#include "GUIMenu/Asura_GUIMenu_Widget_Slider.h"

#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "Interface/Asura_Cursor.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"

// data: 0x01A2ECBC
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertSliderStyleFlags[3] = {
    { 65536, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_SLIDER_STYLE_NUM_STEPS },
    { 131072, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_SLIDER_STYLE_FLAGS },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};

// match: 0x00FE73D0
Asura_GUIMenu_Widget_Slider::Asura_GUIMenu_Widget_Slider()
    : m_pxPath(NULL),
      m_fPosition(0.0f),
      m_fOldPosition(0.0f),
      m_fTimeElapsed(0.0f),
      m_uNumSteps(0),
      m_uEditingAudioHash(0),
      m_uSliderFlags(0),
      m_hAudio(-1),
      m_fConsoleVarLowerLimit(0.0f),
      m_fConsoleVarUpperLimit(1.0f),
      m_bCursorDrag(false),
      m_uButtonRepeatPhase(0),
      m_fCurrentRepeatDelay(0.0f),
      m_fInitialRepeatDelay(0.3f),
      m_fSecondaryRepeatDelay(0.1f)
{
    m_usType = 2003;
}

// match: 0x00FE75F0
Asura_GUIMenu_Widget_Slider::~Asura_GUIMenu_Widget_Slider()
{
}

// match: 0x00FE7660
void Asura_GUIMenu_Widget_Slider::Update(float fElapsedTime)
{
    InitFromConsoleVar();
    Asura_GUIMenu_Root::Update(fElapsedTime);
    m_fTimeElapsed = fElapsedTime;

    switch (GetCurrentState()) {
        break;
        case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
            if (IsSliderFlagSet(4) && !m_bCursorDrag) {
                SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_EDITING);
            } else {
                SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
            }
            break;
            break;
        case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
            SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
            break;
        case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
            SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
            break;
        case ASURA_GUIMENU_WIDGET_STATE_EDITING:
            if (m_hAudio != -1 && (m_uSliderFlags & 1)) {
                if (!Asura_Sound_Event_System::IsLooping(m_hAudio) && (m_uSliderFlags & 2)) {
                    if (Asura_Sound_Event_System::IsPlaying(m_hAudio)) {
                        Asura_Sound_Event_System::SetVolumeScale(m_hAudio, m_fPosition);
                    } else {
                        StopEditingAudio();
                        PlayEditingAudio();
                    }
                }
            }
            break;
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {
        m_ppxContainerParts[u]->Update(fElapsedTime);
    }

    if (m_pxPath != NULL) {
        m_pxPath->SetCurrentPathValue(m_fPosition);

        if (m_fOldPosition != m_fPosition) {
            if (GetFlag(128) == true) {
                Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 1, 2003, Asura_Maths::FloatToInt(m_fPosition * 100.0f));
            }
        }

        m_fOldPosition = m_fPosition;
    }
}

// match: 0x00FE7A20
void Asura_GUIMenu_Widget_Slider::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_Slider *pxSourceSlider = static_cast<const Asura_GUIMenu_Widget_Slider *>(pxSource);
    SetEditingAudioHash(pxSourceSlider->GetEditingAudioHash());
    SetSliderFlags(pxSourceSlider->GetSliderFlags());
    SetNumSteps(pxSourceSlider->GetNumSteps());
    m_xConsoleVar.Copy(&pxSourceSlider->m_xConsoleVar);
}

// match: 0x00FE7CA0
unsigned int Asura_GUIMenu_Widget_Slider::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    unsigned int uButtonsTrapped = 0;
    unsigned int uButtonPresses = xInput.m_uButtonPresses;
    bool bUseCursor = xInput.m_bUseCursor;

    if (Asura_Cursor::IsTouchScreen() && xInput.m_bIsDragging) {
        if (!xInput.m_bWasDragging) {
            uButtonPresses |= 0x40000000;
        } else {
            uButtonPresses |= 0x80000000;
        }
        bUseCursor = true;
    }

    float fStep = 0.0f;
    bool bStep = false;
    if (m_uNumSteps < 2) {
        fStep = m_fTimeElapsed * 1.0f;
        bStep = false;
    } else {
        fStep = 1.0f / static_cast<float>(m_uNumSteps);
        bStep = true;
    }

    Asura_GUIMenu_Widget_State eCurrentWidgetState = GetCurrentState();
    switch (eCurrentWidgetState) {
        case ASURA_GUIMENU_WIDGET_STATE_EDITING: {
            bool bStopEdit = false;

            if (bUseCursor && (uButtonPresses & 0x40000000)) {
                if (IsSliderFlagSet(4) && m_pxPath != NULL) {
                    if (m_pxPath->ContainsPos(xInput.m_xCursorPos)) {
                        uButtonsTrapped |= 0x40000000;
                        m_bCursorDrag = true;
                    }
                }
            }

            if (m_bCursorDrag) {
                if (bUseCursor && (uButtonPresses & 0x80000000) && m_pxPath != NULL) {
                    SetSliderFromCursorPos(xInput.m_xCursorPos);
                }
            } else {
                bool bLeftPressed = (uButtonPresses & 4) != 0;
                bLeftPressed |= (uButtonPresses & 0x20000) != 0;
                bool bRightPressed = (uButtonPresses & 8) != 0;
                bRightPressed |= (uButtonPresses & 0x40000) != 0;

                if (bLeftPressed) {
                    uButtonsTrapped |= 0x20004;
                }
                if (bRightPressed) {
                    uButtonsTrapped |= 0x40008;
                }

                bool bPressed = bLeftPressed | bRightPressed;

                if (!HandleInputAutoRepeat(bPressed)) {
                    bLeftPressed = false;
                    bRightPressed = false;
                }

                if (bLeftPressed) {
                    m_fPosition -= fStep;
                    if (m_fPosition < 0.0f) {
                        m_fPosition = 0.0f;
                        bStep = false;
                    }

                    SetConsoleVar();

                    if (bStep && !(m_uSliderFlags & 2)) {
                        PlayEditingAudio();
                    }
                } else if (bRightPressed) {
                    m_fPosition += fStep;
                    if (m_fPosition > 1.0f) {
                        m_fPosition = 1.0f;
                        bStep = false;
                    }

                    SetConsoleVar();

                    if (bStep && bStep && !(m_uSliderFlags & 2)) {
                        PlayEditingAudio();
                    }
                } else if ((uButtonPresses & 16) || (uButtonPresses & 16384)) {
                    if (!IsSliderFlagSet(4)) {
                        bStopEdit = true;
                        if (uButtonPresses & 16) {
                            uButtonsTrapped |= 16;
                            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
                        } else {
                            uButtonsTrapped |= 16384;
                            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_CANCEL);
                        }
                    }
                }

                if (IsSliderFlagSet(4) == true) {
                    bool bNavigateChange = false;
                    unsigned int uHashExitID = 0;

                    if (uButtonPresses & 1) {
                        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP);
                        uButtonsTrapped |= 1;
                        bNavigateChange = true;
                    } else if (uButtonPresses & 2) {
                        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN);
                        uButtonsTrapped |= 2;
                        bNavigateChange = true;
                    }

                    if (uHashExitID != 0) {
                        Asura_GUIMenu_System::DispatchMessage(uHashExitID, GetID(), 4, 0, 0);
                        Asura_GUIMenu_System::DispatchMessage(this, GetID(), 5, 0, 0);
                    }

                    if (bNavigateChange) {
                        if (uHashExitID != 0) {
                            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
                        } else {
                            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
                        }
                    }
                }
            }

            if (bStopEdit) {
                SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
                SetConsoleVar();
                StopEditingAudio();
                m_bCursorDrag = false;
            }
            break;
        }
        default: {
            uButtonsTrapped |= ProcessNavigationInput(uButtonPresses);

            bool bStartEdit = false;
            if (uButtonPresses & 16) {
                if (eCurrentWidgetState != ASURA_GUIMENU_WIDGET_STATE_DISABLED) {
                    uButtonsTrapped |= 16;
                    bStartEdit = true;
                    m_bCursorDrag = false;
                }
            } else if (bUseCursor && (uButtonPresses & 0x40000000) && m_pxPath != NULL) {
                if (m_pxPath->ContainsPos(xInput.m_xCursorPos)) {
                    uButtonsTrapped |= 0x40000000;
                    bStartEdit = true;
                    m_bCursorDrag = true;
                    SetSliderFromCursorPos(xInput.m_xCursorPos);
                }
            }

            if (bStartEdit) {
                SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_EDITING);
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
                if (m_uSliderFlags & 2) {
                    PlayEditingAudio();
                }
            }
            break;
        }
    }

    return uButtonsTrapped;
}

// match: 0x00FE83E0
bool Asura_GUIMenu_Widget_Slider::HandleInputAutoRepeat(bool bHeldValue)
{
    bool bRetVal = bHeldValue;
    if (bHeldValue == true) {
        switch (m_uButtonRepeatPhase) {
            case 1:
                m_fCurrentRepeatDelay -= m_fTimeElapsed;
                if (m_fCurrentRepeatDelay < 0.0f) {
                    m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                    m_uButtonRepeatPhase++;
                } else {
                    bRetVal = false;
                }
                break;
            case 2:
                m_fCurrentRepeatDelay -= m_fTimeElapsed;
                if (m_fCurrentRepeatDelay < 0.0f) {
                    m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                } else {
                    bRetVal = false;
                }
                break;
            default:
                m_uButtonRepeatPhase++;
                m_fCurrentRepeatDelay = m_fInitialRepeatDelay;
                break;
        }
    } else {
        m_uButtonRepeatPhase = 0;
        m_fCurrentRepeatDelay = 0.0f;
    }
    return bRetVal;
}

// match: 0x00FE85D0
void Asura_GUIMenu_Widget_Slider::PlayEditingAudio()
{
    if (m_uEditingAudioHash != 0) {
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uEditingAudioHash);
        if (pxEvent != NULL) {
            Asura_Vector_3 xPos(*Asura_Camera::GetPosition());
            if (m_uSliderFlags & 2) {
                if (m_hAudio == -1) {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, &m_hAudio, &xPos, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
                    if (m_uSliderFlags & 1) {
                        Asura_Sound_Event_System::SetVolumeScale(m_hAudio, m_fPosition);
                    }
                }
            } else {
                int hTemp = -1;
                Asura_Sound_Event_System::PlayEvent(pxEvent, &hTemp, &xPos, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
                if ((m_uSliderFlags & 1) && hTemp != -1) {
                    Asura_Sound_Event_System::SetVolumeScale(hTemp, m_fPosition);
                }
                if (hTemp != -1) {
                    Asura_Sound_Event_System::FinishedWithHandle(hTemp);
                }
            }
        }
    }
}

// match: 0x00FE87D0
void Asura_GUIMenu_Widget_Slider::StopEditingAudio()
{
    if (m_hAudio != -1) {
        Asura_Sound_Event_System::Stop(m_hAudio, -1.0f, true);
        m_hAudio = -1;
    }
}

// match: 0x00FE8860
bool Asura_GUIMenu_Widget_Slider::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    InitFromConsoleVar();
    Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 2, 2003, 0);
    return true;
}

// match: 0x00FE88F0
bool Asura_GUIMenu_Widget_Slider::OnDeInit(const Asura_Message_GUIMenu_Notify * /*pxMessage*/)
{
    if (GetFlag(64) == true) {
        Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 1, 2003, Asura_Maths::FloatToInt(m_fPosition * 100.0f));
        SetConsoleVar();
    }
    return true;
}

// match: 0x00FE89B0
bool Asura_GUIMenu_Widget_Slider::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled = false;
    if (pxMessage->uFromID != GetID()) {
        if (pxMessage->WidgetType == 2003) {
            m_fPosition = static_cast<float>(pxMessage->uData) / 100.0f;
            SetConsoleVar();
        }
        bHandled = true;
    }
    return bHandled;
}

// match: 0x00FE8A70
bool Asura_GUIMenu_Widget_Slider::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled = false;
    if (pxMessage->uFromID != GetID()) {
        Asura_GUIMenu_System::DispatchMessage(pxMessage->uFromID, GetID(), 1, 2003, Asura_Maths::FloatToInt(m_fPosition * 100.0f));
        bHandled = true;
    }
    return bHandled;
}

// match: 0x00FE8B30
bool Asura_GUIMenu_Widget_Slider::OnClicked(const Asura_Message_GUIMenu_Notify * /*pxMessage*/)
{
    return true;
}

// match: 0x00FE8B70
bool Asura_GUIMenu_Widget_Slider::OnRollIn(const Asura_Message_GUIMenu_Notify * /*pxMessage*/)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}

// match: 0x00FE8BD0
bool Asura_GUIMenu_Widget_Slider::OnRollOut(const Asura_Message_GUIMenu_Notify * /*pxMessage*/)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}

// match: 0x00FE8C30
bool Asura_GUIMenu_Widget_Slider::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_State eNewState;
    if (pxMessage->uData) {
        if (IsFocusedObject()) {
            eNewState = ASURA_GUIMENU_WIDGET_STATE_HILIGHTED;
        } else {
            eNewState = ASURA_GUIMENU_WIDGET_STATE_DEFAULT;
        }
    } else {
        eNewState = ASURA_GUIMENU_WIDGET_STATE_DISABLED;
    }

    SetCurrentState(eNewState);
    return true;
}

// match: 0x00FE8CD0
void Asura_GUIMenu_Widget_Slider::SetActivePathFromHash(unsigned int uHashID)
{
    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {
        if (m_ppxContainerParts[u]->GetID() == uHashID) {
            if (m_ppxContainerParts[u]->GetType() == 1003) {
                m_pxPath = static_cast<Asura_GUIMenu_Element_Path *>(m_ppxContainerParts[u]);
                return;
            }
        }
    }
}

// match: 0x00FE8DB0
unsigned int Asura_GUIMenu_Widget_Slider::GetActivePathHash() const
{
    unsigned int uHashID = 0;
    if (m_pxPath != NULL) {
        uHashID = m_pxPath->GetID();
    }
    return uHashID;
}
































































































































































































































































// match: 0x00FE8E30
void Asura_GUIMenu_Widget_Slider::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    ReadAllChildObjects(xStream, this);

    unsigned int uHashActivePath;
    xStream >> uHashActivePath;
    SetActivePathFromHash(uHashActivePath);

    switch (uChunkVersion) {
        case 0: {
            break;
        }
        case 1: {
            float fStep;
            xStream >> fStep;
            m_uNumSteps = (fStep == 0.0f) ? 0 : Asura_Maths::FloatToInt_Near(1.0f / fStep);
            xStream >> m_uEditingAudioHash;
            xStream >> m_uSliderFlags;
            break;
        }
        case 2: {
            float fStep;
            xStream >> fStep;
            m_uNumSteps = (fStep == 0.0f) ? 0 : Asura_Maths::FloatToInt_Near(1.0f / fStep);
            xStream >> m_uEditingAudioHash;
            xStream >> m_uSliderFlags;
            m_xConsoleVar.ReadFromChunkStream(xStream);
            break;
        }
        case 3: {
            xStream >> m_uNumSteps;
            xStream >> m_uEditingAudioHash;
            xStream >> m_uSliderFlags;
            m_xConsoleVar.ReadFromChunkStream(xStream);
            break;
        }
        default: {
















            ASURA_ASSERTF(false, "Unhandled chunk version ( %d ) for GUIMenu Slider", uChunkVersion);
            break;
        }
    }
}

// match: 0x00FE9230
void Asura_GUIMenu_Widget_Slider::SetupDefaultElements()
{
}

// match: 0x00FE9270
void Asura_GUIMenu_Widget_Slider::InitFromConsoleVar()
{
    if (!m_xConsoleVar.IsBlank()) {
        float fInitVal;
        float fRange;
        m_xConsoleVar.Update();
        m_xConsoleVar.GetFloatValue(fInitVal);
        Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleVar.GetHash());
        if (pxVar != NULL) {
            m_fConsoleVarLowerLimit = pxVar->m_xData.fLowerLimit;
            m_fConsoleVarUpperLimit = pxVar->m_xData.fUpperLimit;
        }

        fRange = m_fConsoleVarUpperLimit - m_fConsoleVarLowerLimit;
        m_fPosition = (fInitVal - m_fConsoleVarLowerLimit) / fRange;
    }
}

// match: 0x00FE93F0
void Asura_GUIMenu_Widget_Slider::SetConsoleVar() const
{
    if (!m_xConsoleVar.IsBlank()) {
        float fFinalVal;
        float fRange = m_fConsoleVarUpperLimit - m_fConsoleVarLowerLimit;
        fFinalVal = (m_fPosition * fRange) + m_fConsoleVarLowerLimit;
        m_xConsoleVar.SetFloatValue(fFinalVal);
    }
}

// match: 0x00FE94C0
void Asura_GUIMenu_Widget_Slider::SetSliderFromCursorPos(const Asura_Vector_2 &xCursorPos)
{
    if (m_pxPath == NULL) {
        return;
    }
    m_fPosition = m_pxPath->GetPathValueNearestPosition(xCursorPos, true);
    SetConsoleVar();
}

// match: 0x00FE9550
void Asura_GUIMenu_Widget_Slider::SetSliderFlag(unsigned int uSliderFlag, bool bTrueOrFalse)
{
    if (bTrueOrFalse) {
        m_uSliderFlags |= uSliderFlag;
    } else {
        m_uSliderFlags &= (0xFFFFFFFF - uSliderFlag);
    }
}

// match: 0x00FE95D0
bool Asura_GUIMenu_Widget_Slider::IsSliderFlagSet(unsigned int uSliderFlag) const
{
    return (m_uSliderFlags & uSliderFlag) != 0;
}

// match: 0x00FE9620
bool Asura_GUIMenu_Widget_Slider::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (m_pxPath == pxObject) {
        m_pxPath = NULL;
    }
    return Asura_GUIMenu_Root::RemoveFromThisContainer(pxObject);
}

#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_Widget_CheckBox.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugText.h"

// data: 0x01A2EB14
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertCheckboxStyleFlags[2] = {
    { Asura_GUIMenu_Widget_CheckBox::ASURA_GUIMENU_WIDGET_CHECKBOX_LOCAL_FLAG_FLAGS_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_CHECKBOX_STYLE_FLAG_FLAGS },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};












































// match: 0x00FC6C20
// Asura_GUIMenu_Widget_CheckBox::Asura_GUIMenu_Widget_CheckBox
Asura_GUIMenu_Widget_CheckBox::Asura_GUIMenu_Widget_CheckBox()
    : m_bIsOn(false), m_uCheckboxFlags(0)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX;
}




// match: 0x00FC6D30
// Asura_GUIMenu_Widget_CheckBox::~Asura_GUIMenu_Widget_CheckBox
Asura_GUIMenu_Widget_CheckBox::~Asura_GUIMenu_Widget_CheckBox()
{
}





// match: 0x00FC6DA0
// Asura_GUIMenu_Widget_CheckBox::Render
void Asura_GUIMenu_Widget_CheckBox::Render(unsigned int uState)
{
    PARENT::Render(uState);
}



// match: 0x00FC6E00
// Asura_GUIMenu_Widget_CheckBox::Update
void Asura_GUIMenu_Widget_CheckBox::Update(float fElapsedTime)
{
    Asura_GUIMenu_Root::Update(fElapsedTime);

    switch (GetCurrentState()) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT:
    case ASURA_GUIMENU_WIDGET_STATE_DISABLED:
        break;

    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;

    case ASURA_GUIMENU_WIDGET_STATE_HILIGHTED:
        break;

    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;

    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        break;
    }













    if (IsCheckboxFlagSet(2)) {
        switch (m_xConsoleVar.GetType()) {
        case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
        {
            m_xConsoleVar.GetBoolValue(m_bIsOn);
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_INVALID:
        {
            ASURA_ASSERTF(false, "Checkbox var is invalid. Either var doesn't exist or hasn't been created yet. :%s", GetNameAsChar());
            break;
        }
        default:
        {




            ASURA_ASSERTF(false, "Checkbox supports bool types only at present :%s", GetNameAsChar());
            break;
        }
        }
    }
}




// match: 0x00FC7040
// Asura_GUIMenu_Widget_CheckBox::Copy
void Asura_GUIMenu_Widget_CheckBox::Copy(const Asura_GUIMenu_Root *pxSource)
{
    PARENT::Copy(pxSource);
    const Asura_GUIMenu_Widget_CheckBox *pxSourceCheckbox = static_cast<const Asura_GUIMenu_Widget_CheckBox *>(pxSource);
    m_xConsoleVar.Copy(&pxSourceCheckbox->m_xConsoleVar);
    m_uCheckboxFlags = pxSourceCheckbox->GetCheckboxFlags();
}



// match: 0x00FC70F0
// Asura_GUIMenu_Widget_CheckBox::CopySpecial
void Asura_GUIMenu_Widget_CheckBox::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    PARENT::CopySpecial(pxSource, eCopyType);
    if (pxSource->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX) {
        const Asura_GUIMenu_Widget_CheckBox *pxSourceCheckbox = static_cast<const Asura_GUIMenu_Widget_CheckBox *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_MAIN) {
            m_xConsoleVar.Copy(&pxSourceCheckbox->m_xConsoleVar);
            m_uCheckboxFlags = pxSourceCheckbox->GetCheckboxFlags();
        }
    }
}






// match: 0x00FC71C0
// Asura_GUIMenu_Widget_CheckBox::ProcessInputActivity
unsigned int Asura_GUIMenu_Widget_CheckBox::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    unsigned int uButtonsTrapped = 0;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    bool bNavigateChange = false;
    bool bDataChange = false;
    unsigned int uHashExitID = 0;

    if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_UP)) {
        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP);
        uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_UP);
        bNavigateChange = true;
    } else if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_DOWN)) {
        uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN);
        uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_DOWN);
        bNavigateChange = true;
    } else if (IsCheckboxFlagSet(1)) {
        if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_LEFT)) {
            uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_LEFT);
            bDataChange = true;
        } else if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT)) {
            uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT);
            bDataChange = true;
        }
    } else {
        if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_LEFT)) {
            uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_LEFT);
            uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_LEFT);
            bNavigateChange = true;
        } else if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT)) {
            uHashExitID = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_RIGHT);
            uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_RIGHT);
            bNavigateChange = true;
        }
    }

    if (xInput.m_bUseCursor && ContainsPos(xInput.m_xCursorPos)) {
        if (uButtonPresses & (1 << ASURA_GUIMENU_ACTION_BITSHIFT_CLICK)) {
            uButtonsTrapped |= (1 << ASURA_GUIMENU_ACTION_BITSHIFT_CLICK);
            bDataChange = true;
        }
    }

    if (uHashExitID != 0 && GetID() != uHashExitID) {
        Asura_GUIMenu_System::DispatchMessageA(uHashExitID, GetID(), 4, 0, 0);
        Asura_GUIMenu_System::DispatchMessageA(this, GetID(), 5, 0, 0);
    }

    if (bNavigateChange) {
        if (uHashExitID != 0) {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
        } else {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
        }
    }

    if (bDataChange) {
        m_bIsOn ^= true;
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_VALUE_CHANGE);

        unsigned int uFlags = GetFlags();
        uFlags |= 128;
        SetFlags(uFlags);

        if (GetFlag(128) == true) {
            Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX, m_bIsOn);
            SetConsoleVar();
        }
    }

    if (uButtonsTrapped == 0) {
        uButtonsTrapped = PARENT::ProcessInputActivity(xInput);
    }

    return uButtonsTrapped;
}


































// match: 0x00FC74F0
// Asura_GUIMenu_Widget_CheckBox::SetCheckboxFlags
void Asura_GUIMenu_Widget_CheckBox::SetCheckboxFlags(unsigned int uNumericFlags)
{
    m_uCheckboxFlags = uNumericFlags;
}

// match: 0x00FC7540
// Asura_GUIMenu_Widget_CheckBox::SetCheckboxFlag
void Asura_GUIMenu_Widget_CheckBox::SetCheckboxFlag(unsigned int uNumericFlag, bool bTrueOrFalse)
{
    if (bTrueOrFalse) {
        m_uCheckboxFlags |= uNumericFlag;
    } else {
        m_uCheckboxFlags &= (0xFFFFFFFF - uNumericFlag);
    }
}




// match: 0x00FC75C0
// Asura_GUIMenu_Widget_CheckBox::GetCheckboxFlags
unsigned int Asura_GUIMenu_Widget_CheckBox::GetCheckboxFlags() const
{
    return m_uCheckboxFlags;
}

// match: 0x00FC7600
// Asura_GUIMenu_Widget_CheckBox::GetCheckboxFlagsAsPtr
unsigned int *Asura_GUIMenu_Widget_CheckBox::GetCheckboxFlagsAsPtr()
{
    return &m_uCheckboxFlags;
}

// match: 0x00FC7640
// Asura_GUIMenu_Widget_CheckBox::IsCheckboxFlagSet
bool Asura_GUIMenu_Widget_CheckBox::IsCheckboxFlagSet(unsigned int uCheckboxFlag) const
{
    return (m_uCheckboxFlags & uCheckboxFlag) != 0;
}


// match: 0x00FC7690
// Asura_GUIMenu_Widget_CheckBox::OnInit
bool Asura_GUIMenu_Widget_CheckBox::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    PARENT::OnInit(pxMessage);
    InitFromConsoleVar();

    Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 2, ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX, 0);

    return true;
}



// match: 0x00FC7720
// Asura_GUIMenu_Widget_CheckBox::OnDeInit
bool Asura_GUIMenu_Widget_CheckBox::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (GetFlag(64) == true) {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX, m_bIsOn);
        SetConsoleVar();
    }

    return true;
}


// match: 0x00FC77C0
// Asura_GUIMenu_Widget_CheckBox::OnDataChange
bool Asura_GUIMenu_Widget_CheckBox::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled = false;
    if (pxMessage->uFromID != GetID()) {
        if (pxMessage->WidgetType == ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX) {
            m_bIsOn = pxMessage->uData != 0;
            SetConsoleVar();
        }

        bHandled = true;
    }
    return bHandled;
}





// match: 0x00FC7860
// Asura_GUIMenu_Widget_CheckBox::OnDataRequest
bool Asura_GUIMenu_Widget_CheckBox::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled = false;
    if (pxMessage->uFromID != GetID()) {
        Asura_GUIMenu_System::DispatchMessageA(pxMessage->uFromID, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX, m_bIsOn);

        bHandled = true;
    }
    return bHandled;
}




// match: 0x00FC7900
// Asura_GUIMenu_Widget_CheckBox::OnClicked
bool Asura_GUIMenu_Widget_CheckBox::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bToggle = false;
    if (pxMessage->uData == (1 << ASURA_GUIMENU_ACTION_BITSHIFT_ACCEPT) && !IsCheckboxFlagSet(1)) {
        bToggle = true;
    } else if (pxMessage->uData == (1 << ASURA_GUIMENU_ACTION_BITSHIFT_CLICK)) {
        bToggle = true;
    }

    if (bToggle) {
        m_bIsOn ^= true;
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
    }

    unsigned int uFlags = GetFlags();
    uFlags |= 128;
    SetFlags(uFlags);

    if (GetFlag(128) == true) {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFFu, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_CHECKBOX, m_bIsOn);
        SetConsoleVar();
    }

    return true;
}













// match: 0x00FC7A40
// Asura_GUIMenu_Widget_CheckBox::OnRollIn
bool Asura_GUIMenu_Widget_CheckBox::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}

// match: 0x00FC7AA0
// Asura_GUIMenu_Widget_CheckBox::OnRollOut
bool Asura_GUIMenu_Widget_CheckBox::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}

// match: 0x00FC7B00
// Asura_GUIMenu_Widget_CheckBox::OnEnable
bool Asura_GUIMenu_Widget_CheckBox::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_State eNewState;
    if (pxMessage->uData != 0) {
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





// match: 0x00FC7BA0
// Asura_GUIMenu_Widget_CheckBox::ReadFromChunkStream
void Asura_GUIMenu_Widget_CheckBox::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    PARENT::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);

    ReadAllChildObjects(xStream, this);

    if (uChunkVersion >= 1) {
        m_xConsoleVar.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 2) {
        xStream >> m_uCheckboxFlags;
    }
}









































































// match: 0x00FC7C50
// Asura_GUIMenu_Widget_CheckBox::SetupDefaultElements
void Asura_GUIMenu_Widget_CheckBox::SetupDefaultElements()
{
}



// match: 0x00FC7C90
// Asura_GUIMenu_Widget_CheckBox::InitFromConsoleVar
void Asura_GUIMenu_Widget_CheckBox::InitFromConsoleVar()
{
    m_xConsoleVar.Update();
    m_xConsoleVar.GetBoolValue(m_bIsOn);
}
// match: 0x00FC7D20
// Asura_GUIMenu_Widget_CheckBox::SetConsoleVar
void Asura_GUIMenu_Widget_CheckBox::SetConsoleVar() const
{
    m_xConsoleVar.SetBoolValue(m_bIsOn);
}
// match: 0x00FC7D90
// Asura_GUIMenu_Widget_CheckBox::RenderFunctionalAdditionalInfo
void Asura_GUIMenu_Widget_CheckBox::RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol)
{
    unsigned int uTextColour = 0xFFFFFFFF;
    if (m_bIsOn) {
        Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "On");
    } else {
        Asura_DebugText::AddTextBlock(uCol, uRow++, uTextColour, 0, "Off");
    }
    Asura_String xVarStr = m_xConsoleVar.BuildDebugStr();
    Asura_DebugText::AddTextBlock(uCol + 2, uRow, uTextColour, 0, "%s", xVarStr.GetString());
    ++uRow;
}

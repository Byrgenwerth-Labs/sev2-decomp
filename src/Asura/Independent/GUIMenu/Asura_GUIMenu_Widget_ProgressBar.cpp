#include "Asura_GUIMenu_Widget_ProgressBar.h"
#include "Asura_GUIMenu_Element_Image.h"
#include "Asura_GUIMenu_System.h"
#include "Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Memory/Asura_Mem.h"
#include "Core/Asura_Maths.h"

// data: 0x01A2EC64
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertProgressBarStyleFlags[5] = {
    { Asura_GUIMenu_Widget_ProgressBar::ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_MINIMUM_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_MINIMUM },
    { Asura_GUIMenu_Widget_ProgressBar::ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_MAXIMUM_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_MAXIMUM },
    { Asura_GUIMenu_Widget_ProgressBar::ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_STEP_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_STEP },
    { Asura_GUIMenu_Widget_ProgressBar::ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_OVERLAYS_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_PROGRESSBAR_STYLE_FLAG_OVERLAYS },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};













// match: 0x00FE4690
// Asura_GUIMenu_ProgressBar_Overlay_Info::Reset
void Asura_GUIMenu_ProgressBar_Overlay_Info::Reset()
{
    m_uHashImageID = 0u;

    m_xCurrentRect.Set(0.0f, 0.0f, 0.0f, 0.0f);

    m_xOrgUV.Zero();
    m_xCurrentUV.Zero();
    m_eAxisMovement = ASURA_GUIMENU_PROGRESSBAR_AXIS_NONE;
    m_uOverlayFlags = 0u;
}
// pdbx: overlap: the first line entry of Asura_GUIMenu_ProgressBar_Overlay_Info::CopyFromElementImage is line 47, but line 44 is the first free one
// match: 0x00FE4800
// Asura_GUIMenu_ProgressBar_Overlay_Info::CopyFromElementImage
void Asura_GUIMenu_ProgressBar_Overlay_Info::CopyFromElementImage(const Asura_GUIMenu_Element_Image *const pxImage)
{
    if (pxImage != NULL) {
        m_uHashImageID = pxImage->GetID();
        m_xOrgUV.xUV0 = pxImage->GetUV(0);
        m_xOrgUV.xUV1 = pxImage->GetUV(1);
    }
}






















// match: 0x00FE48B0
// Asura_GUIMenu_Widget_ProgressBar::Asura_GUIMenu_Widget_ProgressBar
Asura_GUIMenu_Widget_ProgressBar::Asura_GUIMenu_Widget_ProgressBar()
    : m_fElapsedTime(0.0f)
    , m_fPosition(0.0f)
    , m_fOldPosition(0.0f)
    , m_fMinValue(0.0f)
    , m_fMaxValue(1.0f)
    , m_fStepValue(0.0f)
    , m_bUpdatePositionFromConsoleVar(false)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR;
    for (unsigned int u = 0; u < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; u++) {
        m_axImageOverlayToChange[u].Reset();
    }
}







// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_ProgressBar::~Asura_GUIMenu_Widget_ProgressBar is line 103, but line 103 is the first free one
// match: 0x00FE4B30
// Asura_GUIMenu_Widget_ProgressBar::~Asura_GUIMenu_Widget_ProgressBar
Asura_GUIMenu_Widget_ProgressBar::~Asura_GUIMenu_Widget_ProgressBar()
{
} // pdbx: the closing brace's line entry is line 105





// match: 0x00FE4BA0
// Asura_GUIMenu_Widget_ProgressBar::Render
void Asura_GUIMenu_Widget_ProgressBar::Render(unsigned int uState)
{
    int iOverlayIndex;
    Asura_GUIMenu_Widget_State eState;
    if (IsRenderingDisabled()) {
        return;
    }

    eState = GetCurrentState();

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; u++) {
        if (m_ppxContainerParts[u]->IsActionEnabled(eState)) {
            iOverlayIndex = IsImageOverlay(m_ppxContainerParts[u]->GetID());
            if (iOverlayIndex != -1) {
                RenderImageOverlay(iOverlayIndex, u, uState);
            } else {
                m_ppxContainerParts[u]->Render(uState);
            }
        }
    }
}













// match: 0x00FE4CF0
// Asura_GUIMenu_Widget_ProgressBar::RenderImageOverlay
void Asura_GUIMenu_Widget_ProgressBar::RenderImageOverlay(unsigned int uOverlayIndex, unsigned int uContainerIndex, unsigned int uState)
{
    if (uOverlayIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS) {
        Asura_GUIMenu_Element_Image *pxImage = static_cast<Asura_GUIMenu_Element_Image *>(m_ppxContainerParts[uContainerIndex]);
        if (pxImage != NULL) {
            Asura_GUIMenu_ProgressBar_Overlay_Info *pxOverlay = GetActiveOverlayImageDataPtr(uOverlayIndex);
            UpdateProgressBarElementInfo(pxOverlay, pxImage);

            Asura_Bounding_Rectangle xOriginalScaledWorldBounds = pxImage->GetScaledWorldBounds();
            Asura_GUIMenu_UV_Set xOriginalUVs;
            xOriginalUVs.xUV0 = pxImage->GetUV(0);
            xOriginalUVs.xUV1 = pxImage->GetUV(1);

            pxImage->SetScaledWorldBounds(pxOverlay->m_xCurrentRect);
            pxImage->SetUV(0, pxOverlay->m_xCurrentUV.xUV0);
            pxImage->SetUV(1, pxOverlay->m_xCurrentUV.xUV1);

            pxImage->Render(uState);

            pxImage->SetScaledWorldBounds(xOriginalScaledWorldBounds);
            pxImage->SetUV(0, xOriginalUVs.xUV0);
            pxImage->SetUV(1, xOriginalUVs.xUV1);
        }
    }
}















// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_ProgressBar::Update is line 193, but line 191 is the first free one
// match: 0x00FE4F10
// Asura_GUIMenu_Widget_ProgressBar::Update
void Asura_GUIMenu_Widget_ProgressBar::Update(float fElapsedTime)
{
    Asura_GUIMenu_Root::Update(fElapsedTime);
    m_fElapsedTime = fElapsedTime;
    switch (GetCurrentState()) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT:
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
    default:
        break;
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; u++) {
        m_ppxContainerParts[u]->Update(fElapsedTime);
    }

    UpdatePositionFromConsoleVar();
}


















// match: 0x00FE5060
// Asura_GUIMenu_Widget_ProgressBar::Copy
void Asura_GUIMenu_Widget_ProgressBar::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_ProgressBar *pxSourceProgressBar = static_cast<const Asura_GUIMenu_Widget_ProgressBar *>(pxSource);
    SetMinAndMaxValue(pxSourceProgressBar->m_fMinValue, pxSourceProgressBar->m_fMaxValue);
    SetStepValue(pxSourceProgressBar->m_fStepValue);

    m_xConsoleVar.Copy(&pxSourceProgressBar->m_xConsoleVar);
    m_bUpdatePositionFromConsoleVar = pxSourceProgressBar->m_bUpdatePositionFromConsoleVar;

    CopyOverlayInfo(pxSourceProgressBar);
}




// match: 0x00FE5160
// Asura_GUIMenu_Widget_ProgressBar::CopyOverlayInfo
void Asura_GUIMenu_Widget_ProgressBar::CopyOverlayInfo(const Asura_GUIMenu_Widget_ProgressBar *pxSourceProgressBar)
{
    if (pxSourceProgressBar != NULL) {
        const Asura_GUIMenu_ProgressBar_Overlay_Info *pxOverlayInfo = NULL;
        Asura_GUIMenu_Root *pxSourceItem = NULL;
        Asura_GUIMenu_Root *pxDestItem = NULL;
        Asura_String xLocalName;
        for (unsigned int u = 0; u < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; u++) {
            pxOverlayInfo = &pxSourceProgressBar->m_axImageOverlayToChange[u];
            if (pxOverlayInfo != NULL) {
                pxSourceItem = pxSourceProgressBar->SearchForOverlayContainerItem(pxOverlayInfo->m_uHashImageID);
                if (pxSourceItem != NULL) {
                    pxDestItem = FindContainerItemByLocalNameHash(pxSourceItem->GetNameHash(), true);
                    if (pxDestItem != NULL) {
                        SetActiveOverlayImageData(u, pxDestItem->GetID(), pxOverlayInfo->m_eAxisMovement, pxOverlayInfo->m_uOverlayFlags);
                    }
                }
            }
        }

        m_xConsoleVar = pxSourceProgressBar->GetConsoleVar();
        m_bUpdatePositionFromConsoleVar = !m_xConsoleVar.IsBlank();
    }
}














// match: 0x00FE5470
// Asura_GUIMenu_Widget_ProgressBar::Resize
void Asura_GUIMenu_Widget_ProgressBar::Resize(const Asura_Bounding_Rectangle &xBounds)
{
    Asura_GUIMenu_Root::Resize(xBounds);

    UpdateActiveOverlayImageData();
}

// match: 0x00FE54D0
// Asura_GUIMenu_Widget_ProgressBar::UpdateProgressBarElementInfo
void Asura_GUIMenu_Widget_ProgressBar::UpdateProgressBarElementInfo(Asura_GUIMenu_ProgressBar_Overlay_Info *pxOverlay, const Asura_GUIMenu_Element_Image *pxImage)
{
    if (pxImage != NULL && pxOverlay != NULL) {
        pxOverlay->m_xCurrentRect = pxImage->GetScaledWorldBounds();
        pxOverlay->m_xOrgUV.xUV0 = pxImage->GetUV(0);
        pxOverlay->m_xOrgUV.xUV1 = pxImage->GetUV(1);
        pxOverlay->m_xCurrentUV = pxOverlay->m_xOrgUV;
        switch (pxOverlay->m_eAxisMovement) {
        case ASURA_GUIMENU_PROGRESSBAR_AXIS_NORTH: {
            float fHeight = pxOverlay->m_xCurrentRect.MaxY - pxOverlay->m_xCurrentRect.MinY;
            pxOverlay->m_xCurrentRect.MinY = pxOverlay->m_xCurrentRect.MaxY - (fHeight * m_fPosition);
            if (pxOverlay->m_uOverlayFlags & 1) {
                float fUVHeight = pxOverlay->m_xOrgUV.xUV1.v - pxOverlay->m_xOrgUV.xUV0.v;
                pxOverlay->m_xCurrentUV.xUV0.v = pxOverlay->m_xOrgUV.xUV1.v - (fUVHeight * m_fPosition);
            }
            break;
        }
        case ASURA_GUIMENU_PROGRESSBAR_AXIS_EAST: {
            float fWidth = pxOverlay->m_xCurrentRect.MaxX - pxOverlay->m_xCurrentRect.MinX;
            pxOverlay->m_xCurrentRect.MaxX = pxOverlay->m_xCurrentRect.MinX + (fWidth * m_fPosition);
            if (pxOverlay->m_uOverlayFlags & 1) {
                float fUVWidth = pxOverlay->m_xOrgUV.xUV1.u - pxOverlay->m_xOrgUV.xUV0.u;
                pxOverlay->m_xCurrentUV.xUV1.u = pxOverlay->m_xOrgUV.xUV0.u + (fUVWidth * m_fPosition);
            }
            break;
        }
        case ASURA_GUIMENU_PROGRESSBAR_AXIS_SOUTH: {
            float fHeight = pxOverlay->m_xCurrentRect.MaxY - pxOverlay->m_xCurrentRect.MinY;
            pxOverlay->m_xCurrentRect.MaxY = pxOverlay->m_xCurrentRect.MinY + (fHeight * m_fPosition);
            if (pxOverlay->m_uOverlayFlags & 1) {
                float fUVHeight = pxOverlay->m_xOrgUV.xUV1.v - pxOverlay->m_xOrgUV.xUV0.v;
                pxOverlay->m_xCurrentUV.xUV1.v = pxOverlay->m_xOrgUV.xUV0.v + (fUVHeight * m_fPosition);
            }
            break;
        }
        case ASURA_GUIMENU_PROGRESSBAR_AXIS_WEST: {
            float fWidth = pxOverlay->m_xCurrentRect.MaxX - pxOverlay->m_xCurrentRect.MinX;
            pxOverlay->m_xCurrentRect.MinX = pxOverlay->m_xCurrentRect.MaxX - (fWidth * m_fPosition);
            if (pxOverlay->m_uOverlayFlags & 1) {
                float fUVWidth = pxOverlay->m_xOrgUV.xUV1.u - pxOverlay->m_xOrgUV.xUV0.u;
                pxOverlay->m_xCurrentUV.xUV0.u = pxOverlay->m_xOrgUV.xUV1.u - (fUVWidth * m_fPosition);
            }
            break;
        }
        default:
            break;
        }
    }
}






















// match: 0x00FE58B0
// Asura_GUIMenu_Widget_ProgressBar::UpdatePositionFromConsoleVar
void Asura_GUIMenu_Widget_ProgressBar::UpdatePositionFromConsoleVar()
{
    if (m_bUpdatePositionFromConsoleVar) {
        float fConsoleVarValue = 0.0f;
        Asura_CommandConsole_VarRepository::Var::TYPE eType = m_xConsoleVar.GetType();
        if (eType == Asura_CommandConsole_VarRepository::Var::TYPE_INVALID) {
            m_xConsoleVar.Update();
        } else if (eType == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT) {
            m_xConsoleVar.GetFloatValue(fConsoleVarValue);
        } else if (eType == Asura_CommandConsole_VarRepository::Var::TYPE_INT) {
            int iConsoleVarValue = 0;
            m_xConsoleVar.GetIntValue(iConsoleVarValue);
            fConsoleVarValue = (float)iConsoleVarValue;
        }
        UpdateBarPos(fConsoleVarValue);
    }
}










// pdbx: overlap: the first line entry of Asura_GUIMenu_Widget_ProgressBar::OnInit is line 412, but line 409 is the first free one
// match: 0x00FE5A40
// Asura_GUIMenu_Widget_ProgressBar::OnInit
bool Asura_GUIMenu_Widget_ProgressBar::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    Asura_GUIMenu_System::DispatchMessageA(0xffffffffu, GetID(), 2u, 2008u, 0u);
    return true;
} // pdbx: the closing brace's line entry is line 417

// match: 0x00FE5AC0
// Asura_GUIMenu_Widget_ProgressBar::OnDeInit
bool Asura_GUIMenu_Widget_ProgressBar::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (GetFlag(128u) == true) {

        Asura_GUIMenu_System::DispatchMessageA(0xffffffffu, GetID(), 1u, 2008u, Asura_Maths::FloatToInt(m_fPosition * 100.0f));
    }

    return true;
}

// match: 0x00FE5BF0
// Asura_GUIMenu_Widget_ProgressBar::OnDataChange
bool Asura_GUIMenu_Widget_ProgressBar::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled = false;
    float fFinalValue;
    if (pxMessage->uFromID != GetID()) {
        if (pxMessage->WidgetType == ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR) {
            switch ((pxMessage->uActionType >> 16) & 0xFFFF) {
            case 1:
                UpdateBarPos(pxMessage->uData / 100.0f);
                break;
            case 2: {
                fFinalValue = ConvertToRange(m_fPosition);
                Asura_GUIMenu_System::DispatchMessageA(pxMessage->uFromID, GetID(), 1u, ASURA_GUIMENU_TYPEID_WIDGET_PROGRESSBAR, Asura_Maths::FloatToInt(fFinalValue * 100.0f));
                break;
            }
            case 3:
                AddStep();
                break;
            case 4:
                SubstractStep();
                break;
            }
        }
        bHandled = true;
    }
    return bHandled;
}






















// match: 0x00FE5D90
// Asura_GUIMenu_Widget_ProgressBar::OnDataRequest
bool Asura_GUIMenu_Widget_ProgressBar::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandled;
    float fRange;
    float fFinalValue;
    float fMin;
    float fMax;
    bHandled = false;
    if (pxMessage->uFromID != GetID()) {
        fMin = GetMinimumValue();
        fMax = GetMaximumValue();
        fRange = fMax - fMin;
        fFinalValue = fRange * m_fPosition + fMin;



        Asura_GUIMenu_System::DispatchMessageA(pxMessage->uFromID, GetID(), 1u, 2008u, Asura_Maths::FloatToInt(fFinalValue * 100.0f));
        bHandled = true;
    }
    return bHandled;

}

// match: 0x00FE5EA0
// Asura_GUIMenu_Widget_ProgressBar::OnClicked
bool Asura_GUIMenu_Widget_ProgressBar::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FE5EE0
// Asura_GUIMenu_Widget_ProgressBar::OnRollIn
bool Asura_GUIMenu_Widget_ProgressBar::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}

// match: 0x00FE5F40
// Asura_GUIMenu_Widget_ProgressBar::OnRollOut
bool Asura_GUIMenu_Widget_ProgressBar::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}

// match: 0x00FE5FA0
// Asura_GUIMenu_Widget_ProgressBar::OnEnable
bool Asura_GUIMenu_Widget_ProgressBar::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_State eNewState;
    if (pxMessage->uData != 0u) {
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








// match: 0x00FE6040
// Asura_GUIMenu_Widget_ProgressBar::SetActiveOverlayImageData
void Asura_GUIMenu_Widget_ProgressBar::SetActiveOverlayImageData(const unsigned int uIndex, const unsigned int uHashImageID, Asura_GUIMenu_ProgressBar_Axis_Movement eAxisMovement, const unsigned int uOverlayFlags)
{
    Asura_GUIMenu_Root *pxItem = NULL;
    Asura_GUIMenu_Element_Image *pxImageItem = NULL;

    ASURA_ASSERT(uIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS, "Asura_GUIMenu_Widget_ProgressBar::SetActiveOverlayImage - uIndex >= MAX_PROGRESSBAR_IMAGE_OVERLAYS");
    if (uIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS) {
        pxItem = FindContainerItemByID(uHashImageID);
        if (pxItem != NULL && pxItem->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
            pxImageItem = static_cast<Asura_GUIMenu_Element_Image *>(pxItem);
            m_axImageOverlayToChange[uIndex].CopyFromElementImage(pxImageItem);
            m_axImageOverlayToChange[uIndex].m_eAxisMovement = eAxisMovement;
            m_axImageOverlayToChange[uIndex].m_uOverlayFlags = uOverlayFlags;
        } else {
            m_axImageOverlayToChange[uIndex].Reset();
        }
    }
}








// match: 0x00FE61B0
// Asura_GUIMenu_Widget_ProgressBar::UpdateActiveOverlayImageData
void Asura_GUIMenu_Widget_ProgressBar::UpdateActiveOverlayImageData()
{
    for (unsigned int u = 0; u < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; u++) {
        if (m_axImageOverlayToChange[u].m_uHashImageID != 0) {
            Asura_GUIMenu_Root *pxRoot = FindContainerItemByID(m_axImageOverlayToChange[u].m_uHashImageID);



            ASURA_ASSERT(pxRoot, "Failed to find GUI item associated with progress bar overlay");
            if (pxRoot != NULL) {
                if (pxRoot->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
                    m_axImageOverlayToChange[u].CopyFromElementImage(static_cast<Asura_GUIMenu_Element_Image *>(pxRoot));
                }
            }
        }
    }
}

// match: 0x00FE6300
// Asura_GUIMenu_Widget_ProgressBar::GetActiveOverlayImageData
Asura_GUIMenu_ProgressBar_Overlay_Info Asura_GUIMenu_Widget_ProgressBar::GetActiveOverlayImageData(unsigned int uIndex) const
{
    Asura_GUIMenu_ProgressBar_Overlay_Info xInfo;
    Asura_Mem::Set(&xInfo, 0, sizeof(Asura_GUIMenu_ProgressBar_Overlay_Info));


    ASURA_ASSERT(uIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS, "Asura_GUIMenu_Widget_ProgressBar::SetActiveOverlayImage - uIndex >= MAX_PROGRESSBAR_IMAGE_OVERLAYS");
    if (uIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS) {
        xInfo = m_axImageOverlayToChange[uIndex];
    }
    return xInfo;
}




// match: 0x00FE6440
// Asura_GUIMenu_Widget_ProgressBar::GetActiveOverlayImageDataPtr
Asura_GUIMenu_ProgressBar_Overlay_Info *Asura_GUIMenu_Widget_ProgressBar::GetActiveOverlayImageDataPtr(unsigned int uIndex)
{
    Asura_GUIMenu_ProgressBar_Overlay_Info *pxInfo = NULL;

    ASURA_ASSERT(uIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS, "Asura_GUIMenu_Widget_ProgressBar::SetActiveOverlayImage - uIndex >= MAX_PROGRESSBAR_IMAGE_OVERLAYS");
    if (uIndex < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS) {
        pxInfo = &m_axImageOverlayToChange[uIndex];
    }
    return pxInfo;
}




// match: 0x00FE6510
// Asura_GUIMenu_Widget_ProgressBar::IsImageOverlay
int Asura_GUIMenu_Widget_ProgressBar::IsImageOverlay(unsigned int uHashID)
{
    for (int i = 0; i < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; i++) {
        if (m_axImageOverlayToChange[i].m_uHashImageID == uHashID) {
            return i;
        }
    }
    return -1;
}




// match: 0x00FE6590
// Asura_GUIMenu_Widget_ProgressBar::SetMaximumValue
void Asura_GUIMenu_Widget_ProgressBar::SetMaximumValue(float fMax)
{
    ASURA_ASSERT(fMax > GetMinimumValue(), "Asura_GUIMenu_Widget_ProgressBar::SetMaximumValue - Max value specified is less than the minimum value.  This value will not be set.");
    if (fMax > GetMinimumValue()) {
        m_fMaxValue = fMax;
    }
}



// match: 0x00FE6670
// Asura_GUIMenu_Widget_ProgressBar::GetMaximumValue
float Asura_GUIMenu_Widget_ProgressBar::GetMaximumValue() const
{
    return m_fMaxValue;
}

// match: 0x00FE66B0
// Asura_GUIMenu_Widget_ProgressBar::SetMinimumValue
void Asura_GUIMenu_Widget_ProgressBar::SetMinimumValue(float fMin)
{
    ASURA_ASSERT(fMin < GetMaximumValue(), "Asura_GUIMenu_Widget_ProgressBar::SetMinimumValue - Min value specified is greater than the maximum value.  This value will not be set.");
    if (fMin < GetMaximumValue()) {
        m_fMinValue = fMin;
    }
}



// match: 0x00FE6790
// Asura_GUIMenu_Widget_ProgressBar::GetMinimumValue
float Asura_GUIMenu_Widget_ProgressBar::GetMinimumValue() const
{
    return m_fMinValue;
}
// match: 0x00FE67D0
// Asura_GUIMenu_Widget_ProgressBar::SetMinAndMaxValue
void Asura_GUIMenu_Widget_ProgressBar::SetMinAndMaxValue(float fMin, float fMax)
{
    ASURA_ASSERT(fMin<=fMax, "Asura_GUIMenu_Widget_ProgressBar::SetMinAndMaxValue - minimum should be less than maximum");
    m_fMinValue = Asura_Maths::Min<float>(fMin, fMax);
    m_fMaxValue = Asura_Maths::Max<float>(fMin, fMax);
}


// match: 0x00FE68C0
// Asura_GUIMenu_Widget_ProgressBar::SetStepValue
void Asura_GUIMenu_Widget_ProgressBar::SetStepValue(float fStep)
{
    float fRange = GetMaximumValue() - GetMinimumValue();

    ASURA_ASSERT(fStep <= fRange, "Asura_GUIMenu_Widget_ProgressBar::SetStepValue - Step specified is greater than the range given by Min & Max.");
    if (fStep <= fRange) {
        m_fStepValue = fStep;
    }
}


// match: 0x00FE69C0
// Asura_GUIMenu_Widget_ProgressBar::GetStepValue
float Asura_GUIMenu_Widget_ProgressBar::GetStepValue() const
{
    return m_fStepValue;
}

// match: 0x00FE6A00
// Asura_GUIMenu_Widget_ProgressBar::AddStep
void Asura_GUIMenu_Widget_ProgressBar::AddStep()
{
    UpdateBarPos(ConvertToRange(m_fPosition) + GetStepValue());
}

// match: 0x00FE6A90
// Asura_GUIMenu_Widget_ProgressBar::SubstractStep
void Asura_GUIMenu_Widget_ProgressBar::SubstractStep()
{
    UpdateBarPos(ConvertToRange(m_fPosition) - GetStepValue());
}




// match: 0x00FE6B20
// Asura_GUIMenu_Widget_ProgressBar::UpdateBarPos
void Asura_GUIMenu_Widget_ProgressBar::UpdateBarPos(float fNewPos)
{
    if (fNewPos < GetMinimumValue()) {
        m_fPosition = 0.0f;
        return;
    }
    if (fNewPos > GetMaximumValue()) {
        m_fPosition = 1.0f;
        return;
    }
    m_fPosition = ConvertFromRange(fNewPos);
    if (m_fPosition > 1.0f) {
        m_fPosition = 1.0f;
    }
    if (m_fPosition < 0.0f) {
        m_fPosition = 0.0f;
    }
}







// match: 0x00FE6C50
// Asura_GUIMenu_Widget_ProgressBar::ConvertToRange
float Asura_GUIMenu_Widget_ProgressBar::ConvertToRange(float fNewPos)
{
    float fRange;
    float fCurrentPos;
    float fMin;
    float fMax;
    fMin = GetMinimumValue();
    fMax = GetMaximumValue();
    fRange = fMax - fMin;
    fCurrentPos = (fRange * m_fPosition) + fMin;
    return fCurrentPos;
}


// match: 0x00FE6CF0
// Asura_GUIMenu_Widget_ProgressBar::ConvertFromRange
float Asura_GUIMenu_Widget_ProgressBar::ConvertFromRange(float fNewPos)
{
    float fPos = fNewPos - GetMinimumValue();
    fPos /= (GetMaximumValue() - GetMinimumValue());
    return fPos;
}





// match: 0x00FE6D80
// Asura_GUIMenu_Widget_ProgressBar::SearchForOverlayContainerItem
Asura_GUIMenu_Root *Asura_GUIMenu_Widget_ProgressBar::SearchForOverlayContainerItem(unsigned int uSearchID) const
{
    unsigned int i;
    Asura_GUIMenu_Root *pxItem = NULL;
    Asura_GUIMenu_Root *pxFoundItem = NULL;
    for (i = 0; i < GetContainerCount(); i++) {
        pxItem = GetContainerItem(i);
        if (pxItem->GetID() == uSearchID) {
            pxFoundItem = pxItem;
            break;
        }
    }
    return pxFoundItem;
}












































// match: 0x00FE6E40
// Asura_GUIMenu_Widget_ProgressBar::ApplyScalingFlagsToChildren
void Asura_GUIMenu_Widget_ProgressBar::ApplyScalingFlagsToChildren()
{
    Asura_GUIMenu_Root::ApplyScalingFlagsToChildren();
    for (unsigned int u = 0; u < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; u++) {
        if (m_axImageOverlayToChange[u].m_uHashImageID != 0) {
            Asura_GUIMenu_Root *pxRoot = FindContainerItemByID(m_axImageOverlayToChange[u].m_uHashImageID);




            ASURA_ASSERT(pxRoot, "Failed to find GUI item associated with progress bar overlay");
            if (pxRoot != NULL) {
                pxRoot->SetScalingFlags(GetScalingFlags());
            }
        }
    }
}

// match: 0x00FE6F80
// Asura_GUIMenu_Widget_ProgressBar::ApplyAnchoringFlagsToChildren
void Asura_GUIMenu_Widget_ProgressBar::ApplyAnchoringFlagsToChildren()
{
    Asura_GUIMenu_Root::ApplyAnchoringFlagsToChildren();
    for (unsigned int u = 0; u < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; u++) {
        if (m_axImageOverlayToChange[u].m_uHashImageID != 0) {
            Asura_GUIMenu_Root *pxRoot = FindContainerItemByID(m_axImageOverlayToChange[u].m_uHashImageID);




            ASURA_ASSERT(pxRoot, "Failed to find GUI item associated with progress bar overlay");
            if (pxRoot != NULL) {
                pxRoot->SetPosMode(0u, GetPosMode(0u));
                pxRoot->SetPosMode(1u, GetPosMode(1u));
            }
        }
    }
}












// match: 0x00FE70D0
// Asura_GUIMenu_Widget_ProgressBar::ReadFromChunkStream
void Asura_GUIMenu_Widget_ProgressBar::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    unsigned int u;
    unsigned int uHashImageID;
    unsigned int uAxisMovement;
    unsigned int uOverlayFlags;
    float fTemp;

    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xffffffffu);
    ReadAllChildObjects(xStream, this);

    xStream >> fTemp;
    SetMaximumValue(fTemp);

    xStream >> fTemp;
    SetMinimumValue(fTemp);

    xStream >> fTemp;
    SetStepValue(fTemp);

    if (uChunkVersion > 0u) {
        m_xConsoleVar.ReadFromChunkStream(xStream);
        m_bUpdatePositionFromConsoleVar = !m_xConsoleVar.IsBlank();
    }

    for (u = 0; u < ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS; u++) {
        xStream >> uHashImageID;
        xStream >> uAxisMovement;
        xStream >> uOverlayFlags;

        SetActiveOverlayImageData(u, uHashImageID, static_cast<Asura_GUIMenu_ProgressBar_Axis_Movement>(uAxisMovement), uOverlayFlags);
    }
}

// pdbx: globals the PDB places in Asura_GUIMenu_Widget_ProgressBar.obj (their lines are not recorded):
//   0x01A2EC64  Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertProgressBarStyleFlags[5];

// pdbx: functions the PDB places in Asura_GUIMenu_Widget_ProgressBar.obj whose lines are in other files (or that have none):
//   0x00FE47A0  Asura_GUIMenu_UV::Zero  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_base.h:49
//   0x00FE4740  Asura_GUIMenu_UV_Set::Zero  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_element_base.h:64
//   0x00FE5320  Asura_GUIMenu_Widget_ProgressBar::GetConsoleVar  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_progressbar.h:154
//   0x00FE4A20  Asura_GUIMenu_Widget_ProgressBar::SetupDefaultElements  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_progressbar.h:166
//   0x00FE72F0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00FE7360  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00FE5B70  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x00FE4A60  Asura_GUIMenu_Widget_ProgressBar::`scalar deleting destructor'  (no line entries)
//   0x00FE4AD0  Asura_GUIMenu_ProgressBar_Overlay_Info::Asura_GUIMenu_ProgressBar_Overlay_Info  (no line entries)
//   0x00FE5360  Asura_GUIMenu_ConsoleVar::operator=  (no line entries)
//   0x00FE5400  Asura_GUIMenu_ConsoleItem::operator=  (no line entries)

#include "GUIMenu/Asura_GUIMenu_Widget_DropDown.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"






















// data: 0x01BACEEC
Asura_GUIMenu_Widget_DropDown *Asura_GUIMenu_Widget_DropDown::s_pxPopulationDropDown = NULL;
// data: 0x01BACEF0
unsigned int Asura_GUIMenu_Widget_DropDown::s_uPopulationElementIndex = 0u;

// match: 0x00FC7F20
Asura_GUIMenu_Widget_DropDown::Asura_GUIMenu_Widget_DropDown()
    : m_bShowDropDown(false)
    , m_uSelectedIndex(0u)
    , m_bInitialised(false)
    , m_bConstantVarUpdate(false)
    , m_pfnValidIndexCallback(NULL)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN;
}





// match: 0x00FC8070
Asura_GUIMenu_Widget_DropDown::~Asura_GUIMenu_Widget_DropDown()
{
}



// match: 0x00FC8130
Asura_GUIMenu_Widget_ListBox *Asura_GUIMenu_Widget_DropDown::GetListBox()
{
    for (unsigned int i = 0u; i < m_usContainerPartsCount; ++i) {
        if (m_ppxContainerParts[i]->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {
            return static_cast<Asura_GUIMenu_Widget_ListBox *>(m_ppxContainerParts[i]);
        }
    }

    return NULL;
}


// match: 0x00FC81E0
unsigned int Asura_GUIMenu_Widget_DropDown::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    if (IsHiddenByConditionVar() == true) {

        return 0u;
    }


    int iActionButtonIndex = -1;
    unsigned int uButtonsTrapped = 0u;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;

    if (m_bShowDropDown == true) {

        Asura_GUIMenu_Widget_ListBox *pxListBox = GetListBox();
        if (pxListBox != NULL) {

            pxListBox->SetDropDown(true);

            uButtonsTrapped = pxListBox->ProcessInputActivity(xInput);


            if ((uButtonsTrapped & 0x40000000) || (uButtonsTrapped & 0x10)) {

                if (!pxListBox->IsDraggingScrollbar()) {

                    ShowDropDown(false);

                    m_uSelectedIndex = pxListBox->GetSelectedIndex();
                }

                Asura_GUIMenu_ConsoleVar *pxVar = pxListBox->GetCurrentValueVar();

                if (pxVar != NULL && !pxVar->IsBlank()) {

                    pxVar->SetIntValue(m_uSelectedIndex);
                }
                pxListBox->SetSelectedIndex(m_uSelectedIndex);
            }

            if (uButtonsTrapped != 0u) {

                return uButtonsTrapped;
            }
        }
    }

    uButtonsTrapped = ProcessNavigationInput(uButtonPresses);

    if (uButtonsTrapped == 0u) {



        for (unsigned int u = 0u; u <= 14u; ++u) {

            unsigned int uAcceptType = 1u << u;

            if (uButtonPresses & uAcceptType) {

                iActionButtonIndex = uAcceptType;
                uButtonsTrapped |= uAcceptType;
            }
        }
    }

    if (xInput.m_bUseCursor && ContainsPos(xInput.m_xCursorPos)) {

        if (uButtonPresses & 0x40000000) {

            iActionButtonIndex = 0x40000000;
            uButtonsTrapped |= 0x40000000;
        }
    }

    if (iActionButtonIndex != -1) {

        if (IsSelectable()) {

            DoClickActions(uButtonsTrapped);
        }
    }

    return uButtonsTrapped;
}
// match: 0x00FC8580
void Asura_GUIMenu_Widget_DropDown::DoClickActions(unsigned int uButton)
{
    bool bDropDownActioned = false;
    bool bDropDownCanceled = false;

    if (uButton & 0x40000000) {
        uButton = 16u;
    }

    if (uButton & 16u) {
        bDropDownActioned = true;
    }

    if (uButton & 0x4000u) {
        bDropDownCanceled = true;
    }

    if (bDropDownActioned == true && m_bShowDropDown == false) {
        ShowDropDown(true);
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
    }

    if (bDropDownCanceled == true && m_bShowDropDown == true) {
        Asura_GUIMenu_Widget_ListBox *pxListBox = GetListBox();
        if (pxListBox != NULL) {
            Asura_GUIMenu_ConsoleVar *pxVar = pxListBox->GetCurrentValueVar();
            if (pxVar != NULL && !pxVar->IsBlank()) {
                pxVar->SetIntValue(m_uSelectedIndex);
            }
            pxListBox->SetSelectedIndex(m_uSelectedIndex);
        }
        ShowDropDown(false);
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_CANCEL);
    }
}






















// match: 0x00FC86E0
void Asura_GUIMenu_Widget_DropDown::ShowDropDown(bool bShow)
{
    Asura_GUIMenu_Widget_ListBox *pxListBox = GetListBox();
    if (pxListBox != NULL) {
        pxListBox->SetSelectable(bShow);
        if (bShow == true && m_bShowDropDown == false) {
            pxListBox->ShouldUpdateConsoleVar(m_bConstantVarUpdate);
            m_xOldScaledWorldBounds = m_xScaledWorldBounds;

            Asura_Bounding_Rectangle xListBoxBounds = pxListBox->GetScaledWorldBounds();
            Asura_Bounding_Rectangle xMergedBounds;
            xMergedBounds.MinX = Asura_Maths::Min<float>(xListBoxBounds.MinX, m_xScaledWorldBounds.MinX);
            xMergedBounds.MinY = Asura_Maths::Min<float>(xListBoxBounds.MinY, m_xScaledWorldBounds.MinY);
            xMergedBounds.MaxX = Asura_Maths::Max<float>(xListBoxBounds.MaxX, m_xScaledWorldBounds.MaxX);
            xMergedBounds.MaxY = Asura_Maths::Max<float>(xListBoxBounds.MaxY, m_xScaledWorldBounds.MaxY);
            SetScaledWorldBounds(xMergedBounds);
            pxListBox->SetSelectedIndex(m_uSelectedIndex);
            pxListBox->SetRenderingDisabledFlag(false, false);
            Asura_GUIMenu_System::DispatchMessageA(pxListBox, GetID(), 4u, 0u, 0u);
            m_bShowDropDown = true;
        } else if (bShow == false && m_bShowDropDown == true) {
            SetScaledWorldBounds(m_xOldScaledWorldBounds);
            pxListBox->SetRenderingDisabledFlag(true, false);
            Asura_GUIMenu_System::DispatchMessageA(pxListBox, GetID(), 5u, 0u, 0u);
            pxListBox->ShouldUpdateConsoleVar(true);
            m_bShowDropDown = false;
        }
    }
}



















// match: 0x00FC8A10
bool Asura_GUIMenu_Widget_DropDown::ShouldUsePopulationFunction(const Asura_GUIMenu_ConsoleCmd *pxPopFunction) const
{
    if (pxPopFunction == NULL) return false;
    if (pxPopFunction->GetName().GetLength() == 0) return false;




    return true;
}



// match: 0x00FC8A90
void Asura_GUIMenu_Widget_DropDown::AddTextElementCallback(const wchar_t *wszPopulationData)
{
    Asura_GUIMenu_Root *pxElementItem = s_pxPopulationDropDown->GetContainerItem(s_uPopulationElementIndex);
    if (pxElementItem != NULL && pxElementItem->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_TEXT) {
        Asura_GUIMenu_Element_Text *pxText = static_cast<Asura_GUIMenu_Element_Text *>(pxElementItem);
        pxText->SetText(wszPopulationData);
    }
}



// match: 0x00FC8B20
void Asura_GUIMenu_Widget_DropDown::AddImageElementCallback(const wchar_t *wszPopulationData)
{
}

// match: 0x00FC8B50
// stop: relocation CRC: ucIgnore #2 scope 58, ours 54 (+4 scopes, 0 $LN diff in lines 359..427 after fixing 2nd switch from Button::Update); bracing all 3 cases TEXT/IMAGE/default reaches only 57, leaving 1 unaccounted scope (remastered also skips 392..406)
void Asura_GUIMenu_Widget_DropDown::Update(float fElapsedTime)
{
    Asura_GUIMenu_Widget_ListBox *pxListBox = GetListBox();
    if (!m_bInitialised) {
        if (pxListBox != NULL) {
            m_uSelectedIndex = pxListBox->GetSelectedIndex();
        }
        m_bInitialised = true;
    }

    if (pxListBox != NULL && !m_bShowDropDown) {
        Asura_GUIMenu_ConsoleVar *pxVar = pxListBox->GetCurrentValueVar();
        if (pxVar != NULL && !pxVar->IsBlank()) {
            int iValue = 0;
            pxVar->GetIntValue(iValue);

            unsigned int uLoopCounter = 0u;
            while (m_pfnValidIndexCallback != NULL && !m_pfnValidIndexCallback(iValue) && uLoopCounter != pxListBox->GetMaxAllowedEntries()) {
                if (iValue < static_cast<int>(pxListBox->GetMaxAllowedEntries())) {
                    ++iValue;
                } else {
                    iValue = 0;
                }
                ++uLoopCounter;
            }

            if (m_uSelectedIndex != static_cast<unsigned int>(iValue)) {
                m_uSelectedIndex = iValue;
                pxListBox->SetSelectedIndex(m_uSelectedIndex);
            }
        }
    }

    const Asura_GUIMenu_Menu_Page *pxMenuPage = FindOwnerMenu();


























    ASURA_ASSERT(pxMenuPage && pxMenuPage->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE, "");
    if (pxMenuPage == NULL) {
        return;
    }

    Asura_GUIMenu_Root::Update(fElapsedTime);

    if (IsHiddenByConditionVar() == true) {
        return;
    }

    char acBuffer[12];
    Asura_PrintfToBfr(acBuffer, "%u", 12u, true, m_uSelectedIndex);

    s_pxPopulationDropDown = this;

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; ++u) {
        s_uPopulationElementIndex = u;
        Asura_GUIMenu_ConsoleCmd *pxPopFunction = GetPopulationFunctionForItem(m_ppxContainerParts[u]->GetID());
        if (pxPopFunction != NULL)
        {
            if (ShouldUsePopulationFunction(pxPopFunction) == true) {
                switch (m_ppxContainerParts[u]->GetType()) {
                case ASURA_GUIMENU_TYPEID_ELEMENT_TEXT:
                    pxPopFunction->Execute(acBuffer, AddTextElementCallback);
                    break;
                case ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE:
                    if (ShouldUsePopulationFunction(pxPopFunction)) {
                        pxPopFunction->Execute(acBuffer, AddImageElementCallback);
                    }
                    break;
                default:



































                    ASURA_ASSERT(false, "Unhandled element type in drop down");
                    break;
                }
            }
        }
    }

    switch (GetCurrentState()) {
    case ASURA_GUIMENU_WIDGET_STATE_DEFAULT: break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_ON:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;
    case ASURA_GUIMENU_WIDGET_STATE_HILIGHTED:
        if (!IsSelectable()) {
            for (unsigned int u = 0u; u < 4u; ++u) {
                unsigned int uExitHash = GetNavExitID(static_cast<Asura_GUIMenu_Navigation_Exit>(u));
                if (uExitHash != 0u) {
                    Asura_GUIMenu_System::DispatchMessageA(uExitHash, GetID(), 4u, 0u, 0u);
                    Asura_GUIMenu_System::DispatchMessageA(this, GetID(), 5u, 0u, 0u);
                    break;
                }
            }
        }
        break;
    case ASURA_GUIMENU_WIDGET_STATE_CLICKED:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_HILIGHTED);
        break;
    case ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF:
        SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        ShowDropDown(false);
        break; case ASURA_GUIMENU_WIDGET_STATE_DISABLED: break; default: break;
    }
}



































// match: 0x00FC9160
void Asura_GUIMenu_Widget_DropDown::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
}



// match: 0x00FC91C0
void Asura_GUIMenu_Widget_DropDown::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Widget_Base::CopySpecial(pxSource, eCopyType);
    // RULE-EXCEPTION: R17, empty if branch required by target's GetType() call and cmp
    if (pxSource->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_DROPDOWN) {
    }
}








// match: 0x00FC9230
void Asura_GUIMenu_Widget_DropDown::Render(unsigned int uState)
{
    if (IsRenderingDisabled()) {
        return;
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; ++u) {
        if (m_ppxContainerParts[u]->IsWidget()) {
            m_ppxContainerParts[u]->Render(uState);
        } else {
            m_ppxContainerParts[u]->Render(GetCurrentState() | uState);
        }
    }
}













// match: 0x00FC9370
bool Asura_GUIMenu_Widget_DropDown::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{

    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);


    m_bShowDropDown = false;

    Asura_GUIMenu_Widget_ListBox *pxListBox = GetListBox();
    if (pxListBox != NULL && !pxListBox->IsRenderingDisabled()) {

        pxListBox->SetRenderingDisabledFlag(true, true);
        pxListBox->SetSelectable(false);
    }

    m_bInitialised = false;

    return true;
}


// match: 0x00FC9430
bool Asura_GUIMenu_Widget_DropDown::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC9470
bool Asura_GUIMenu_Widget_DropDown::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC94B0
bool Asura_GUIMenu_Widget_DropDown::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC94F0
bool Asura_GUIMenu_Widget_DropDown::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (!IsSelectable()) {
        return false;
    }

    return true;
}



// match: 0x00FC9560
bool Asura_GUIMenu_Widget_DropDown::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnRollIn(pxMessage);
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}




// match: 0x00FC95D0
bool Asura_GUIMenu_Widget_DropDown::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnRollOut(pxMessage);
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}




// match: 0x00FC9640
bool Asura_GUIMenu_Widget_DropDown::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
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








// match: 0x00FC96E0
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_DropDown::GetPopulationFunctionForItem(unsigned int uItem)
{
    return m_xPopulationFunctionTree.GetDataByHash(uItem, true);
}
// match: 0x00FC9740
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_DropDown::AddPopulationFunction(unsigned int uItem)
{
    ASURA_ASSERTF(!m_xPopulationFunctionTree.GetDataByHash(uItem), "Population for item '%x' already exists.", uItem);
    return m_xPopulationFunctionTree.AddNode(uItem);
}
// match: 0x00FC9830
void Asura_GUIMenu_Widget_DropDown::RemovePopulationFunction(unsigned int uItem)
{
    m_xPopulationFunctionTree.DeleteNodeByHash(uItem);
}
// match: 0x00FC9890
void Asura_GUIMenu_Widget_DropDown::RemapPopulationFunction(unsigned int uOldID, unsigned int uNewID)
{
    m_xPopulationFunctionTree.ReplaceHash(uOldID, uNewID);
}
// match: 0x00FC9900
void Asura_GUIMenu_Widget_DropDown::ChildIDChanged(unsigned int uOldID, unsigned int uNewID)
{
    Asura_GUIMenu_Root::ChildIDChanged(uOldID, uNewID);
    RemapPopulationFunction(uOldID, uNewID);
}













// match: 0x00FC9970
void Asura_GUIMenu_Widget_DropDown::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    ReadAllChildObjects(xStream, this);

    unsigned int uFunctionCountToRead;
    xStream >> uFunctionCountToRead;

    for (unsigned int u = 0u; u < uFunctionCountToRead; ++u) {
        unsigned int uID;
        xStream >> uID;
        Asura_GUIMenu_ConsoleCmd *pxPopFunc = m_xPopulationFunctionTree.GetDataByHash(uID, true);
        if (pxPopFunc != NULL) {
            pxPopFunc->ReadFromChunkStream(xStream);
        } else {











            ASURA_ASSERTF(pxPopFunc, "Failed to find population function for entry template item '%s' (ID: 0x%x)\nPopulation function data for this item will be lost!", GetContainerItem(u)->GetNameAsChar(), uID);
            Asura_GUIMenu_ConsoleCmd xDummy;
            xDummy.ReadFromChunkStream(xStream);
        }
    }

    if (uChunkVersion >= 1u) {
        xStream >> m_bConstantVarUpdate;
    }
}






// match: 0x00FC9BB0
bool Asura_GUIMenu_Widget_DropDown::AddToThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (!Asura_GUIMenu_Root::AddToThisContainer(pxObject)) {
        return false;
    }

    if (pxObject->GetType() != ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {
        AddPopulationFunction(pxObject->GetID());
    }

    return true;
}


// match: 0x00FC9C50
bool Asura_GUIMenu_Widget_DropDown::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (!Asura_GUIMenu_Root::RemoveFromThisContainer(pxObject)) {
        return false;
    }

    if (pxObject->GetType() != ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {
        RemovePopulationFunction(pxObject->GetID());
    }

    return true;
}























































































































// match: 0x00FC9CF0
void Asura_GUIMenu_Widget_DropDown::RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol)
{
}








// match: 0x00FC9D30
void Asura_GUIMenu_Widget_DropDown::SetupDefaultElements()
{
}

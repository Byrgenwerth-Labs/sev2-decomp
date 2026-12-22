#include "GUIMenu/Asura_GUIMenu_Widget_Grid.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Debugging/Asura_DebugText.h"















































// match: 0x00FCB990
Asura_GUIMenu_Widget_Grid::Asura_GUIMenu_Widget_Grid()
    : m_pxGroupTemplate(NULL)
    , m_uGridColumnCount(2u)
    , m_uGridRowCount(2u)
    , m_bSelectedItemAlwaysHilited(false)
    , m_bRememberLastSelection(false)
    , m_bTemplateGroupBuilt(false)
    , m_bEnableScrolling(true)
    , m_ppxGroupEntrys(NULL)
    , m_iSelectedIndex(-1)
    , m_iColumn(-1)
    , m_iRow(-1)
    , m_iMaxItems(0)
    , m_iLastSelectedColumn(-1)
    , m_iLastSelectedRow(-1)
    , m_xTemplateUnscaledBounds(0.0f, 0.0f, 0.0f, 0.0f)
    , m_xOrigin(Asura_Maths::ZeroVector2)
    , m_xOriginPosOffset(Asura_Maths::ZeroVector2)
    , m_xActualPosOffset(Asura_Maths::ZeroVector2)
    , m_xSlope(Asura_Maths::ZeroVector2)
    , m_pxRowScrollBar(NULL)
    , m_pxColumnScrollBar(NULL)
    , m_fDragDelta(0.0f)
    , m_pxDraggingBar(NULL)
    , m_bUpdateSelectionPos(false)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_GRID;
}

// match: 0x00FCBC40
Asura_GUIMenu_Widget_Grid::~Asura_GUIMenu_Widget_Grid()
{
    delete[] m_ppxGroupEntrys;
}

// match: 0x00FCBCE0
void Asura_GUIMenu_Widget_Grid::SetTemplateGroup(Asura_GUIMenu_Widget_Group *pxGroup)
{
    m_pxGroupTemplate = pxGroup;
    m_xTemplateUnscaledBounds = m_pxGroupTemplate->GetUnscaledLocalBounds();
    m_pxGroupTemplate->EnableTemplateGroup(true);
}

// match: 0x00FCBDE0
bool Asura_GUIMenu_Widget_Grid::ProcessCellSelection(const unsigned int uButtonPresses)
{
    const unsigned int uAnyDir = 15u;
    if (!(uButtonPresses & uAnyDir)) {
        return false;
    }

    int iNewIndex = 0;
    bool bHasUpLink = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP) != 0;
    bool bHasDownLink = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN) != 0;
    bool bHasLeftLink = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_LEFT) != 0;
    bool bHasRightLink = GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_RIGHT) != 0;

    int iMaxLoopCount = GetNumItems();
    int iLoopCount = 0;

    do {
        if (uButtonPresses & 1u) {
            --m_iRow;
        }
        if (uButtonPresses & 2u) {
            ++m_iRow;
        }
        if (uButtonPresses & 4u) {
            --m_iColumn;
        }
        if (uButtonPresses & 8u) {
            ++m_iColumn;
        }

        if (m_iRow < 0) {
            if (bHasUpLink == true) {
                return false;
            }
            m_iRow = static_cast<int>(m_uGridRowCount) - 1;
        } else if (m_iRow >= static_cast<int>(m_uGridRowCount)) {
            if (bHasDownLink == true) {
                return false;
            }
            m_iRow = 0;
        }

        if (m_iColumn < 0) {
            if (bHasLeftLink == true) {
                return false;
            }
            m_iColumn = static_cast<int>(m_uGridColumnCount) - 1;
        } else if (m_iColumn >= static_cast<int>(m_uGridColumnCount)) {
            if (bHasRightLink == true) {
                return false;
            }
            m_iColumn = 0;
        }

        iNewIndex = CalcIndexFromColumnRow(m_iColumn, m_iRow);
        ++iLoopCount;
    } while (iLoopCount <= iMaxLoopCount && iNewIndex == -1);

    if (iNewIndex != -1 && IsIndexValid(iNewIndex) == true) {
        SetSelectionIndex(iNewIndex);
        return true;
    } else {
        SetSelectionIndex(-1);
    }

    return true;
}

// match: 0x00FCC0E0
bool Asura_GUIMenu_Widget_Grid::UpdateScrollbar(Asura_GUIMenu_Element_Path *pxPath, Asura_Vector_2 xCursorPos)
{
    if (pxPath != NULL) {
        if (pxPath->ContainsPos(xCursorPos)) {
            m_fDragDelta = 0.0f;
            unsigned short usContainerPartsCount = static_cast<unsigned short>(pxPath->GetContainerCount());
            for (unsigned int u = 0u; u < usContainerPartsCount; ++u) {
                if (pxPath->GetContainerItem(u)) {
                    if (pxPath->GetContainerItem(u)->ContainsPos(xCursorPos)) {
                        float fPosition = pxPath->GetPathValueNearestPosition(xCursorPos, false);
                        m_fDragDelta = pxPath->GetCurrentPathValue() - fPosition;
                    }
                }
            }
            m_pxDraggingBar = pxPath;
            return true;
        }
    }
    return false;
}
// match: 0x00FCC290
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
unsigned int Asura_GUIMenu_Widget_Grid::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    if (IsHiddenByConditionVar() == true) {
        return 0u;
    }

    int iActionButtonIndex = -1;
    unsigned int uButtonsTrapped = 0u;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;

    if (xInput.m_bUseCursor && (uButtonPresses & 0x40000000) && !(uButtonsTrapped & 0x40000000)) {
        if (!UpdateScrollbar(m_pxRowScrollBar, xInput.m_xCursorPos)) {
            UpdateScrollbar(m_pxColumnScrollBar, xInput.m_xCursorPos);
        }
    }

    if (m_pxDraggingBar != NULL) {
        bool bMouseButtonDragging = (uButtonPresses & 0x40000000) || (uButtonPresses & 0x80000000);
        if (xInput.m_bUseCursor && bMouseButtonDragging == true) {
            float fPosition = m_pxDraggingBar->GetPathValueNearestPosition(xInput.m_xCursorPos, false);
            fPosition += m_fDragDelta;
            fPosition = Asura_Maths::ClampToRange<float>(fPosition, 0.0f, 1.0f);
            m_pxDraggingBar->SetCurrentPathValue(fPosition);
        } else {
            m_pxDraggingBar = NULL;
        }
    }

    if (!ProcessCellSelection(uButtonPresses)) {
        uButtonsTrapped = ProcessNavigationInput(uButtonPresses);
    }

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
        unsigned int uMaxCount = GetNumItems();
        for (unsigned int u = 0u; u < uMaxCount; ++u) {
            Asura_GUIMenu_Widget_Group *pxGroup = m_ppxGroupEntrys[u];
            if (pxGroup != NULL && pxGroup->ContainsPos(xInput.m_xCursorPos)) {
                SetSelectionIndex(u);
                break;
            }
        }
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

// match: 0x00FCC6B0
void Asura_GUIMenu_Widget_Grid::DoClickActions(unsigned int uButton)
{
    if (uButton & 0x40000000) {
        uButton = 16u;
    }

    m_xCommandManager.Execute(uButton, m_iSelectedIndex, true);
}










































// match: 0x00FCC740
void Asura_GUIMenu_Widget_Grid::Update(float fElapsedTime)
{
    const Asura_GUIMenu_Menu_Page *pxMenuPage = FindOwnerMenu();




    ASURA_ASSERT(pxMenuPage && pxMenuPage->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_MENUPAGE, "");
    if (pxMenuPage == NULL) {
        return;
    }

    BuildTemplateGroups();

    Asura_GUIMenu_Root::Update(fElapsedTime);

    if (IsHiddenByConditionVar() == true) {
        return;
    }

    LayoutTemplateGroups();

    switch (GetCurrentState()) {
    default:
        break;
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
        break;
    }
}

// match: 0x00FCC9B0
void Asura_GUIMenu_Widget_Grid::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_Grid *pxSourceGrid = static_cast<const Asura_GUIMenu_Widget_Grid *>(pxSource);
    m_uGridColumnCount = pxSourceGrid->m_uGridColumnCount;
    m_uGridRowCount = pxSourceGrid->m_uGridRowCount;
    m_iMaxItems = pxSourceGrid->m_iMaxItems;
    m_bSelectedItemAlwaysHilited = pxSourceGrid->m_bSelectedItemAlwaysHilited;
    m_bRememberLastSelection = pxSourceGrid->m_bRememberLastSelection;
    m_bEnableScrolling = pxSourceGrid->m_bEnableScrolling;

    m_xSlope = pxSourceGrid->m_xSlope;

    if (pxSourceGrid->m_pxGroupTemplate != NULL) {
        unsigned int uHash = pxSourceGrid->m_pxGroupTemplate->GetNameHash();
        m_pxGroupTemplate = static_cast<Asura_GUIMenu_Widget_Group *>(FindContainerItemByLocalNameHash(uHash, true));
    }

    if (pxSourceGrid->m_pxColumnScrollBar != NULL) {
        unsigned int uHash = pxSourceGrid->m_pxColumnScrollBar->GetNameHash();
        m_pxColumnScrollBar = static_cast<Asura_GUIMenu_Element_Path *>(FindContainerItemByLocalNameHash(uHash, true));
    }

    if (pxSourceGrid->m_pxRowScrollBar != NULL) {
        unsigned int uHash = pxSourceGrid->m_pxRowScrollBar->GetNameHash();
        m_pxRowScrollBar = static_cast<Asura_GUIMenu_Element_Path *>(FindContainerItemByLocalNameHash(uHash, true));
    }

    m_xCommandManager.Copy(&pxSourceGrid->m_xCommandManager);
}

// match: 0x00FCCBA0
void Asura_GUIMenu_Widget_Grid::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Widget_Base::CopySpecial(pxSource, eCopyType);
    // RULE-EXCEPTION: R17, empty if branch required by target's GetType() call and cmp
    if (pxSource->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_GRID) {
    }
}
// match: 0x00FCCC10
void Asura_GUIMenu_Widget_Grid::SetSelectionIndex(int iSelectedIndex)
{
    if (m_iSelectedIndex != -1) {
        m_ppxGroupEntrys[m_iSelectedIndex]->SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    }

    m_iSelectedIndex = iSelectedIndex;

    if (m_iSelectedIndex != -1) {
        m_ppxGroupEntrys[m_iSelectedIndex]->SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
        CalcValidColumnRowFromIndex(m_iSelectedIndex, m_iColumn, m_iRow);
        m_bUpdateSelectionPos = true;
    } else {
        m_iRow = -1;
        m_iColumn = -1;
    }
}

// match: 0x00FCCD30
void Asura_GUIMenu_Widget_Grid::Render(unsigned int uState)
{
    if (IsRenderingDisabled()) {
        return;
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; ++u) {
        if (m_ppxContainerParts[u]->IsWidget()) {
            Asura_GUIMenu_Widget_Base *pxBase = static_cast<Asura_GUIMenu_Widget_Base *>(m_ppxContainerParts[u]);
            pxBase->Render(pxBase->GetCurrentState() | uState);
        } else {
            m_ppxContainerParts[u]->Render(GetCurrentState() | uState);
        }
    }
}

// match: 0x00FCCE70
bool Asura_GUIMenu_Widget_Grid::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);

    if (!m_bRememberLastSelection) {
        m_iLastSelectedColumn = -1;
        m_iLastSelectedRow = -1;
    }

    BuildTemplateGroups();

    return true;
}

// match: 0x00FCCF10
bool Asura_GUIMenu_Widget_Grid::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FCCF50
bool Asura_GUIMenu_Widget_Grid::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FCCF90
bool Asura_GUIMenu_Widget_Grid::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}

// match: 0x00FCCFD0
bool Asura_GUIMenu_Widget_Grid::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (!IsSelectable()) {
        return false;
    }

    DoClickActions(pxMessage->uData);

    return true;
}

// match: 0x00FCD050
void Asura_GUIMenu_Widget_Grid::MakeBestSelection(unsigned int uButtonDir)
{
    if (m_ppxGroupEntrys == NULL) {
        return;
    }

    if (m_iLastSelectedColumn != -1 || m_iLastSelectedRow != -1) {
        m_iRow = m_iLastSelectedRow;
        m_iColumn = m_iLastSelectedColumn;
        if (uButtonDir & 1u) {
            m_iRow = m_uGridRowCount;
        }
        if (uButtonDir & 2u) {
            m_iRow = -1;
        }
        if (uButtonDir & 4u) {
            m_iColumn = m_uGridColumnCount;
        }
        if (uButtonDir & 8u) {
            m_iColumn = -1;
        }
        ProcessCellSelection(uButtonDir);
    }

    if (m_iSelectedIndex == -1) {
        int iIndex = 0;
        int iMaxCount = GetNumItems();
        while (iIndex < iMaxCount && !IsIndexValid(iIndex)) {
            ++iIndex;
        }
        if (iIndex < iMaxCount) {
            SetSelectionIndex(iIndex);
        }
        return;
    } else {
        CalcValidColumnRowFromIndex(m_iSelectedIndex, m_iColumn, m_iRow);
    }
}

// match: 0x00FCD230
bool Asura_GUIMenu_Widget_Grid::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnRollIn(pxMessage);

    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);

    MakeBestSelection(pxMessage->uData);

    return true;
}

// match: 0x00FCD2B0
bool Asura_GUIMenu_Widget_Grid::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnRollOut(pxMessage);

    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);

    if (m_bRememberLastSelection == true) {
        m_iLastSelectedColumn = m_iColumn;
        m_iLastSelectedRow = m_iRow;

        if (!m_bSelectedItemAlwaysHilited) {
            SetSelectionIndex(-1);
        }
    } else {
        SetSelectionIndex(-1);
    }

    return true;
}

// match: 0x00FCD390
bool Asura_GUIMenu_Widget_Grid::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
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

// match: 0x00FCD430
bool Asura_GUIMenu_Widget_Grid::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (m_pxGroupTemplate == pxObject) {
        m_pxGroupTemplate = NULL;
    }
    if (m_pxRowScrollBar == pxObject) {
        m_pxRowScrollBar = NULL;
    }
    if (m_pxColumnScrollBar == pxObject) {
        m_pxColumnScrollBar = NULL;
    }
    return Asura_GUIMenu_Root::RemoveFromThisContainer(pxObject);
}

// match: 0x00FCD4F0
void Asura_GUIMenu_Widget_Grid::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    ReadAllChildObjects(xStream, this);

    Asura_GUIMenu_Widget_Group *pxBestGroup = NULL;
    for (int i = 0; i < GetContainerCount(); ++i) {
        if (GetContainerItem(i)->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_GROUP) {
            Asura_GUIMenu_Widget_Group *pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(GetContainerItem(i));
            if (pxGroup->IsTemplateGroup() == true) {
                SetTemplateGroup(pxGroup);
            }
            pxBestGroup = pxGroup;
        }
    }

    if (m_pxGroupTemplate == NULL && pxBestGroup != NULL) {
        SetTemplateGroup(pxBestGroup);
    }

    xStream >> m_uGridColumnCount;
    xStream >> m_uGridRowCount;
    xStream >> m_bSelectedItemAlwaysHilited;
    xStream >> m_bRememberLastSelection;

    xStream >> m_xSlope.x;
    xStream >> m_xSlope.y;

    unsigned int uHashColumnID = 0u;
    unsigned int uHashRowID = 0u;

    xStream >> uHashColumnID;
    xStream >> uHashRowID;

    if (uChunkVersion >= 1u) {
        xStream >> m_iMaxItems;
        xStream >> m_bEnableScrolling;
        m_xCommandManager.ReadFromChunkStream(xStream);
    }

    Asura_GUIMenu_Root *pxTempRoot = FindContainerItemByID(uHashColumnID);
    if (pxTempRoot == NULL || pxTempRoot->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_PATH) {
        SetColumnScrollbar(static_cast<Asura_GUIMenu_Element_Path *>(pxTempRoot));
    }

    pxTempRoot = FindContainerItemByID(uHashRowID);
    if (pxTempRoot == NULL || pxTempRoot->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_PATH) {
        SetRowScrollbar(static_cast<Asura_GUIMenu_Element_Path *>(pxTempRoot));
    }

    m_xUnscaledLocalBounds.MaxX = m_uGridColumnCount * m_xTemplateUnscaledBounds.MaxX + m_xUnscaledLocalBounds.MinX;
    m_xUnscaledLocalBounds.MaxY = m_uGridRowCount * m_xTemplateUnscaledBounds.MaxY + m_xUnscaledLocalBounds.MinY;

    BuildTemplateGroups();
}

// match: 0x00FCD960
void Asura_GUIMenu_Widget_Grid::SetupDefaultElements()
{
}

// match: 0x00FCD9A0
bool Asura_GUIMenu_Widget_Grid::IsCreatedFromTemplate(Asura_GUIMenu_Root *pxRoot) const
{
    if (pxRoot->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_GROUP) {
        Asura_GUIMenu_Widget_Group *pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(pxRoot);
        return pxGroup->HasBeenCreatedFromTemplate();
    }

    return false;
}

// match: 0x00FCDA60
bool Asura_GUIMenu_Widget_Grid::IsTemplateOrCreatedFromTemplate(Asura_GUIMenu_Root *pxRoot) const
{
    if (pxRoot->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_GROUP) {
        Asura_GUIMenu_Widget_Group *pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(pxRoot);
        return pxGroup->HasBeenCreatedFromTemplate() || pxGroup->IsTemplateGroup();
    }

    return false;
}

// match: 0x00FCDB20
bool Asura_GUIMenu_Widget_Grid::GetPopulationResult(Asura_GUIMenu_Root *pxRoot)
{
    bool bResult = pxRoot->GetPopulationResult();
    for (int i = 0; i < pxRoot->GetContainerCount(); ++i) {
        bResult |= GetPopulationResult(pxRoot->GetContainerItem(i));
    }
    return bResult;
}

// match: 0x00FCDBD0
void Asura_GUIMenu_Widget_Grid::CalculateOriginOffset(Asura_Bounding_Rectangle xCellBounds)
{
    Asura_Vector_2 xCellDims = xCellBounds.GetDimension();
    Asura_Vector_2 xGridDims = m_xUnscaledLocalBounds.GetDimension();
    Asura_Vector_2 xMoveDims = xCellDims - xGridDims;
    xMoveDims += xCellBounds.GetTopLeft();

    if (0.0f > xMoveDims.x) {
        xMoveDims.x = 0.0f;
    }
    if (0.0f > xMoveDims.y) {
        xMoveDims.y = 0.0f;
    }

    if (m_pxRowScrollBar != NULL) {
        m_xOrigin.y = m_pxRowScrollBar->GetCurrentPathValue();
    }
    if (m_pxColumnScrollBar != NULL) {
        m_xOrigin.x = m_pxColumnScrollBar->GetCurrentPathValue();
    }

    m_xOriginPosOffset.x = -xMoveDims.x * m_xOrigin.x;
    m_xOriginPosOffset.y = -xMoveDims.y * m_xOrigin.y;
}

// match: 0x00FCDE30
void Asura_GUIMenu_Widget_Grid::LayoutTemplateGroups()
{
    if (m_pxGroupTemplate == NULL) {
        return;
    }
    if (m_ppxGroupEntrys == NULL) {
        return;
    }

    float fWidth = m_xTemplateUnscaledBounds.GetWidth();
    float fHeight = m_xTemplateUnscaledBounds.GetHeight();

    Asura_Vector_2 xTemplatePos = m_xTemplateUnscaledBounds.GetTopLeft();

    Asura_GUIMenu_Root *pxItem;
    int Count = 0;
    unsigned int uMaxCount = GetNumItems();

    Asura_Bounding_Rectangle xCellBounds;
    xCellBounds.Reset();

    Asura_Vector_2 xSlopeOffset(m_xSlope);

    for (unsigned int u = 0u; u < uMaxCount; ++u) {
        pxItem = m_ppxGroupEntrys[u];

        if (!GetPopulationResult(pxItem)) {
            pxItem->SetRenderingDisabledFlag(true, false);
        } else {
            pxItem->SetRenderingDisabledFlag(false, false);
        }

        if (!pxItem->IsRenderingDisabled()) {
            int iRow = Count / m_uGridColumnCount;
            int iColumn = Count - iRow * m_uGridColumnCount;

            Asura_Vector_2 pos(xTemplatePos);
            pos.x += static_cast<float>(iColumn) * fWidth;
            pos.y += static_cast<float>(iRow) * fHeight;

            xSlopeOffset = m_xSlope;

            xSlopeOffset.x *= static_cast<float>(iRow);
            xSlopeOffset.y *= static_cast<float>(iColumn);

            pos += xSlopeOffset;

            pxItem->SetUnscaledLocalPos(pos);

            xCellBounds.MinX = Asura_Maths::Min<float>(xCellBounds.MinX, pos.x);
            xCellBounds.MinY = Asura_Maths::Min<float>(xCellBounds.MinY, pos.y);
            xCellBounds.MaxX = Asura_Maths::Max<float>(xCellBounds.MaxX, pxItem->GetUnscaledLocalBounds().GetBottomRight().x);
            xCellBounds.MaxY = Asura_Maths::Max<float>(xCellBounds.MaxY, pxItem->GetUnscaledLocalBounds().GetBottomRight().y);

            ++Count;
        }
    }

    if (m_bUpdateSelectionPos == true) {
        ForceSelectedIndexVisible(xCellBounds);
        m_bUpdateSelectionPos = false;
    }

    if (m_bEnableScrolling) {
        CalculateOriginOffset(xCellBounds);
    } else {
        m_xOriginPosOffset.Zero();
    }

    Asura_Vector_2 delta = m_xOriginPosOffset - m_xActualPosOffset;
    delta.x *= 0.05f;
    delta.y *= 0.05f;
    m_xActualPosOffset += delta;

    for (unsigned int u = 0u; u < uMaxCount; ++u) {
        m_ppxGroupEntrys[u]->SetUnscaledLocalPos(m_ppxGroupEntrys[u]->GetUnscaledLocalPos() + m_xActualPosOffset);
    }

    SetScaledWorldBounds(GetScaledWorldBounds());
}

// match: 0x00FCE4C0
void Asura_GUIMenu_Widget_Grid::CreateTemplateChildren(Asura_GUIMenu_Root *pxSourceRoot, Asura_GUIMenu_Root *pxDestRoot)
{
    for (int i = 0; i < pxSourceRoot->GetContainerCount(); ++i) {
        Asura_GUIMenu_Root *pxSourceChild = pxSourceRoot->GetContainerItem(i);
        Asura_GUIMenu_Root *pxDestChild = Asura_GUIMenu_System::Create(pxSourceChild->GetType(), pxSourceChild->GetUnscaledLocalBounds(), true);
        pxDestRoot->AddToThisContainer(pxDestChild);
        pxDestChild->GenerateHashID();
        pxDestChild->Copy(pxSourceChild);
        CreateTemplateChildren(pxSourceChild, pxDestChild);
    }
}

// match: 0x00FCE5E0
void Asura_GUIMenu_Widget_Grid::InitialisePopulationIndexes(Asura_GUIMenu_Root *pxRoot, int iIndex)
{
    pxRoot->SetPopulationIndex(iIndex);
    pxRoot->SetVisibilityIndex(iIndex);
    for (int i = 0; i < pxRoot->GetContainerCount(); ++i) {
        InitialisePopulationIndexes(pxRoot->GetContainerItem(i), iIndex);
    }
}

// match: 0x00FCE6A0
bool Asura_GUIMenu_Widget_Grid::IsIndexValid(int iIndex)
{
    if (m_ppxGroupEntrys == NULL) {
        return false;
    }

    int iMaxCount = GetNumItems();
    if (iMaxCount <= iIndex) {
        return false;
    } else if (m_ppxGroupEntrys[iIndex]->IsRenderingDisabled() == true) {
        return false;
    }

    return true;
}

// match: 0x00FCE750
Asura_GUIMenu_Widget_Group *Asura_GUIMenu_Widget_Grid::GetGroupFromIndex(unsigned int uIndex)
{
    unsigned int uCount = GetNumItems();
    if (uCount < uIndex) {
        return NULL;
    }
    return m_ppxGroupEntrys[uIndex];
}

// match: 0x00FCE7D0
void Asura_GUIMenu_Widget_Grid::ForceSelectedIndexVisible(Asura_Bounding_Rectangle xCellBounds)
{
    if (m_iSelectedIndex == -1) {
        return;
    }

    Asura_Bounding_Rectangle xGridBounds = GetUnscaledLocalBounds();
    Asura_Bounding_Rectangle xSelectedBounds = m_ppxGroupEntrys[m_iSelectedIndex]->GetUnscaledLocalBounds();

    Asura_Vector_2 xGridDims = xGridBounds.GetDimension();
    Asura_Vector_2 xCellDims = xCellBounds.GetDimension();
    Asura_Vector_2 xMoveDims = xCellDims - xGridDims;

    Asura_Vector_2 xGridOrigin = xGridBounds.GetTopLeft();
    xGridOrigin = Asura_Maths::ZeroVector2 - xGridOrigin;
    xGridBounds.Displace(xGridOrigin);
    xSelectedBounds.Displace(m_xOriginPosOffset);

    if (xGridBounds.Contains(xSelectedBounds.GetTopLeft()) && xGridBounds.Contains(xSelectedBounds.GetBottomRight())) {
        return;
    }

    if (xGridBounds.MinX > xSelectedBounds.MinX) {
        m_xOrigin.x += (xSelectedBounds.MinX - xGridBounds.MinX) / xMoveDims.x;
    } else if (xSelectedBounds.MaxX > xGridBounds.MaxX) {
        m_xOrigin.x += (xSelectedBounds.MaxX - xGridBounds.MaxX) / xMoveDims.x;
    }

    if (xGridBounds.MinY > xSelectedBounds.MinY) {
        m_xOrigin.y += (xSelectedBounds.MinY - xGridBounds.MinY) / xMoveDims.y;
    } else if (xSelectedBounds.MaxY > xGridBounds.MaxY) {
        m_xOrigin.y += (xSelectedBounds.MaxY - xGridBounds.MaxY) / xMoveDims.y;
    }

    Asura_Maths::ClampToRange<float>(m_xOrigin.x, 0.0f, 1.0f);
    Asura_Maths::ClampToRange<float>(m_xOrigin.y, 0.0f, 1.0f);

    if (m_pxColumnScrollBar != NULL) {
        m_pxColumnScrollBar->SetCurrentPathValue(m_xOrigin.x);
    }
    if (m_pxRowScrollBar != NULL) {
        m_pxRowScrollBar->SetCurrentPathValue(m_xOrigin.y);
    }
}

// match: 0x00FCEC50
int Asura_GUIMenu_Widget_Grid::CalcIndexFromColumnRow(int iColumn, int iRow)
{
    Asura_GUIMenu_Root *pxItem;
    unsigned int uMaxCount = GetNumItems();
    int iLocalColumn = 0;
    int iLocalRow = 0;

    for (unsigned int u = 0u; u < uMaxCount; ++u) {
        pxItem = m_ppxGroupEntrys[u];
        if (!pxItem->IsRenderingDisabled()) {
            if (iLocalColumn == iColumn && iLocalRow == iRow) {
                return u;
            }

            ++iLocalColumn;
            if (iLocalColumn == static_cast<int>(m_uGridColumnCount)) {
                iLocalColumn = 0;
                ++iLocalRow;
            }
        }
    }

    return -1;
}

// match: 0x00FCED60
bool Asura_GUIMenu_Widget_Grid::CalcValidColumnRowFromIndex(int iIndex, int &iColumn, int &iRow)
{
    Asura_GUIMenu_Root *pxItem;
    int iMaxCount = GetNumItems();
    if (iIndex >= iMaxCount) {
        return false;
    }

    if (m_ppxGroupEntrys[iIndex]->IsRenderingDisabled() == true) {
        return false;
    }

    iColumn = 0;
    iRow = 0;

    for (int i = 0; i < iMaxCount; ++i) {
        pxItem = m_ppxGroupEntrys[i];
        if (!pxItem->IsRenderingDisabled()) {
            if (i == iIndex) {
                return true;
            }

            ++iColumn;
            if (iColumn == static_cast<int>(m_uGridColumnCount)) {
                iColumn = 0;
                ++iRow;
            }
        }
    }

    return false;
}























































































































































































































































































// match: 0x00FCEEB0
void Asura_GUIMenu_Widget_Grid::BuildTemplateGroups()
{
    if (!m_bTemplateGroupBuilt && m_pxGroupTemplate != NULL) {
        int iTemplateIndex = 0;
        for (int i = 0; i < GetContainerCount(); ++i) {
            if (GetContainerItem(i) == m_pxGroupTemplate) {
                iTemplateIndex = i;
            }
        }

        m_iSelectedIndex = -1;
        m_iLastSelectedColumn = -1;
        m_iLastSelectedRow = -1;

        const int iCount = GetNumItems();





        m_ppxGroupEntrys = new Asura_GUIMenu_Widget_Group *[iCount];

        char szBufferName[200];
        for (int i = 0; i < iCount; ++i) {






            Asura_GUIMenu_Widget_Group *pxGroup = new Asura_GUIMenu_Widget_Group;
            Asura_PrintfToBfr(szBufferName, "Group %d", 200u, true, i + 1);
            pxGroup->SetName(szBufferName);
            pxGroup->GenerateHashID();
            pxGroup->CreatedFromTemplate(true);
            pxGroup->Copy(m_pxGroupTemplate);
            CreateTemplateChildren(m_pxGroupTemplate, pxGroup);
            InitialisePopulationIndexes(pxGroup, i);
            AddToThisContainer(pxGroup);
            MoveItemToIndex(pxGroup, iTemplateIndex + i);
            m_ppxGroupEntrys[i] = pxGroup;
        }

        m_bTemplateGroupBuilt = true;
        m_pxGroupTemplate->SetRenderingDisabledFlag(true, true);
    }
}

// match: 0x00FCF2C0
void Asura_GUIMenu_Widget_Grid::DeleteTemplateGroups()
{
    if (m_bTemplateGroupBuilt == true) {
        delete[] m_ppxGroupEntrys;
        m_ppxGroupEntrys = NULL;

        Asura_GUIMenu_Root *pxItem;
        unsigned int u = 0u;
        while (u < GetContainerCount()) {
            pxItem = GetContainerItem(u);
            if (IsCreatedFromTemplate(pxItem) == true) {
                RemoveFromThisContainer(pxItem);
                delete pxItem;
            } else {
                ++u;
            }
        }

        m_bTemplateGroupBuilt = false;
        m_pxGroupTemplate->SetRenderingDisabledFlag(false, true);
    }
}

// match: 0x00FCF460
void Asura_GUIMenu_Widget_Grid::RenderFunctionalAdditionalInfo(unsigned int &uRow, unsigned int uCol)
{
    unsigned int uTextColour = 0xFF0000FF;
    Asura_GUIMenu_Root *pxItem;
    for (int i = 0; i < GetContainerCount(); ++i) {
        pxItem = GetContainerItem(i);
        if (IsTemplateOrCreatedFromTemplate(pxItem) == true) {
            Asura_Vector_2 xPos = pxItem->GetScaledWorldPos();
            Asura_DebugText::AddTextBlock(uCol, uRow, uTextColour, 0, "%s %f %f", pxItem->GetNameAsChar(), xPos.x, xPos.y);
            ++uRow;
        }
    }
}

// match: 0x00FCF5C0
void Asura_GUIMenu_Widget_Grid::ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren)
{
    Asura_GUIMenu_Root::ProcessTriggerEvent(eEvent, false);
    if (bPassToChildren == true) {
        Asura_GUIMenu_Root *pxItem;
        for (int i = 0; i < GetContainerCount(); ++i) {
            pxItem = GetContainerItem(i);
            if (!IsTemplateOrCreatedFromTemplate(pxItem)) {
                pxItem->ProcessTriggerEvent(eEvent, true);
            } else if (eEvent >= Asura_GUIMenu_Trigger::ON_TRANS_IN) {
                pxItem->ProcessTriggerEvent(eEvent, true);
            }
        }
    }
}

// match: 0x00FCF6E0
int Asura_GUIMenu_Widget_Grid::GetNumItems() const
{
    const int iNumItems = m_uGridColumnCount * m_uGridRowCount;
    if (m_iMaxItems > 0) {
        return Asura_Maths::Min<int>(m_iMaxItems, iNumItems);
    }
    return iNumItems;
}

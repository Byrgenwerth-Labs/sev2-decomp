#include "GUIMenu/Asura_GUIMenu_Widget_ListView.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"

// data: 0x0197107C
static const float fGUIMENU_LISTVIEW_MOUSEWHEEL_SCROLL_STEP = 0.1f;

// data: 0x01971080
const float Asura_GUIMenu_Widget_ListView_Type_Interface::s_fASURA_GUIMENU_WIDGET_LISTVIEW_CONTROL_INITIAL_REPEAT_DELAY = 0.5f;




































// match: 0x00FDD020
Asura_GUIMenu_Widget_ListView::Asura_GUIMenu_Widget_ListView()
    : m_bAreEntriesCreated(false),
      m_iNumListEntries(1),
      m_iSelectedIndex(-1)
{
    m_fElapsedTime = 0.0f;
    m_bSelectionChanging = false;


    m_pxView = new Asura_GUIMenu_Widget_ListView_List(*this);
    m_usType = 2015;
}







// match: 0x00FDD500
Asura_GUIMenu_Widget_ListView::~Asura_GUIMenu_Widget_ListView()
{
    delete m_pxView;
}


// match: 0x00FDD5D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_GUIMenu_Widget_ListView_Type_Interface *Asura_GUIMenu_Widget_ListView::CreateViewInstance(Asura_GUIMenu_Widget_ListView &xListView, Asura_GUIMenu_Widget_ListView::ListViewTypeEnum eType)
{
    switch (eType) {

    case LISTVIEW_TYPE_LIST: return new Asura_GUIMenu_Widget_ListView_List(xListView);
    case LISTVIEW_TYPE_DROPDOWN: return new Asura_GUIMenu_Widget_ListView_Dropdown(xListView);
    case LISTVIEW_TYPE_CAROUSEL: return new Asura_GUIMenu_Widget_ListView_Carousel(xListView);
    case LISTVIEW_TYPE_GRID: return new Asura_GUIMenu_Widget_ListView_Grid(xListView);
    default: ASURA_ASSERT(false, "Unhandled GuiMenu ListView view type in CreateViewInstance");
        break;
    }
    ASURA_ASSERT(false, "Unknown guimenu listview type");
    return NULL;
}

// match: 0x00FDE000
void Asura_GUIMenu_Widget_ListView::Update(float fElapsedTime)
{
    m_fElapsedTime = fElapsedTime;

    bool bWasForcedHidden = m_ppxContainerParts[0]->GetDisplayConditions()->GetForceHidden();
    m_ppxContainerParts[0]->GetDisplayConditions()->SetForceHidden(true);

    Asura_GUIMenu_Widget_Base::Update(fElapsedTime);

    m_ppxContainerParts[0]->GetDisplayConditions()->SetForceHidden(bWasForcedHidden);

    if (IsHiddenByConditionVar()) {
        return;
    }

    m_pxView->Update();
}

// match: 0x00FDE150
void Asura_GUIMenu_Widget_ListView::Render(unsigned int uState)
{
    Asura_GUIMenu_Widget_Base::Render(uState);

    if (IsHiddenByConditionVar()) {
        return;
    }

    m_pxView->Render();
}

// match: 0x00FDE1F0
unsigned int Asura_GUIMenu_Widget_ListView::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    return m_pxView->ProcessInputActivity(xInput);
}

// match: 0x00FDE270
unsigned int Asura_GUIMenu_Widget_ListView_List::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    if (m_xListView.m_iNumListEntries == 0) {
        m_xListView.m_iSelectedIndex = -1;
        return 0;
    }
    if (Asura_GUIMenu_System::IsActionRequested(Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_MOUSE_WHEEL_UP)) {
        m_fScrollOffset -= fGUIMENU_LISTVIEW_MOUSEWHEEL_SCROLL_STEP;
        if (m_fScrollOffset < 0.0f) {
            m_fScrollOffset = 0.0f;
            m_xListView.m_bSelectionChanging = true;
        }
    } else if (Asura_GUIMenu_System::IsActionRequested(Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_MOUSE_WHEEL_DOWN)) {
        m_fScrollOffset += fGUIMENU_LISTVIEW_MOUSEWHEEL_SCROLL_STEP;
        if (m_fScrollOffset > static_cast<float>(m_xListView.m_iNumListEntries)) {
            m_fScrollOffset = static_cast<float>(m_xListView.m_iNumListEntries);
            m_xListView.m_bSelectionChanging = true;
        }
    }

    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    bool bDecPressed = ((uButtonPresses & 0x8000) != 0) || ((uButtonPresses & 0x1) != 0);
    bool bIncPressed = ((uButtonPresses & 0x10000) != 0) || ((uButtonPresses & 0x2) != 0);
    unsigned int uButtonsToTrap = uButtonPresses & 0x18003;
    bool bPressed = bDecPressed | bIncPressed;
    unsigned int uButtonsTrapped = 0;

    if (!HandleInputAutoRepeat(bPressed)) {
        bDecPressed = false;
        bIncPressed = false;
        uButtonsTrapped |= uButtonsToTrap;
    }

    if (bDecPressed && m_xListView.m_iSelectedIndex > 0) {
        --m_xListView.m_iSelectedIndex;
        m_xListView.m_bSelectionChanging = true;
    }

    if (bIncPressed && m_xListView.m_iSelectedIndex < m_xListView.m_iNumListEntries - 1) {
        ++m_xListView.m_iSelectedIndex;
        m_xListView.m_bSelectionChanging = true;
    }

    return 0;
}

// match: 0x00FDE570
unsigned int Asura_GUIMenu_Widget_ListView_Grid::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{
    if (m_xListView.m_iNumListEntries == 0) {
        m_xListView.m_iSelectedIndex = 0;
        return 0;
    }

    const unsigned int uButtonPresses = xInput.m_uButtonPresses;
    bool bUpPressed = ((uButtonPresses & 0x8000) != 0) || ((uButtonPresses & 0x1) != 0);
    bool bDownPressed = ((uButtonPresses & 0x10000) != 0) || ((uButtonPresses & 0x2) != 0);
    bool bLeftPressed = ((uButtonPresses & 0x20000) != 0) || ((uButtonPresses & 0x4) != 0);
    bool bRightPressed = ((uButtonPresses & 0x40000) != 0) || ((uButtonPresses & 0x8) != 0);
    unsigned int uButtonsToTrap = uButtonPresses & 0x18003;
    bool bPressed = bUpPressed | bDownPressed | bLeftPressed | bRightPressed;
    unsigned int uButtonsTrapped = 0;

    if (!HandleInputAutoRepeat(bPressed)) {
        bUpPressed = false;
        bDownPressed = false;
        bLeftPressed = false;
        bRightPressed = false;
        uButtonsTrapped |= uButtonsToTrap;
    }

    if (bPressed) {
        int iY = m_xListView.m_iSelectedIndex / m_iNumColumns;
        int iX = ((m_xListView.m_iSelectedIndex + 1) - (iY * m_iNumColumns)) - 1;

        if (bLeftPressed && iX > 0) {
            --iX;
        }
        if (bRightPressed && iX < m_iNumColumns - 1) {
            ++iX;
        }
        if (bUpPressed && iY > 0) {
            --iY;
        }
        if (bDownPressed) {
            int iNumRows = Asura_Maths::FloatToInt_Ceil(static_cast<float>(m_xListView.m_iNumListEntries) / static_cast<float>(m_iNumColumns));
            if (iY < iNumRows - 1) {
                ++iY;
            }
        }

        int iNewSelectionIndex = iY * m_iNumColumns + iX;
        if (iNewSelectionIndex < m_xListView.m_iNumListEntries) {
            m_xListView.m_iSelectedIndex = iNewSelectionIndex;
            m_xListView.m_bSelectionChanging = true;
        }
    }

    return 0;
}

// match: 0x00FDE9B0
bool Asura_GUIMenu_Widget_ListView_Type_Interface::HandleInputAutoRepeat(bool bHeldValue)
{
    bool bRetVal = bHeldValue;
    if (bHeldValue) {
        switch (m_uButtonRepeatPhase) {
        case 1:
            m_fCurrentRepeatDelay -= m_xListView.m_fElapsedTime;
            if (m_fCurrentRepeatDelay < 0.0f) {
                m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                ++m_uButtonRepeatPhase;
            } else {
                bRetVal = false;
            }
            break;
        case 2:
            m_fCurrentRepeatDelay -= m_xListView.m_fElapsedTime;
            if (m_fCurrentRepeatDelay < 0.0f) {
                m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
            } else {
                bRetVal = false;
            }
            break;
        default:
            ++m_uButtonRepeatPhase;
            m_fCurrentRepeatDelay = m_fInitialRepeatDelay;
            break;
        }
    } else {
        m_uButtonRepeatPhase = 0;
        m_fCurrentRepeatDelay = 0.0f;
    }
    return bRetVal;
}

// match: 0x00FDEB50
void Asura_GUIMenu_Widget_ListView::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Widget_Base::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);
    if (uChunkVersion >= 2) {
        ReadAllChildObjects(xStream, this);
        xStream >> m_iNumListEntries;
        unsigned int uViewType;
        xStream >> uViewType;
        delete m_pxView;
        m_pxView = CreateViewInstance(*this, static_cast<ListViewTypeEnum>(uViewType));
        m_pxView->ReadFromChunkStream(xStream, pxParentObject, uChunkVersion);
    }
}

// match: 0x00FDED00
void Asura_GUIMenu_Widget_ListView_List::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    xStream >> m_iNumRows;
}

// match: 0x00FDED60
void Asura_GUIMenu_Widget_ListView_Grid::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    xStream >> m_iNumVisibleRows;
    xStream >> m_iNumVisibleColumns;
    xStream >> m_iNumColumns;
}

// match: 0x00FDEDE0
void Asura_GUIMenu_Widget_ListView::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Widget_Base::Copy(pxSource);
    const Asura_GUIMenu_Widget_ListView *pxSourceListView = static_cast<const Asura_GUIMenu_Widget_ListView *>(pxSource);
    delete m_pxView;
    m_pxView = CreateViewInstance(*this, pxSourceListView->m_pxView->GetType());
    m_pxView->Copy(pxSourceListView->m_pxView);
    m_iNumListEntries = pxSourceListView->m_iNumListEntries;
}

// match: 0x00FDEF40
void Asura_GUIMenu_Widget_ListView::ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren)
{
    Asura_GUIMenu_Root::ProcessTriggerEvent(eEvent, bPassToChildren);
    bool bUpdateEntryList = false;
    switch (eEvent) {
    case Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_ACTIVE:
    case Asura_GUIMenu_Trigger::EXIT_STATE_MENU_PAGE_ACTIVE:
    case Asura_GUIMenu_Trigger::ON_TRANS_IN:
    case Asura_GUIMenu_Trigger::ON_TRANS_OUT:
    case Asura_GUIMenu_Trigger::ON_TRANS_BACK_IN:
    case Asura_GUIMenu_Trigger::ON_TRANS_BACK_OUT:
    case Asura_GUIMenu_Trigger::ENTER_HIDE:
    case Asura_GUIMenu_Trigger::EXIT_HIDE:
    case Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT:
        bUpdateEntryList = true;
        break;
    default:
        bUpdateEntryList = false;
        break;
    }

    if (bUpdateEntryList) {
        if (GetContainerCount() == 1) {
            for (int n = 0; n < m_iNumListEntries; ++n) {
                Asura_GUIMenu_Widget_Group *pxNewGroup = static_cast<Asura_GUIMenu_Widget_Group *>(Asura_GUIMenu_System::CreateCopy(this, m_ppxContainerParts[0], NULL));
                pxNewGroup->SetFlags(2);
                SetPopulationIndexesRecusive(pxNewGroup, n);
                m_bSelectionChanging = true;
            }
            m_iSelectedIndex = (m_iNumListEntries != 0) ? 0 : -1;
        }
        for (int n = 1; n < GetContainerCount(); ++n) {
            GetContainerItem(n)->ProcessTriggerEvent(eEvent, true);
        }
    }
}

// match: 0x00FDF100
void Asura_GUIMenu_Widget_ListView::SetPopulationIndexesRecusive(Asura_GUIMenu_Root *pxRoot, int iIndex)
{
    pxRoot->SetPopulationIndex(iIndex);
    pxRoot->SetVisibilityIndex(iIndex);
    for (int i = 0; i < pxRoot->GetContainerCount(); ++i) {
        SetPopulationIndexesRecusive(pxRoot->GetContainerItem(i), iIndex);
    }
}

// match: 0x00FDF1B0
void Asura_GUIMenu_Widget_ListView_List::Update()
{
    if (m_xListView.m_bSelectionChanging) {
        Asura_Bounding_Rectangle xListViewRect = m_xListView.GetScaledWorldBounds();
        Asura_Vector_2 xListViewDimensions = xListViewRect.GetDimension();
        const float fRowHeight = xListViewDimensions.y / static_cast<float>(m_iNumRows);
        Asura_Bounding_Rectangle xRowRect;

        if (m_eScrollingState == SCROLLING_STATE_NONE) {
            if (m_fScrollOffset > static_cast<float>(m_xListView.m_iSelectedIndex)) {
                m_xScrollStartTimeMS = Asura_Timers::GetMSecsSinceStart();
                m_eScrollingState = SCROLLING_STATE_UP;
                m_fScrollTransitionStartValue = m_fScrollOffset;
                m_fScrollTransitionEndValue = static_cast<float>(m_xListView.m_iSelectedIndex);
            } else if (static_cast<float>(m_xListView.m_iSelectedIndex + 1) > static_cast<float>(m_iNumRows) + m_fScrollOffset) {
                m_xScrollStartTimeMS = Asura_Timers::GetMSecsSinceStart();
                m_eScrollingState = SCROLLING_STATE_DOWN;
                m_fScrollTransitionStartValue = m_fScrollOffset;
                m_fScrollTransitionEndValue = static_cast<float>(m_xListView.m_iSelectedIndex - m_iNumRows + 1);
            }
        }

        switch (m_eScrollingState) {
        case SCROLLING_STATE_UP:
        case SCROLLING_STATE_DOWN:
            {
                float fCoeff = static_cast<float>(Asura_Timers::GetMSecsSinceStart() - m_xScrollStartTimeMS) / static_cast<float>(m_xScrollTransitionTotalTimeMS);
                if (fCoeff >= 1.0f) {
                    m_fScrollOffset = m_fScrollTransitionEndValue;
                    m_eScrollingState = SCROLLING_STATE_NONE;
                    m_xListView.m_bSelectionChanging = false;
                } else {
                    m_fScrollOffset = (m_fScrollTransitionEndValue - m_fScrollTransitionStartValue) * fCoeff + m_fScrollTransitionStartValue;
                }
            }
            break;
        default:
            break;
        }

        for (int n = 0; n < m_xListView.m_iNumListEntries; ++n) {
            Asura_GUIMenu_Root *pxGroup = m_xListView.GetContainerItem(n + 1);
            int iTopmostVisibleIndex = n;
            int iBottommostVisibleIndex = n;

            switch (m_eScrollingState) {
            case SCROLLING_STATE_UP:
                ++iTopmostVisibleIndex;
                break;
            case SCROLLING_STATE_DOWN:
                ++iTopmostVisibleIndex;
                --iBottommostVisibleIndex;
                break;
            default:
                break;
            }

            if (m_fScrollOffset > static_cast<float>(iTopmostVisibleIndex)) {
                pxGroup->SetRenderingDisabledFlag(true, true);
            } else if (static_cast<float>(iBottommostVisibleIndex) >= static_cast<float>(m_iNumRows) + m_fScrollOffset) {
                pxGroup->SetRenderingDisabledFlag(true, true);
            } else {
                pxGroup->SetRenderingDisabledFlag(false, true);

                xRowRect.MinX = xListViewRect.MinX;
                xRowRect.MaxX = xListViewRect.MaxX;
                xRowRect.MinY = (static_cast<float>(n) - m_fScrollOffset) * fRowHeight + xListViewRect.MinY;
                xRowRect.MaxY = xRowRect.MinY + fRowHeight;

                Asura_Bounding_Rectangle xVirtualBounds = xRowRect;
                Asura_Vector_2 xScale(Asura_GUIMenu_System::GetVirtualScreenScale());
                xVirtualBounds.MaxX /= xScale.x;
                xVirtualBounds.MaxY /= xScale.y;
                xVirtualBounds.MinX /= xScale.x;
                xVirtualBounds.MinY /= xScale.y;
                pxGroup->Resize(xVirtualBounds);
            }
        }
    }
}

// match: 0x00FDF800
void Asura_GUIMenu_Widget_ListView_List::Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource)
{
    Asura_GUIMenu_Widget_ListView_Type_Interface::Copy(pxSource);
    if (pxSource->GetType() == Asura_GUIMenu_Widget_ListView::LISTVIEW_TYPE_LIST) {
        m_iNumRows = static_cast<const Asura_GUIMenu_Widget_ListView_List *>(pxSource)->m_iNumRows;
    }
}

// match: 0x00FDF890
void Asura_GUIMenu_Widget_ListView_Grid::Update()
{
    if (m_xListView.m_bSelectionChanging) {
        Asura_Bounding_Rectangle xListViewRect = m_xListView.GetScaledWorldBounds();
        Asura_Vector_2 xListViewDimensions = xListViewRect.GetDimension();
        const float fColWidth = xListViewDimensions.x / static_cast<float>(m_iNumVisibleColumns);
        const float fRowHeight = xListViewDimensions.y / static_cast<float>(m_iNumVisibleRows);
        Asura_Bounding_Rectangle xRowRect;

        int iY = m_xListView.m_iSelectedIndex / m_iNumColumns;
        int iX = ((m_xListView.m_iSelectedIndex + 1) - (iY * m_iNumColumns)) - 1;

        if (m_eScrollingState == SCROLLING_STATE_NONE) {
            if (m_fScrollOffsetX > static_cast<float>(iX)) {
                m_xScrollStartTimeMS = Asura_Timers::GetMSecsSinceStart();
                m_eScrollingState = SCROLLING_STATE_LEFT;
                m_fScrollTransitionStartValue = m_fScrollOffsetX;
                m_fScrollTransitionEndValue = static_cast<float>(iX);
            } else if (static_cast<float>(iX + 1) > static_cast<float>(m_iNumVisibleColumns) + m_fScrollOffsetX) {
                m_xScrollStartTimeMS = Asura_Timers::GetMSecsSinceStart();
                m_eScrollingState = SCROLLING_STATE_RIGHT;
                m_fScrollTransitionStartValue = m_fScrollOffsetX;
                m_fScrollTransitionEndValue = static_cast<float>(iX - m_iNumVisibleColumns + 1);
            }
            if (m_fScrollOffsetY > static_cast<float>(iY)) {
                m_xScrollStartTimeMS = Asura_Timers::GetMSecsSinceStart();
                m_eScrollingState = SCROLLING_STATE_UP;
                m_fScrollTransitionStartValue = m_fScrollOffsetY;
                m_fScrollTransitionEndValue = static_cast<float>(iY);
            } else if (static_cast<float>(iY + 1) > static_cast<float>(m_iNumVisibleRows) + m_fScrollOffsetY) {
                m_xScrollStartTimeMS = Asura_Timers::GetMSecsSinceStart();
                m_eScrollingState = SCROLLING_STATE_DOWN;
                m_fScrollTransitionStartValue = m_fScrollOffsetY;
                m_fScrollTransitionEndValue = static_cast<float>(iY - m_iNumVisibleRows + 1);
            }
        }

        switch (m_eScrollingState) {
        case SCROLLING_STATE_LEFT:
        case SCROLLING_STATE_RIGHT:
            {
                float fCoeff = static_cast<float>(Asura_Timers::GetMSecsSinceStart() - m_xScrollStartTimeMS) / static_cast<float>(m_xScrollTransitionTotalTimeMS);
                if (fCoeff >= 1.0f) {
                    m_fScrollOffsetX = m_fScrollTransitionEndValue;
                    m_eScrollingState = SCROLLING_STATE_NONE;
                    m_xListView.m_bSelectionChanging = false;
                } else {
                    m_fScrollOffsetX = (m_fScrollTransitionEndValue - m_fScrollTransitionStartValue) * fCoeff + m_fScrollTransitionStartValue;
                }
                break;
            }
        case SCROLLING_STATE_UP:
        case SCROLLING_STATE_DOWN:
            {
                float fCoeff = static_cast<float>(Asura_Timers::GetMSecsSinceStart() - m_xScrollStartTimeMS) / static_cast<float>(m_xScrollTransitionTotalTimeMS);
                if (fCoeff >= 1.0f) {
                    m_fScrollOffsetY = m_fScrollTransitionEndValue;
                    m_eScrollingState = SCROLLING_STATE_NONE;
                    m_xListView.m_bSelectionChanging = false;
                } else {
                    m_fScrollOffsetY = (m_fScrollTransitionEndValue - m_fScrollTransitionStartValue) * fCoeff + m_fScrollTransitionStartValue;
                }
            }
            break;
        default:
            break;
        }

        for (int n = 0; n < m_xListView.m_iNumListEntries; ++n) {
            Asura_GUIMenu_Root *pxGroup = m_xListView.GetContainerItem(n + 1);

            iY = n / m_iNumColumns;
            iX = ((n + 1) - (iY * m_iNumColumns)) - 1;

            int iLeftmostVisibleIndex = iX;
            int iRightmostVisibleIndex = iX;
            int iTopmostVisibleIndex = iY;
            int iBottommostVisibleIndex = iY;

            switch (m_eScrollingState) {
            case SCROLLING_STATE_LEFT:
                ++iLeftmostVisibleIndex;
                break;
            case SCROLLING_STATE_RIGHT:
                ++iLeftmostVisibleIndex;
                --iRightmostVisibleIndex;
                break;
            case SCROLLING_STATE_UP:
                ++iTopmostVisibleIndex;
                break;
            case SCROLLING_STATE_DOWN:
                ++iTopmostVisibleIndex;
                --iBottommostVisibleIndex;
                break;
            default:
                break;
            }

            if (m_fScrollOffsetX > static_cast<float>(iLeftmostVisibleIndex) || m_fScrollOffsetY > static_cast<float>(iTopmostVisibleIndex)) {
                pxGroup->SetRenderingDisabledFlag(true, true);
            } else if (static_cast<float>(iRightmostVisibleIndex) >= static_cast<float>(m_iNumVisibleColumns) + m_fScrollOffsetX ||
                       static_cast<float>(iBottommostVisibleIndex) >= static_cast<float>(m_iNumVisibleRows) + m_fScrollOffsetY) {
                pxGroup->SetRenderingDisabledFlag(true, true);
            } else {
                pxGroup->SetRenderingDisabledFlag(false, true);

                xRowRect.MinX = (static_cast<float>(iX) - m_fScrollOffsetX) * fColWidth + xListViewRect.MinX;
                xRowRect.MaxX = xRowRect.MinX + fColWidth;
                xRowRect.MinY = (static_cast<float>(iY) - m_fScrollOffsetY) * fRowHeight + xListViewRect.MinY;
                xRowRect.MaxY = xRowRect.MinY + fRowHeight;

                Asura_Bounding_Rectangle xVirtualBounds = xRowRect;
                Asura_Vector_2 xScale(Asura_GUIMenu_System::GetVirtualScreenScale());
                xVirtualBounds.MaxX /= xScale.x;
                xVirtualBounds.MaxY /= xScale.y;
                xVirtualBounds.MinX /= xScale.x;
                xVirtualBounds.MinY /= xScale.y;
                pxGroup->Resize(xVirtualBounds);
            }
        }
    }
}

// match: 0x00FE01A0
void Asura_GUIMenu_Widget_ListView_List::Render()
{
    for (int n = 0; n < m_xListView.m_iNumListEntries; ++n) {
        Asura_GUIMenu_Widget_Group *pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(m_xListView.GetContainerItem(n + 1));
        bool bSelected = (m_xListView.m_iSelectedIndex == n);
        pxGroup->SetCurrentState(bSelected ? ASURA_GUIMENU_WIDGET_STATE_HILIGHTED : ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
    }
}

// match: 0x00FE0270
void Asura_GUIMenu_Widget_ListView_Grid::Render()
{
    for (int n = 0; n < m_xListView.m_iNumListEntries; ++n) {
        Asura_GUIMenu_Widget_Group *pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(m_xListView.GetContainerItem(n + 1));
        bool bSelected = (m_xListView.m_iSelectedIndex == n);
        pxGroup->SetCurrentState(bSelected ? ASURA_GUIMENU_WIDGET_STATE_HILIGHTED : ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
    }
}

// match: 0x00FE0340
void Asura_GUIMenu_Widget_ListView_Grid::Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource)
{
    Asura_GUIMenu_Widget_ListView_Type_Interface::Copy(pxSource);
    if (pxSource->GetType() == Asura_GUIMenu_Widget_ListView::LISTVIEW_TYPE_GRID) {
        const Asura_GUIMenu_Widget_ListView_Grid *pxList = static_cast<const Asura_GUIMenu_Widget_ListView_Grid *>(pxSource);
        m_iNumVisibleRows = pxList->m_iNumVisibleRows;
        m_iNumVisibleColumns = pxList->m_iNumVisibleColumns;
        m_iNumColumns = pxList->m_iNumColumns;
    }
}

// match: 0x00FE03F0
void Asura_GUIMenu_Widget_ListView_Type_Interface::Copy(const Asura_GUIMenu_Widget_ListView_Type_Interface *pxSource)
{
}

// match: 0x00FE0430
bool Asura_GUIMenu_Widget_ListView::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnInit(pxMessage);
    Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 2, 2015, 0);
    return true;
}

// match: 0x00FE04B0
bool Asura_GUIMenu_Widget_ListView::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_Base::OnDeInit(pxMessage);
    if (GetFlag(64) == true) {
        Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 1, 2015, m_iSelectedIndex);
    }
    return true;
}

// match: 0x00FE0550
bool Asura_GUIMenu_Widget_ListView::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (pxMessage->uFromID != GetID()) {
        Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 1, 2015, m_iSelectedIndex);
    }
    return true;
}

// match: 0x00FE05E0
bool Asura_GUIMenu_Widget_ListView::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (GetFlag(128) == true && pxMessage->uData == 16) {
        Asura_GUIMenu_System::DispatchMessage(0xFFFFFFFFu, GetID(), 1, 2015, m_iSelectedIndex);
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
    }
    return true;
}

// match: 0x00FE0690
bool Asura_GUIMenu_Widget_ListView::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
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

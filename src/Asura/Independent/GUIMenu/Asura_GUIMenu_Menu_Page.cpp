

























































#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Group.h"
#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"

static const unsigned int ASURA_GUIMENU_MAX_ALLOWED_LAYERS = 10u;

// data: 0x0196AE78
const float fASURA_MAX_MENU_TRANSITION_TIME = 5.0f;
// data: 0x0196AE7C
const float fASURA_MAX_MENU_INPUT_DELAY_TIME = 0.6f;

// data: 0x01A2E7F8
Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertMenuPageStyleFlags[8] = {
    { 0x00040000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_WIDTH },
    { 0x00080000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_HEIGHT },
    { 0x00100000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_MENUPAGE_FLAGS },
    { 0x00200000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONINIT },
    { 0x00400000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONDEINIT },
    { 0x00800000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONUPDATE },
    { 0x01000000u, Asura_GUIMenu_Root::ASURA_GUIMENU_MENU_PAGE_STYLE_FLAG_ONBACK },
    { 0x00000000u, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS },
};

// data: 0x01A2E838
Asura_GUIMenu_Menu_Page::DisplayPriority Asura_GUIMenu_Menu_Page::s_eMinRenderPriority = Asura_GUIMenu_Menu_Page::HUD_LOW;

// match: 0x00F97850
Asura_GUIMenu_Menu_Page::Asura_GUIMenu_Menu_Page()
    : m_pxActiveWidget(NULL),
      m_uHashActiveWidget(0u),
      m_uStartupWidgetOverride(0u),
      m_uHashBackMenuID(0u),
      m_uHashBackWidgetID(0u),
      m_uMenuPageFlags(263u),
      m_uMenuState(0u),
      m_fStateTimer(0.0f),
      m_fFocusTimer(0.0f),
      m_uRefCount(0u),
      m_bTransBack(false),
      m_bCloseImediate(false),
      m_xInitialWidgetList(static_cast<Asura_CollectionHelper_Allocation *>(NULL)),
      m_pxSuppressInputUntilMenuClosed(NULL),
      m_fPageTurnOffset(0.0f),
      m_fPageTurnSnappedOffset(0.0f),
      m_bPageTurning(false),
      m_bAllowPageTurnLeft(false),
      m_bAllowPageTurnRight(false)
{
    m_xVirtualSize.Zero();
    m_usType = 1;
    m_eDisplayPriority = NORMAL;
    m_bAllowedFocus = true;
    m_pxLayerPages = NULL;
    m_bLayer = false;
    m_bRenderToTexture = false;
    m_xClearColour.Set(0.0f, 0.0f, 0.0f, 1.0f);
}












// match: 0x00F97D00
Asura_GUIMenu_Menu_Page::~Asura_GUIMenu_Menu_Page()
{
    m_xName.MakeNull();
    delete m_pxLayerPages;
    m_xInitialWidgetList.Release();


    Asura_GUIMenu_System::RemoveMenuPageFromRenderUpdateList(this, true);



}








// match: 0x00F97EB0
void Asura_GUIMenu_Menu_Page::Update(float fElapsedTime)
{
    unsigned int uType;
    Asura_GUIMenu_Widget_Base *pxWidget;
    bool bIsWidgetHidden;
    Asura_GUIMenu_Root *pxParent;
    Asura_GUIMenu_Widget_Base *pxParentWidget;
    if (Asura_GUIMenu_System::IsMenuPageDefered(this)) {
        return;
    }

    if (Asura_GUIMenu_System::GetFocusedMenuHashID() == GetID()) {



        Asura_GUIMenu_System::SetActiveWidgetConsoleVar(m_uHashActiveWidget);
    }




    if (GetState() != 4096u) {

        Asura_GUIMenu_Root::Update(fElapsedTime);
        GetOnUpdateCommand()->Execute(NULL, NULL);
    }

    switch (GetState()) {
    case 0x20000: {
        m_fStateTimer = m_fStateTimer - fElapsedTime;
        if (0.0f >= m_fStateTimer) {
            m_fStateTimer = 0.0f;
            SetState(8192u);
        }
        break; }
    case 0x40000: {
        m_fStateTimer = m_fStateTimer - fElapsedTime;
        if (0.0f >= m_fStateTimer) {
            GetOnDeInitCommand()->Execute(NULL, NULL);
            if (!m_xOnDeInitCommand.IsBlank()) {
                Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Call Deinit Command (%s) for Page (%s)", m_xOnDeInitCommand.GetName().GetString(), GetNameAsChar());
            }
            m_fStateTimer = 0.0f;
            if (!IsLayerType()) {
                Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Update() deactivate page (%s)", GetNameAsChar());
                Asura_GUIMenu_System::SetMenuPageActiveByID(GetID(), false);
                SetState(0u);
            }
        }
        break; }
    case 0x80000: {
        m_fStateTimer = m_fStateTimer - fElapsedTime;
        if (0.0f >= m_fStateTimer) {
            m_fStateTimer = 0.0f;
            SetState(8192u);
        }
        break; }
    case 0x100000: {
        m_fStateTimer = m_fStateTimer - fElapsedTime;
        if (0.0f >= m_fStateTimer) {
            GetOnDeInitCommand()->Execute(NULL, NULL);
            if (!m_xOnDeInitCommand.IsBlank()) {
                Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFFu, "Call Deinit Command (%s) for Page (%s)", m_xOnDeInitCommand.GetName().GetString(), GetNameAsChar());
            }
            m_fStateTimer = 0.0f;
            if (!IsLayerType()) {
                Asura_GUIMenu_System::SetMenuPageActiveByID(GetID(), false);
                SetState(0u);
            }
        }
        break; }
    case 8192u: {
        m_fStateTimer = m_fStateTimer + fElapsedTime;
        break; }
    case 0u: {
        break; }
    default: {



















































        ASURA_ASSERT(false, "unhandled case");
        break; }
    }

    if (Asura_GUIMenu_System::GetFocusedMenuHashID() == GetID()) {
        m_fFocusTimer = m_fFocusTimer + fElapsedTime;
    } else {
        m_fFocusTimer = 0.0f;
    }

    if (m_pxActiveWidget != NULL) {
        uType = m_pxActiveWidget->GetType();
        if (uType >= 2000u && uType <= 3999u) {
            pxWidget = static_cast<Asura_GUIMenu_Widget_Base *>(m_pxActiveWidget);
            bIsWidgetHidden = pxWidget->IsSelectable() == 0;
            pxParent = pxWidget->GetParentObject();
            while (pxParent != NULL) {
                if (pxParent->IsWidget()) {
                    pxParentWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxParent);
                    bIsWidgetHidden = bIsWidgetHidden | pxParentWidget->IsHiddenByConditionVar();
                }
                pxParent = pxParent->GetParentObject();
            }
            if (bIsWidgetHidden == true) {
                Asura_GUIMenu_System::DispatchMessageA(m_pxActiveWidget, GetID(), 5u, 0u, 0u);
                m_pxActiveWidget = NULL;
                m_uHashActiveWidget = 0u;
            }
        } else {
















            ASURA_ASSERT(false, "m_pxActiveWidget is not a widget");
            m_pxActiveWidget = NULL;
            m_uHashActiveWidget = 0u;
        }
    }

    if (m_bPageTurning || !Asura_Maths::ApproximatelyEquals(m_fPageTurnOffset, m_fPageTurnSnappedOffset, 9.99999997e-07f)) {
        AutoResize();
    }
}




// match: 0x00F98860
void Asura_GUIMenu_Menu_Page::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Root::Copy(pxSource);

    const Asura_GUIMenu_Menu_Page *pxSourceMenu = static_cast<const Asura_GUIMenu_Menu_Page *>(pxSource);

    const Asura_Collection_Vector<unsigned int> *pxWidgetList = pxSourceMenu->GetInitialWidgetListConst();

    m_xInitialWidgetList.Clear();





    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = pxWidgetList->BeginIteration();
        xIter.IsIterating();
        xIter.Next())
    {
        unsigned int uHash = xIter.GetData();
        m_xInitialWidgetList.PushBack(uHash);
    }

    (&m_xOnInitCommand)->Copy(&pxSourceMenu->m_xOnInitCommand);
    (&m_xOnUpdateCommand)->Copy(&pxSourceMenu->m_xOnUpdateCommand);
    (&m_xOnDeInitCommand)->Copy(&pxSourceMenu->m_xOnDeInitCommand);
    (&m_xOnBackCommand)->Copy(&pxSourceMenu->m_xOnBackCommand);
    SetMenuPageFlags(pxSourceMenu->GetMenuPageFlags());
    m_xVirtualSize = pxSourceMenu->GetVirtualSize();

    m_eDisplayPriority = pxSourceMenu->m_eDisplayPriority;

    m_bLayer = pxSourceMenu->m_bLayer;

    if (m_pxLayerPages != NULL)
    {
        delete m_pxLayerPages;
        m_pxLayerPages = NULL;
    }

    Asura_LinkList<unsigned int> *pxSourceLayerPages = pxSourceMenu->m_pxLayerPages;

    if (pxSourceLayerPages != NULL)
    {
        Asura_LinkList_It<unsigned int> xLayerIter(pxSourceLayerPages, NULL);

        while (!xLayerIter.Done())
        {
            unsigned int uHashID = *xLayerIter.GetCurrent();


            AddLayer(uHashID);

            xLayerIter.Next();
        }
    }
}
// match: 0x00F98C70
void Asura_GUIMenu_Menu_Page::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Root::CopySpecial(pxSource, eCopyType);
    if (pxSource->GetType() == 1) {
        const Asura_GUIMenu_Menu_Page *pxSourceMenu = static_cast<const Asura_GUIMenu_Menu_Page *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_LAYERS) {
            m_eDisplayPriority = pxSourceMenu->m_eDisplayPriority;
            m_bLayer = pxSourceMenu->m_bLayer;
            Asura_LinkList<unsigned int> *pxSourceLayerPages = pxSourceMenu->m_pxLayerPages;
            if (pxSourceLayerPages != NULL) {
                Asura_LinkList_It<unsigned int> xLayerIter(pxSourceLayerPages, NULL);
                while (!xLayerIter.Done()) {
                    unsigned int uHashID = *xLayerIter.GetCurrent();
                    AddLayer(uHashID);
                    xLayerIter.Next();
                }
            }
        }
    }
}

















// match: 0x00F98DD0
void Asura_GUIMenu_Menu_Page::Resize(const float fNewWidth, const float fNewHeight)
{
    Asura_Bounding_Rectangle xNewBounds = GetUnscaledLocalBounds();
    xNewBounds.MaxX = xNewBounds.MinX + fNewWidth;
    xNewBounds.MaxY = xNewBounds.MinY + fNewHeight;
    Resize(xNewBounds);
}




// match: 0x00F98ED0
void Asura_GUIMenu_Menu_Page::GetUnscaledVirtualBounds(Asura_Bounding_Rectangle &xBounds) const
{
    xBounds = GetUnscaledLocalBounds();
    if (HasVirtualSize() && xBounds.GetWidth() != 0.0f && xBounds.GetHeight() != 0.0f) {
        float fXScale = m_xVirtualSize.x / xBounds.GetWidth();
        float fYScale = m_xVirtualSize.y / xBounds.GetHeight();
        xBounds.MinX = xBounds.MinX * fXScale;
        xBounds.MaxX = xBounds.MaxX * fXScale;
        xBounds.MinY = xBounds.MinY * fYScale;
        xBounds.MaxY = xBounds.MaxY * fYScale;
    }
}






// match: 0x00F99030
bool Asura_GUIMenu_Menu_Page::HasVirtualSize() const
{
    return (m_xVirtualSize.x >= 1.0f && m_xVirtualSize.y >= 1.0f);
}



// match: 0x00F990C0
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Menu_Page::FindBestWidget() const
{


    Asura_GUIMenu_Widget_Base *pxBestWidget = NULL;



    for (unsigned int i = 0u; i < m_xInitialWidgetList.GetSize(); i++)
    {
        unsigned int uWidgetHash = m_xInitialWidgetList[i];

        Asura_GUIMenu_Widget_Base *pxWidget = FindWidget(uWidgetHash);

        if (pxWidget != NULL)
        {
            unsigned int uType = pxWidget->GetType();

            if (uType >= 2000u && uType <= 3999u)
            {
                if (pxWidget->IsSelectable() == true)
                {
                    bool bIsHidden = pxWidget->IsHiddenByConditionVar();


                    Asura_GUIMenu_Root *pxParent = pxWidget->GetParentObject();
                    while (pxParent != NULL)
                    {
                        if (pxParent->IsWidget())
                        {
                            Asura_GUIMenu_Widget_Base *pxParentWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxParent);
                            bIsHidden |= pxParentWidget->IsHiddenByConditionVar();
                        }
                        pxParent = pxParent->GetParentObject();
                    }

                    if (!bIsHidden)
                    {

                        return pxWidget;
                    }
                }
            }
        }
    }

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int i = 0u; i < uContainerCount; i++)
    {
        unsigned int uType = m_ppxContainerParts[i]->GetType();

        if (uType >= 2000u && uType <= 3999u)
        {

            Asura_GUIMenu_Widget_Base *pxWidget = static_cast<Asura_GUIMenu_Widget_Base *>(m_ppxContainerParts[i]);

            bool bIsNotSelectable = !pxWidget->IsSelectable();


            Asura_GUIMenu_Root *pxParent = pxWidget->GetParentObject();
            while (pxParent != NULL)
            {
                if (pxParent->IsWidget())
                {
                    Asura_GUIMenu_Widget_Base *pxParentWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxParent);
                    bIsNotSelectable |= pxParentWidget->IsHiddenByConditionVar();
                }
                pxParent = pxParent->GetParentObject();
            }

            if (pxWidget->GetType() == 2006)
            {



                Asura_GUIMenu_Widget_Group *pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(pxWidget);
                pxWidget = pxGroup->FindBestWidget();
                if (pxWidget != NULL)
                {
                    bIsNotSelectable = false;

                } else {

                    pxWidget = static_cast<Asura_GUIMenu_Widget_Base *>(m_ppxContainerParts[i]);
                }
            }

            if (!bIsNotSelectable && pxWidget->GetContainerCount() > 0)
            {
                if (pxBestWidget != NULL)
                {
                    if (pxWidget->GetType() == 2001)
                    {
                        if (pxBestWidget->GetType() == 2001)
                        {

                            unsigned int uNumLinksBestWidget = 0u;
                            unsigned int uNumLinksNewWidget = 0u;
                            for (unsigned int u = 0u; u < 4u; u++)
                            {
                                if (pxBestWidget->GetNavExitID(static_cast<Asura_GUIMenu_Navigation_Exit>(u)))
                                {
                                    uNumLinksBestWidget++;
                                }
                                if (pxWidget->GetNavExitID(static_cast<Asura_GUIMenu_Navigation_Exit>(u)))
                                {
                                    uNumLinksNewWidget++;
                                }
                            }
                            if (uNumLinksNewWidget > uNumLinksBestWidget)
                            {
                                pxBestWidget = pxWidget;
                            }

                        } else {

                            pxBestWidget = pxWidget;
                        }
                    }

                } else {

                    pxBestWidget = pxWidget;
                }


                if (pxBestWidget->GetID() == GetStartupWidgetID() || pxBestWidget->GetID() == m_uStartupWidgetOverride)
                {
                    return pxBestWidget;
                }
            }
        }
    }

    return pxBestWidget;
}


// match: 0x00F99580
void Asura_GUIMenu_Menu_Page::RemoveActiveWidget()
{
    m_pxActiveWidget = NULL;
    m_uHashActiveWidget = 0u;
}
// match: 0x00F995E0
bool Asura_GUIMenu_Menu_Page::CanRecieveInput() const
{

    if (GetState() == 0x20000 || GetState() == 0x80000) {




        if (m_fFocusTimer < fASURA_MAX_MENU_INPUT_DELAY_TIME) {

            return false;
        }

    } else if (GetState() == 0x40000 || GetState() == 0x100000) {


        return false;
    }

    return true;
}
// match: 0x00F996A0
bool Asura_GUIMenu_Menu_Page::CanRecieveInputWhenNotSelected() const
{
    return (GetMenuPageFlags() & 2048) != 0;
}

// match: 0x00F99700
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
unsigned int Asura_GUIMenu_Menu_Page::ProcessInputActivity(const Asura_GUIMenu_Input &xInput)
{



    if (Asura_Core::IsInputIntercepted())
    {
        return 0u;
    }












    if (IsSuppressingInputWhileMenuCloses())
    {
        if (Asura_GUIMenu_System::IsMenuPageClosing(m_pxSuppressInputUntilMenuClosed))
        {
            return 0u;

        } else {

            m_pxSuppressInputUntilMenuClosed = NULL;
        }
    }

    unsigned int uButtonsTrapped = 0u;
    unsigned int uButtonPresses = xInput.m_uButtonPresses;

    bool bHasCursorWidget = false;

    if (xInput.m_bUseCursor)
    {



        bool bButtonHeld = (uButtonPresses & 0x80000000u) && !(uButtonPresses & 0x40000000u);
        if (!bButtonHeld)
        {
            Asura_GUIMenu_Widget_Base *pxCursorWidget = FindSelectableWidgetAtPos(xInput.m_xCursorPos);

            bHasCursorWidget = pxCursorWidget != NULL;






            if ((pxCursorWidget != NULL || Asura_GUIMenu_System::GetAllowCursorDeselect()) && pxCursorWidget != m_pxActiveWidget)
            {


                if (pxCursorWidget != NULL)
                {
                    Asura_GUIMenu_System::DispatchMessageA(pxCursorWidget, GetID(), 4u, 0u, 0u);
                }


                if (m_pxActiveWidget != NULL)
                {
                    Asura_GUIMenu_System::DispatchMessageA(m_pxActiveWidget, GetID(), 5u, 0u, 0u);
                }


                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_CURSOR_NAVIGATE);

                m_pxActiveWidget = pxCursorWidget;
                if (m_pxActiveWidget != NULL)
                {
                    m_uHashActiveWidget = m_pxActiveWidget->GetID();

                } else {

                    m_uHashActiveWidget = 0u;
                }
            }
        }
    }

    if (CanKeyPressBackOutOfThisMenu() && Asura_GUIMenu_System::Platform_ProcessMenuBackControls(uButtonPresses, uButtonsTrapped))
    {


        Asura_GUIMenu_Widget_Button *pxBackButton = GetTrapBackKeyPressButton();

        if (pxBackButton != NULL && pxBackButton->IsSelectable() && pxBackButton->DoesButtonHaveActionCommands() == true)
        {




            Asura_GUIMenu_Input xAccept;
            xAccept.m_uButtonPresses = 16u;
            pxBackButton->ProcessInputActivity(xAccept);
            uButtonsTrapped |= 16384u;

        } else if (CanBackOutOfThisMenu()) {

            uButtonsTrapped |= 16384u;

            BackOut();
        }
    } else {
        if (m_pxActiveWidget != NULL)
        {




            uButtonsTrapped = m_pxActiveWidget->ProcessInputActivity(xInput);
        }
    }

    if (m_pxActiveWidget == NULL)
    {
        if (!Asura_GUIMenu_System::GetAllowCursorDeselect())
        {

            Asura_GUIMenu_Widget_Base *pxBestWidget = FindBestWidget();
            if (pxBestWidget != NULL)
            {
                m_pxActiveWidget = pxBestWidget;
                m_uHashActiveWidget = m_pxActiveWidget->GetID();
                Asura_GUIMenu_System::DispatchMessageA(m_pxActiveWidget, GetID(), 4u, 0u, 0u);

            } else {


                m_uHashActiveWidget = 0u;
            }

        } else {

            m_uHashActiveWidget = 0u;
        }
    }



    if (Asura_GUIMenu_System::GetUseCursor())
    {
        static float ls_fOldOffset = 0.0f;

        if (!xInput.m_bWasDragging && xInput.m_bIsDragging && !bHasCursorWidget && PageTurnElementExistsAtPos(xInput.m_xCursorPos))
        {


            m_bPageTurning = true;
            ls_fOldOffset = m_fPageTurnOffset - m_fPageTurnSnappedOffset;
            m_fPageTurnOffset = 0.0f;
        }

        if (m_bPageTurning && xInput.m_bIsDragging)
        {


            bool bAllow = true;
            float fNoPageTurnBounce = m_xScaledWorldBounds.GetWidth() * 0.1f;

            if (!m_bAllowPageTurnLeft && xInput.GetDrag().x + ls_fOldOffset < -fNoPageTurnBounce)
            {
                bAllow = false;
            }
            if (!m_bAllowPageTurnRight && xInput.GetDrag().x + ls_fOldOffset > fNoPageTurnBounce)
            {
                bAllow = false;
            }

            if (bAllow)
            {
                m_fPageTurnOffset = m_fPageTurnSnappedOffset + xInput.GetDrag().x + ls_fOldOffset;
            }

        } else if (m_bPageTurning && xInput.m_bWasDragging) {



            const float fPAGE_QUICK_FLIP_CURSOR_SPEED = 10.0f;

            bool bCanQuickFlip = Asura_Maths::Abs(m_fPageTurnOffset - m_fPageTurnSnappedOffset) > GetScaledWorldBounds().GetWidth() * 0.5f;


            if ((m_bAllowPageTurnLeft && xInput.GetCursorVelocity().x < 0.0f) || (m_bAllowPageTurnRight && xInput.GetCursorVelocity().x > 0.0f))
            {
                bCanQuickFlip |= Asura_Maths::Abs(xInput.GetCursorVelocity().x) > fPAGE_QUICK_FLIP_CURSOR_SPEED;
            }

            if (bCanQuickFlip)
            {
                m_fPageTurnSnappedOffset += GetScaledWorldBounds().GetWidth() * Asura_Maths::Sign(m_fPageTurnOffset - m_fPageTurnSnappedOffset);
            }

            m_bPageTurning = false;

            UpdateAllowPageTurn();

        } else if (!Asura_Maths::ApproximatelyEquals(m_fPageTurnOffset, m_fPageTurnSnappedOffset, 1e-6f)) {

            const float fPAGE_TURN_SPEED = 10.0f;

            m_fPageTurnOffset = Asura_Maths::Lerp(m_fPageTurnOffset, m_fPageTurnSnappedOffset, Asura_Maths::Min<float>(Asura_Timers::GetFrameTime() * fPAGE_TURN_SPEED, 1.0f));
        }
    }

    return uButtonsTrapped;



}
// match: 0x00F9A5D0
void Asura_GUIMenu_Menu_Page::BackOut()
{
    bool bIsCodeUpdate = false;


    Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_CANCEL);

    unsigned int uMenuHash;
    unsigned int uWidgetHash;
    GetBackMenuAndWidgetHash(uMenuHash, uWidgetHash, false);

    Asura_GUIMenu_Menu_Page *pxPageToBackInto = NULL;

    if (uMenuHash != 0u)
    {
        pxPageToBackInto = Asura_GUIMenu_System::GetMenuPageByID(uMenuHash);
        if (pxPageToBackInto != NULL)
        {
            if (pxPageToBackInto->GetMenuPageFlags() & 16u)
            {
                bIsCodeUpdate = true;
            }
        }

        if (bIsCodeUpdate)
        {
            Asura_GUIMenu_System::InitMenuPageData(uMenuHash, true);

        } else {

            Asura_GUIMenu_System::OpenMenuPageOnWidget(uMenuHash, uWidgetHash, true, false);
        }
    }

    ClearBackMenuHash();

    if (ShouldCloseMenuOnBackAction())
    {
        EnableBackTransitionMode();
        if (pxPageToBackInto != NULL)
        {
            pxPageToBackInto->EnableBackTransitionMode();
        }

        if (m_uMenuPageFlags & 16u)
        {
            Asura_GUIMenu_System::DeInitMenuPageData(GetID());

        } else {

            Asura_GUIMenu_System::CloseMenuPage(GetID(), false);
        }

        if (pxPageToBackInto != NULL)
        {
            Asura_GUIMenu_System::DeferOpeningMenuPage(pxPageToBackInto, this, false);
        }
    }
}


// match: 0x00F9A860
bool Asura_GUIMenu_Menu_Page::WillRender()
{
    if (!GetState()) {

        if (!IsLayerType()) {

            return false;
        }
    }

    if (Asura_GUIMenu_System::IsMenuPageDefered(this)) {

        return false;
    }

    if (Asura_GUIMenu_Menu_Page::ComparePriorities(m_eDisplayPriority, Asura_GUIMenu_Menu_Page::s_eMinRenderPriority) < 0) {

        return false;
    }



    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_HUD)) {
        if (Asura_GUIMenu_Menu_Page::ComparePriorities(m_eDisplayPriority, HUD_HIGH) <= 0) {
            return false;
        }
    }
    return IsRenderingDisabled() == 0;
}


// match: 0x00F9A9C0
void Asura_GUIMenu_Menu_Page::Render(unsigned int uState)
{
    unsigned int uContainerCount;
    unsigned int i;
    if (!GetState()) {
        if (IsLayerType() == true) {
            SetState(8192u);
        } else {
            return;
        }
    }

    if (Asura_GUIMenu_System::IsMenuPageDefered(this)) {
        return;
    }

    if (!IsRenderingDisabled()) {
        if ((m_uMenuPageFlags & 0x20) != 0) {
            Asura_Render::AllowFullScreenRendering();
        }

        uContainerCount = GetContainerCount();
        i = 0u;
        for (; i < uContainerCount; i = i + 1) {
            if (!m_ppxContainerParts[i]->IsRenderingDisabled()) {
                if (m_ppxContainerParts[i]->IsWidget()) {
                    m_ppxContainerParts[i]->Render(GetState());
                } else {
                    m_ppxContainerParts[i]->Render(GetState() | 1087);
                }
            }
        }

        if (DoesMenuRenderWidescreenBars() == true) {
            Asura_GUIMenu_System::EnableWidescreenBarsThisFrame();
        }

        Asura_Render::FlushDisplay();
    }
}




















// match: 0x00F9AC00
bool Asura_GUIMenu_Menu_Page::IsWidgetOnMenu(unsigned int uHashId)
{
    return FindWidget(uHashId) != NULL;
}


// match: 0x00F9AC60
bool Asura_GUIMenu_Menu_Page::HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bRet = false;
    unsigned int uMessageType = pxMessage->uActionType & 65535;


    if (uMessageType != 0u) {

        switch (uMessageType) {

        case 7:
            bRet = OnInit(pxMessage);
            break;

        case 8:
            bRet = OnDeInit(pxMessage);
            break;

        case 1:
            bRet = OnDataChange(pxMessage);
            break;

        case 2:
            bRet = OnDataRequest(pxMessage);
            break;

        case 3:
            bRet = OnClicked(pxMessage);
            break;

        case 4:



            if (pxMessage->uToID != 0u && pxMessage->uToID != GetID()) {

                m_uHashActiveWidget = pxMessage->uToID;
                m_pxActiveWidget = FindWidget(m_uHashActiveWidget);

                if (m_pxActiveWidget != NULL) {



                    ASURA_ASSERTF(m_pxActiveWidget->IsWidget(), "initial widget %s on page %s is not widget type", m_pxActiveWidget->GetNameAsChar(), GetNameAsChar());

                    if (!m_pxActiveWidget->IsWidget()) {

                        m_pxActiveWidget = NULL;
                        m_uHashActiveWidget = 0u;
                    }
                }
            }

            bRet = OnRollIn(pxMessage);
            break;

        case 5:
            bRet = OnRollOut(pxMessage);
            break;

        case 6:
            bRet = OnEnable(pxMessage);
            break;

        default:
            break;
        }
    }

    return bRet;
}


// match: 0x00F9AFF0
bool Asura_GUIMenu_Menu_Page::AddToThisContainer(Asura_GUIMenu_Root *pxObject)
{
    bool bRet = false;
    ASURA_ASSERT(pxObject != NULL, "Asura_GUIMenu_Menu_Page::AddToThisContainer - Asura_GUIMenu_Root* pxObject == NULL");

    CheckAndExpandContainerIfNecessary();


    if (m_usContainerPartsCount < m_usMaxContainerPartsCount) {

        m_ppxContainerParts[m_usContainerPartsCount] = pxObject;
        m_usContainerPartsCount++;
        pxObject->SetParentObject(this);
        bRet = true;
    }

    return bRet;
}



// match: 0x00F9B150
bool Asura_GUIMenu_Menu_Page::Whisper(const Asura_Message_GUIMenu_Notify *pxNotify)
{
    bool bMessageHandled = false;
    Asura_GUIMenu_Widget_Base *pxWidget = NULL;
    bool bIsOwnerOfWidgetHash = false;

    ASURA_ASSERT(pxNotify != NULL, "Asura_GUIMenu_Menu_Page::Whisper - Asura_Message_GUIMenu_Notify* pxNotify == NULL");



    if (pxNotify->uToID == GetID() || pxNotify->uToID == 0u)
    {
        bMessageHandled = HandleMessage(pxNotify);

    } else {

        pxWidget = FindWidget(pxNotify->uToID);
        bIsOwnerOfWidgetHash = pxWidget != NULL;
    }

    if (pxWidget == NULL)
    {
        if ((bIsOwnerOfWidgetHash || pxNotify->uToID == 0u)

            && !bMessageHandled)
        {
            for (unsigned int u = 0u; u < GetContainerCount(); u++)
            {
                bMessageHandled = m_ppxContainerParts[u]->Whisper(pxNotify);

                if (bMessageHandled == true && pxNotify->uToID != 0u)
                    break;
            }
        }


    } else {

        bMessageHandled = HandleMessage(pxNotify);
        bMessageHandled = pxWidget->Whisper(pxNotify);
    }

    return bMessageHandled;
}







































// match: 0x00F9B370
unsigned int Asura_GUIMenu_Menu_Page::GetStartupWidgetID() const
{
    if (m_xInitialWidgetList.GetSize() > 0) {
        return m_xInitialWidgetList[0u];
    }
    return 0u;
}




// match: 0x00F9B3F0
void Asura_GUIMenu_Menu_Page::ValidateStartUpWidgets()
{
    for (unsigned int i = 0u; i < m_xInitialWidgetList.GetSize(); i++) {
        unsigned int uWidgetHash = m_xInitialWidgetList[i];
        Asura_GUIMenu_Widget_Base *pxBase = FindWidget(uWidgetHash);
        if (pxBase == NULL) {
            if (m_xInitialWidgetList.FindAndErase(uWidgetHash) == true) {
                i--;
            }
        }
    }
}








// match: 0x00F9B4D0
void Asura_GUIMenu_Menu_Page::ResetStartupWidgetID()
{
    m_xInitialWidgetList.Clear();
}


// match: 0x00F9B530
unsigned int Asura_GUIMenu_Menu_Page::GetStartupOverrideWidgetID() const
{
    return m_uStartupWidgetOverride;
}


// match: 0x00F9B570
void Asura_GUIMenu_Menu_Page::SetStartupOverrideWidgetID(unsigned int uHashStartupOverrideWidgetID)
{
    if (FindContainerObject(uHashStartupOverrideWidgetID)) {

        m_uStartupWidgetOverride = uHashStartupOverrideWidgetID;
    }
}


// match: 0x00F9B5E0
unsigned int Asura_GUIMenu_Menu_Page::GetMenuPageFlags() const
{
    return m_uMenuPageFlags;
}



































































// match: 0x00F9B620
// stop: relocation CRC: the CRC is exact with the uChunkVersion >= 2 && <= 6 test as two ifs (more scopes and one more $LN label); no line entry shows two
void Asura_GUIMenu_Menu_Page::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    unsigned int uStartupWidget;


    Asura_GUIMenu_Root::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFFu);














    if (uChunkVersion < 8u)
    {
        float fWidth;
        float fHeight;
        xStream >> fWidth;
        xStream >> fHeight;
        m_xUnscaledLocalBounds.MaxX = fWidth + m_xUnscaledLocalBounds.MinX;
        m_xUnscaledLocalBounds.MaxY = fHeight + m_xUnscaledLocalBounds.MinY;
    }

    Asura_GUIMenu_System::SetLoadingMenu(this);
    ReadAllChildObjects(xStream, this);
    Asura_GUIMenu_System::SetLoadingMenu(NULL);
    if (uChunkVersion < 8u)
    {

        for (unsigned int u = 0u; u < m_usContainerPartsCount; u++)
        {
            Asura_GUIMenu_Root *pxRootItem = m_ppxContainerParts[u];
            pxRootItem->FixupBoundsFromChildren();
        }
    }







    if (uChunkVersion < 15u)
    {
        xStream >> uStartupWidget;

        m_xInitialWidgetList.Reserve(1u);

        if (uStartupWidget != 0u)
        {
            m_xInitialWidgetList.PushFront(uStartupWidget);
        }

    } else {

        unsigned int uNumberStartupWidgets;
        xStream >> uNumberStartupWidgets;

        m_xInitialWidgetList.Reserve(uNumberStartupWidgets + 1);

        for (unsigned int u = 0u; u < uNumberStartupWidgets; u++)
        {
            unsigned int uHash;
            xStream >> uHash;
            m_xInitialWidgetList.PushBack(uHash);
        }
    }



























































    if (uChunkVersion >= 1u)
    {
        xStream.SkipString();
    }

    if (uChunkVersion >= 2u && uChunkVersion <= 6u)
    {
        int iPlatform;
        xStream >> iPlatform;
    }




    if (uChunkVersion >= 3u)
    {
        m_xOnInitCommand.ReadFromChunkStream(xStream);
        m_xOnDeInitCommand.ReadFromChunkStream(xStream);
        if (uChunkVersion >= 6u)
        {
            m_xOnUpdateCommand.ReadFromChunkStream(xStream);
        }
        if (uChunkVersion >= 13u)
        {
            m_xOnBackCommand.ReadFromChunkStream(xStream);
        }
    }

    if (uChunkVersion >= 4u)
    {
        xStream >> m_uMenuPageFlags;
    }


    if (uChunkVersion < 9u)
    {
        if (GetMenuPageFlags() & 2u)
        {

            m_uMenuPageFlags |= 256u;
        }
    }

    if (uChunkVersion < 11u)
    {

        m_uMenuPageFlags &= 0xFFFFFDFFu;
    }

    if (uChunkVersion >= 10u)
    {
        xStream >> m_xVirtualSize;

    } else {



        if (GetUnscaledLocalBounds().GetWidth() == 640.0f && GetUnscaledLocalBounds().GetHeight() == 528.0f)
        {
            m_xVirtualSize.x = 640.0f;
            m_xVirtualSize.y = 480.0f;
        }
    }




    if (Asura_GUIMenu_System::AddToMenuList(this))
    {
        AutoResize();
    }

    if (uChunkVersion >= 12u)
    {
        xStream >> m_bLayer;

        int iPriority;
        xStream >> iPriority;

        m_eDisplayPriority = static_cast<DisplayPriority>(iPriority);



        unsigned int uLayerCount;
        unsigned int uHash;
        xStream >> uLayerCount;

        for (unsigned int i = 0u; i < uLayerCount; i++)
        {
            xStream >> uHash;


            AddLayer(uHash);
        }
    }

    if (uChunkVersion >= 14u)
    {
        xStream >> m_bRenderToTexture;

        if (m_bRenderToTexture == true)
        {
            Asura_GUIMenu_System::RequestCreationOfRenderTarget();
        }

        xStream >> m_xClearColour.m_fR;
        xStream >> m_xClearColour.m_fG;
        xStream >> m_xClearColour.m_fB;
        xStream >> m_xClearColour.m_fA;
    }




}









































































































































































































// match: 0x00F9BCD0
void Asura_GUIMenu_Menu_Page::AutoResize()
{


    Asura_Bounding_Rectangle xBounds;
    GetUnscaledVirtualBounds(xBounds);


    Asura_Bounding_Rectangle xScreenBounds;
    if (Asura_GUIMenu_System::GetAutoMenuSizesSet())
    {
        xScreenBounds.SetTopLeft(Asura_Maths::ZeroVector2);
        xScreenBounds.SetBottomRight(Asura_GUIMenu_System::GetAutoMenuSizes());
        xScreenBounds.Displace(Asura_GUIMenu_System::GetAutoMenuOffsets());

    } else {

        xScreenBounds.SetTopLeft(Asura_Maths::ZeroVector2);
        xScreenBounds.SetBottomRight(Asura_Vector_2(static_cast<float>(Asura_Viewport::GetWidth()), static_cast<float>(Asura_Viewport::GetHeight())));
    }


    if (Asura_GUIMenu_System::HasVirtualResolution())
    {
        xScreenBounds.MinX /= Asura_GUIMenu_System::GetVirtualScreenScale().x;
        xScreenBounds.MaxX /= Asura_GUIMenu_System::GetVirtualScreenScale().x;
        xScreenBounds.MinY /= Asura_GUIMenu_System::GetVirtualScreenScale().y;
        xScreenBounds.MaxY /= Asura_GUIMenu_System::GetVirtualScreenScale().y;
    }

    if (CanAutoResize())
    {








        float fAspectRatio = xScreenBounds.GetWidth() / xScreenBounds.GetHeight();

        if (fAspectRatio > 16.0f / 9.0f)
        {
            float fNewWidth = 0.0f;
            if (fAspectRatio > 3.6f)
            {

                fNewWidth = xScreenBounds.GetWidth() / 3.0f;

            } else {

                fNewWidth = xScreenBounds.GetHeight() / 9.0f * 16.0f;
            }
            xScreenBounds.MinX = (xScreenBounds.GetWidth() - fNewWidth) * 0.5f;
            xScreenBounds.MaxX = xScreenBounds.MinX + fNewWidth;
            xBounds = xScreenBounds;

        } else {

            xBounds = xScreenBounds;
        }

    } else if (m_uMenuPageFlags & 8u) {


        xBounds.Displace((xScreenBounds.GetDimension() * 0.5f - xBounds.GetDimension() * 0.5f) - (xBounds.GetTopLeft() - xScreenBounds.GetTopLeft()));
    }


    Resize(xBounds);

}




// match: 0x00F9C1F0
void Asura_GUIMenu_Menu_Page::DeselectActiveWidget()
{
    Asura_GUIMenu_System::DispatchMessageA(m_pxActiveWidget, GetID(), 5u, 0u, 0u);
    RemoveActiveWidget();
}
// match: 0x00F9C270
bool Asura_GUIMenu_Menu_Page::SelectBestWidget()
{
    bool bResult;
    Asura_GUIMenu_Widget_Base *pxWidget;
    bResult = false;
    pxWidget = FindBestWidget();
    if (pxWidget != NULL) {
        bResult = SelectWidget(pxWidget->GetID());
    }
    return bResult;
}

// match: 0x00F9C2F0
bool Asura_GUIMenu_Menu_Page::SelectWidget(unsigned int uWidgetHash)
{
    // pdbx: partial lift (1 of 78 instructions unrecognised)
    bool bResult;
    Asura_GUIMenu_Widget_Base *pxWidget;
    bResult = false;
    DeselectActiveWidget();
    pxWidget = FindWidget(uWidgetHash);
    if (pxWidget != NULL) {
        Asura_GUIMenu_System::DispatchMessageA(pxWidget, GetID(), 4u, 0u, 0u);
        m_uHashActiveWidget = uWidgetHash;
        m_pxActiveWidget = pxWidget;
        if (m_pxActiveWidget != NULL) {





            ASURA_ASSERTF(m_pxActiveWidget->IsWidget(), "initial widget %s on page %s is not widget type", m_pxActiveWidget->GetNameAsChar(), GetNameAsChar());
            if (!m_pxActiveWidget->IsWidget()) {
                m_pxActiveWidget = NULL;
                m_uHashActiveWidget = 0u;
            }
        }
        bResult = true;
    }
    return bResult;
}




// match: 0x00F9C4B0
bool Asura_GUIMenu_Menu_Page::InitLayer(Asura_GUIMenu_Menu_Page *pxParentPage)
{
    if (!IsLayerType()) { return false; }

    unsigned int uTransState = 0x20000;
    m_bTransBack = pxParentPage->IsBackTransitionModeEnabled();

    if (m_bTransBack) {

        uTransState = 0x80000;
    }



    RecurseInitialiseAnimators(true);

    const unsigned int uContainerCount = GetContainerCount();

    for (unsigned int u = 0u; u < uContainerCount; u++) {

        m_ppxContainerParts[u]->InitialiseHideAnimations();
    }

    m_fFocusTimer = 0.0f;



    m_fStateTimer = Asura_Maths::Min<float>(fASURA_MAX_MENU_TRANSITION_TIME, GetTransitionDuration(uTransState));
    SetState(uTransState);


    for (unsigned int u = 0u; u < uContainerCount; u++) {

        Asura_GUIMenu_System::DispatchMessageA(m_ppxContainerParts[u], GetID(), 7u, 0u, 0u);
    }

    for (unsigned int u = 0u; u < uContainerCount; u++) {

        if (!m_ppxContainerParts[u]->IsWidget()) {




            m_ppxContainerParts[u]->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_ALL_STATES, true);
        }
    }

    AutoResize();

    return true;
}
// match: 0x00F9C730
bool Asura_GUIMenu_Menu_Page::DeInitLayer(Asura_GUIMenu_Menu_Page *pxParentPage)
{
    Asura_GUIMenu_Root *pxItem;

    if (!IsLayerType()) { return false; }

    if (!pxParentPage->IsCloseImediateModeEnabled()) {

        unsigned int uTransState = 0x40000;
        m_bTransBack = pxParentPage->IsBackTransitionModeEnabled();

        if (m_bTransBack) {

            uTransState = 0x100000;
        }

        m_fStateTimer = Asura_Maths::Min<float>(fASURA_MAX_MENU_TRANSITION_TIME, GetTransitionDuration(uTransState));
        SetState(uTransState);
    }

    GetOnDeInitCommand()->Execute(NULL, NULL);

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; u++) {

        pxItem = m_ppxContainerParts[u];

        if (pxItem != NULL) {

            Asura_Message_GUIMenu_Notify xMsg;

            xMsg.uToID = pxItem->GetID();
            xMsg.uFromID = GetID();
            xMsg.uActionType = 8u;
            xMsg.WidgetType = 0u;
            xMsg.uData = 0u;

            pxItem->Whisper(&xMsg);
        }
    }

    return true;
}




// match: 0x00F9C980
bool Asura_GUIMenu_Menu_Page::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandledMessage = false;


    if (pxMessage->uToID == GetID())
    {
        m_bCloseImediate = false;











        if (!(GetMenuPageFlags() & 16u))
        {
            Asura_GUIMenu_System::SetMenuPageActiveByID(GetID(), true);
        }




        RecurseInitialiseAnimators(true);

        const unsigned int uContainerCount = GetContainerCount();

        for (unsigned int u = 0u; u < uContainerCount; u++)
        {
            m_ppxContainerParts[u]->InitialiseHideAnimations();
        }

        m_fFocusTimer = 0.0f;
        if (m_bTransBack == true)
        {

            m_fStateTimer = Asura_Maths::Min<float>(fASURA_MAX_MENU_TRANSITION_TIME, GetTransitionDuration(0x80000));
            SetState(0x80000);
            m_bTransBack = false;

        } else {


            m_fStateTimer = Asura_Maths::Min<float>(fASURA_MAX_MENU_TRANSITION_TIME, GetTransitionDuration(0x20000));
            SetState(0x20000);
        }

        GetOnInitCommand()->Execute(NULL, NULL);


        for (unsigned int u = 0u; u < uContainerCount; u++)
        {
            Asura_GUIMenu_System::DispatchMessageA(m_ppxContainerParts[u], GetID(), 7u, 0u, 0u);
        }

        for (unsigned int u = 0u; u < uContainerCount; u++)
        {
            if (!m_ppxContainerParts[u]->IsWidget())
            {



                m_ppxContainerParts[u]->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_ALL_STATES, true);
            }
        }

        if (m_uStartupWidgetOverride != 0u)
        {

            m_uHashActiveWidget = m_uStartupWidgetOverride;
            m_uStartupWidgetOverride = 0u;

        } else {

            Asura_GUIMenu_Widget_Base *pxWidget = FindBestWidget();
            if (pxWidget != NULL)
            {
                m_uHashActiveWidget = pxWidget->GetID();

            } else {

                m_uHashActiveWidget = 0u;
            }
        }


        if (m_uHashActiveWidget != 0u)
        {

            m_pxActiveWidget = FindWidget(m_uHashActiveWidget);


            if (m_pxActiveWidget != NULL)
            {

                ASURA_ASSERTF(m_pxActiveWidget->IsWidget(), "initial widget %s on page %s is not widget type", m_pxActiveWidget->GetNameAsChar(), GetNameAsChar());

                if (m_pxActiveWidget->IsWidget())
                {
                    Asura_GUIMenu_Widget_Base *pxWidget = static_cast<Asura_GUIMenu_Widget_Base *>(m_pxActiveWidget);
                    if (!pxWidget->IsSelectable())
                    {
                        RemoveActiveWidget();
                    }

                } else {

                    m_pxActiveWidget = NULL;
                    m_uHashActiveWidget = 0u;
                }
            }






            if (m_pxActiveWidget == NULL)
            {

                Asura_GUIMenu_Widget_Base *pxBestWidget = FindBestWidget();

                if (pxBestWidget != NULL)
                {
                    m_pxActiveWidget = pxBestWidget;
                    m_uHashActiveWidget = pxBestWidget->GetID();
                }
            }

            if (m_pxActiveWidget != NULL)
            {
                ASURA_ASSERT(m_pxActiveWidget->GetID() == m_uHashActiveWidget, "forgot to change m_uHashActiveWidget");

                m_pxActiveWidget->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ON_INIT_WIDGET_SELECTION, true);


                Asura_GUIMenu_System::DispatchMessageA(m_pxActiveWidget, GetID(), 4u, 0u, 0u);
            }
        }

        AutoResize();

        m_fPageTurnOffset = 0.0f;
        m_fPageTurnSnappedOffset = 0.0f;
        m_bPageTurning = false;

        UpdateAllowPageTurn();

        bHandledMessage = true;
    }

    return bHandledMessage;
}


// match: 0x00F9CFB0
bool Asura_GUIMenu_Menu_Page::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    m_pxSuppressInputUntilMenuClosed = NULL;

    Asura_GUIMenu_Root *pxItem;
    bool bHandledMessage = false;


    if (pxMessage->uToID == GetID()) {


        if (GetState() != 0x100000 && GetState() != 0x40000) {




            if (m_bTransBack == true) {


                m_fStateTimer = Asura_Maths::Min<float>(fASURA_MAX_MENU_TRANSITION_TIME, GetTransitionDuration(0x100000));
                SetState(0x100000);
                m_bTransBack = false;

            } else {


                m_fStateTimer = Asura_Maths::Min<float>(fASURA_MAX_MENU_TRANSITION_TIME, GetTransitionDuration(0x40000));
                SetState(0x40000);
            }

            if (IsCloseImediateModeEnabled() == true) {

                m_fStateTimer = 0.0f;
            }

            const unsigned int uContainerCount = GetContainerCount();
            for (unsigned int u = 0u; u < uContainerCount; u++) {

                pxItem = m_ppxContainerParts[u];

                Asura_GUIMenu_System::DispatchMessageA(pxItem, GetID(), 8u, 0u, 0u);
            }
        }
        else {

            ASURA_ASSERT(false, "Trying to call OnDeInit for a page already transitioning out");
        }

        bHandledMessage = true;
    }

    return bHandledMessage;
}


// match: 0x00F9D240
bool Asura_GUIMenu_Menu_Page::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bHandledMessage;
    bHandledMessage = false;
    if (pxMessage->uToID == GetID()) {

        Asura_GUIMenu_System::DispatchMessageA(0u, pxMessage->uFromID, 2u, 0u, 0u);

        bHandledMessage = true;
    }

    return bHandledMessage;
}







// match: 0x00F9D2D0
float Asura_GUIMenu_Menu_Page::GetLongestAnimatorDuration(unsigned int uStateFlags) const
{
    float fLongestDuration = Asura_GUIMenu_Root::GetLongestAnimatorDuration(uStateFlags);

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; u++)
    {
        fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetLongestAnimatorDuration(uStateFlags));
    }

    return fLongestDuration;
}
// match: 0x00F9D410
float Asura_GUIMenu_Menu_Page::GetTransitionDuration(unsigned int uStateFlag) const
{
    float fLongestDuration = Asura_GUIMenu_Root::GetTransitionDuration(uStateFlag);

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; u++)
    {
        fLongestDuration = Asura_Maths::Max<float>(fLongestDuration, m_ppxContainerParts[u]->GetTransitionDuration(uStateFlag));
    }

    return fLongestDuration;
}


// match: 0x00F9D550
bool Asura_GUIMenu_Menu_Page::DoesMenuRenderWidescreenBars() const
{
    return (m_uMenuPageFlags & 512) != 0;
}


// match: 0x00F9D5A0
bool Asura_GUIMenu_Menu_Page::CanBackIntoThisMenu() const
{
    return (m_uMenuPageFlags & 1) != 0;
}


// match: 0x00F9D5F0
bool Asura_GUIMenu_Menu_Page::CanBackOutOfThisMenu() const
{
    return (m_uMenuPageFlags & 2) != 0;
}
// match: 0x00F9D640
bool Asura_GUIMenu_Menu_Page::CanKeyPressBackOutOfThisMenu() const
{
    return (m_uMenuPageFlags & 256) != 0;
}


// match: 0x00F9D690
bool Asura_GUIMenu_Menu_Page::ShouldCloseMenuOnBackAction() const
{
    return (m_uMenuPageFlags & 4) != 0;
}
// match: 0x00F9D6E0
Asura_GUIMenu_Widget_Button *Asura_GUIMenu_Menu_Page::GetTrapBackKeyPressButton(Asura_GUIMenu_Widget_Group *pxGroup)
{
    unsigned int uContainerCount = pxGroup->GetContainerCount();
    for (unsigned int u = 0u; u < uContainerCount; u++) {
        if (pxGroup->GetContainerItem(u)->IsWidget()) {
            Asura_GUIMenu_Root *pxItem = pxGroup->GetContainerItem(u);
            if (pxItem->GetType() == 2001) {
                Asura_GUIMenu_Widget_Button *pxButton = static_cast<Asura_GUIMenu_Widget_Button *>(pxItem);
                if (pxButton->TrapBackKeyPress() == true) {
                    return pxButton;
                }
            } else if (pxItem->GetType() == 2006) {
                Asura_GUIMenu_Widget_Group *pxChildGroup = static_cast<Asura_GUIMenu_Widget_Group *>(pxItem);
                Asura_GUIMenu_Widget_Button *pxButton = GetTrapBackKeyPressButton(pxChildGroup);
                if (pxButton != NULL) {
                    return pxButton;
                }
            }
        }
    }
    return NULL;
}











// match: 0x00F9D820
Asura_GUIMenu_Widget_Button *Asura_GUIMenu_Menu_Page::GetTrapBackKeyPressButton()
{
    unsigned int uContainerCount;
    unsigned int u;
    Asura_GUIMenu_Widget_Button *pxButton;
    Asura_GUIMenu_Widget_Group *pxGroup;
    uContainerCount = GetContainerCount();
    u = 0u;
    for (; u < uContainerCount; u = u + 1) {
        if (m_ppxContainerParts[u]->IsWidget()) {
            pxButton = NULL;
            if (m_ppxContainerParts[u]->GetType() == 2001) {
                pxButton = static_cast<Asura_GUIMenu_Widget_Button *>(m_ppxContainerParts[u]);
                if (pxButton->TrapBackKeyPress() == true) {
                    if (pxButton->IsSelectable()) {
                        if (!pxButton->IsHiddenByConditionVar()) {
                            return pxButton;
                        }
                    }
                }
            } else {
                if (m_ppxContainerParts[u]->GetType() == 2006) {
                    pxGroup = static_cast<Asura_GUIMenu_Widget_Group *>(m_ppxContainerParts[u]);
                    pxButton = GetTrapBackKeyPressButton(pxGroup);
                    if (pxButton != NULL) {
                        return pxButton;
                    }
                }
            }
        }
    }
    return NULL;
}




// match: 0x00F9D9A0
void Asura_GUIMenu_Menu_Page::SuppressInputUntilClosed(Asura_GUIMenu_Menu_Page *pxPage)
{
    ASURA_ASSERT(!m_pxSuppressInputUntilMenuClosed, "Calling SuppressInputUntilClosed() but we already have a menu for that purpose");
    m_pxSuppressInputUntilMenuClosed = pxPage;
}
// match: 0x00F9DA60
bool Asura_GUIMenu_Menu_Page::IsSuppressingInputWhileMenuCloses()
{
    if (m_pxSuppressInputUntilMenuClosed != NULL) {
        if (Asura_GUIMenu_System::IsMenuPageClosing(m_pxSuppressInputUntilMenuClosed)) {
            return true;
        }
    }
    return false;
}






// match: 0x00F9DAE0
void Asura_GUIMenu_Menu_Page::GetBackMenuAndWidgetHash(unsigned int &uOutMenuHash, unsigned int &uOutWidgetHash, bool bGetLocalOnly)
{
    uOutMenuHash = m_uHashBackMenuID;
    uOutWidgetHash = m_uHashBackWidgetID;

    if (!bGetLocalOnly) {

        if (m_uHashBackMenuID != 0u) {

            Asura_GUIMenu_Menu_Page *pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(m_uHashBackMenuID);
            while (pxMenuPage != NULL) {

                if (pxMenuPage->CanBackIntoThisMenu()) {

                    uOutMenuHash = pxMenuPage->GetID();
                    return;

                } else {
                    unsigned int uHashMenuTemp;
                    unsigned int uHashWidgetTemp;


                    pxMenuPage->GetBackMenuAndWidgetHash(uHashMenuTemp, uHashWidgetTemp, false);


                    pxMenuPage->ClearBackMenuHash();

                    pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uHashMenuTemp);

                    uOutMenuHash = uHashMenuTemp;
                    uOutWidgetHash = uHashWidgetTemp;
                }
            }
        }
    }


}


// match: 0x00F9DC60
unsigned int Asura_GUIMenu_Menu_Page::GetBackMenuHash(bool bGetLocalOnly) const
{
    unsigned int uHashBackID;
    Asura_GUIMenu_Menu_Page *pxMenuPage;
    unsigned int uHashMenuTemp;
    uHashBackID = m_uHashBackMenuID;
    if (!bGetLocalOnly) {
        pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(m_uHashBackMenuID);
        while (pxMenuPage != NULL) {
            if (pxMenuPage->CanBackIntoThisMenu()) {
                uHashBackID = pxMenuPage->GetID();
                break;

            } else {




                uHashMenuTemp = pxMenuPage->GetBackMenuHash(false);


                pxMenuPage->ClearBackMenuHash();

                pxMenuPage = Asura_GUIMenu_System::GetMenuPageByID(uHashMenuTemp);

                uHashBackID = uHashMenuTemp;
            }
        }
    }

    return uHashBackID;
}


// match: 0x00F9DD50
void Asura_GUIMenu_Menu_Page::SetBackMenuHash(unsigned int uBackMenuHash, unsigned int uBackWidgetHash)
{








    m_uHashBackMenuID = uBackMenuHash;
    m_uHashBackWidgetID = uBackWidgetHash;
}


// match: 0x00F9DDB0
bool Asura_GUIMenu_Menu_Page::CanAutoResize()
{
    return (m_uMenuPageFlags & 128) != 0;
}



// match: 0x00F9DE00
void Asura_GUIMenu_Menu_Page::ForceGenerateAllSubIDs()
{
    unsigned int uContainerCount;
    unsigned int i;
    GenerateHashID();
    uContainerCount = GetContainerCount();
    i = 0u;
    for (; i < uContainerCount; i = i + 1) {
        m_ppxContainerParts[i]->ForceGenerateAllSubIDs();
    }
}
















































// match: 0x00F9DEC0
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Menu_Page::FindWidget(const unsigned int uHashWidgetID) const
{
    Asura_GUIMenu_Widget_Base *pxFoundWidget;
    Asura_GUIMenu_Menu_Widget_Match *pxMatchFound;
    unsigned int u;
    Asura_GUIMenu_Root *pxFoundRoot;
    pxFoundWidget = NULL;
    pxMatchFound = Asura_GUIMenu_System::FastSearchForWidget(uHashWidgetID);
    if (pxMatchFound != NULL) {
        if (pxMatchFound->pxMenuPage->GetID() == GetID()) {
            if (pxMatchFound->pxWidgetBase->GetID() == uHashWidgetID) {
                pxFoundWidget = pxMatchFound->pxWidgetBase;
            }
        }
    }
    if (pxFoundWidget == NULL) {
        u = 0u;
        for (; u < GetContainerCount(); u = u + 1) {
            if (m_ppxContainerParts[u]->GetID() == uHashWidgetID) {


                if (m_ppxContainerParts[u]->GetType() >= 2000) {
                    if (m_ppxContainerParts[u]->GetType() <= 2999) {
                        pxFoundWidget = static_cast<Asura_GUIMenu_Widget_Base *>(m_ppxContainerParts[u]);
                        Asura_GUIMenu_System::AddWidgetToSearchCache(pxFoundWidget, this);
                        break;
                    }
                }
            }
            pxFoundRoot = m_ppxContainerParts[u]->FindContainerItemByID(uHashWidgetID);
            if (pxFoundRoot != NULL) {


                if (pxFoundRoot->GetType() >= 2000) {
                    if (pxFoundRoot->GetType() <= 2999) {
                        pxFoundWidget = static_cast<Asura_GUIMenu_Widget_Base *>(pxFoundRoot);
                        Asura_GUIMenu_System::AddWidgetToSearchCache(pxFoundWidget, this);
                        break;
                    }
                }
            }
            if (pxFoundWidget != NULL) {
                break;
            }
        }
    }

    return pxFoundWidget;
}
























// match: 0x00F9E110
const Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Menu_Page::GetOnInitCommand() const
{
    return &m_xOnInitCommand;
}


// match: 0x00F9E150
const Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Menu_Page::GetOnDeInitCommand() const
{
    return &m_xOnDeInitCommand;
}


// match: 0x00F9E190
const Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Menu_Page::GetOnUpdateCommand() const
{
    return &m_xOnUpdateCommand;
}


// match: 0x00F9E1D0
const Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Menu_Page::GetOnBackCommand() const
{
    return &m_xOnBackCommand;
}



// match: 0x00F9E210
float Asura_GUIMenu_Menu_Page::GetTimeActive() const
{
    if (GetState() == 8192u) {
        return m_fStateTimer;
    } else {
        return 0.0f;
    }
}



// match: 0x00F9E280
float Asura_GUIMenu_Menu_Page::GetTransitionAnimTime() const
{
    if (GetState() == 0x80000 || GetState() == 0x100000 || GetState() == 0x20000 || GetState() == 0x40000) {
        return m_fStateTimer;
    } else {
        return 0.0f;
    }
}






// match: 0x00F9E330
float Asura_GUIMenu_Menu_Page::GetTimeFocused() const
{
    if (Asura_GUIMenu_System::GetFocusedMenuHashID() == GetID()) {
        return m_fFocusTimer;
    } else {
        return 0.0f;
    }
}



// match: 0x00F9E3A0
void Asura_GUIMenu_Menu_Page::ProcessStateChangeTrigger(unsigned int uNewState)
{
    if (GetState() == uNewState)
    {
        return;
    }

    Asura_GUIMenu_Trigger::Event_Type eExitType = Asura_GUIMenu_Trigger::EVENT_INVALID;
    Asura_GUIMenu_Trigger::Event_Type eEnterType = Asura_GUIMenu_Trigger::EVENT_INVALID;

    switch (GetState())
    {
        // guess: an unreachable break before the first case (jmp at 2734, no default compare)
        break;
    case 2048u:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_MENU_PAGE_FADE_IN;
        break;
    case 4096u:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_MENU_PAGE_FADE_OUT;
        break;
    case 8192u:
        eExitType = Asura_GUIMenu_Trigger::EXIT_STATE_MENU_PAGE_ACTIVE;
    }


    switch (uNewState)
    {
        // guess: as in the switch above
        break;
    case 0x20000:
        eEnterType = Asura_GUIMenu_Trigger::ON_TRANS_IN;
        break;
    case 0x40000:
        eEnterType = Asura_GUIMenu_Trigger::ON_TRANS_OUT;
        break;
    case 0x80000:
        eEnterType = Asura_GUIMenu_Trigger::ON_TRANS_BACK_IN;
        break;
    case 0x100000:
        eEnterType = Asura_GUIMenu_Trigger::ON_TRANS_BACK_OUT;
        break;
    case 2048u:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_FADE_IN;
        break;
    case 4096u:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_FADE_OUT;
        break;
    case 8192u:
        eEnterType = Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_ACTIVE;
    }


    ProcessTriggerEvent(eExitType, true);
    ProcessTriggerEvent(eEnterType, true);
}
// match: 0x00F9E5A0
unsigned int Asura_GUIMenu_Menu_Page::GetNumberLayers()
{
    if (m_pxLayerPages == NULL) {
        return 0u;
    }
    return m_pxLayerPages->Size();
}


// match: 0x00F9E610
void Asura_GUIMenu_Menu_Page::AddLayer(unsigned int uLayerHashID)
{
    if (uLayerHashID == 0u) {
        return;
    }



    if (m_pxLayerPages == NULL) {
        m_pxLayerPages = new Asura_LinkList<unsigned int>;
    }
    m_pxLayerPages->PushFront(uLayerHashID);


    ASURA_ASSERT(m_pxLayerPages->Size() <= ASURA_GUIMENU_MAX_ALLOWED_LAYERS, "Too many layers have been added to this menu page");
}
// match: 0x00F9E770
void Asura_GUIMenu_Menu_Page::RemoveLayer(unsigned int uLayerHashID)
{
    if (m_pxLayerPages == NULL || uLayerHashID == 0u) {
        return;
    }
    m_pxLayerPages->Remove(uLayerHashID);
    if (!m_pxLayerPages->Size()) {
        delete m_pxLayerPages;
        m_pxLayerPages = NULL;
    }
}




// match: 0x00F9E870
void Asura_GUIMenu_Menu_Page::ReplaceLayer(unsigned int uOldLayerHashID, unsigned int uNewLayerHashID)
{
    if (IsLayer(uOldLayerHashID)) {
        RemoveLayer(uOldLayerHashID);
        AddLayer(uNewLayerHashID);
    }
}

// match: 0x00F9E8F0
bool Asura_GUIMenu_Menu_Page::IsLayer(unsigned int uLayerHashID)
{
    if (uLayerHashID == GetID()) {
        return false;
    }
    if (m_pxLayerPages != NULL && uLayerHashID != 0u) {
        Asura_LinkList_It<unsigned int> xLayerIter(m_pxLayerPages, NULL);
        while (!xLayerIter.Done()) {
            unsigned int uHash = *xLayerIter.GetCurrent();
            if (uLayerHashID == uHash) {
                return true;
            }
            xLayerIter.Next();
        }
    }
    return false;
}











// match: 0x00F9EA00
bool Asura_GUIMenu_Menu_Page::IsLayerRecursive(unsigned int uLayerHashID, int iDepth)
{
    if (uLayerHashID == GetID()) {


        return false;
    }

    if (m_pxLayerPages != NULL && uLayerHashID != 0u) {

        Asura_LinkList_It<unsigned int> xLayerIter(m_pxLayerPages, NULL);

        while (!xLayerIter.Done()) {

            unsigned int uHash = *xLayerIter.GetCurrent();

            if (uLayerHashID == uHash) {

                return true;
            }


            Asura_GUIMenu_Menu_Page *pxLayerPage = Asura_GUIMenu_System::GetMenuPageByID(uHash);


            if (pxLayerPage != NULL && pxLayerPage->IsLayerRecursive(uLayerHashID, iDepth + 1) == true) {

                return true;
            }

            xLayerIter.Next();
        }
    }

    return false;
}
// match: 0x00F9EB60
void Asura_GUIMenu_Menu_Page::AddLayer(Asura_GUIMenu_Menu_Page *pxPage)
{
    if (pxPage != NULL) {
        AddLayer(pxPage->GetID());
    }
}

// match: 0x00F9EBD0
void Asura_GUIMenu_Menu_Page::RemoveLayer(Asura_GUIMenu_Menu_Page *pxPage)
{
    if (pxPage != NULL) {
        RemoveLayer(pxPage->GetID());
    }
}


// match: 0x00F9EC40
bool Asura_GUIMenu_Menu_Page::IsLayer(Asura_GUIMenu_Menu_Page *pxPage)
{
    if (pxPage != NULL) {
        return IsLayer(pxPage->GetID());
    }
    return false;
}



// match: 0x00F9ECB0
bool Asura_GUIMenu_Menu_Page::IsLayerRecursive(Asura_GUIMenu_Menu_Page *pxPage, int iDepth)
{
    if (pxPage != NULL) {
        return IsLayerRecursive(pxPage->GetID(), iDepth);
    }
    return false;
}


// match: 0x00F9ED20
void Asura_GUIMenu_Menu_Page::UpdateAllowPageTurn()
{
    float fMin = 0.0f;
    float fMax = 0.0f;
    GetPageTurnLimitsRecursive(fMin, fMax);
    const float fScale = Asura_GUIMenu_System::GetVirtualScreenScale().x;
    fMin = fMin * fScale;
    fMax = fMax * fScale;
    fMin = fMin + m_fPageTurnSnappedOffset;
    fMax = fMax + m_fPageTurnSnappedOffset;
    const float fLeeway = m_xScaledWorldBounds.GetWidth() * 0.100000001f;
    m_bAllowPageTurnRight = -fLeeway > fMin;
    m_bAllowPageTurnLeft = fMax > m_xScaledWorldBounds.MaxX + fLeeway;
}

// pdbx: globals the PDB places in Asura_GUIMenu_Menu_Page.obj (their lines are not recorded):
//   0x0196AE78  const float fASURA_MAX_MENU_TRANSITION_TIME;
//   0x0196AE7C  const float fASURA_MAX_MENU_INPUT_DELAY_TIME;
//   0x01A2E7F8  Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertMenuPageStyleFlags[8];
//   0x01A2E838  Asura_GUIMenu_Menu_Page::DisplayPriority Asura_GUIMenu_Menu_Page::s_eMinRenderPriority;

// pdbx: functions the PDB places in Asura_GUIMenu_Menu_Page.obj whose lines are in other files (or that have none):
//   0x00F9F170  Asura_Collection_Vector<unsigned int>::PushFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:553
//   0x00F9F270  Asura_Collection_Vector<unsigned int>::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x00F9F1D0  Asura_Collection_Vector<unsigned int>::FindAndErase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:651
//   0x00F9EF00  Asura_LinkList_It<unsigned int>::Asura_LinkList_It<unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:410
//   0x00F9EFD0  Asura_LinkList_It<unsigned int>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:426
//   0x00F9F030  Asura_LinkList_It<unsigned int>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:461
//   0x00F9F0C0  Asura_LinkList_It<unsigned int>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:482
//   0x00F9F110  Asura_LinkList_It<unsigned int>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:488
//   0x00F9A460  Asura_Core::IsInputIntercepted  c:\sourcecode\asura_root\asura\independent\core\asura_core.h:34
//   0x00F985F0  Asura_Maths::ApproximatelyEquals  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:303
//   0x00F9A070  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x00F9C0C0  Asura_Bounding_Rectangle::GetTopLeft  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1140
//   0x00F9A590  Asura_GUIMenu_ButtonSettings_Manager::GetButtonSettingsCount  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_commandmanager.h:176
//   0x00F97AF0  Asura_GUIMenu_Menu_Page::Resize  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:134
//   0x00F98BA0  Asura_GUIMenu_Menu_Page::GetVirtualSize  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:188
//   0x00F9A7B0  Asura_GUIMenu_Menu_Page::ClearBackMenuHash  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:195
//   0x00F98BE0  Asura_GUIMenu_Menu_Page::SetMenuPageFlags  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:199
//   0x00F986E0  Asura_GUIMenu_Menu_Page::GetState  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:214
//   0x00F9A810  Asura_GUIMenu_Menu_Page::EnableBackTransitionMode  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:244
//   0x00F9C6F0  Asura_GUIMenu_Menu_Page::IsBackTransitionModeEnabled  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:245
//   0x00F9C940  Asura_GUIMenu_Menu_Page::IsCloseImediateModeEnabled  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:248
//   0x00F9A960  Asura_GUIMenu_Menu_Page::ComparePriorities  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:254
//   0x00F98720  Asura_GUIMenu_Menu_Page::IsLayerType  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:274
//   0x00F98C30  Asura_GUIMenu_Menu_Page::GetInitialWidgetListConst  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:306
//   0x00F98760  Asura_GUIMenu_Menu_Page::SetState  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:325
//   0x00F97B50  Asura_GUIMenu_Menu_Page::OnDataChange  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:333
//   0x00F97B90  Asura_GUIMenu_Menu_Page::OnClicked  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:335
//   0x00F97BD0  Asura_GUIMenu_Menu_Page::OnRollIn  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:336
//   0x00F97C10  Asura_GUIMenu_Menu_Page::OnRollOut  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:337
//   0x00F97C50  Asura_GUIMenu_Menu_Page::OnEnable  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_menu_page.h:338
//   0x00F9A280  Asura_GUIMenu_Input::Asura_GUIMenu_Input  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:188
//   0x00F9A340  Asura_GUIMenu_Input::GetDrag  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:191
//   0x00F9A400  Asura_GUIMenu_Input::GetCursorVelocity  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:192
//   0x00F9B100  Asura_GUIMenu_Root::SetParentObject  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:574
//   0x00F9E0B0  Asura_GUIMenu_Root::FindContainerItemByID  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:713
//   0x00F9BC50  Asura_GUIMenu_System::SetLoadingMenu  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:414
//   0x00F9A4B0  Asura_GUIMenu_System::GetUseCursor  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:434
//   0x00F9A4F0  Asura_GUIMenu_System::GetAllowCursorDeselect  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:437
//   0x00F9C130  Asura_GUIMenu_System::GetAutoMenuSizes  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:445
//   0x00F9C170  Asura_GUIMenu_System::GetAutoMenuOffsets  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:447
//   0x00F9C1B0  Asura_GUIMenu_System::GetAutoMenuSizesSet  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:448
//   0x00F9ABC0  Asura_GUIMenu_System::EnableWidescreenBarsThisFrame  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:474
//   0x00F9BC90  Asura_GUIMenu_System::RequestCreationOfRenderTarget  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_system.h:556
//   0x00F987D0  Asura_GUIMenu_Widget_Base::IsSelectable  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_base.h:174
//   0x00F9A530  Asura_GUIMenu_Widget_Button::DoesButtonHaveActionCommands  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_widget_button.h:85
//   0x00F9F320  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F9F400  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F9F390  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F9F470  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F98680  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00F9A210  Asura_Maths::Sign  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:85
//   0x00F97C90  Asura_GUIMenu_Menu_Page::`scalar deleting destructor'  (no line entries)
//   0x00F97E40  Asura_LinkList<unsigned int>::`scalar deleting destructor'  (no line entries)

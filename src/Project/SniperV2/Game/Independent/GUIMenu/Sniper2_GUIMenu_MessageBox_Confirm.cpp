#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Confirm.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
















// match: 0x017BB3F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_Confirm::Sniper2_GUIMenu_MessageBox_Confirm()
    : Asura_GUIMenu_MessageBox(8u, Asura_GUIMenu_MessageBox::PRIORITY_HIGH, 0u, NULL)
{
    Reset();
}
// match: 0x017BB540
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Confirm::OpenConfirmGoingForward(unsigned int uNextMenuHashID, Asura_GUIMenu_MessageBox::FLAGS eFlags)
{
    Reset();
    SetFlags(eFlags);
    m_uNextMenuHashID = uNextMenuHashID;

    Open(false);
}


// match: 0x017BB5C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Confirm::OpenConfirmGoingBack(Asura_GUIMenu_MessageBox::FLAGS eFlags)
{
    Reset();
    m_bGoBack = true;
    SetFlags(eFlags);

    Open(false);
}


// match: 0x017BB640
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Confirm::OpenConfirmExecute(void (__cdecl *pfnExecute)(), void (__cdecl *pfnCancel)(), Asura_GUIMenu_MessageBox::FLAGS eFlags, bool bGoBack)
{
    Reset();
    SetFlags(eFlags);
    m_bGoBack = bGoBack;

    m_pfnExecute = pfnExecute;
    m_pfnCancel = pfnCancel;

    Open(false);
}


// match: 0x017BB6D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_Confirm::OnPopulate()
{
    const wchar_t *wszLocalText = NULL;
    if (Asura_HashedLocalisedText::IsValidString(0x33155F, m_uConfirmationText)) {
        wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, m_uConfirmationText);
    }





    ASURA_ASSERT(wszLocalText, "Couldn't find confirmation text");
    if (wszLocalText == NULL) {

        Asura_CommandConsole::PrintRaw(L"Confirm?");

    } else {

        Asura_CommandConsole::PrintRaw(wszLocalText);
    }

    return true;
}



// match: 0x017BB7F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Confirm::OnUpdate()
{
    if (Sniper2_Settings::IsMultiPlayer() &&
        Sniper2_Game_Core::HasGameStarted() &&
        m_pfnExecute == Sniper2_Core::QuitToFrontEnd &&
        (Sniper2_Game::GetState() == SNIPER2_GAMESTATE_JOINING ||
         Sniper2_Game::GetState() == SNIPER2_GAMESTATE_WAITFORCLIENTS ||
         Sniper2_Game::GetState() == SNIPER2_GAMESTATE_FINISHINGINITIALISATION)) {
        return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
    }
    return Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING;
}


// match: 0x017BB8A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Confirm::OnClickOK()
{
    if (m_uNextMenuHashID != 0u) {
        Asura_GUIMenu_System::CloseAllMenuPages(false);
        if (Asura_GUIMenu_System::OpenMenuPage(m_uNextMenuHashID, true, true)) {
            Asura_GUIMenu_Menu_Page *pxPage = Asura_GUIMenu_System::GetMenuPageByID(m_uNextMenuHashID);
            if (pxPage != NULL) {
                unsigned int uBackgroundMenuHash = Asura_GUIMenu_MessageBox_System::GetLastOpenedMenuHashID();
                pxPage->SetBackMenuHash(uBackgroundMenuHash, 0u);
            }
        }
    }
    if (m_pfnExecute != NULL) {
        m_pfnExecute();
    }
    if (m_bGoBack) {
        unsigned int uBackgroundMenuHash = Asura_GUIMenu_MessageBox_System::GetLastOpenedMenuHashID();
        Asura_GUIMenu_Menu_Page *pxPageToBackFrom = Asura_GUIMenu_System::GetMenuPageByID(uBackgroundMenuHash);
        if (pxPageToBackFrom != NULL) {
            pxPageToBackFrom->BackOut();
        }
    }
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}









// match: 0x017BB9C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Confirm::OnClickCancel()
{
    if (m_pfnCancel != NULL) {
        m_pfnCancel();
    }
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}

// match: 0x017BBA30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Confirm::OnOpen()
{
}
// match: 0x017BBA70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_Confirm::ShouldOpen()
{
    return false;
}
// match: 0x017BBAB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_Confirm::Reset()
{
    m_uConfirmationText = 0x997D5E2B;
    m_uNextMenuHashID = 0u;
    m_pfnExecute = NULL;
    m_pfnCancel = NULL;
    m_bGoBack = false;
}

// data: 0x01E6A9F8
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_Confirm Sniper2_GUIMenu_MessageBox_Confirm::s_xConfirmPromptMsgBox;

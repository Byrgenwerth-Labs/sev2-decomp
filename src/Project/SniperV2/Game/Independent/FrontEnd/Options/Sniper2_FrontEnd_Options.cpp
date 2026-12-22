#include "FrontEnd/Options/Sniper2_FrontEnd_Options.h"
#include "FrontEnd/Sniper2_FrontEnd_3DMenuHandler.h"
#include "Interface/Asura_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Debugging/Asura_Version.h"
#include "Camera/Asura_Camera.h"
#include "FrontEnd/Sniper2_FrontEnd_HashIDs.h"

















// match: 0x0166CB70
void Sniper2_FrontEnd_Options::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Options.OnInit", Sniper2_FrontEnd_Options::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.OnUpdate", Sniper2_FrontEnd_Options::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.OnDeInit", Sniper2_FrontEnd_Options::Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.OnBack", Sniper2_FrontEnd_Options::Cmd_OnBack);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.GetVersionString", Sniper2_FrontEnd_Options::Cmd_GetVersionString);
}

// match: 0x0166CC20
void Sniper2_FrontEnd_Options::AddVariables()
{
}

// match: 0x0166CC50
bool Sniper2_FrontEnd_Options::Cmd_OnInit(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (!bHelp) {
        Asura_GUIMenu_Menu_Page *pxPageOptions = Asura_GUIMenu_System::GetMenuPageByID(0x4DD0F5BD);
        Asura_GUIMenu_Menu_Page *pxPageOptionsGame = Asura_GUIMenu_System::GetMenuPageByID(0xE49B21D2);
        Asura_GUIMenu_Menu_Page *pxPageOptionsDisplay = Asura_GUIMenu_System::GetMenuPageByID(0x247865E3);
        Asura_GUIMenu_Menu_Page *pxPageOptionsAudio = Asura_GUIMenu_System::GetMenuPageByID(0x1849F878);
        Asura_GUIMenu_Menu_Page *pxPageOptionsControls = Asura_GUIMenu_System::GetMenuPageByID(0x205E7FF3);
        Asura_GUIMenu_Menu_Page *pxPageOptionsCredits = Asura_GUIMenu_System::GetMenuPageByID(0xBAF04EBE);
        Asura_GUIMenu_Menu_Page *pxPageOptionsControlLayout = Asura_GUIMenu_System::GetMenuPageByID(0x6DD7002C);
        Asura_GUIMenu_Menu_Page *pxPageOptionsKbdMs = Asura_GUIMenu_System::GetMenuPageByID(0xECC964C4);
        Asura_GUIMenu_Menu_Page *pxPageOptionsKeyAssign = Asura_GUIMenu_System::GetMenuPageByID(0xF7E45575);
        Asura_GUIMenu_Menu_Page *pxPageOptionsRes = Asura_GUIMenu_System::GetMenuPageByID(0xA0A178AC);
        Asura_GUIMenu_Menu_Page *pxPageLayer = Asura_GUIMenu_System::GetMenuPageByID(0x7FCEB901);
        if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_IN_GAME) {
            if (pxPageOptions != NULL) { pxPageOptions->EnableRenderToTexture(false); }
            if (pxPageLayer != NULL) { pxPageLayer->EnableRenderToTexture(false); }
            if (pxPageOptionsGame != NULL) { pxPageOptionsGame->EnableRenderToTexture(false); }
            if (pxPageOptionsDisplay != NULL) { pxPageOptionsDisplay->EnableRenderToTexture(false); }
            if (pxPageOptionsAudio != NULL) { pxPageOptionsAudio->EnableRenderToTexture(false); }
            if (pxPageOptionsControls != NULL) { pxPageOptionsControls->EnableRenderToTexture(false); }
            if (pxPageOptionsCredits != NULL) { pxPageOptionsCredits->EnableRenderToTexture(false); }
            if (pxPageOptionsControlLayout != NULL) { pxPageOptionsControlLayout->EnableRenderToTexture(false); }
            if (pxPageOptionsKbdMs != NULL) { pxPageOptionsKbdMs->EnableRenderToTexture(false); }
            if (pxPageOptionsKeyAssign != NULL) { pxPageOptionsKeyAssign->EnableRenderToTexture(false); }
            if (pxPageOptionsRes != NULL) { pxPageOptionsRes->EnableRenderToTexture(false); }
        } else {
            if (pxPageOptions != NULL) { pxPageOptions->EnableRenderToTexture(true); }
            if (pxPageLayer != NULL) { pxPageLayer->EnableRenderToTexture(true); }
            if (pxPageOptionsGame != NULL) { pxPageOptionsGame->EnableRenderToTexture(true); }
            if (pxPageOptionsDisplay != NULL) { pxPageOptionsDisplay->EnableRenderToTexture(true); }
            if (pxPageOptionsAudio != NULL) { pxPageOptionsAudio->EnableRenderToTexture(true); }
            if (pxPageOptionsControls != NULL) { pxPageOptionsControls->EnableRenderToTexture(true); }
            if (pxPageOptionsCredits != NULL) { pxPageOptionsCredits->EnableRenderToTexture(true); }
            if (pxPageOptionsControlLayout != NULL) { pxPageOptionsControlLayout->EnableRenderToTexture(true); }
            if (pxPageOptionsKbdMs != NULL) { pxPageOptionsKbdMs->EnableRenderToTexture(true); }
            if (pxPageOptionsKeyAssign != NULL) { pxPageOptionsKeyAssign->EnableRenderToTexture(true); }
            if (pxPageOptionsRes != NULL) { pxPageOptionsRes->EnableRenderToTexture(true); }
        }
        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szArg, bInterrogate, bHelp);
    }
    return true;
}







// match: 0x0166CFC0
bool Sniper2_FrontEnd_Options::Cmd_OnUpdate(bool bHelp)
{
    return true;
}




// match: 0x0166CFF0
bool Sniper2_FrontEnd_Options::Cmd_OnDeInit(bool bHelp)
{
    return true;
}




// match: 0x0166D020
bool Sniper2_FrontEnd_Options::Cmd_OnBack(const char *szArg, bool bInterrogate, bool bHelp)
{
    if (!bHelp) {
        if (Sniper2_Settings::GetPlayerProfile().HasChanged()) {
            Sniper2_PlayerProfileLoadAndSave::RequestControlConfigSave(bHelp);
        }
        Sniper2_FrontEnd_3DMenuHandler::Cmd_ActivateCutscene(szArg, bInterrogate, bHelp);
    }
    return true;
}





// match: 0x0166D0F0
bool Sniper2_FrontEnd_Options::Cmd_GetVersionString(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate && szASURA_VERSION_STRING != NULL) {
        Asura_CommandConsole::Printf(L"%S", szASURA_VERSION_STRING);
        return true;
    }
    return false;
}

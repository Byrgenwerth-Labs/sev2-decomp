#include "FrontEnd/Options/Sniper2_FrontEnd_Options_ControlLayout.h"
#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Controls.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Interface/Asura_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "Core/Asura_Timers.h"















// data: 0x01E66A03
bool Sniper2_FrontEnd_Options_ControlLayout::s_bFirstUpdate = false;
// match: 0x0166D910
void Sniper2_FrontEnd_Options_ControlLayout::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.Options.ControlLayout.OnInit", Sniper2_FrontEnd_Options_ControlLayout::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.ControlLayout.OnUpdate", Sniper2_FrontEnd_Options_ControlLayout::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.ControlLayout.OnDeInit", Sniper2_FrontEnd_Options_ControlLayout::Cmd_OnDeInit);
    Asura_CommandConsole::AddCmd(L"Frontend.Options.ControlLayout.ListLayout", Sniper2_FrontEnd_Options_ControlLayout::Cmd_ListLayout);
}
// match: 0x0166D9B0
void Sniper2_FrontEnd_Options_ControlLayout::AddVariables()
{
}
// match: 0x0166D9E0
bool Sniper2_FrontEnd_Options_ControlLayout::Cmd_OnInit(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        Sniper2_FrontEnd_Options_ControlLayout::s_bFirstUpdate = true;
        Asura_CommandConsole::PrintRaw(L"ControlLayout menu init");
    }

    return true;
}


// match: 0x0166DA50
bool Sniper2_FrontEnd_Options_ControlLayout::Cmd_OnUpdate(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        if (Asura_GUIMenu_System::GetFocusedMenu()) {
            Asura_GUIMenu_Root *pxRoot = Asura_GUIMenu_System::GetFocusedMenu()->FindContainerItemByLocalNameHash(0xE85E733C, true);
            if (pxRoot != NULL) {
                if (pxRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX) {
                    Asura_GUIMenu_Widget_ListBox *pxListBox = static_cast<Asura_GUIMenu_Widget_ListBox *>(pxRoot);
                    if (pxListBox != NULL) {
                        pxListBox->Update(Asura_Timers::GetGameTimeSlice());
                        if (Sniper2_FrontEnd_Options_ControlLayout::s_bFirstUpdate) {
                            pxListBox->SetSelectedIndex(Sniper2_FrontEnd_Options_Controls::s_xControlsSettings.GetControllerLayout());
                            Sniper2_FrontEnd_Options_ControlLayout::s_bFirstUpdate = false;
                        } else {
                            Sniper2_FrontEnd_Options_Controls::s_xControlsSettings.SetControlLayout(static_cast<Sniper2_ControlsSettings::CONTROL_LAYOUT>(pxListBox->GetSelectedIndex()));
                        }
                    }
                }
            }
        }
        Asura_CommandConsole::PrintRaw(L"ControlLayout menu update");
    }

    return true;
}






// match: 0x0166DC10
bool Sniper2_FrontEnd_Options_ControlLayout::Cmd_OnDeInit(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (bHelp) branch required by target's 2-byte jmp
    if (bHelp) {
    } else {
        const Sniper2_ControlsSettings &xControlsSettings = Sniper2_Settings::GetPlayerProfile().GetControlsSettings();
        if (xControlsSettings != Sniper2_FrontEnd_Options_Controls::s_xControlsSettings) {
            Sniper2_Settings::GetPlayerProfile().SetControlsSettings(Sniper2_FrontEnd_Options_Controls::s_xControlsSettings);
        }
        Asura_CommandConsole::PrintRaw(L"ControlLayout menu shutdown");
    }

    return true;
}



// match: 0x0166DCB0
bool Sniper2_FrontEnd_Options_ControlLayout::Cmd_ListLayout(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        return true;
    }

    if (uElementIndex == 0u) {
        Asura_CommandConsole::Printf(L"A");
    } else if (uElementIndex == 1u) {
        Asura_CommandConsole::Printf(L"B");
    } else if (uElementIndex == 2u) {
        Asura_CommandConsole::Printf(L"C");
    } else {
        return false;
    }

    return true;
}

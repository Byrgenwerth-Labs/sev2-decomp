#include "FrontEnd/InGame/Sniper2_FrontEnd_InGame_GameOver.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01E66C54
unsigned int Sniper2_FrontEnd_InGame_GameOver::s_uGameOverSubtitleTextHashID = 0;
















// match: 0x016714D0
// Sniper2_FrontEnd_InGame_GameOver::AddCommands
void Sniper2_FrontEnd_InGame_GameOver::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.GameOver.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.GameOver.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.InGame.GameOver.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.GameOver.PopulateTitleText", Cmd_PopulateTitleText);
    Asura_CommandConsole::AddCmd(L"FrontEnd.InGame.GameOver.PopulateSubtitleText", Cmd_PopulateSubtitleText);
}

// match: 0x01671580
// Sniper2_FrontEnd_InGame_GameOver::AddVariables
void Sniper2_FrontEnd_InGame_GameOver::AddVariables()
{
}

// match: 0x016715B0
// Sniper2_FrontEnd_InGame_GameOver::Cmd_OnInit
bool Sniper2_FrontEnd_InGame_GameOver::Cmd_OnInit(bool bHelp)
{
    return true;
}

// match: 0x016715E0
// Sniper2_FrontEnd_InGame_GameOver::Cmd_OnUpdate
bool Sniper2_FrontEnd_InGame_GameOver::Cmd_OnUpdate(bool bHelp)
{
    // RULE-EXCEPTION: R17, empty if (!bHelp) branch required for target's jne/jmp sequence.
    if (!bHelp) {
    }
    else {
        Asura_CommandConsole::PrintRaw(L"Controls menu update");
    }

    return true;
}

// match: 0x01671640
// Sniper2_FrontEnd_InGame_GameOver::Cmd_OnDeInit
bool Sniper2_FrontEnd_InGame_GameOver::Cmd_OnDeInit(bool bHelp)
{
    return true;
}

// match: 0x01671670
// Sniper2_FrontEnd_InGame_GameOver::Cmd_PopulateTitleText
bool Sniper2_FrontEnd_InGame_GameOver::Cmd_PopulateTitleText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    return false;
}

// match: 0x016716A0
// Sniper2_FrontEnd_InGame_GameOver::Cmd_PopulateSubtitleText
bool Sniper2_FrontEnd_InGame_GameOver::Cmd_PopulateSubtitleText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }

    if (s_uGameOverSubtitleTextHashID != 0) {
        const wchar_t *wszSubtitle = Asura_HashedLocalisedText::GetString(0x33155F, s_uGameOverSubtitleTextHashID);
        Asura_CommandConsole::PrintRaw(wszSubtitle);
        return true;
    }

    return false;
}

#pragma once













class Sniper2_FrontEnd_InGame_GameOver {
public:
    static void AddCommands();
    static void AddVariables();

    // match: 0x01658D00
    // Sniper2_FrontEnd_InGame_GameOver::SetGameOverSubtitleTextHashID
    static void SetGameOverSubtitleTextHashID(unsigned int uHash)
    {
        s_uGameOverSubtitleTextHashID = uHash;
    }

private:
    static bool Cmd_OnInit(bool bHelp);
    static bool Cmd_OnUpdate(bool bHelp);
    static bool Cmd_OnDeInit(bool bHelp);
    static bool Cmd_PopulateTitleText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateSubtitleText(unsigned int uIndex, bool bInterrogate, bool bHelp);

    static unsigned int s_uGameOverSubtitleTextHashID;
};

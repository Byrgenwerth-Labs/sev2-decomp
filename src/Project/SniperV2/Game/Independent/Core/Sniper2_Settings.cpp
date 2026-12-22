#include "Core/Sniper2_Settings.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Sniper2_Core.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "DLC/Sniper2_Asset_MetaData.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Camera/Asura_Camera.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
// data: 0x01A33FD4
float Sniper2_Settings::s_fPhysicsObjectOutOfWorldKillCoordMP_X = 512.0f;
// data: 0x01A33FD8
float Sniper2_Settings::s_fPhysicsObjectOutOfWorldKillCoordMP_Y = 25.0f;
// data: 0x01A33FDC
float Sniper2_Settings::s_fPhysicsObjectOutOfWorldKillCoordMP_Z = 512.0f;
// data: 0x01E63878
char Sniper2_Settings::s_acAddressToConnectTo[32] = "";
// data: 0x01E63898
char Sniper2_Settings::s_acGametypeName[32] = "";
// data: 0x01E638B8
char Sniper2_Settings::s_acLevelName[96] = "";
// data: 0x01E63918
char Sniper2_Settings::s_acLevelMapName[96] = "";
// data: 0x01E63978
char Sniper2_Settings::s_acLevelBrieingImageName[96] = "";
// data: 0x01E639D8
char Sniper2_Settings::s_acLevelMapFileName[96] = "";
// data: 0x01E63A38
unsigned int Sniper2_Settings::s_xLevelBriefingImageHashID = 0;
// data: 0x01E63A3C
unsigned int Sniper2_Settings::s_xBaseLevelMapHashID = 0;
// data: 0x01E63A40
unsigned int Sniper2_Settings::s_xBaseMissionHashID = 0;
// data: 0x01E63A44
unsigned int Sniper2_Settings::s_xBaseEnvironmentHashID = 0;
// data: 0x01A33FE0
bool Sniper2_Settings::s_bIsServer = true;
// data: 0x01E63A48
bool Sniper2_Settings::s_bExternalNetwork = false;
// data: 0x01E63A49
bool Sniper2_Settings::s_bIsUsingGameFrontEnd = false;
// data: 0x01A33FE1
bool Sniper2_Settings::s_bIsSinglePlayer = true;
// data: 0x01A33FE2
bool Sniper2_Settings::s_bCompetitiveCoop = true;
// data: 0x01E63A4A
bool Sniper2_Settings::s_bAdversarialMP = false;
// data: 0x01E63A4B
bool Sniper2_Settings::s_bShowMoveTestsVolumes = false;
// data: 0x01A33FE3
bool Sniper2_Settings::s_bBulletCamera = true;
// data: 0x01A33FE4
unsigned int Sniper2_Settings::s_uNumberOfLocalPlayers = 1;
// data: 0x01A33FE8
unsigned int Sniper2_Settings::s_uMaxNetPlayers = 2;
// data: 0x01E63A4C
unsigned int Sniper2_Settings::s_uGameType = 0;
// data: 0x01A33FEC
unsigned int Sniper2_Settings::s_auGameTypeMinimumPlayers[4] = { 2, 2, 2, 2 };
// data: 0x01A33FFC
unsigned int Sniper2_Settings::s_auGameTypeMaxScoreLimit[4] = { 1000000, 0, 0, 0 };
// data: 0x01E63A50
int Sniper2_Settings::s_iRequestedMultiplayerTeam = 0;
// data: 0x01E63A54
bool Sniper2_Settings::s_bSpectatorCamera = false;
// data: 0x01E63A55
bool Sniper2_Settings::s_bKillCamera = false;
// data: 0x01E63A56
bool Sniper2_Settings::s_bHeartRate = false;
// data: 0x01E63A57
bool Sniper2_Settings::s_bGameEnding = false;
// data: 0x01E63A58
bool Sniper2_Settings::s_bChallengeMode = false;
// data: 0x01A3400C
bool Sniper2_Settings::s_bUseBulletDrop = true;
// data: 0x01A3400D
bool Sniper2_Settings::s_bUseWind = true;
// data: 0x01A3400E
bool Sniper2_Settings::s_bGlintEnabled = true;
// data: 0x01E63A59
bool Sniper2_Settings::s_bFriendlyFire = false;
// data: 0x01E63A5C
unsigned int Sniper2_Settings::s_uWindStrength = 0;
// data: 0x01A3400F
unsigned char Sniper2_Settings::s_ucNumOfTeams = 1;
// data: 0x01E63A60
unsigned int Sniper2_Settings::s_uDiffBPHash = 0;
// data: 0x01E63A64
const Asura_Blueprint *Sniper2_Settings::s_pxDiffBPWeapon = NULL;
// data: 0x01E63A68
const Asura_Blueprint *Sniper2_Settings::s_pxDiffBPTactical = NULL;
// data: 0x01E63A6C
const Asura_Blueprint *Sniper2_Settings::s_pxDiffBPAI = NULL;
// data: 0x01E63A78
Sniper2_PlayerProfile Sniper2_Settings::s_xPlayerProfile;
// match: 0x01506570
void Sniper2_Settings::SetLevelMapFileName(const char *szLevelName)
{
    Asura_String xLevelName(szLevelName);
    Asura_String xLevelPath;
    xLevelName.SplitFilename(&xLevelPath, &xLevelName, NULL);
    Asura_PrintfToBfr(s_acLevelMapFileName, "%s\\%s%s", sizeof(s_acLevelMapFileName), true, xLevelPath.GetString(), xLevelName.GetString(), ".map");
}

// match: 0x01506690
void Sniper2_Settings::SetLevelBriefingImageName(const char *szLevelName)
{
    Asura_String xLevelNameNoPathOrExtension(szLevelName);
    xLevelNameNoPathOrExtension.SplitFilename(NULL, &xLevelNameNoPathOrExtension, NULL);
    Asura_PrintfToBfr(s_acLevelBrieingImageName, "%s%s%s", sizeof(s_acLevelBrieingImageName), true, "\\hud\\briefing_screens\\", xLevelNameNoPathOrExtension.GetString(), "_brief.tga");
    s_xLevelBriefingImageHashID = GetBaseLevelBriefingIMageHashFromFullFilename(s_acLevelBrieingImageName);
}




// match: 0x015067A0
void Sniper2_Settings::SetLevelMapName(const char *szLevelName)
{
    Asura_String xLevelNameNoPathOrExtension(szLevelName);
    xLevelNameNoPathOrExtension.SplitFilename(NULL, &xLevelNameNoPathOrExtension, NULL);
    Asura_PrintfToBfr(s_acLevelMapName, "%s%s%s", sizeof(s_acLevelMapName), true, "\\hud\\LevelMaps\\", xLevelNameNoPathOrExtension.GetString(), ".tga");
    s_xBaseLevelMapHashID = GetBaseLevelMapHashFromFullMapFilename(s_acLevelMapName);
    SetLevelMapFileName(szLevelName);
}





// match: 0x015068C0
void Sniper2_Settings::SetLevelName(const char *szLevelName)
{
    Asura_PrintfToBfr(s_acLevelName, "%s", sizeof(s_acLevelName), true, szLevelName);
    s_xBaseEnvironmentHashID = GetBaseEnvironmentHashFromMissionFilename(szLevelName);
    s_xBaseMissionHashID = GetBaseMissionHashFromMissionFilename(szLevelName);

    GameType eGameType = GetGameType();
    SetIsCompetitiveCoop(true);
    SetIsAdversarialMP(false);

    const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level>::GetEntryByBPHash(s_xBaseMissionHashID);
    if (pxMapHeader != NULL) {
        eGameType = static_cast<GameType>(pxMapHeader->GetGameModes());
        SetGameType(eGameType);
    }
    if (eGameType == SNIPER2_GAMETYPE_OVERWATCH) {
        SetIsCompetitiveCoop(false);
    }

    SetLevelMapName(szLevelName);
    SetLevelBriefingImageName(szLevelName);
}














// match: 0x01506AA0
void Sniper2_Settings::SetGametypeName(const char *szGametypeName)
{
    Asura_PrintfToBfr(s_acGametypeName, "%s", sizeof(s_acGametypeName), true, szGametypeName);
}

// match: 0x01506B00
void Sniper2_Settings::SetAddressToConnectTo(const char *szAddress)
{
    Asura_PrintfToBfr(s_acAddressToConnectTo, "%s", sizeof(s_acAddressToConnectTo), true, szAddress);
}
// match: 0x01506B60
void Sniper2_Settings::SetAddressToConnectTo(const Asura_NetAddress &xAddress, unsigned int uPort)
{
    const char *szString = Asura_NetTransport_System::GetStringFromAddress(xAddress, static_cast<unsigned short>(uPort));
    Asura_PrintfToBfr(s_acAddressToConnectTo, "%s", sizeof(s_acAddressToConnectTo), true, szString);
}


// match: 0x01506C00
void Sniper2_NetworkSession::Set()
{
    m_uSize = sizeof(*this);
    Asura_PrintfToBfr(m_acLevelName, "%s", sizeof(m_acLevelName), true, Sniper2_Settings::GetLevelName());
    Asura_PrintfToBfr(m_acGametypeName, "%s", sizeof(m_acGametypeName), true, Sniper2_Settings::GetGametypeName());
    m_uDifficulty = Sniper2_Settings::GetDifficultyBPHash();
}

// match: 0x01506D30
void Sniper2_NetworkSession::CopyToSettings() const
{
    ASURA_ASSERT(m_uSize == sizeof(*this), "invalid network session");
    Sniper2_Settings::SetLevelName(m_acLevelName);
    Sniper2_Settings::SetGametypeName(m_acGametypeName);
    Sniper2_Settings::SetDifficultyBP(m_uDifficulty);
}
// match: 0x01506E20
bool Sniper2_NetworkSession::IsValid() const
{
    return m_uSize == sizeof(*this);
}
// match: 0x01506E70
const char *Sniper2_NetworkSession::GetLevelName() const
{
    if (IsValid()) {
        return m_acLevelName;
    }
    return "invalid";
}

// match: 0x01506EE0
const char *Sniper2_NetworkSession::GetGametypeName() const
{
    if (IsValid()) {
        return m_acGametypeName;
    }
    return "invalid";
}

// match: 0x01506F50
unsigned int Sniper2_NetworkSession::GetDifficulty() const
{
    if (IsValid()) {
        return m_uDifficulty;
    }
    return 0;
}



// match: 0x01506FC0
void Sniper2_Settings::UpdatePlayerProfileAtMatchEnd(const Sniper2_PlayerInfo_Stats &xMatchEndStats, float fMatchTime)
{
}



// match: 0x01506FF0
bool Sniper2_Settings::ConsoleCmd_ChangeInvertedLook(const bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Sniper2_ControlsSettings xSettings = GetPlayerProfile().GetControlsSettings();
    xSettings.ToggleLookInverted();
    GetPlayerProfile().SetControlsSettings(xSettings);
    return true;
}



// match: 0x01507160
bool Sniper2_Settings::ConsoleCmd_SetChallengeMode(unsigned int uChallengeMode, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Set if in challenge mode");
        return true;
    } else {
        SetIsChallengeMode(uChallengeMode > 0);
    }
    return true;
}




// match: 0x01507230
bool Sniper2_Settings::IsTeamGameType(unsigned char ucGameType)
{
    GameType eGameType = GetGameType();
    if (ucGameType < SNIPER2_NUM_GAMETYPES) {
        eGameType = static_cast<GameType>(ucGameType);
    } else if (ucGameType > SNIPER2_NUM_GAMETYPES) {




        ASURA_ASSERT(false, "Invalid game type argument in Sniper2_Settings::IsTeamGameType");
        return false;
    }
    bool bTeamGame = false;
    switch (eGameType) {
    case SNIPER2_GAMETYPE_COOP:
        break;
    }
    return bTeamGame;
}







// match: 0x01507320
bool Sniper2_Settings::ConsoleCmd_IsTeamGame(const bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Return true is playing a team game mode.");
        return true;
    } else {
        Asura_CommandConsole::PrintRaw(IsTeamGameType(SNIPER2_NUM_GAMETYPES) ? L"1" : L"0");
    }
    return true;
}




// match: 0x015073D0
bool Sniper2_Settings::ConsoleCmd_IsCampaign(const bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Returns true is playing a campaign.");
        return true;
    } else {
        Asura_CommandConsole::PrintRaw((s_uGameType == SNIPER2_GAMETYPE_SOLO || s_uGameType == SNIPER2_GAMETYPE_COOP) ? L"1" : L"0");
    }
    return true;
}




// match: 0x01507480
bool Sniper2_Settings::ConsoleCmd_GetNumOfTeams(const bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Return number of teams.");
        return true;
    } else {
        Asura_CommandConsole::Printf(L"%d", s_ucNumOfTeams);
    }
    return true;
}




// match: 0x01507500
bool Sniper2_Settings::ConsoleCmd_DisplayLevelName(const bool bHelp)
{
    if (!bHelp) {
        unsigned int xBaseLevelHash = 0;
        if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END) {
            xBaseLevelHash = IsSinglePlayer() ? GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission() : GetPlayerProfile().GetGeneralGameSettings().GetCoopCampaignCurrentMission();
        } else {
            xBaseLevelHash = s_xBaseMissionHashID;
        }
        if (xBaseLevelHash == 0) {
            xBaseLevelHash = IsSinglePlayer() ? Sniper2_Asset_MetaData_Level::GetCampaignMissionByIndex(0, false) : Sniper2_Asset_MetaData_Level::GetCampaignMissionByIndex(0, true);
        }
        const Asura_Blueprint *pxLevel = Asura_Blueprint_System::GetBlueprintByHashID(0x85253153, xBaseLevelHash);
        if (pxLevel != NULL) {
            Asura_String xStringTable = pxLevel->GetParameterAsString(0xA7193E5D, NULL);
            unsigned int uStringTable = xStringTable.GetHash();
            unsigned int uVisibleName = pxLevel->GetParameterAsHash(0x7D3E1FD, 0);
            if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName)) {
                Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName));
            }
        }
    }
    return true;
}















// match: 0x01507700
void Sniper2_Settings::SetWindStrength(unsigned int uWindStrength)
{
    if (uWindStrength < SNIPER_NUM_WINDSTRENGTHS) {
        s_uWindStrength = uWindStrength;
    }
}

// match: 0x01507740
void Sniper2_Settings::SetNumOfTeams(unsigned char ucNumOfTeams)
{
    if (ucNumOfTeams > 0 && ucNumOfTeams <= 2) {
        s_ucNumOfTeams = ucNumOfTeams;
    }
}

// match: 0x01507790
void Sniper2_Settings::SetDifficultyBP(unsigned int uBPHash)
{
    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x6D0BF7BB, uBPHash);
    if (pxBP != NULL) {
        SetDifficultyBPWeapon(pxBP->GetParameterAsHash(0x7699AF20, 0));
        SetDifficultyBPTactical(pxBP->GetParameterAsHash(0x2F4D2B67, 0));
        SetDifficultyBPAI(pxBP->GetParameterAsHash(0xE3B31B2C, 0));
    }
    s_uDiffBPHash = uBPHash;
}







// match: 0x01507860
void Sniper2_Settings::SetDifficultyBPWeapon(unsigned int uBPHash)
{
    s_uDiffBPHash = 0;
    s_pxDiffBPWeapon = Asura_Blueprint_System::GetBlueprintByHashID(0x7699AF20, uBPHash);
    ASURA_ASSERTF(s_pxDiffBPWeapon, "Weapon difficulty blueprint 0x%08x not found", uBPHash);
    if (s_pxDiffBPWeapon != NULL) {
        s_bUseWind = s_pxDiffBPWeapon->GetParameterAsBool(0x8837EEB1, true);
    }
}



// match: 0x01507970
void Sniper2_Settings::SetDifficultyBPTactical(unsigned int uBPHash)
{
    s_uDiffBPHash = 0;
    s_pxDiffBPTactical = Asura_Blueprint_System::GetBlueprintByHashID(0x2F4D2B67, uBPHash);
    ASURA_ASSERTF(s_pxDiffBPTactical, "tactical difficulty blueprint 0x%08x not found", uBPHash);
}
// match: 0x01507A60
void Sniper2_Settings::SetDifficultyBPAI(unsigned int uBPHash)
{
    s_uDiffBPHash = 0;
    s_pxDiffBPAI = Asura_Blueprint_System::GetBlueprintByHashID(0xE3B31B2C, uBPHash);
    ASURA_ASSERTF(s_pxDiffBPAI, "AI difficulty blueprint 0x%08x not found", uBPHash);
}
// match: 0x01507B50
float Sniper2_Settings::GetDifficultyGlintDelay()
{
    if (s_pxDiffBPTactical != NULL) {
        return s_pxDiffBPTactical->GetParameterAsFloat(0x1C4938AB, 0.0f);
    }
    return 0.0f;
}


// match: 0x01507BC0
void Sniper2_Settings::AddConsoleCommands()
{
    GetPlayerProfile().AddConsoleCommands();
    GetPlayerProfile().AddConsoleVars();
    Asura_CommandConsole::AddCmd(L"Player.ChangeInvertedLook", ConsoleCmd_ChangeInvertedLook);
    Asura_CommandConsole::AddCmd(L"Sniper2.Settings.SetChallengeMode", ConsoleCmd_SetChallengeMode);
    Asura_CommandConsole::AddCmd(L"Sniper2.Settings.IsTeamGame", ConsoleCmd_IsTeamGame);
    Asura_CommandConsole::AddCmd(L"Sniper2.Settings.NumOfTeams", ConsoleCmd_GetNumOfTeams);
    Asura_CommandConsole::AddCmd(L"Sniper2.Settings.DisplayLevelName", ConsoleCmd_DisplayLevelName);
    Asura_CommandConsole::AddCmd(L"Sniper2.Settings.IsCampaign", ConsoleCmd_IsCampaign);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.GameType", &s_uGameType, 0u, 3u);
    Asura_CommandConsole::AddVar(L"Player.ShowContextMovesTestVolumes", &s_bShowMoveTestsVolumes);
    Asura_CommandConsole::AddVar(L"Player.UseSpectatorCamera", &s_bSpectatorCamera);
    Asura_CommandConsole::AddVar(L"Player.UseKillCamera", &s_bKillCamera);
    Asura_CommandConsole::AddVar(L"Player.ShowHeartRate", &s_bHeartRate);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.IsGameEnding", &s_bGameEnding).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.IsChallengeMode", &s_bChallengeMode).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.ScopeGlint.Enabled", &s_bGlintEnabled);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.UseBulletDrop", &s_bUseBulletDrop);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.UseWind", &s_bUseWind);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.FriendlyFireOn", &s_bFriendlyFire);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.WindSpeedStrength", &s_uWindStrength, 0u, 3u);
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.IsServer", &s_bIsServer).MakeReadOnly();
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.IsSinglePlayer", &s_bIsSinglePlayer).MakeReadOnly();
    static bool bIsSubmissionBuild = false;
    Asura_CommandConsole::AddVar(L"Sniper2.Settings.IsSubmissionBuild", &bIsSubmissionBuild).MakeReadOnly();
}














// match: 0x01507E30
void Sniper2_Settings::LoadPlayerProfile(const Sniper2_PlayerProfile &xPlayerProfile)
{
    s_xPlayerProfile = xPlayerProfile;
}

// match: 0x015080A0
unsigned int Sniper2_Settings::GetBaseLevelBriefingIMageHashFromFullFilename(const char *szBriefingImage)
{
    Asura_String xBriefingImageNoExt(szBriefingImage);
    xBriefingImageNoExt.StripExtension();
    return Asura_GetHashID(xBriefingImageNoExt.GetString());
}


// match: 0x01508170
unsigned int Sniper2_Settings::GetBaseLevelMapHashFromFullMapFilename(const char *szMap)
{
    Asura_String xMissionNoExt(szMap);
    xMissionNoExt.StripExtension();
    return Asura_GetHashID(xMissionNoExt.GetString());
}


// match: 0x01508240
unsigned int Sniper2_Settings::GetBaseMissionHashFromMissionFilename(const char *szMission)
{
    Asura_String xMission(szMission);
    Asura_String xMissionNoPathOrExt;
    xMission.SplitFilename(NULL, &xMissionNoPathOrExt, NULL);
    return Asura_GetHashID(xMissionNoPathOrExt.GetString());
}



// match: 0x01508350
unsigned int Sniper2_Settings::GetBaseEnvironmentHashFromMissionFilename(const char *szMission)
{
    Asura_String xMission(szMission);
    Asura_String xMissionNoPathOrExt;
    xMission.SplitFilename(NULL, &xMissionNoPathOrExt, NULL);
    int iPos = 0;
    if (xMissionNoPathOrExt.Contains("_", &iPos)) {
        const char *xMap = xMissionNoPathOrExt.GetString() + iPos + 1;
        return Asura_GetHashID(xMap);
    }
    return 0;
}

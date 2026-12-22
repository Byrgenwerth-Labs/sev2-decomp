#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Sniper2_Enums.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Network_Session.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_NetSocket.h"
class Asura_Blueprint;
class Asura_ControlMapping;
struct Asura_NetAddress;
class Sniper2_PlayerInfo_Stats;
class Sniper2_PlayerProfile;
// guess: GameType: read by 154 modules; narrowest common header (154 readers)
// pdbx: 0x23518, 4 bytes
enum GameType {
    SNIPER2_GAMETYPE_COOP = 0,
    SNIPER2_GAMETYPE_KILL_TALLY = 1,
    SNIPER2_GAMETYPE_BOMBINGRUN = 2,
    SNIPER2_GAMETYPE_OVERWATCH = 3,
    SNIPER2_NUM_GAMETYPES = 4,
    SNIPER2_GAMETYPE_SOLO = 4,
};
// guess: PlayerSlot: read by 93 modules; narrowest common header (154 readers)
// pdbx: 0xBAB9, 4 bytes
enum PlayerSlot {
    SNIPER2_PLAYER_SNIPER = 0,
    SNIPER2_PLAYER_SPOTTER = 1,
    SNIPER2_NUM_PLAYERSLOTS = 2,
};
// pdbx: 0x24741, 1 bytes
class Sniper2_Settings {
public:
    enum Team {
        SNIPER2_TEAM_ONE = 0,
        SNIPER2_TEAM_TWO = 1,
        SNIPER2_TEAM_THREE = 2,
        SNIPER2_TEAM_FOUR = 3,
        SNIPER2_NUM_TEAMS = 4,
    };
    enum WindStrength {
        SNIPER2_WINDSTRENGTH_ZERO = 0,
        SNIPER2_WINDSTRENGTH_LIGHT = 1,
        SNIPER2_WINDSTRENGTH_MEDIUM = 2,
        SNIPER2_WINDSTRENGTH_STRONG = 3,
        SNIPER_NUM_WINDSTRENGTHS = 4,
    };
    static const char *GetLevelMapFileName();
    static void SetLevelMapFileName(const char *szLevelName);
    static const char *GetLevelBriefingImageName();
    static const char *GetLevelMapName();
    static void SetLevelBriefingImageName(const char *szLevelName);
    static void SetLevelMapName(const char *szLevelName);
    static void SetLevelName(const char *szLevelName);
 // match: 0x014EF3E0
    static const char *GetLevelName() { return s_acLevelName; }
    static void SetGametypeName(const char *szGametypeName);
 // match: 0x01506CB0
    static const char *GetGametypeName() { return s_acGametypeName; }
 // match: 0x014E7600
    static char *GetAddressToConnectTo() { return s_acAddressToConnectTo; }
    static unsigned int GetLevelBriefingImageHashID() { return s_xLevelBriefingImageHashID; } // match: 0x0165B770
    static unsigned int GetBaseLevelMapHashID() { return s_xBaseLevelMapHashID; } // match: 0x017196A0
    static unsigned int GetBaseMissionHashID() { return s_xBaseMissionHashID; } // match: 0x014EF420
    static unsigned int GetBaseEnvironmentHashID();
    static void SetAddressToConnectTo(const char *szAddress);
    static void SetAddressToConnectTo(const Asura_NetAddress &xAddress, unsigned int uPort);
    static void SetIsServer(bool bIsServer) { s_bIsServer = bIsServer; } // match: 0x014E7390
    static void SetExternalNetworkActive(bool bExternalNetwork) { s_bExternalNetwork = bExternalNetwork; } // match: 0x014E8C40
 // match: 0x017DA2E0
    static void SetNumberOfLocalPlayers(unsigned int uNum) { s_uNumberOfLocalPlayers = uNum; }
    static void SetMaxNetPlayers(unsigned int uNum) { s_uMaxNetPlayers = uNum; } // match: 0x016660D0
 // match: 0x015069E0
    static void SetGameType(GameType eGameType) { s_uGameType = eGameType; }
 // match: 0x014FFAE0
    static GameType GetGameType() { return static_cast<GameType>(s_uGameType); }
    // match: 0x01663290
    static unsigned int GetGameTypeMinimumPlayers(GameType eGameType) { return (eGameType < 4) ? s_auGameTypeMinimumPlayers[eGameType] : 0; }
    // match: 0x016615B0
    static unsigned int GetGameTypeMaxScoreLimit(GameType eGameType) { return (eGameType < 4) ? s_auGameTypeMaxScoreLimit[eGameType] : 0; }
    static void SetRequestedMultiplayerTeam(Sniper2_Settings::Team eTeam) { s_iRequestedMultiplayerTeam = eTeam; } // match: 0x01666690
    static Sniper2_Settings::Team GetRequestedMultiplayerTeam() { return static_cast<Sniper2_Settings::Team>(s_iRequestedMultiplayerTeam); } // match: 0x01666110
    static bool GetIsServer() { return s_bIsServer; } // match: 0x014E7640
    static bool GetExternalNetworkActive() { return s_bExternalNetwork; } // match: 0x014E7680
    static unsigned int GetNumberOfLocalPlayers() { return s_uNumberOfLocalPlayers; } // match: 0x014E76C0
    static unsigned int GetMaxNetPlayers() { return s_uMaxNetPlayers; } // match: 0x014E7700
 // match: 0x01669550
    static bool IsDedicatedServer() { return s_uNumberOfLocalPlayers == 0u; }
    static bool GetIsUsingGameFrontEnd() { return s_bIsUsingGameFrontEnd; } // match: 0x014E6FC0
 // match: 0x014E8950
    static void SetIsUsingGameFrontEnd(bool bUsing) { s_bIsUsingGameFrontEnd = bUsing; }
    static bool GetIsDevelopment() { return GetIsUsingGameFrontEnd() == 0; } // match: 0x01662D70
 // match: 0x014E6D40
    static bool IsSinglePlayer() { return s_bIsSinglePlayer; }
    static bool IsMultiPlayer() { return s_bIsSinglePlayer == 0; } // match: 0x014EF210
 // match: 0x0152A730
    static bool IsCoop() { return IsMultiPlayer() && !s_bAdversarialMP; }
 // match: 0x0152A7B0
    static bool IsCompetitiveCoop() { return IsCoop() && s_bCompetitiveCoop; }
 // match: 0x0152A830
    static bool IsAsymmetricalCoop() { return IsCoop() && !s_bCompetitiveCoop; }
 // match: 0x014F7140
    static bool IsAdversarialMP() { return IsMultiPlayer() && s_bAdversarialMP; }
 // match: 0x01506A20
    static void SetIsCompetitiveCoop(bool bCompetitiveCoop) { s_bCompetitiveCoop = bCompetitiveCoop; }
 // match: 0x01506A60
    static void SetIsAdversarialMP(bool bAdversarialMP) { s_bAdversarialMP = bAdversarialMP; }
 // match: 0x01651FE0
    static void SetIsSinglePlayer(bool bIsSinglePlayer) { s_bIsSinglePlayer = bIsSinglePlayer; }
    static bool IsTeamGameType(unsigned char ucGameType); static void LoadPlayerProfile(const Sniper2_PlayerProfile &xPlayerProfile);
 // match: 0x014E88B0
    static Sniper2_PlayerProfile &GetPlayerProfile() { return s_xPlayerProfile; }
    static void UpdatePlayerProfileAtMatchEnd(const Sniper2_PlayerInfo_Stats &xMatchEndStats, float fMatchTime);
    static void AddConsoleCommands();
    static bool ConsoleCmd_ChangeInvertedLook(const bool bHelp);
    static bool ConsoleCmd_SetChallengeMode(unsigned int uChallengeMode, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_IsTeamGame(const bool bHelp);
    static bool ConsoleCmd_GetNumOfTeams(const bool bHelp);
    static bool ConsoleCmd_DisplayLevelName(const bool bHelp);
    static bool ConsoleCmd_IsCampaign(const bool bHelp);
 // match: 0x015D2110
    static bool ShouldMoveTestsVolumesBeRendered() { return s_bShowMoveTestsVolumes; }
    static void SetRenderTestVolumes(bool);
    static bool UseSpectatorCamera() { return s_bSpectatorCamera; } // match: 0x01681510
    static bool UseKillCamera() { return s_bKillCamera; } // match: 0x01563A40
 // match: 0x0166BCA0
    static bool UseBulletCamera() { return s_bBulletCamera; }
    static bool GetFriendlyFire() { return s_bFriendlyFire; } // match: 0x0157FA90
    static void SetFriendlyFire(bool bFire) { s_bFriendlyFire = bFire; } // match: 0x01662DD0
    static bool GetIsGameEnding() { return s_bGameEnding; } // match: 0x014F07B0
    static void SetIsGameEnding(bool bGameEnding) { s_bGameEnding = bGameEnding; } // match: 0x014EFA30
    static bool GetIsChallengeMode() { return s_bChallengeMode; } // match: 0x01662E10
 // match: 0x015071F0
    static void SetIsChallengeMode(bool bChallengeMode) { s_bChallengeMode = bChallengeMode; }
    static bool IsWindEnabled() { return s_bUseWind; } // match: 0x016F5780
    static void SetWindEnabled(bool bUseWind) { s_bUseWind = bUseWind; } // match: 0x01662E50
 // match: 0x01458750
    static bool IsGlintEnabled() { return s_bGlintEnabled; }
    static unsigned int GetWindStrength() { return s_uWindStrength; } // match: 0x01662E90
    static void SetWindStrength(unsigned int uWindStrength);
    static unsigned char GetNumOfTeams() { return s_ucNumOfTeams; } // match: 0x01662ED0
    static void SetNumOfTeams(unsigned char ucNumOfTeams);
    static bool IsBulletDropEnabled();
    static void SetBulletDropEnabled(bool bBulletDrop) { s_bUseBulletDrop = bBulletDrop; } // match: 0x01662F10
    static void SetDifficultyBP(unsigned int uBPHash);
    static void SetDifficultyBPWeapon(unsigned int uBPHash);
    static void SetDifficultyBPTactical(unsigned int uBPHash);
    static void SetDifficultyBPAI(unsigned int uBPHash);
 // match: 0x01506CF0
    static unsigned int GetDifficultyBPHash() { return s_uDiffBPHash; }
    static const Asura_Blueprint *GetDifficultyBPWeapon() { return s_pxDiffBPWeapon; } // match: 0x014F10C0
    static const Asura_Blueprint *GetDifficultyBPTactical() { return s_pxDiffBPTactical; } // match: 0x014F1100
 // match: 0x0144BCC0
    static const Asura_Blueprint *GetDifficultyBPAI() { return s_pxDiffBPAI; }
    static float GetDifficultyGlintDelay();
    static const Asura_ControlMapping *GetMenuControlMapping(unsigned int &uControlID, unsigned int &uCurrentControllerIndex);
    static float s_fPhysicsObjectOutOfWorldKillCoordMP_X;
    static float s_fPhysicsObjectOutOfWorldKillCoordMP_Y;
    static float s_fPhysicsObjectOutOfWorldKillCoordMP_Z;
private:
    static unsigned int GetBaseLevelBriefingIMageHashFromFullFilename(const char *szBriefingImage);
    static unsigned int GetBaseLevelMapHashFromFullMapFilename(const char *szMap);
    static unsigned int GetBaseMissionHashFromMissionFilename(const char *szMission);
    static unsigned int GetBaseEnvironmentHashFromMissionFilename(const char *szMission);
    static char s_acAddressToConnectTo[32];
    static char s_acLevelName[96];
    static char s_acLevelMapFileName[96];
    static char s_acLevelBrieingImageName[96];
    static char s_acLevelMapName[96];
    static char s_acGametypeName[32];
    static unsigned int s_xLevelBriefingImageHashID;
    static unsigned int s_xBaseLevelMapHashID;
    static unsigned int s_xBaseMissionHashID;
    static unsigned int s_xBaseEnvironmentHashID;
    static bool s_bIsServer;
    static bool s_bExternalNetwork;
    static unsigned int s_uNumberOfLocalPlayers;
    static unsigned int s_uMaxNetPlayers;
    static unsigned int s_uGameType;
    static unsigned int s_auGameTypeMinimumPlayers[4];
    static unsigned int s_auGameTypeMaxScoreLimit[4];
    static int s_iRequestedMultiplayerTeam;
    static Sniper2_PlayerProfile s_xPlayerProfile;
    static bool s_bIsSinglePlayer;
    static bool s_bCompetitiveCoop; static bool s_bAdversarialMP;
public:
    static bool ShowHeartRate() { return s_bHeartRate; } // match: 0x016F2730
private: static bool s_bIsUsingGameFrontEnd; static bool s_bShowMoveTestsVolumes;
    static bool s_bSpectatorCamera;
    static bool s_bKillCamera;
    static bool s_bBulletCamera;
    static bool s_bHeartRate;
    static bool s_bGameEnding;
    static bool s_bChallengeMode;
    static bool s_bUseBulletDrop;
    static bool s_bUseWind;
    static bool s_bGlintEnabled;
    static bool s_bFriendlyFire;
    static unsigned int s_uWindStrength;
    static unsigned char s_ucNumOfTeams;
    static unsigned int s_uDiffBPHash;
    static const Asura_Blueprint *s_pxDiffBPWeapon;
    static const Asura_Blueprint *s_pxDiffBPTactical;
    static const Asura_Blueprint *s_pxDiffBPAI;
};
// guess: Sniper2_NetworkSession: out-of-line functions in Sniper2_Settings.cpp (6)
// pdbx: 0x143F0, 136 bytes
class Sniper2_NetworkSession {
public:
    const char *GetLevelName() const;
    const char *GetGametypeName() const;
    unsigned int GetDifficulty() const;
    void Set();
    void CopyToSettings() const;
private:
    bool IsValid() const;
    /* 0x0000 */ unsigned int m_uSize;
    /* 0x0004 */ char m_acLevelName[96];
    /* 0x0064 */ char m_acGametypeName[32];
    /* 0x0084 */ unsigned int m_uDifficulty;
};
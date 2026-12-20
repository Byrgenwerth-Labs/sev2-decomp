#pragma once

struct Asura_NetAddress;
class CSteamID;

// guess: Asura_PC_SteamworksConfig: out-of-line functions in Asura_PC_SteamworksConfig.cpp (14)
// pdbx: 0x144DE, 1 bytes
class Asura_PC_SteamworksConfig {
public:
    static void RegisterConsoleCmds();
    static bool SetServer(const char *szConfig);
    static bool SetClient(const char *szConfig);
    static bool SetLobby(const char *szConfig);
    static bool SetLobby(CSteamID xLobby);
    static bool SetPassword(const char *szPass);
    static void ClearConfig();
    static bool IsServer();
    static bool IsConfigured();
    static bool IsJoiningLobby();
    static bool IsJoiningServer();
    static const char *GetPassword();
    static Asura_NetAddress GetAddress();
    static unsigned short GetPort();
private:
    static bool s_bWasConfigured;
    static bool s_bIsServer;
    static bool s_bJoiningLobby;
    static bool s_bJoiningServer;
    static Asura_NetAddress s_xAddress;
    static unsigned short s_usPort;
    static char *s_szPassword;
};

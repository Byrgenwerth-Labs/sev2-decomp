#pragma once

#include "steam/ISteamGameServer.h"
#include "steam/ISteamMasterServerUpdater.h"
#include "steam/ISteamUtils.h"

enum EServerMode {
    eServerModeInvalid = 0,
    eServerModeNoAuthentication = 1,
    eServerModeAuthentication = 2,
    eServerModeAuthenticationAndSecure = 3,
};

extern "C" __declspec(dllimport) bool __cdecl SteamGameServer_Init(unsigned int unIP, unsigned short usPort, unsigned short usGamePort, unsigned short usSpectatorPort, unsigned short usQueryPort, EServerMode eServerMode, const char *pchGameDir, const char *pchVersionString);
extern "C" __declspec(dllimport) void __cdecl SteamGameServer_Shutdown();
extern "C" __declspec(dllimport) void __cdecl SteamGameServer_RunCallbacks();
extern "C" __declspec(dllimport) ISteamGameServer *__cdecl SteamGameServer();
extern "C" __declspec(dllimport) ISteamMasterServerUpdater *__cdecl SteamMasterServerUpdater();
extern "C" __declspec(dllimport) ISteamUtils *__cdecl SteamGameServerUtils();
extern "C" __declspec(dllimport) bool __cdecl SteamAPI_IsSteamRunning();

#include <process.h>
#include <errno.h>

#include "Core/Asura_PC-CLI_BotSpawner.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Network.h"

// data: 0x01E5F54C
int Asura_PCCLI_BotSpawner::s_iBotsToSpawn = 0;
// data: 0x01E5F550
int Asura_PCCLI_BotSpawner::s_iAutomatchTestingBotsToSpawn = 0;
// data: 0x01E5F554
unsigned int Asura_PCCLI_BotSpawner::s_uNextBotSpawnTime = 0;
// data: 0x01A30FB0
unsigned int Asura_PCCLI_BotSpawner::s_uNumBotsSpawned = 1;
// data: 0x01A30FB4
unsigned int Asura_PCCLI_BotSpawner::s_uNumAutomatchTestingBotsSpawned = 1;

// data: 0x01A30FB8
const wchar_t *wszCMD_ADDBOT = L"AddBot";
// data: 0x01A30FBC
const wchar_t *wszCMD_ADDBOT_AUTOMATCH = L"AddAutomatchingBot";
// data: 0x01A30FC0
const wchar_t *wszCMD_BOT_STARTID = L"BotStartID";


















// match: 0x013E47A0
// Asura_PCCLI_BotSpawner::Initialise
void Asura_PCCLI_BotSpawner::Initialise()
{
    Asura_CommandConsole::AddCmd(wszCMD_ADDBOT, Asura_PCCLI_BotSpawner::ConsoleCmd_SpawnBots);
    Asura_CommandConsole::AddCmd(wszCMD_ADDBOT_AUTOMATCH, Asura_PCCLI_BotSpawner::ConsoleCmd_SpawnAutomatchTestingBots);
    Asura_CommandConsole::AddCmd(wszCMD_BOT_STARTID, Asura_PCCLI_BotSpawner::ConsoleCmd_BotStartID);
}

// match: 0x013E4830
// Asura_PCCLI_BotSpawner::Update
void Asura_PCCLI_BotSpawner::Update()
{
    if (s_iBotsToSpawn != 0) {
        if (Asura_Network::IsNetworkInitialised() && Asura_Network::IsServer()) {
            if (Asura_Timers::GetMSecsSinceStart() > s_uNextBotSpawnTime) {
                s_uNextBotSpawnTime = Asura_Timers::GetMSecsSinceStart() + 2000;
                SpawnBot(false);
                s_iBotsToSpawn--;
            }
        }
    }
    if (s_iAutomatchTestingBotsToSpawn != 0) {
        if (Asura_Timers::GetMSecsSinceStart() > s_uNextBotSpawnTime) {
            s_uNextBotSpawnTime = Asura_Timers::GetMSecsSinceStart() + 2000;
            SpawnBot(true);
            s_iAutomatchTestingBotsToSpawn--;
        }
    }
}

// match: 0x013E4930
// Asura_PCCLI_BotSpawner::Shutdown
void Asura_PCCLI_BotSpawner::Shutdown()
{
    Asura_CommandConsole::RemoveCmd(wszCMD_ADDBOT);
    Asura_CommandConsole::RemoveCmd(wszCMD_ADDBOT_AUTOMATCH);
    Asura_CommandConsole::RemoveCmd(wszCMD_BOT_STARTID);
}

// match: 0x013E49B0
// Asura_PCCLI_BotSpawner::ConsoleCmd_BotStartID
bool Asura_PCCLI_BotSpawner::ConsoleCmd_BotStartID(unsigned int uID, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Sets start ID for spawned bots.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf(L"Current Regular Bot ID: %u", s_uNumBotsSpawned);
        Asura_CommandConsole::Printf(L"Current Automatch Bot ID: %u", s_uNumAutomatchTestingBotsSpawned);
    } else {
        s_uNumBotsSpawned = uID;
        s_uNumAutomatchTestingBotsSpawned = uID;
    }
    return true;
}

// match: 0x013E4A60
// Asura_PCCLI_BotSpawner::ConsoleCmd_SpawnBots
bool Asura_PCCLI_BotSpawner::ConsoleCmd_SpawnBots(int iLimit, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf(L"Spawn fake client applications.");
    } else if (iLimit <= 100) {
        s_iBotsToSpawn = iLimit;
    } else {
        Asura_CommandConsole::Printf(L"can't spawn that many bots.");
        return false;
    }
    return true;
}

// match: 0x013E4B00
// Asura_PCCLI_BotSpawner::ConsoleCmd_SpawnAutomatchTestingBots
bool Asura_PCCLI_BotSpawner::ConsoleCmd_SpawnAutomatchTestingBots(int iLimit, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf(L"Spawn automatch testing client applications.");
    } else if (iLimit <= 100) {
        s_iAutomatchTestingBotsToSpawn = iLimit;
    } else {
        Asura_CommandConsole::Printf(L"can't spawn that many bots.");
        return false;
    }
    return true;
}

// match: 0x013E4BA0
// Asura_PCCLI_BotSpawner::SpawnBot
void Asura_PCCLI_BotSpawner::SpawnBot(bool bAutomatchEnabled)
{
    char szCmdLine[256];
    char acFullPath[260];
    GetModuleFileNameA(0, acFullPath, 260);
    acFullPath[259] = '\0';

    if (bAutomatchEnabled) {
        Project_GetSpawnBotCommandline(szCmdLine, 256, s_uNumAutomatchTestingBotsSpawned, true);
    } else {
        Project_GetSpawnBotCommandline(szCmdLine, 256, s_uNumBotsSpawned, false);
    }

    int err = _spawnl(_P_NOWAIT, acFullPath, acFullPath, szCmdLine, 0);

    if (err == -1) {
        switch (errno) {
        case E2BIG:
            Asura_CommandConsole::Printf(L"Spawn failed : argument list greater than 128 bytes.");
            break;
        case EINVAL:
            Asura_CommandConsole::Printf(L"Spawn failed : mode argument is invalid.");
            break;
        case ENOMEM:
            Asura_CommandConsole::Printf(L"Spawn failed : Not enough memory is available to execute new process");
            break;
        case ENOENT:
            Asura_CommandConsole::Printf(L"Spawn failed : path to %S not found.", acFullPath);
            break;
        case ENOEXEC:
            Asura_CommandConsole::Printf(L"Spawn failed : %S is an invalid executable.", acFullPath);
            break;
        default:
            Asura_CommandConsole::Printf(L"Spawn Failed : Unhandled errno = %d", err);
            break;
        }
    } else {
        if (bAutomatchEnabled) {
            s_uNumAutomatchTestingBotsSpawned++;
        } else {
            s_uNumBotsSpawned++;
        }
    }
}

#include "Main/Asura_PC-CLI_Manager.h"

#include "Core/Asura_CommandLine.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_PC-CLI_BotSpawner.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Windows.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_Version.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Interface/Asura_CfgFileReader.h"
#include "Interface/Asura_CommandConsole.h"
#include "Main/Asura_Project_Main.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Rendering/Asura_Viewport.h"

// data: 0x01A30FE4
const wchar_t *wszPriorityCommands[3] = {
    L"NOASSERT",
    L"PORT",
    L"LANONLY"
};

// data: 0x01A30FF0
static const char *szCMDLINE_OPTION_LOGDIR = "-logdir";
// data: 0x01A30FF4
static const char *szCMDLINE_OPTION_PORT = "-port";
// data: 0x01A30FF8
static const char *szCMDLINE_OPTION_LANONLY = "-lanonly";

// data: 0x01E5F5BC
char Asura_PCCLI_Manager::s_acBindtoIPAddress[16] = { 0 };
// data: 0x01E5F5CC
bool Asura_PCCLI_Manager::s_bPlayingOnline = false;
// data: 0x01E5F5CD
bool Asura_PCCLI_Manager::s_bIsHosting = false;
// data: 0x01E5F5CE
bool Asura_PCCLI_Manager::s_bJoinRequested = false;
// data: 0x01E5F5CF
static bool g_bOverrodeLogfilesDir = false;
// data: 0x01E5F5D0
char *Asura_PCCLI_Manager::s_szCommandLine = NULL;




























// match: 0x013E8040
// Asura_PCCLI_Manager::EarlyCommandLineCheck
void Asura_PCCLI_Manager::EarlyCommandLineCheck()
{
    char szStringArg[260];
    if (Asura_CommandLine::GetStringArgument(szCMDLINE_OPTION_LOGDIR, szStringArg, sizeof(szStringArg)) > 0) {
        g_bOverrodeLogfilesDir = true;
        __Asura_Logfile_OverrideDir(szStringArg, false);
    } else {
        CreateMutexA(NULL, FALSE, "SEV2 dedicated serverLogfilesMutex");
        if (GetLastError() != 0) {
            Asura_PrintfToBfr(szStringArg, "logfiles_%d", sizeof(szStringArg), true, GetCurrentProcessId());
            __Asura_Logfile_OverrideDir(szStringArg, false);
        }
    }

    int iPort = 0;
    if (Asura_CommandLine::GetIntArgument(szCMDLINE_OPTION_PORT, &iPort)) {
        Asura_NetTransport_System::SetPort(static_cast<unsigned short>(iPort));
    }
    if (Asura_CommandLine::GetBoolArgument(szCMDLINE_OPTION_LANONLY)) {
        s_bPlayingOnline = false;
    }
}








// match: 0x013E8220
// Asura_PCCLI_Manager::LateCommandLineCheck
void Asura_PCCLI_Manager::LateCommandLineCheck()
{
}
// match: 0x013E8250
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_PCCLI_Manager::Initialise
bool Asura_PCCLI_Manager::Initialise(char *&lpCmdLine) {
    Asura_FileAccess::Platform_SetWorkingDirectory();

    Project_EarlyInitialise();

    Asura_PC_Steamworks::BypassApplicationMutex();

    Asura_Core::EarlyInitialise();
    Asura_Project::EarlyInitialise();

    Asura_Viewport::Set(800, 600);

    Asura_Core::LateInitialise();
    Asura_Project::LateInitialise();

    Asura_CommandConsole_Restrictions::SetAllowDVSInConsole(false);

    if (!Project_DisplayIntroText()) {
        Asura_CommandConsole::Printf(L"-----------------------------------------------");
        Asura_CommandConsole::Printf("SEV2 dedicated server");
        Asura_CommandConsole::Printf(L"-----------------------------------------------");
        Asura_CommandConsole::Printf(L" Build      %S", Asura_BuildTimeAndDate);
        Asura_CommandConsole::Printf(L" Network ID %d", Asura_NetTransport_System::Project_GetVersionID());
        Asura_CommandConsole::Printf(L"-----------------------------------------------");
        Asura_CommandConsole::Printf(L" ");
    }

    Asura_CommandConsole::Printf(L" Logging to \"%S\\\"", __Asura_Logfile_GetDir());
    if (!g_bOverrodeLogfilesDir) {
        Asura_CommandConsole::Printf(L" The logfiles directory can be set using ");
        Asura_CommandConsole::Printf(L"  \"-logdir=<dir>\" on the command line.");
    }
    Asura_CommandConsole::Printf(L"-----------------------------------------------");

    Asura_CommandConsole_Restrictions xRestrict(1u);

    Asura_CommandConsole::AddCmd(L"Exec", ConsoleCmd_ExecConfig);
    Asura_CommandConsole::AddCmd(L"IP", ConsoleCmd_IP);

    Project_AddConsoleCommands();

    if (Project_ShouldParseCommandLine()) {
        PerformCommandLineActions(lpCmdLine);
    } else {
        if (lpCmdLine != NULL) {
            const unsigned int uLen = strlen(lpCmdLine) + 1;





























            s_szCommandLine = new char[uLen];
            Asura_Mem::Copy(s_szCommandLine, lpCmdLine, uLen);
        }
    }
    LateCommandLineCheck();
    Project_LateInitialise();
    return true;
}
// match: 0x013E85F0
// Asura_PCCLI_Manager::PerformCommandLineActions
void Asura_PCCLI_Manager::PerformCommandLineActions(char *lpCmdLine)
{
    ProcessCommandLine(lpCmdLine, false);
    if (Project_ShouldExecuteDefaultConfig()) {
        if (!ProcessCommandLine("-exec default.cfg", false)) {
            Asura_CommandConsole::Printf(L"default config file \"%S\" not found.", "default.cfg");
        }
    }
}
// match: 0x013E8690
// Asura_PCCLI_Manager::ParseCommandLine
void Asura_PCCLI_Manager::ParseCommandLine()
{
    if (s_szCommandLine != NULL) {
        PerformCommandLineActions(s_szCommandLine);
        delete[] s_szCommandLine;
        s_szCommandLine = NULL;
    }
}
// match: 0x013E8720
// Asura_PCCLI_Manager::Shutdown
void Asura_PCCLI_Manager::Shutdown()
{
    delete[] s_szCommandLine;
    s_szCommandLine = NULL;
    Asura_Project::Shutdown();
    Asura_Core::Shutdown();
    Asura_Windows::Shutdown();
    ASURA_OUTPUT_TO_DEBUGGER("return 0\n");
}
// match: 0x013E8800
// Asura_PCCLI_Manager::Update
void Asura_PCCLI_Manager::Update()
{
    float fMaxFrameRate = (Asura_Network::IsNetworkInitialised() && Asura_Network::IsServer()) ? 60.0f : 20.0f;
    Asura_Timers::SetMaxFrameRate(fMaxFrameRate);
    Project_Update();
    Asura_PCCLI_BotSpawner::Update();
}

// match: 0x013E8900
// Asura_PCCLI_Manager::UpdateFrontEnd
void Asura_PCCLI_Manager::UpdateFrontEnd()
{
    Asura_CommandConsole::Update();
}



// match: 0x013E8950
// Asura_PCCLI_Manager::ProcessCommandLine
bool Asura_PCCLI_Manager::ProcessCommandLine(char *lpCmdLine, bool bPriorityCommands)
{
    if (lpCmdLine == NULL || *lpCmdLine == '\0') {
        Asura_CommandConsole::Printf(L"No command line parameters.");
        return false;
    }

    bool bReturnValue = true;
    wchar_t *wszSeps = L"-";
    int length = strlen(lpCmdLine) + 1;





    wchar_t *wszCommandLine = new wchar_t[length];
    Asura_PrintfToBfr(wszCommandLine, L"%S", length, true, lpCmdLine);
    _wcsupr(wszCommandLine);

    wchar_t *wszToken = wcstok(wszCommandLine, wszSeps);
    while (wszToken != NULL) {
        bool bIsPriorityCommand = false;
        for (unsigned int j = 0; j < 3; j++) {
            wchar_t wszUpperCommand[64];
            wcscpy(wszUpperCommand, wszPriorityCommands[j]);
            _wcsupr(wszUpperCommand);
            bIsPriorityCommand = wcsstr(wszToken, wszUpperCommand) != NULL;
            if (bIsPriorityCommand) {
                break;
            }
        }

        if (!(bIsPriorityCommand ^ bPriorityCommands)) {
            bool bExclude = (_wcsnicmp(wszToken, L"logdir", wcslen(L"logdir")) == 0)
                || (_wcsnicmp(wszToken, L"IP=", wcslen(L"IP=")) == 0);
            if (!bExclude) {
                Asura_CommandConsole::Execute(wszToken, &bReturnValue);
            }
        }

        wszToken = wcstok(NULL, wszSeps);
    }

    delete[] wszCommandLine;
    return bReturnValue;
}












// match: 0x013E8CF0
// Asura_PCCLI_Manager::ProcessCommandLine
bool Asura_PCCLI_Manager::ProcessCommandLine(int iNumArgs, const char **aszArgs, bool bPriorityCommands)
{
    if (iNumArgs < 1) {
        return false;
    }

    int iLen = 0;
    for (int i = 1; i < iNumArgs; i++) {
        iLen += strlen(aszArgs[i]);
    }
    char *szCmdLine = new char[iLen + 10];
    szCmdLine[0] = '\0';
    for (int i = 1; i < iNumArgs; i++) {
        strcat(szCmdLine, aszArgs[i]);
    }

    bool bRet = ProcessCommandLine(szCmdLine, bPriorityCommands);
    delete[] szCmdLine;
    return bRet;
}

// match: 0x013E8E50
// Asura_PCCLI_Manager::ConsoleCmd_ExecConfig
bool Asura_PCCLI_Manager::ConsoleCmd_ExecConfig(const wchar_t *wszFile, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        Asura_CommandConsole::Printf(L"Exec a config file.");
    } else {
        return Asura_CfgFileReader::ExecuteFile(wszFile);
    }

    return true;
}

// match: 0x013E8ED0
// stop: PCH includes winsock.h via windows.h (no WIN32_LEAN_AND_MEAN), so inet_addr lacks winsock2.h dllimport
// Asura_PCCLI_Manager::ConsoleCmd_IP
bool Asura_PCCLI_Manager::ConsoleCmd_IP(const wchar_t *wszIP, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::PrintRaw(L"Sets local IP address to bind to (dotted IP).");
    } else if (bInterrogate) {
        if (s_acBindtoIPAddress[0] != '\0') {
            Asura_CommandConsole::Printf("IP: %s", s_acBindtoIPAddress);
        } else {
            Asura_CommandConsole::PrintRaw(L"Using default IP address");
        }
    } else {
        if (s_bIsHosting || s_bJoinRequested) {
            Asura_CommandConsole::PrintRaw(L"IP command ignored; already hosting");
            return false;
        }

        char acIP[16];
        if (Asura_CommandLine::GetStringArgument("ip", acIP, sizeof(acIP)) != 0) {
            Asura_CommandConsole::Printf("IP command ignored; already set to %s on command line", acIP);
            return false;
        }

        Asura_PrintfToBfr(acIP, "%S", sizeof(acIP), true, wszIP);
        if (inet_addr(acIP) != 0) {
            Asura_PrintfToBfr(s_acBindtoIPAddress, "%S", sizeof(s_acBindtoIPAddress), true, wszIP);
            ConsoleCmd_IP(NULL, true, false);
        } else {
            Asura_CommandConsole::Printf(L"Invalid IP address %s", wszIP);
            return false;
        }
    }

    return true;
}

// match: 0x013E90C0
// Asura_PCCLI_Manager::GetIPToBindTo
bool Asura_PCCLI_Manager::GetIPToBindTo(char *pcBuffer, unsigned int uBufferLen)
{
    if (s_acBindtoIPAddress[0] != '\0' && uBufferLen >= 16u) {
        Asura_PrintfToBfr(pcBuffer, "%s", uBufferLen, true, s_acBindtoIPAddress);
        return true;
    }
    return false;
}

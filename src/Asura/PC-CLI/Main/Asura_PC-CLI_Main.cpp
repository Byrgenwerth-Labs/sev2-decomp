#include "Core/Asura_Windows.h"
#include "Core/Asura_CommandLine.h"
#include "Main/Asura_PC-CLI_Manager.h"
#include "Main/Asura_Project_Main.h"




































// match: 0x013E7D40
bool CommandLineInitErrorFunc()
{
    ASURA_ASSERT(false, "Error in parsing commandline, make sure it doesnt have missmatched \"'s");
    return false;
}







// match: 0x013E7DF0
int __stdcall Asura_WinMain(HINSTANCE__ *hInstance, HINSTANCE__ *hPrevInstance, char *szCmdLine, int nCmdShow)
{
    if (!IsDebuggerPresent()) {
        AsuraAssert_SetIgnoreAll(true);
    }

    if (!Asura_CommandLine::Initialise(szCmdLine, CommandLineInitErrorFunc)) {
        Asura_CommandLine::Shutdown();
        return 0;
    }

    Asura_PCCLI_Manager::EarlyCommandLineCheck();

    Asura_Windows::Initialise(hInstance, hPrevInstance, szCmdLine, nCmdShow, NULL, false);

    if (!Asura_PCCLI_Manager::Initialise(szCmdLine)) {
        Asura_CommandLine::Shutdown();
        return -1;
    }

    while (Asura_Project::MainLoop()) {
        Asura_Windows::CheckForWindowsMessages();

        Asura_PCCLI_Manager::UpdateFrontEnd();
        Asura_PCCLI_Manager::Update();
    }

    Asura_PCCLI_Manager::Shutdown();
    Asura_CommandLine::Shutdown();
    return 0;
}






// match: 0x013E7F50
// stop: MATCH? extern "C" WinMain local static ucIgnore unresolved (tool gap)
int __stdcall WinMain(HINSTANCE__ *hInstance, HINSTANCE__ *hPrevInstance, char *lpCmdLine, int nCmdShow)
{
    int iError = 0;


















    iError = Asura_WinMain(hInstance, hPrevInstance, lpCmdLine, nCmdShow);

    ASURA_ASSERTF(0 == iError, "Process finishing with Error Value %d", iError);
    return iError;
}

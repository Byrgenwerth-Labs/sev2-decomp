#include "Interface/Asura_CommandConsole.h"
#include "Interface/Asura_CommandConsole_IO.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Entity/Intangible/Asura_ClientEntity_ConsoleVar.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Input/Asura_ControlManager.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_ControlMapping.h"
#include "Input/Asura_Input.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_InternetSimulation.h"
#include "Network/Asura_NetTransport_System.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Animation/IK/Asura_Animation_IK_Chain_LOS.h"
#include "Animation/IK/Asura_Animation_IK_Chain_MarkerPoint.h"
#include "Carpet/Asura_Carpet_MeshManager.h"
#include "Debugging/Asura_ScreenShot_System.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"

#define CONSOLE_INPUT_HISTORY_MAX_LINES 8
#define ASURA_COMMAND_CONSOLE_MAX_LINES 128

enum INPUT_HISTORY_DELTA {
    INPUT_HISTORY_DELTA_FORWARD = -1,
    INPUT_HISTORY_DELTA_BACK = 1
};

static const unsigned int uASURA_CONSOLE_DEFAULT_RESTRICTIONS = 6;
static const Asura_CommandConsole::REMOVE eASURA_REMOVE_DEFAULT = Asura_CommandConsole::REMOVE_AT_SHUTDOWN;

static void AttemptTabCompletion(bool);
static void ClearConsole();
static bool ConsoleCmd_Clear(bool);
static bool ConsoleCmd_Help(const wchar_t *, bool, bool);
static bool ConsoleCmd_ListCmds(const wchar_t *, bool, bool);
static bool ConsoleCmd_ListVars(const wchar_t *, bool, bool);
static bool ConsoleCmd_FontScale(float, bool, bool);
static bool ConsoleCmd_Run(const wchar_t *, bool, bool);
static bool ConsoleCmd_OpenDVS(bool);
static void EmptyInputBuffer();
static void EmptyTabCompletionBuffer();
static void MoveInputBufferIntoHistory();
static bool ParseCommandBuffer(const wchar_t *, bool, bool, bool *, void (__cdecl *)(const wchar_t *), unsigned int);
static void ShowConsole();
static void UpdateOutputBufferStateForNewLine();
static void UseInputHistoryEntry(INPUT_HISTORY_DELTA);

// data: 0x01BADB1C
static bool g_bConsoleInitialised = false;
// data: 0x01BADAB4
Asura_CommandConsole_IO *g_pxIO = NULL;
// data: 0x01BAD04A
static bool g_bConsoleDown = false;
// data: 0x01BAD049
static bool g_bConsoleEnabled = false;
// data: 0x01BADAB0
static wchar_t **g_pwszConsoleContents = NULL;
// data: 0x01BADAAC
static unsigned int g_uConsoleNumLinesUsed = 0;
// data: 0x01BADAA8
static unsigned int g_uConsoleFirstLineUsed = 0;
// data: 0x01BAD9A4
static unsigned int g_uConsoleLastLineUsed = 0;
// data: 0x01BAD9A8
static wchar_t g_wszConsoleInputBuffer[128];
// data: 0x01BAD9A0
static unsigned int g_uConsoleInputCursorPosition = 0;
// data: 0x01BAD8A0
static wchar_t g_wszTabCompletionBuffer[128];
// data: 0x01BAD0A0
static wchar_t g_awszConsoleInputHistory[CONSOLE_INPUT_HISTORY_MAX_LINES][128];
// data: 0x01BAD09C
static unsigned int g_uConsoleNumInputHistoryLines = 0;
// data: 0x01BAD098
static unsigned int g_uConsoleFirstInputHistoryLine = 0;
// data: 0x01BAD094
static int g_iConsoleCurInputHistoryEntry = 0;
// data: 0x01BADAB8
static void (__cdecl *g_pfnOutputOverride)(const wchar_t *) = NULL;
// data: 0x01BADB20
static unsigned int g_uNumTimedLines = 0;
// data: 0x01BAD05C
static float g_afLineTimers[14];









































// data: 0x01BAE398
static Asura_ControlMap g_xConsoleDummyControlMap(0);







// data: 0x01BADB24
static Asura_CommandConsole::REMOVE g_eRemoveType = eASURA_REMOVE_DEFAULT;
// data: 0x01BAD050
static Asura_CommandConsole_HelperObject<Asura_CommandConsole::REMOVE> *g_pxCurRemoveHelper = NULL;
// data: 0x01BAD04C
static unsigned int g_uNumRemoveHelpers = 0;
// data: 0x01A2EE70
static unsigned int g_uRestrictFlags = uASURA_CONSOLE_DEFAULT_RESTRICTIONS;
// data: 0x01BAD058
static Asura_CommandConsole_HelperObject<unsigned int> *g_pxCurRestrictionHelper = NULL;
// data: 0x01BAD054
static unsigned int g_uNumRestrictionHelpers = 0;
// data: 0x01A2EE74
static bool g_bAllowDVSFromConsole = true;
// data: 0x01BAD048
static bool g_bAllowGUIMenuFromDVS = false;



























// data: 0x01BAE3B4
Asura_CommandConsole::VarBase Asura_CommandConsole::VarBase::s_xDummy(NULL, true, "", Asura_CommandConsole::REMOVE_AT_SHUTDOWN, 0);
// data: 0x01BAE3C8
Asura_CommandConsole::CmdBase Asura_CommandConsole::CmdBase::s_xDummy(Asura_CommandConsole::REMOVE_AT_SHUTDOWN, 0, 0x136A1328);









// match: 0x01002110
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, const Asura_Callback_Base_1Arg<bool, bool> &xCallback)
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_NoParams(wszCmdName, xCallback);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01002440
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_NoParams(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01002670
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(bool, bool, bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_ParamBool(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01002A10
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(int, bool, bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_ParamInt(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01002DB0
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(unsigned int, bool, bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_ParamUInt(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01003110
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(float, bool, bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_ParamFloat(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01003470
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(const char *, bool, bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_ParamString(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x010037D0
Asura_CommandConsole::CmdBase &Asura_CommandConsole::AddCmd(const wchar_t *wszCmdName, bool (__cdecl *pfnCmdFn)(const wchar_t *, bool, bool))
{
    Asura_CommandConsole_CmdList::Node *pxNode = new Asura_CommandConsole_CmdList::Node_ParamWString(wszCmdName, pfnCmdFn);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Add(wszCmdName, pxNode, g_eRemoveType, g_uRestrictFlags);
}
// match: 0x01003B30
bool Asura_CommandConsole::RemoveCmd(const wchar_t *wszCmd)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Remove(wszCmd);
}
// match: 0x01003BE0
bool Asura_CommandConsole::CmdExists(const wchar_t *wszCmd)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Find(wszCmd, false) != NULL;
}
// match: 0x01003CA0
bool Asura_CommandConsole::CmdExists(const char *szCmd)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_CmdList::Find(szCmd, false) != NULL;
}
// match: 0x01003D60
Asura_CommandConsole::VarBase &Asura_CommandConsole::AddVar(const wchar_t *wszVarName, bool *pbData)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");


    Asura_CommandConsole_VarRepository::Var::Data xData;
    xData.pbData = pbData;

    return Asura_CommandConsole_VarRepository::Add(wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN, xData, g_eRemoveType, false);
}
// match: 0x01003E70
Asura_CommandConsole::VarBase &Asura_CommandConsole::AddVar(const wchar_t *wszVarName, int *piData, int iLowerLimit, int iUpperLimit)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");


    Asura_CommandConsole_VarRepository::Var::Data xData;

    xData.piData = piData;
    xData.iLowerLimit = iLowerLimit;
    xData.iUpperLimit = iUpperLimit;

    return Asura_CommandConsole_VarRepository::Add(wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE_INT, xData, g_eRemoveType, false);
}
// match: 0x01003F90
Asura_CommandConsole::VarBase &Asura_CommandConsole::AddVar(const wchar_t *wszVarName, unsigned int *puData, unsigned int uLowerLimit, unsigned int uUpperLimit)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    ASURA_ASSERTF(uLowerLimit <= INT_MAX && uUpperLimit <= INT_MAX, "unsigned int is restricted to positive int range for command \"%S\"", wszVarName);

    Asura_CommandConsole_VarRepository::Var::Data xData;

    xData.uPtrVal = reinterpret_cast<unsigned int>(puData); // RULE-EXCEPTION: R4, the union has no unsigned int pointer member
    xData.iLowerLimit = static_cast<int>(uLowerLimit);
    xData.iUpperLimit = static_cast<int>(uUpperLimit);

    return Asura_CommandConsole_VarRepository::Add(wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE_INT, xData, g_eRemoveType, false);
}
// match: 0x01004140
Asura_CommandConsole::VarBase &Asura_CommandConsole::AddVar(const wchar_t *wszVarName, float *pfData, float fLowerLimit, float fUpperLimit)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");


    Asura_CommandConsole_VarRepository::Var::Data xData;

    xData.pfData = pfData;
    xData.fLowerLimit = fLowerLimit;
    xData.fUpperLimit = fUpperLimit;

    return Asura_CommandConsole_VarRepository::Add(wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT, xData, g_eRemoveType, false);
}
// match: 0x01004270
Asura_CommandConsole::VarBase &Asura_CommandConsole::AddVar(const wchar_t *wszVarName, wchar_t *wszData, unsigned int uBfrSize)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");



    ASURA_ASSERT(wcslen(wszVarName) < 1023, "Var name is too long for the DVS");


    Asura_CommandConsole_VarRepository::Var::Data xData;

    xData.wszData = wszData;
    xData.uBfrSize = uBfrSize;

    return Asura_CommandConsole_VarRepository::Add(wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE_STRING, xData, g_eRemoveType, false);
}
// match: 0x01004400
bool Asura_CommandConsole::RemoveVar(const wchar_t *wszVar, const bool bRemoveChildren)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_VarRepository::Remove(wszVar, bRemoveChildren);
}
// match: 0x010044C0
bool Asura_CommandConsole::VarExists(const wchar_t *wszVar)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_VarRepository::Find(wszVar) != NULL;
}
// match: 0x01004580
bool Asura_CommandConsole::VarExists(const char *szVar)
{

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    return Asura_CommandConsole_VarRepository::Find(szVar) != NULL;
}

// match: 0x01004640
bool Asura_CommandConsole::Hide(bool bForce, bool bInstant)
{
    ASURA_ASSERT(g_bConsoleDown, "");
    if (!g_pxIO->CanBeHidden()) {

        return false;
    }

    if (!Project_OnConsoleUp()) {

        if (!bForce) { return false; }

        ASURA_ASSERT(false, "Console being forced up but project code tried to suppress event.");
    }

    g_bConsoleDown = false;
    g_pxIO->SetDown(false, bInstant);


    g_iConsoleCurInputHistoryEntry = -1;


    Asura_ControlManager::RemoveOverrideControls(&g_xConsoleDummyControlMap);


    return true;
}
// match: 0x010047F0
bool Asura_CommandConsole::CanBeHidden()
{
    return g_pxIO->CanBeHidden();
}
// match: 0x01004850
void Asura_CommandConsole::EarlyInitialise()
{

    ASURA_ASSERT(!g_bConsoleInitialised, "Console has already been initialised.");
    g_bConsoleInitialised = true;


    g_pxIO = PlatformProject_CreateIO();
    ASURA_ASSERT(g_pxIO, "");


    g_bConsoleDown = !g_pxIO->CanBeHidden();
    g_bConsoleEnabled = true;
    g_pfnOutputOverride = NULL;


    if (!g_pxIO->CanArchiveOutput()) {

        g_pwszConsoleContents = new wchar_t *[128];
        g_pwszConsoleContents[0] = new wchar_t[128 * 128];
        for (unsigned int u = 1; u < 128; u++) {

            g_pwszConsoleContents[u] = g_pwszConsoleContents[0] + u * 128;
        }

        g_uConsoleNumLinesUsed = 0;
    }


    EmptyInputBuffer();
    EmptyTabCompletionBuffer();


    g_uConsoleNumInputHistoryLines = 0;
    g_iConsoleCurInputHistoryEntry = -1;


    Asura_CommandConsole_CmdList::Initialise();
    Asura_CommandConsole_VarRepository::Initialise();




    Asura_CommandConsole_Restrictions xRestrict1(1);
    AddCmd(L"Clear", ConsoleCmd_Clear);

    Asura_CommandConsole_Restrictions xRestrict2(0xFFFFFFFF);
    AddCmd(L"Help", ConsoleCmd_Help);
    AddCmd(L"?", ConsoleCmd_Help);

    Asura_CommandConsole_Restrictions xRestrict3(1);
    AddCmd(L"ListCmds", ConsoleCmd_ListCmds);
    AddCmd(L"ListVars", ConsoleCmd_ListVars);

    AddCmd(L"Run", ConsoleCmd_Run);



    {
        Asura_CommandConsole_Restrictions xRestrict4(0xFFFFFFFF);
        AddCmd(L"Quit", ConsoleCmd_Quit);
    }

    {
        Asura_CommandConsole_Restrictions xRestrict5(6);
        AddCmd(L"FontScale", ConsoleCmd_FontScale);
        AddCmd(L"TextBorder", ConsoleCmd_SetBorder);
        AddCmd(L"SetFont", ConsoleCmd_SetFont);
    }

    {
        Asura_CommandConsole_Restrictions xRestrict6(0xFFFFFFFF);
        AddCmd(L"DVS.Border", ConsoleCmd_SetDVSBorder);

        AddVar(L"DVS.AllowFromConsole", &g_bAllowDVSFromConsole);
        AddVar(L"DVS.AllowGUIMenuCmdsAndVars", &g_bAllowGUIMenuFromDVS);
    }



    Platform_Initialise();






    Asura_DebugVariableSystem::EarlyInitialise();

}

// match: 0x01004D80
bool Asura_CommandConsole::IsConsoleDown()
{
    return g_bConsoleDown;
}
// match: 0x01004DC0
bool Asura_CommandConsole::IsConsoleEnabled()
{
    return g_bConsoleEnabled;
}
// match: 0x01004E00
bool Asura_CommandConsole::IsHandlingInput()
{

    if (Asura_DebugVariableSystem::IsOpen()) {

        return true;
    }

    return IsConsoleDown();
}





// match: 0x01004E60
void Asura_CommandConsole::KeyPressedCallback(wchar_t wcKey)
{


    Asura_Input::UpdateInputBuffer(g_wszConsoleInputBuffer, 128, g_uConsoleInputCursorPosition, KeyPressOverride, &wcKey, 1);





}




// match: 0x01004ED0
bool Asura_CommandConsole::KeyPressOverride(wchar_t wcKey)
{








    switch (wcKey) {


        case ASURA_KEYID_TAB: {



            AttemptTabCompletion(false);
            return true;
        }
        case ASURA_KEYID_ESCAPE: {

            EmptyInputBuffer();
            EmptyTabCompletionBuffer();
            return true;
        }
        case ASURA_KEYID_ENTER:
        case ASURA_KEYID_NUMPADENTER: {

            ParseCommandBuffer(g_wszConsoleInputBuffer, true, true, NULL, NULL, 1);
            return true;
        }
        case ASURA_KEYID_PAGEUP: {

            g_pxIO->Scroll(false, false);
            return true;
        }
        case ASURA_KEYID_PAGEDOWN: {

            g_pxIO->Scroll(true, false);
            return true;
        }
        case ASURA_KEYID_HOME: {


            if (Asura_Input::CheckKeyModifiers(ASURA_KEY_MOD_CTRL, 0)) {




                g_pxIO->Scroll(false, true);
                return true;
            }
            break;
        }
        case ASURA_KEYID_END: {


            if (Asura_Input::CheckKeyModifiers(ASURA_KEY_MOD_CTRL, 0)) {




                g_pxIO->Scroll(true, true);
                return true;
            }
            break;
        }
        case ASURA_KEYID_UP: {

            UseInputHistoryEntry(INPUT_HISTORY_DELTA_BACK);
            return true;
        }
        case ASURA_KEYID_DOWN: {

            UseInputHistoryEntry(INPUT_HISTORY_DELTA_FORWARD);
            return true;
        }
        default: {
            break;
        }
    }




    EmptyTabCompletionBuffer();


    return false;

}
// match: 0x01005150
void Asura_CommandConsole::ProcessAsuraInput()
{
    if (Project_IsConsoleToggled()) {

        if (g_pxIO->CanBeHidden()) {

            Hide(false, false);
        }

    } else {



        Asura_Input::UpdateInputBuffer(g_wszConsoleInputBuffer, 128, g_uConsoleInputCursorPosition, KeyPressOverride);
    }




}

// match: 0x01005210
void Asura_CommandConsole::Render()
{
    Asura_CPUProfile_Renderer::SetName(76, "Command Console"); Asura_CPUProfile_Renderer::StartProfile(76);
    Platform_BeginRender();

    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");

    g_pxIO->Render();

    Platform_EndRender();


    Asura_DebugVariableSystem::UpdatePostRender();


    Asura_CPUProfile_Renderer::StopProfile(76);
}
// match: 0x01005320
void Asura_CommandConsole::Reset()
{











    Asura_CommandConsole_VarRepository::Reset();
    Asura_CommandConsole_CmdList::Reset();
    g_pxIO->Reset();

    g_bConsoleDown = !g_pxIO->CanBeHidden();
    g_bConsoleEnabled = true;
    g_pfnOutputOverride = NULL;



}
// match: 0x010053E0
void Asura_CommandConsole::SetConsoleEnabled(bool bEnabled)
{
    if (g_pxIO->CanBeHidden()) {

        g_bConsoleEnabled = bEnabled;



        if (g_bConsoleDown && !g_bConsoleEnabled) {

            Hide(true, true);
        }

    } else {

        ASURA_ASSERT(bEnabled, "Can't disable console since it can't be hidden.");
    }
}

// match: 0x010054E0
void Asura_CommandConsole::Shutdown() {

    Asura_DebugVariableSystem::Shutdown();







    Asura_CommandConsole_VarRepository::Shutdown();
    Asura_CommandConsole_CmdList::Shutdown();

    if (g_pwszConsoleContents) {

        delete[] g_pwszConsoleContents[0];
        delete[] g_pwszConsoleContents;
        g_pwszConsoleContents = NULL;
    }

    delete g_pxIO;
    g_pxIO = NULL;


    g_bConsoleInitialised = false;

}
// match: 0x01005610
void Asura_CommandConsole::Update()
{
    Asura_CPUProfile_Renderer::SetName(76, "Command Console"); Asura_CPUProfile_Renderer::StartProfile(76);


    ASURA_ASSERT(g_bConsoleInitialised, "Console hasn't been initialised.");







    if (g_bConsoleDown) {

        if (g_pxIO->CanSupplyInput()) {

            g_pxIO->GetInput(KeyPressedCallback);

        } else {

            ProcessAsuraInput();
        }

    } else {


        if (g_bConsoleEnabled && Project_IsConsoleToggled()) {

            if (Project_OnConsoleDown()) {


                Asura_DebugVariableSystem::CloseDisplayDVS();



                if (!g_bConsoleDown && g_bConsoleEnabled) {

                    Asura_ControlManager::PushOverrideControls(&g_xConsoleDummyControlMap);
                }


                ShowConsole();
                ResetLineTimers();
            }
        }
    }

    UpdateLineTimers();


    Asura_DebugVariableSystem::Update();


    g_pxIO->Update();

    Asura_CPUProfile_Renderer::StopProfile(76);
}

// match: 0x010057F0
void Asura_CommandConsole::PrintRaw(const wchar_t *wszString)
{
    void (__cdecl *pfnOutput)(const wchar_t *) = DefaultExecuteOutputCallback;
    bool bOverrodeOutput = false;

    if (g_pfnOutputOverride) {

        pfnOutput = g_pfnOutputOverride;
        bOverrodeOutput = true;


        g_pfnOutputOverride = NULL;
    }

    pfnOutput(wszString);

    if (bOverrodeOutput) {


        g_pfnOutputOverride = pfnOutput;

    } else {





        g_pxIO->Scroll(true, true);
    }
}












// match: 0x010058C0
void Asura_CommandConsole::Printf(const wchar_t *wszFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, wszFormat);
    wchar_t wszBfr[128];

    Asura_PrintfToBfr(wszBfr, wszFormat, xArgs, 128, true);

    Asura_StringUtil::StripWhitespace(wszBfr, Asura_StringUtil::STRIP_TRAILING);

    PrintRaw(wszBfr);

    va_end(xArgs);
}













// match: 0x010059B0
void Asura_CommandConsole::Printf(const char *szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);
    char szBfr[128];

    Asura_PrintfToBfr(szBfr, szFormat, xArgs, 128, true);

    va_end(xArgs);

    Printf(L"%S", szBfr);
}


// match: 0x01005A90
void Asura_CommandConsole::SetBorderX(float fBorderX)
{
    g_pxIO->SetBorderX(fBorderX);
}
// match: 0x01005B00
void Asura_CommandConsole::SetTexture(int iTextureID)
{
    g_pxIO->SetTexture(iTextureID);
}
// match: 0x01005B70
void Asura_CommandConsole::SetBackgroundColour(unsigned int uColour)
{
    g_pxIO->SetBackgroundColour(uColour);
}
// match: 0x01005BE0
void Asura_CommandConsole::SetFont(const char *szFontName)
{
    g_pxIO->SetFont(szFontName);
}
// match: 0x01005C50
void Asura_CommandConsole::SetFont(int iHandle)
{
    g_pxIO->SetFont(iHandle);
}

// match: 0x01005CC0
void Asura_CommandConsole::SetDVSBorder(float fBorder)
{
    Asura_CommandConsole_IO_Default::SetDVSBorder(fBorder);
}
// match: 0x01005D60
bool Asura_CommandConsole::ConsoleCmd_SetDVSBorder(float fBorder, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Printf("sets amount of screen on each side left as border (0.0 to 0.2)");

    } else {

        if (fBorder >= 0.0f && fBorder <= 0.2f) {

            Asura_CommandConsole_IO_Default::SetDVSBorder(fBorder);

        } else {

            Printf("must be from 0.0 to 0.2");
            return false;
        }
    }
    return true;
}

// match: 0x01005E20
bool Asura_CommandConsole::ConsoleCmd_SetBorder(float fBorder, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Printf(L"changes the horizontal border. value must be between 0.0 and 10.0");

    } else if (bInterrogate) {

        Printf(L"cur border is %.1f.", Asura_Maths::FtoD(g_pxIO->GetBorderX()));

    } else {

        if (fBorder >= 0.0f && fBorder <= 10.0f) {

            g_pxIO->SetBorderX(fBorder);

        } else {

            Printf(L"value must be between 0.0 and 10.0");
            return false;
        }
    }
    return true;
}
// match: 0x01005F80
bool Asura_CommandConsole::ConsoleCmd_SetFont(int iFont, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Printf(L"sets font handle. out-of-range values will cause default font to be used");

    } else {

        return g_pxIO->SetFont(iFont);
    }
    return true;
}

// match: 0x01006020
bool Asura_CommandConsole::ConsoleCmd_Quit(bool bHelp)
{
    if (bHelp) {

        Printf(L"Closes the application.");

    } else {

        if (Project_RequestQuit()) {

            Printf(L"Bye!");

            if (IsConsoleDown()) {

                Hide(true, true);
            }

            Asura_DebugVariableSystem::CloseDisplayDVS();
        }
    }

    return true;
}




// match: 0x010060D0
void Asura_CommandConsole::SetFontScale(float fFontScale)
{
    g_pxIO->SetTextScale(fFontScale);
}
// match: 0x01006140
float Asura_CommandConsole::GetFontScale()
{
    return g_pxIO->GetTextScale();
}
// match: 0x010061A0
void Asura_CommandConsole::GetInputBfrInfo(const wchar_t **pwszBfr, unsigned int *puCursorPos)
{
    if (pwszBfr) { *pwszBfr = g_wszConsoleInputBuffer; }
    if (puCursorPos) { *puCursorPos = g_uConsoleInputCursorPosition; }
}
// match: 0x01006200
void Asura_CommandConsole::GetOutputBfrInfo(const wchar_t *const **ppwszBfr, unsigned int *puStart, unsigned int *puCount, unsigned int *puCurPos)
{
    if (ppwszBfr) { *ppwszBfr = g_pwszConsoleContents; }
    if (puStart) { *puStart = g_uConsoleFirstLineUsed; }
    if (puCount) { *puCount = g_uConsoleNumLinesUsed; }
    if (puCurPos && g_pxIO) { *puCurPos = g_pxIO->GetFirstLineToDisplay(); }
}
// match: 0x010062C0
bool Asura_CommandConsole::Execute(const wchar_t *wszCommand, bool *pbReturnValue, void (__cdecl *pfnOutputCallback)(const wchar_t *))
{
    return ParseCommandBuffer(wszCommand, false, false, pbReturnValue, pfnOutputCallback, 0xFFFFFFFF);
}
// match: 0x01006320
void Asura_CommandConsole::DefaultExecuteOutputCallback(const wchar_t *wszOutput)
{
    if (g_pxIO->CanArchiveOutput()) {

        g_pxIO->AddOutput(wszOutput);

    } else {

        do {

            const wchar_t *wszSplitPoint = g_pxIO->GetLineSplitPoint(wszOutput);
            int iCharsThisLine = (wszSplitPoint - wszOutput) + 1;
            if (iCharsThisLine < 0 || iCharsThisLine > 128) {

                ASURA_ASSERT(false, "Output buffer truncated");
                iCharsThisLine = 128;
            }
            UpdateOutputBufferStateForNewLine();

            Asura_PrintfToBfr(g_pwszConsoleContents[g_uConsoleLastLineUsed], L"%s", iCharsThisLine, true, wszOutput);
            wszOutput = wszSplitPoint;

        } while (wszOutput && *wszOutput);
    }
}





// data: 0x01BAE3D0
Asura_TemplateHashTree<Asura_CommandConsole_CmdList::Node *> Asura_CommandConsole_CmdList::s_xNodeTree;
// match: 0x010064D0
Asura_CommandConsole::CmdBase &Asura_CommandConsole_CmdList::Add(const wchar_t *wszCmdName, Node *pxNodeToAdd, Asura_CommandConsole::REMOVE eRemove, unsigned int uRestrictions)
{
    Asura_CommandConsole::CmdBase &xFail = Asura_CommandConsole::CmdBase::GetDummy();

    if (!wszCmdName || !*wszCmdName || !pxNodeToAdd) {

        ASURA_ASSERT(false, "Invalid parameter(s) passed to AddCmd().");
        return xFail;
    }


    if (Find(wszCmdName, false)) {

        ASURA_ASSERTF(false, "Command name %S already exists.", wszCmdName);
        return xFail;
    }

    if (Asura_CommandConsole_VarRepository::Find(wszCmdName)) {

        ASURA_ASSERTF(false, "Command name %S is already used for a variable.", wszCmdName);
        return xFail;
    }


    pxNodeToAdd->SetRemoveType(eRemove);
    pxNodeToAdd->SetRestrictions(uRestrictions);


    {
        Node *pxPrev = NULL;
        Node *pxNext = s_pxRoot;

        while (pxNext && wcsicmp(pxNodeToAdd->GetName(), pxNext->GetName()) > 0) {

            pxPrev = pxNext;
            pxNext = pxNext->GetNext();
        }

        if (pxPrev) {

            pxPrev->SetNext(pxNodeToAdd);

        } else {

            s_pxRoot = pxNodeToAdd;
        }

        pxNodeToAdd->SetNext(pxNext);
    }


    char szCmdName[128];
    Asura_PrintfToBfr(szCmdName, "%S", 128, true, wszCmdName);
    Node **ppxAllocatedNode = s_xNodeTree.AddNode(Asura_GetHashID(szCmdName));

    ASURA_ASSERT(ppxAllocatedNode, "Failed to allocate new node in hash tree");

    if (ppxAllocatedNode) {

        *ppxAllocatedNode = pxNodeToAdd;
    }


    Asura_DebugVariableSystem::AddCmd(wszCmdName, pxNodeToAdd);


    return pxNodeToAdd ? *pxNodeToAdd : xFail;
}
// match: 0x01006AE0
bool Asura_CommandConsole_CmdList::Remove(const wchar_t *wszCmdName)
{
    if (!wszCmdName || !*wszCmdName) {

        ASURA_ASSERT(false, "Invalid parameter(s) passed to Remove().");
        return false;
    }


    Node *pxNodeToRemove = s_pxRoot;
    while (pxNodeToRemove && wcsicmp(pxNodeToRemove->GetName(), wszCmdName)) {

        pxNodeToRemove = pxNodeToRemove->GetNext();
    }

    if (!pxNodeToRemove) {


        ASURA_ASSERTF(false, "Trying to unregister console command '%S', which doesn't exist.", wszCmdName);
        return false;
    }

    return Remove(pxNodeToRemove);
}

// match: 0x01006C90
bool Asura_CommandConsole_CmdList::Remove(Node *const pxNodeToRemove) {
    ASURA_ASSERT(pxNodeToRemove, "Trying to remove NULL node");

    bool bSuccess = false;

    if (pxNodeToRemove) {

        char szCmdName[128];
        Asura_PrintfToBfr(szCmdName, "%S", 128, true, pxNodeToRemove->GetName());


        bSuccess = s_xNodeTree.DeleteNodeByHash(Asura_GetHashID(szCmdName));

        ASURA_ASSERTF(bSuccess, "Failed to remove command '%s' from hash tree", szCmdName);


        if (bSuccess) {


            if (pxNodeToRemove == s_pxRoot) {

                s_pxRoot = s_pxRoot->GetNext();


            } else {


                Node *pxPrevNode = s_pxRoot;
                while (pxPrevNode && pxPrevNode->GetNext() != pxNodeToRemove) {

                    pxPrevNode = pxPrevNode->GetNext();
                }

                ASURA_ASSERT(pxPrevNode, "Failed to find previous node in internal linked list. Aborting half finished remove operation. Internal linked list and hash tree are now out of sync!");

                if (pxPrevNode) {


                    pxPrevNode->SetNext(pxNodeToRemove->GetNext());

                } else {

                    bSuccess = false;
                }
            }


            if (bSuccess) {


                Asura_DebugVariableSystem::DelCmd(pxNodeToRemove->GetName());


                delete pxNodeToRemove;
            }
        }
    }

    return bSuccess;
}
// match: 0x01007000
void Asura_CommandConsole_CmdList::Node::AddDVSText(wchar_t *wszText, const unsigned int uMaxLength) const
{
}
// match: 0x01007040
void Asura_CommandConsole_CmdList::Node::AddInterogateText(wchar_t *wszText, const unsigned int uMaxLength) const
{
    Asura_StringUtil::Copy(wszText, GetName(), uMaxLength);
}
// match: 0x010070B0
bool Asura_CommandConsole_CmdList::Node_NoParams::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    return m_xCallback.Execute(bHelpReq);
}
// match: 0x01007110
void Asura_CommandConsole_CmdList::Node_NoParams::AddDVSText(wchar_t *wszText, const unsigned int uMaxLength) const
{
    Asura_StringUtil::Copy(wszText, L"+/- To Execute", uMaxLength);
}
// match: 0x01007180
void Asura_CommandConsole_CmdList::Node_NoParams::AddInterogateText(wchar_t *wszText, const unsigned int uMaxLength) const
{
    Asura_PrintfToBfr(wszText, L"? %s", uMaxLength, true, GetName());
}
// match: 0x010071F0
bool Asura_CommandConsole_CmdList::Node_ParamBool::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    bool bParamValue = false;

    if (!*wszParameter || Asura_StringUtil::GetBoolValue(wszParameter, &bParamValue)) {

        const bool bInterrogate = !bHelpReq && !*wszParameter;

        return m_xCallback.Execute(bParamValue, bInterrogate, bHelpReq);

    } else {

        Asura_CommandConsole::Printf(L"%s: ERROR: Invalid parameter (requires a boolean).", GetName());
        return false;
    }
}
// match: 0x01007320
void Asura_CommandConsole_CmdList::Node_ParamBool::AddDVSText(wchar_t *wszText, const unsigned int uMaxLength) const
{
    Asura_StringUtil::Copy(wszText, L"+ On, - Off", uMaxLength);
}
// match: 0x01007390
bool Asura_CommandConsole_CmdList::Node_ParamInt::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    int iParamValue = 0;

    if (!*wszParameter || Asura_StringUtil::GetIntValue(wszParameter, &iParamValue, false)) {

        const bool bInterrogate = !bHelpReq && !*wszParameter;

        return m_xCallback.Execute(iParamValue, bInterrogate, bHelpReq);

    } else {

        Asura_CommandConsole::Printf(L"%s: ERROR: Invalid parameter (requires an integer).", GetName());
        return false;
    }
}
// match: 0x010074D0
bool Asura_CommandConsole_CmdList::Node_ParamUInt::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    int iParamValue = 0;

    if (!*wszParameter || Asura_StringUtil::GetIntValue(wszParameter, &iParamValue, false)) {

        if (*wszParameter && iParamValue < 0) {

            Asura_CommandConsole::Printf(L"%s: ERROR: Parameter cannot be negative.", GetName());
            return false;

        } else {

            const bool bInterrogate = !bHelpReq && !*wszParameter;

            return m_xCallback.Execute(static_cast<unsigned int>(iParamValue), bInterrogate, bHelpReq);
        }

    } else {

        Asura_CommandConsole::Printf(L"%s: ERROR: Invalid parameter (requires an integer).", GetName());
        return false;
    }
}
// match: 0x01007640
bool Asura_CommandConsole_CmdList::Node_ParamFloat::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    float fParamValue = 0.0f;

    if (!*wszParameter || Asura_StringUtil::GetFloatValue(wszParameter, &fParamValue)) {

        const bool bInterrogate = !bHelpReq && !*wszParameter;

        return m_xCallback.Execute(fParamValue, bInterrogate, bHelpReq);

    } else {

        Asura_CommandConsole::Printf(L"%s: ERROR: Invalid parameter (requires a floating-point number).", GetName());
        return false;
    }
}
// match: 0x01007780
bool Asura_CommandConsole_CmdList::Node_ParamString::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    char szBuffer[128];
    const bool bInterrogate = !bHelpReq && !*wszParameter;


    Asura_PrintfToBfr(szBuffer, "%S", 128, true, wszParameter);
    return m_xCallback.Execute(szBuffer, bInterrogate, bHelpReq);
}
// match: 0x010078B0
bool Asura_CommandConsole_CmdList::Node_ParamWString::Execute(const wchar_t *wszParameter, bool bHelpReq) const
{
    const bool bInterrogate = !bHelpReq && !*wszParameter;

    return m_xCallback.Execute(wszParameter, bInterrogate, bHelpReq);
}
// match: 0x01007950
bool Asura_CommandConsole_CmdList::Exec(const wchar_t *wszCmdName, const wchar_t *wszParameter, bool bHelpReq, bool *pbReturnValue)
{
    ASURA_ASSERT(wszCmdName && *wszCmdName && wszParameter, "");


    const Node *pxCmdNode = Find(wszCmdName, false);
    if (!pxCmdNode || !pxCmdNode->IsValid()) {

        return false;
    }


    bool bReturnValue = pxCmdNode->Execute(wszParameter, bHelpReq);

    if (pbReturnValue) { *pbReturnValue = bReturnValue; }

    return true;
}
// match: 0x01007A90
const Asura_CommandConsole_CmdList::Node *Asura_CommandConsole_CmdList::Find(const wchar_t *wszCmdName, bool bAcceptPrefixMatches)
{
    if (bAcceptPrefixMatches) {


        const Node *pxMatchingNode = NULL;

        if (wszCmdName && *wszCmdName) {

            unsigned int uLen = Asura_StringUtil::GetLength(wszCmdName);
            for (const Node *pxNext = s_pxRoot; pxNext; pxNext = pxNext->GetNext()) {

                int iDiff = bAcceptPrefixMatches ? wcsnicmp(wszCmdName, pxNext->GetName(), uLen) : wcsicmp(wszCmdName, pxNext->GetName());
                if (iDiff <= 0) {

                    if (iDiff == 0) { pxMatchingNode = pxNext; }
                    break;
                }
            }
        }
        return pxMatchingNode;

    } else {


        if (wszCmdName && *wszCmdName) {

            char szCmdName[128];
            Asura_PrintfToBfr(szCmdName, "%S", 128, true, wszCmdName);
            Node **ppxMatchingNode = s_xNodeTree.GetDataByHash(Asura_GetHashID(szCmdName));
            if (ppxMatchingNode) { return *ppxMatchingNode; }
        }

        return NULL;
    }
}
// match: 0x01007CF0
const Asura_CommandConsole_CmdList::Node *Asura_CommandConsole_CmdList::Find(const char *szCmdName, bool bAcceptPrefixMatches)
{
    wchar_t awcBuffer[128];
    Asura_PrintfToBfr(awcBuffer, L"%S", 128, true, szCmdName);
    return Find(awcBuffer, bAcceptPrefixMatches);
}
// match: 0x01007DD0
Asura_CommandConsole_CmdList::Node::Node(const wchar_t *wszName, unsigned int uArgClass)
    : Asura_CommandConsole::CmdBase(Asura_CommandConsole::REMOVE_AT_SHUTDOWN, 0, uArgClass)
    , m_pxNext(NULL)
    , m_wszName(NULL)
{
    if (wszName) {

        m_wszName = Asura_StringUtil::Duplicate(wszName);
    }


    ASURA_ASSERT(GetName(), "Node created with NULL name string");
}
// match: 0x01007FA0
Asura_CommandConsole_CmdList::Node::~Node()
{
    delete[] m_wszName;
}

// match: 0x01008060
void Asura_CommandConsole_CmdList::Initialise()
{
    s_pxRoot = NULL;
}
// match: 0x010080A0
void Asura_CommandConsole_CmdList::Reset()
{
    Node *pxNext = NULL;

    for (Node *pxCurrent = s_pxRoot; pxCurrent; pxCurrent = pxNext) {

        pxNext = pxCurrent->GetNext();

        if (pxCurrent->GetRemoveType() == Asura_CommandConsole::REMOVE_AT_RESET) {

            Remove(pxCurrent);
        }
    }
}
// match: 0x01008180
void Asura_CommandConsole_CmdList::Shutdown()
{

    s_xNodeTree.Reset();


    for (Node *pxCur = s_pxRoot; pxCur;) {

        Node *pxNext = pxCur->GetNext();


        Asura_DebugVariableSystem::DelCmd(pxCur->GetName());


        delete pxCur;
        pxCur = pxNext;
    }
    s_pxRoot = NULL;
}




// data: 0x01BAE3F0
Asura_TemplateHashTree<Asura_CommandConsole_VarRepository::Var *> Asura_CommandConsole_VarRepository::s_xVarTree;

// match: 0x01008280
Asura_CommandConsole_VarRepository::Var::Var(wchar_t *wszName, const char *szDesc, bool bReadOnly, bool *pbModified, TYPE eType, Asura_CommandConsole::REMOVE eRemove, const Data &xData, unsigned int uRestrictions)
    : Asura_CommandConsole::VarBase(pbModified, bReadOnly, szDesc, eRemove, uRestrictions)
    , m_xData(xData)
    , m_wszName(wszName)
    , m_eType(eType)

{
    Var *pxPrev = NULL;
    Var *pxNext = s_pxRoot;


    while (pxNext && wcsicmp(m_wszName, pxNext->m_wszName) > 0) {

        pxPrev = pxNext;
        pxNext = pxNext->m_pxNext;
    }

    if (pxPrev) {

        pxPrev->m_pxNext = this;

    } else {

        s_pxRoot = this;
    }
    m_pxNext = pxNext;
}

// match: 0x01008430
Asura_CommandConsole_VarRepository::Var::~Var()
{
    delete[] m_wszName;
    delete[] m_szDesc;

    if (s_pxRoot == this) {


        s_pxRoot = m_pxNext;

    } else {


        Var *pxPrevNode = s_pxRoot;
        while (pxPrevNode->m_pxNext != this) {

            pxPrevNode = pxPrevNode->m_pxNext;
        }


        pxPrevNode->m_pxNext = m_pxNext;
    }
}




// match: 0x01008560
Asura_CommandConsole::VarBase &Asura_CommandConsole_VarRepository::Add(const wchar_t *wszVarName, Var::TYPE eType, const Var::Data &xData, Asura_CommandConsole::REMOVE eRemove, bool bConsoleVarEntity)
{
    Asura_CommandConsole::VarBase &xFail = Asura_CommandConsole::VarBase::GetDummy();

    if (!wszVarName || !*wszVarName || !xData.uPtrVal) {

        ASURA_ASSERT(false, "Invalid parameter(s) passed to AddVar().");
        return xFail;
    }



    wchar_t *wszNameCopy = Asura_StringUtil::Duplicate(wszVarName);

    if (!wszNameCopy) {

        return xFail;
    }


    if (Find(wszNameCopy)) {

        bool bVarRemoved = false;



        if (!bConsoleVarEntity) {





            bVarRemoved = Asura_ClientEntity_ConsoleVar::RemoveOwnedVar(wszVarName, eType, xData, eRemove);
        }


        if (!bVarRemoved) {

            ASURA_ASSERTF(false, "Variable \"%S\" already exists.", wszNameCopy);
            delete[] wszNameCopy;
            return xFail;
        }
    }

    if (Asura_CommandConsole_CmdList::Find(wszNameCopy, false)) {

        ASURA_ASSERTF(false, "Variable name %S is already used for a command.", wszNameCopy);
        delete[] wszNameCopy;
        return xFail;
    }

    Asura_CommandConsole::VarBase *pxNewNodeBase = NULL;








    Var *pxNewNode = Var::Create(wszNameCopy, NULL, false, NULL, eType, eRemove, xData, g_uRestrictFlags, pxNewNodeBase);
    if (!pxNewNode) {

        ASURA_ASSERTF(false, "Couldn't add Var %S.", wszNameCopy);
        return xFail;
    }


    char szVarName[128];
    Asura_PrintfToBfr(szVarName, "%S", 128, true, wszNameCopy);
    Var **ppxAddedNode = s_xVarTree.AddNode(Asura_GetHashID(szVarName));
    s_uVersionCount++;
    if (!ppxAddedNode) {

        ASURA_ASSERTF(false, "Could not add variable with name %s to var tree", szVarName);
        return xFail;
    }

    *ppxAddedNode = pxNewNode;


    Asura_DebugVariableSystem::AddVar(wszNameCopy, pxNewNode);


    return pxNewNodeBase ? *pxNewNodeBase : xFail;
}
// match: 0x01008BD0
void Asura_CommandConsole_VarRepository::UnlinkVar(Var &xVarToUnlink)
{
    const wchar_t *wszVarName = xVarToUnlink.GetName();



    char szVarName[128];
    Asura_PrintfToBfr(szVarName, "%S", 128, true, wszVarName);
    s_xVarTree.DeleteNodeByHash(Asura_GetHashID(szVarName));
    s_uVersionCount++;



    Asura_DebugVariableSystem::DelVar(wszVarName);

}
// match: 0x01008CE0
bool Asura_CommandConsole_VarRepository::Remove(const wchar_t *wszVarName, const bool bRemoveChildren)
{
    if (!wszVarName || !*wszVarName) {

        ASURA_ASSERT(false, "Invalid parameter(s) passed to Remove().");
        return false;
    }

    if (bRemoveChildren) {

        const int iSize = Asura_StringUtil::GetLength(wszVarName);
        Var *pxNodeToRemove = s_pxRoot;
        int iNumRemoved = 0;


        while (pxNodeToRemove) {

            Var *pxNextNode = pxNodeToRemove->GetNext();

            if (!wcsnicmp(pxNodeToRemove->GetName(), wszVarName, iSize)) {

                UnlinkVar(*pxNodeToRemove);
                delete pxNodeToRemove;
                iNumRemoved++;
            }

            pxNodeToRemove = pxNextNode;
        }


        return iNumRemoved > 0;

    } else {

        Var *pxNodeToRemove = s_pxRoot;


        while (pxNodeToRemove && wcsicmp(pxNodeToRemove->GetName(), wszVarName)) {

            pxNodeToRemove = pxNodeToRemove->GetNext();
        }

        if (!pxNodeToRemove) {

            ASURA_ASSERTF(false, "Trying to remove console var '%S', but it doesn't exist.", wszVarName);
            return false;

        } else {


            UnlinkVar(*pxNodeToRemove);
            delete pxNodeToRemove;
            return true;
        }
    }
}
// match: 0x01009090
bool Asura_CommandConsole_VarRepository::IsVarReadOnly(const wchar_t *wszVarName)
{
    const Var *pxVar = Find(wszVarName);
    if (pxVar) {

        return pxVar->IsReadOnly();
    }
    return false;
}
// match: 0x01009100
Asura_CommandConsole_VarRepository::Var *Asura_CommandConsole_VarRepository::Find(const wchar_t *wszVarName)
{

    if (wszVarName && *wszVarName) {

        char szVarName[128];
        Asura_PrintfToBfr(szVarName, "%S", 128, true, wszVarName);
        Var **ppxMatchingVar = s_xVarTree.GetDataByHash(Asura_GetHashID(szVarName));
        if (ppxMatchingVar) { return *ppxMatchingVar; }
    }

    return NULL;
}
// match: 0x01009220
Asura_CommandConsole_VarRepository::Var *Asura_CommandConsole_VarRepository::Find(const char *szVarName)
{
    wchar_t awcBuffer[128];
    Asura_PrintfToBfr(awcBuffer, L"%S", 128, true, szVarName);
    return Find(awcBuffer);
}
// match: 0x010092F0
Asura_CommandConsole_VarRepository::Var *Asura_CommandConsole_VarRepository::Find(const unsigned int uVarNameHash)
{
    if (uVarNameHash) {

        Var **ppxMatchingVar = s_xVarTree.GetDataByHash(uVarNameHash);
        if (ppxMatchingVar) {

            return *ppxMatchingVar;
        }
    }

    return NULL;
}
// match: 0x01009360
void Asura_CommandConsole_VarRepository::Initialise()
{
    s_pxRoot = NULL;
}


// match: 0x010093A0
bool Asura_CommandConsole_VarRepository::GetBoolValue(const char *szVarName)
{



    const Var *pxVar = Find(szVarName);
    if (!pxVar) { return false; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_BOOLEAN, "var %s is not bool type", szVarName);
    if (pxVar->GetType() == Var::TYPE_BOOLEAN) {

        return *pxVar->m_xData.pbData;
    }
    return false;
}
// match: 0x01009500
bool Asura_CommandConsole_VarRepository::GetBoolValue(const unsigned int uHash)
{
    const Var *pxVar = Find(uHash);
    if (!pxVar) { return false; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_BOOLEAN, "var %s is not bool type", pxVar->GetName());
    if (pxVar->GetType() == Var::TYPE_BOOLEAN) {

        return *pxVar->m_xData.pbData;
    }
    return false;
}
// match: 0x01009670
int Asura_CommandConsole_VarRepository::GetIntValue(const char *szVarName)
{



    const Var *pxVar = Find(szVarName);
    if (!pxVar) { return 0; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_INT, "var %s is not int type", szVarName);
    if (pxVar->GetType() == Var::TYPE_INT) {

        return *pxVar->m_xData.piData;
    }
    return 0;
}
// match: 0x010097E0
int Asura_CommandConsole_VarRepository::GetIntValue(const wchar_t *wszVarName)
{










    const Var *pxVar = Find(wszVarName);
    if (!pxVar) { return 0; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_INT, "var %ls is not int type", wszVarName);
    if (pxVar->GetType() == Var::TYPE_INT) {

        return *pxVar->m_xData.piData;
    }
    return 0;
}
// match: 0x01009950
int Asura_CommandConsole_VarRepository::GetIntValue(const unsigned int uHash)
{
    const Var *pxVar = Find(uHash);
    if (!pxVar) { return 0; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_INT, "var %s is not int type", pxVar->GetName());
    if (pxVar->GetType() == Var::TYPE_INT) {

        return *pxVar->m_xData.piData;
    }
    return 0;
}
// match: 0x01009AC0
float Asura_CommandConsole_VarRepository::GetFloatValue(const char *szVarName)
{



    const Var *pxVar = Find(szVarName);
    if (!pxVar) { return 0.0f; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_FLOAT, "var %s is not float type", szVarName);
    if (pxVar->GetType() == Var::TYPE_FLOAT) {

        return *pxVar->m_xData.pfData;
    }
    return 0.0f;
}
// match: 0x01009C30
float Asura_CommandConsole_VarRepository::GetFloatValue(const unsigned int uHash)
{
    const Var *pxVar = Find(uHash);
    if (!pxVar) { return 0.0f; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_FLOAT, "var %s is not float type", pxVar->GetName());
    if (pxVar->GetType() == Var::TYPE_FLOAT) {

        return *pxVar->m_xData.pfData;
    }
    return 0.0f;
}
// match: 0x01009DA0
const wchar_t *Asura_CommandConsole_VarRepository::GetUnicodeStringValue(const char *szVarName)
{


    const Var *pxVar = Find(szVarName);
    if (!pxVar) { return NULL; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_STRING, "var %s is not string type", szVarName);
    if (pxVar->GetType() == Var::TYPE_STRING) {

        return pxVar->m_xData.wszData;
    }
    return NULL;
}
// match: 0x01009F00
const wchar_t *Asura_CommandConsole_VarRepository::GetUnicodeStringValue(const unsigned int uHash)
{
    const Var *pxVar = Find(uHash);
    if (!pxVar) { return NULL; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "var not set???");
    ASURA_ASSERTF(pxVar->GetType() == Var::TYPE_STRING, "var %s is not string type", pxVar->GetName());
    if (pxVar->GetType() == Var::TYPE_STRING) {

        return pxVar->m_xData.wszData;
    }
    return NULL;
}
// match: 0x0100A070
bool Asura_CommandConsole_VarRepository::SetBoolValue(const char *szVarName, bool bValue)
{
    wchar_t awcBuffer[16];
    Asura_PrintfToBfr(awcBuffer, L"%d", 16, true, bValue);
    bool bSetOK = false;
    SetValue(szVarName, awcBuffer, &bSetOK);
    return bSetOK;
}
// match: 0x0100A160
bool Asura_CommandConsole_VarRepository::SetIntValue(const char *szVarName, int iValue)
{
    wchar_t awcBuffer[16];
    Asura_PrintfToBfr(awcBuffer, L"%d", 16, true, iValue);
    bool bSetOK = false;
    SetValue(szVarName, awcBuffer, &bSetOK);
    return bSetOK;
}
// match: 0x0100A250
bool Asura_CommandConsole_VarRepository::SetFloatValue(const char *szVarName, float fValue)
{
    wchar_t awcBuffer[16];
    Asura_PrintfToBfr(awcBuffer, L"%f", 16, true, Asura_Maths::FtoD(fValue));
    bool bSetOK = false;
    SetValue(szVarName, awcBuffer, &bSetOK);
    return bSetOK;
}
// match: 0x0100A350
bool Asura_CommandConsole_VarRepository::SetUnicodeStringValue(const char *szVarName, const wchar_t *wszValue)
{
    bool bSetOK = false;
    SetValue(szVarName, wszValue, &bSetOK);
    return bSetOK;
}

// match: 0x0100A3F0
bool Asura_CommandConsole_VarRepository::ReportValue(const wchar_t *wszVarName)
{
    const Var *pxVar = Find(wszVarName);
    if (!pxVar) { return false; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "");
    switch (pxVar->GetType()) {
        case Var::TYPE_BOOLEAN: {

            Asura_CommandConsole::Printf(L"%s: %s", pxVar->GetName(), *pxVar->m_xData.pbData ? L"true" : L"false");
            break;
        }
        case Var::TYPE_FLOAT: {
            Asura_CommandConsole::Printf(L"%s: %.6f", pxVar->GetName(), Asura_Maths::FtoD(*pxVar->m_xData.pfData));
            break;
        }
        case Var::TYPE_INT: {
            Asura_CommandConsole::Printf(L"%s: %i", pxVar->GetName(), *pxVar->m_xData.piData);
            break;
        }
        case Var::TYPE_STRING: {
            Asura_CommandConsole::Printf(L"%s: %s", pxVar->GetName(), pxVar->m_xData.wszData);
            break;
        }
        default: {
            break;
        }
    }
    return true;
}
// match: 0x0100A5E0
bool Asura_CommandConsole_VarRepository::ReportRange(const wchar_t *wszVarName)
{
    const Var *pxVar = Find(wszVarName);
    if (!pxVar) { return false; }

    ASURA_ASSERT(pxVar->m_xData.uPtrVal, "");
    switch (pxVar->GetType()) {
        case Var::TYPE_BOOLEAN: {

            Asura_CommandConsole::Printf(L"Allowed range of %s: true or false (can also use 0 or 1)", pxVar->GetName());
            break;
        }
        case Var::TYPE_FLOAT: {

            Asura_CommandConsole::Printf(L"Allowed range of %s: [%.1f,%.1f]", pxVar->GetName(), Asura_Maths::FtoD(pxVar->m_xData.fLowerLimit), Asura_Maths::FtoD(pxVar->m_xData.fUpperLimit));
            break;
        }
        case Var::TYPE_INT: {

            Asura_CommandConsole::Printf(L"Allowed range of %s: [%i,%i]", pxVar->GetName(), pxVar->m_xData.iLowerLimit, pxVar->m_xData.iUpperLimit);
            break;
        }
        case Var::TYPE_STRING: {
            Asura_CommandConsole::Printf(L"Allowed length of %s: %d characters", pxVar->GetName(), pxVar->m_xData.uBfrSize - 1);
            break;
        }
        default: {
            break;
        }
    }



    return true;
}
// match: 0x0100A7C0
void Asura_CommandConsole_VarRepository::Reset()
{
    for (Var *pxCur = s_pxRoot; pxCur;) {

        Var *pxNext = pxCur->GetNext();

        if (pxCur->GetRemoveType() == Asura_CommandConsole::REMOVE_AT_RESET) {


            char szVarName[128];
            Asura_PrintfToBfr(szVarName, "%S", 128, true, pxCur->GetName());
            s_xVarTree.DeleteNodeByHash(Asura_GetHashID(szVarName));


            Asura_DebugVariableSystem::DelVar(pxCur->GetName());



            delete pxCur;
        }

        pxCur = pxNext;
    }

    s_uVersionCount++;
}

// match: 0x0100A9A0
bool Asura_CommandConsole_VarRepository::SetValue(const wchar_t *wszVarName, const wchar_t *wszValue, bool *pbSetOK)
{
    Var *pxVar = Find(wszVarName);
    if (!pxVar) { return false; }
    if (pxVar->IsReadOnly()) {

        ASURA_ASSERTF(false, "can't set value of %S as it's a read-only var", wszValue);
        return false;
    }

    Var::Data &xData = pxVar->m_xData;
    bool bError = false;
    bool bOutOfRange = false;
    bool bModified = false;

    const wchar_t *wszTypeDesc = NULL;
    const wchar_t *wszExactErr = L"invalid";

    switch (pxVar->GetType()) {
        case Var::TYPE_BOOLEAN: {
            bool bValue;

            wszTypeDesc = L"boolean";

            if (!Asura_StringUtil::GetBoolValue(wszValue, &bValue)) {

                bError = true;

            } else {


                if (*pxVar->m_xData.pbData != bValue) {

                    bModified = true;
                    *pxVar->m_xData.pbData = bValue;
                }
            }
            break;
        }
        case Var::TYPE_FLOAT: {
            float fValue;

            bError = true;
            wszTypeDesc = L"floating point";


            if (Asura_StringUtil::GetFloatValue(wszValue, &fValue)) {

                if (fValue >= xData.fLowerLimit && fValue <= xData.fUpperLimit) {

                    if (*xData.pfData != fValue) {

                        *xData.pfData = fValue;
                        bModified = true;
                    }
                    bError = false;

                } else {

                    wszExactErr = L"outside permitted range";
                    bOutOfRange = true;
                }
            }
            break;
        }
        case Var::TYPE_INT: {
            int iValue;

            bError = true;
            wszTypeDesc = L"integer";


            if (Asura_StringUtil::GetIntValue(wszValue, &iValue)) {

                if (xData.iLowerLimit <= iValue && iValue <= xData.iUpperLimit) {

                    if (*xData.piData != iValue) {

                        *xData.piData = iValue;
                        bModified = true;
                    }
                    bError = false;

                } else {

                    wszExactErr = L"outside permitted range";
                    bOutOfRange = true;
                }
            }
            break;
        }
        case Var::TYPE_STRING: {


            unsigned int uLen = Asura_StringUtil::GetLength(wszValue);




            wszValue = Asura_StringUtil::StripQuotes(wszValue, &uLen);



            if (uLen + 1 > xData.uBfrSize) {

                uLen = xData.uBfrSize - 1;
                bError = true;
                wszTypeDesc = L"string";
                wszExactErr = L"too long";
                bOutOfRange = true;
            }
            bModified = wcsncmp(xData.wszData, wszValue, uLen) != 0;
            wcsncpy(xData.wszData, wszValue, uLen);
            xData.wszData[uLen] = L'\0';
            break;
        }
        case Var::TYPE_INVALID: {


            wszTypeDesc = L"Var::Invalid";
            wszExactErr = L"Trying to set data to an invalid Var Type.";
            bError = true;
        }
    }


    if (bError) {

        if (pxVar->GetType() == Var::TYPE_STRING) {

            Asura_CommandConsole::Printf(L"Truncated setting of %s variable '%s' because value specified was %s.", wszTypeDesc, wszVarName, wszExactErr);

        } else {

            Asura_CommandConsole::Printf(L"Could not set %s variable '%s' because value specified was %s.", wszTypeDesc, wszVarName, wszExactErr);
        }

        if (bOutOfRange) {

            ReportRange(wszVarName);
        }
    }


    if (bModified) {

        pxVar->SetModified();
    }

    if (pbSetOK) { *pbSetOK = !bError; }
    return true;
}
// match: 0x0100AED0
bool Asura_CommandConsole_VarRepository::SetValue(const char *szVarName, const wchar_t *wszValue, bool *pbSetOK)
{
    wchar_t awcBuffer[128];
    Asura_PrintfToBfr(awcBuffer, L"%S", 128, true, szVarName);
    return SetValue(awcBuffer, wszValue, pbSetOK);
}
// match: 0x0100AFB0
void Asura_CommandConsole_VarRepository::Shutdown()
{

    s_xVarTree.Reset();

    s_uVersionCount++;


    while (s_pxRoot) {


        Asura_DebugVariableSystem::DelVar(s_pxRoot->GetName());


        delete s_pxRoot;
    }
}










// match: 0x0100B2F0
static const wchar_t *GetNextCommandOrVariable(const bool bForceFirstCompletion, bool &bHadAnyMatches, bool &bUsingTabCompletionBuffer, unsigned int &uRootLen, bool bReverse)
{
    const wchar_t *szRoot;
    unsigned int uInputBufferLenExclWspace;

    for (uInputBufferLenExclWspace = Asura_StringUtil::GetLength(g_wszConsoleInputBuffer); uInputBufferLenExclWspace;
         uInputBufferLenExclWspace--) {

        if (!iswspace(g_wszConsoleInputBuffer[uInputBufferLenExclWspace - 1])) {

            break;
        }
    }




    uRootLen = Asura_StringUtil::GetLength(g_wszTabCompletionBuffer);
    if (uRootLen) {

        szRoot = g_wszTabCompletionBuffer;
        bUsingTabCompletionBuffer = true;

    } else {

        uRootLen = uInputBufferLenExclWspace;
        if (uRootLen) {

            szRoot = g_wszConsoleInputBuffer;
            bUsingTabCompletionBuffer = false;

        } else {

            return NULL;
        }
    }

    const wchar_t *wszCmdCompletion = NULL;
    const wchar_t *wszVarCompletion = NULL;
    const wchar_t *wszCompletion = NULL;


    for (const Asura_CommandConsole_CmdList::Node *pxNext = Asura_CommandConsole_CmdList::GetRootNode();
         (bReverse || !wszCmdCompletion) && pxNext;
         pxNext = pxNext->GetNext()) {


        if (Asura_CommandConsole_Restrictions::IsAllowedInConsole(pxNext->GetRestrictions())) {


            if (!szRoot || !wcsnicmp(pxNext->GetName(), szRoot, uRootLen)) {




                int iCompare = wcsnicmp(pxNext->GetName(), g_wszConsoleInputBuffer, uInputBufferLenExclWspace);
                if (bReverse) { iCompare = -iCompare; }

                if (iCompare > 0 || bForceFirstCompletion || !bUsingTabCompletionBuffer) {

                    wszCmdCompletion = pxNext->GetName();
                }
                bHadAnyMatches = true;
            }
        }
    }


    for (const Asura_CommandConsole_VarRepository::Var *pxNext = Asura_CommandConsole_VarRepository::GetRootNode();
         (bReverse || !wszVarCompletion) && pxNext;
         pxNext = pxNext->GetNext()) {


        if (Asura_CommandConsole_Restrictions::IsAllowedInConsole(pxNext->GetRestrictions())) {


            if (!szRoot || !wcsnicmp(pxNext->GetName(), szRoot, uRootLen)) {




                int iCompare = wcsnicmp(pxNext->GetName(), g_wszConsoleInputBuffer, uInputBufferLenExclWspace);
                if (bReverse) { iCompare = -iCompare; }

                if (iCompare > 0 || bForceFirstCompletion || !bUsingTabCompletionBuffer) {

                    wszVarCompletion = pxNext->GetName();
                }
                bHadAnyMatches = true;
            }
        }
    }


    if (!wszCmdCompletion && wszVarCompletion) {

        wszCompletion = wszVarCompletion;
    }


    if (!wszVarCompletion && wszCmdCompletion) {

        wszCompletion = wszCmdCompletion;
    }


    if (wszVarCompletion && wszCmdCompletion) {

        int iCompare = wcsnicmp(wszVarCompletion, wszCmdCompletion, 128);
        if (bReverse) { iCompare = -iCompare; }
        if (iCompare < 0) {

            wszCompletion = wszVarCompletion;

        } else {

            wszCompletion = wszCmdCompletion;
        }
    }

    return wszCompletion;
}
// match: 0x0100B080
static void AttemptTabCompletion(bool bForceFirstCompletion)
{

    bool bUsingTabCompletionBuffer = false;


    bool bHadAnyMatches = false;


    unsigned int uRootLen;



    const bool bReverse = Asura_Input::CheckKeyModifiers(1, 0);









    const wchar_t *wszCompletion = GetNextCommandOrVariable(bForceFirstCompletion, bHadAnyMatches, bUsingTabCompletionBuffer, uRootLen, bReverse);

    if (wszCompletion) {

        if (!bUsingTabCompletionBuffer) {

            wcscpy(g_wszTabCompletionBuffer, g_wszConsoleInputBuffer);
            g_wszTabCompletionBuffer[uRootLen] = L'\0';
        }



        unsigned int uIndexOfLastDot = uRootLen;
        while (wszCompletion[uIndexOfLastDot] && wszCompletion[uIndexOfLastDot] != L'.') {

            uIndexOfLastDot++;
            if (!wszCompletion[uIndexOfLastDot]) {



                uIndexOfLastDot++;
                break;
            }
        }

        bool bMoveCursorToEnd = g_uConsoleInputCursorPosition == Asura_StringUtil::GetLength(g_wszConsoleInputBuffer);




        const unsigned int uMaxLength = Asura_Maths::Min<unsigned int>(uIndexOfLastDot + 1, 128);
        unsigned int uNewLen = Asura_PrintfToBfr(g_wszConsoleInputBuffer, L"%s ", uMaxLength, true, wszCompletion);

        if (bMoveCursorToEnd) {

            g_uConsoleInputCursorPosition = uNewLen;
        }

    } else {

        if (bUsingTabCompletionBuffer && bHadAnyMatches) {



            AttemptTabCompletion(true);
        }
    }



}
// match: 0x0100B810
static void ClearConsole()
{
    if (g_pxIO->CanArchiveOutput()) {

        g_pxIO->ClearOutput();

    } else {

        g_uConsoleNumLinesUsed = 0;
        g_pxIO->SetFirstLineToDisplay(0);
    }
}
// match: 0x0100B790
static bool ConsoleCmd_Clear(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Clear");
        Asura_CommandConsole::Printf(L"    Clears the console.");

    } else {

        ClearConsole();
    }
    return true;
}
// match: 0x0100B8D0
static bool ConsoleCmd_Help(const wchar_t *wszCmd, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Help");
        Asura_CommandConsole::Printf(L"    Describes how to use the console.");

    } else if (bInterrogate) {

        Asura_CommandConsole::Printf(L"How to use the console:");
        Asura_CommandConsole::Printf(L"");
        Asura_CommandConsole::Printf(L"    Type 'listcmds' for a list of all available commands.");
        Asura_CommandConsole::Printf(L"    Type 'listcmds <prefix>' for a list of commands beginning with <prefix>.");
        Asura_CommandConsole::Printf(L"    Type 'help <command>' or '? <command>' for help with a specific command.");
        Asura_CommandConsole::Printf(L"    Type '<command> [<parameter>]' to execute a command.");
        Asura_CommandConsole::Printf(L"");
        Asura_CommandConsole::Printf(L"    Type 'listvars' for a list of all available variables.");
        Asura_CommandConsole::Printf(L"    Type 'listvars <prefix>' for a list of variables beginning with <prefix>.");
        Asura_CommandConsole::Printf(L"    Type '<var name>' to view the value of a variable.");
        Asura_CommandConsole::Printf(L"    Type '<var name> <value>' to set the value of a variable.");

    } else {

        if (!Asura_CommandConsole_CmdList::Exec(wszCmd, L"", true, NULL)) {


            Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(wszCmd);
            if (pxVar) {

                if (pxVar->GetHelpText()) {

                    Asura_CommandConsole::Printf(L"%S", pxVar->GetHelpText());

                } else {

                    Asura_CommandConsole::Printf("no help available for var %S", wszCmd);
                }
                if (pxVar->IsReadOnly()) {

                    Asura_CommandConsole::Printf("var is read-only");

                } else {

                    Asura_CommandConsole_VarRepository::ReportRange(wszCmd);
                }

            } else {

                Asura_CommandConsole::Printf(L"Command '%s' not found.", wszCmd);
                return false;
            }
        }
    }
    return true;
}
// match: 0x0100BB20
static bool ConsoleCmd_ListCmds(const wchar_t *wszPrefix, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"ListCmds [<prefix>]");
        Asura_CommandConsole::Printf(L"    Lists all available console commands. If the prefix");
        Asura_CommandConsole::Printf(L"    parameter is specified then only commands beginning");
        Asura_CommandConsole::Printf(L"    with that string are listed.");

    } else {

        const Asura_CommandConsole_CmdList::Node *pxNext = Asura_CommandConsole_CmdList::GetRootNode();
        if (pxNext) {

            const unsigned int uPrefixLen = Asura_StringUtil::GetLength(wszPrefix);

            bool bFoundAny = false;

            Asura_CommandConsole::Printf(L"Available console commands:");
            for (; pxNext; pxNext = pxNext->GetNext()) {



                if (uPrefixLen && wcsnicmp(pxNext->GetName(), wszPrefix, uPrefixLen)) {

                    continue;
                }


                if (!Asura_CommandConsole_Restrictions::IsAllowedInConsole(pxNext->GetRestrictions())) {

                    continue;
                }

                Asura_CommandConsole::Printf(L"    %s", pxNext->GetName());
                bFoundAny = true;
            }

            if (!bFoundAny) {

                ASURA_ASSERT(uPrefixLen, "");
                Asura_CommandConsole::Printf(L"    [none found matching specified prefix]");
            }

        } else {

            Asura_CommandConsole::Printf(L"No commands available.");
        }
    }
    return true;
}
// match: 0x0100BD10
static bool ConsoleCmd_ListVars(const wchar_t *wszPrefix, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"ListVars [<prefix>]");
        Asura_CommandConsole::Printf(L"    Lists all available variables. If the prefix");
        Asura_CommandConsole::Printf(L"    parameter is specified then only variables beginning");
        Asura_CommandConsole::Printf(L"    with that string are listed.");

    } else {

        const Asura_CommandConsole_VarRepository::Var *pxNext = Asura_CommandConsole_VarRepository::GetRootNode();
        bool bVariablesAvailable = pxNext != NULL;
        if (pxNext) {

            const unsigned int uPrefixLen = Asura_StringUtil::GetLength(wszPrefix);

            bool bFoundAny = false;

            Asura_CommandConsole::Printf(L"Available variables:");
            for (; pxNext; pxNext = pxNext->GetNext()) {



                if (uPrefixLen && wcsnicmp(pxNext->GetName(), wszPrefix, uPrefixLen)) {

                    continue;
                }


                if (!Asura_CommandConsole_Restrictions::IsAllowedInConsole(pxNext->GetRestrictions())) {

                    continue;
                }

                Asura_CommandConsole::Printf(L"    %s", pxNext->GetName());
                bFoundAny = true;
            }

            if (!bFoundAny) {

                if (uPrefixLen) {

                    Asura_CommandConsole::Printf(L"    [none found matching specified prefix]");

                } else {

                    bVariablesAvailable = false;
                }
            }
        }

        if (!bVariablesAvailable) {

            Asura_CommandConsole::Printf(L"No variables available.");
        }
    }
    return true;
}
// match: 0x0100BED0
static bool ConsoleCmd_FontScale(float fSize, bool bInterrogate, bool bHelp)
{
    const float fMINFONTSCALE = 0.1f;
    const float fMAXFONTSCALE = 10.0f;

    if (bHelp) {

        Asura_CommandConsole::Printf(L"FontScale <float size>");
        Asura_CommandConsole::Printf(L"    changes the console font scale. Must be between %.1f and %.1f.", fMINFONTSCALE, fMAXFONTSCALE);

    } else if (bInterrogate) {

        Asura_CommandConsole::Printf(L"    current font scale is %.2f.", Asura_Maths::FtoD(Asura_CommandConsole::GetFontScale()));

    } else {

        if (fSize >= fMINFONTSCALE && fSize <= fMAXFONTSCALE) {

            Asura_CommandConsole::SetFontScale(fSize);

        } else {

            Asura_CommandConsole::Printf(L"value must be between %.2f and %.2f.", fMINFONTSCALE, fMAXFONTSCALE);
            return false;
        }
    }
    return true;
}

// match: 0x0100C020
static bool ConsoleCmd_Run(const wchar_t *wszFileName, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf(L"Run");
        Asura_CommandConsole::Printf(L"    Runs the batch file with the specified file name.");

    } else if (wcslen(wszFileName) > 0) {

        const int iBufferSize = 127;
        char szFileName[iBufferSize];
        Asura_PrintfToBfr(szFileName, "%S", iBufferSize, true, wszFileName);

        const int iFileHandle = Asura_FileAccess::Open(szFileName, false, false);
        if (iFileHandle != -1) {

            char szBuffer[iBufferSize];
            wchar_t wszBuffer[iBufferSize];

            while (Asura_FileAccess::ReadLine(iFileHandle, szBuffer, iBufferSize)) {

                Asura_PrintfToBfr(wszBuffer, L"%S", iBufferSize, true, szBuffer);
                ParseCommandBuffer(wszBuffer, true, false, NULL, NULL, 1);
            }

            Asura_FileAccess::Close(iFileHandle, NULL, false);

        } else {

            Asura_CommandConsole::Printf(L"Run");
            Asura_CommandConsole::Printf(L"    Could not find the specified file.");
        }

        return true;
    }

    return false;
}


// match: 0x0100E500
static bool ConsoleCmd_OpenDVS(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Enter the debug variable system inteface.");

    } else {

        Asura_CommandConsole::Hide(false, false);
        Asura_DebugVariableSystem::OpenDisplayDVS();
    }
    return true;
}



// match: 0x0100C250
static void EmptyInputBuffer()
{
    g_wszConsoleInputBuffer[0] = L'\0';
    g_uConsoleInputCursorPosition = 0;
}
// match: 0x0100C2A0
static void EmptyTabCompletionBuffer()
{
    g_wszTabCompletionBuffer[0] = L'\0';
}
// match: 0x0100CA40
static void MoveInputBufferIntoHistory()
{
    if (g_uConsoleNumInputHistoryLines) {



        if (g_uConsoleFirstInputHistoryLine) {

            g_uConsoleFirstInputHistoryLine--;

        } else {

            g_uConsoleFirstInputHistoryLine = CONSOLE_INPUT_HISTORY_MAX_LINES - 1;
        }


        ASURA_ASSERT(g_uConsoleNumInputHistoryLines <= CONSOLE_INPUT_HISTORY_MAX_LINES, "");
        if (g_uConsoleNumInputHistoryLines < CONSOLE_INPUT_HISTORY_MAX_LINES) {

            g_uConsoleNumInputHistoryLines++;
        }

    } else {

        g_uConsoleNumInputHistoryLines = 1;
        g_uConsoleFirstInputHistoryLine = 0;
    }


    wcscpy(g_awszConsoleInputHistory[g_uConsoleFirstInputHistoryLine], g_wszConsoleInputBuffer);


    g_iConsoleCurInputHistoryEntry = -1;
}





// match: 0x0100C2E0
static bool ParseCommandBuffer(const wchar_t *wszCmdBfr, bool bEcho, bool bInputFromConsole, bool *pbReturnValue, void (__cdecl *pfnOutputCallback)(const wchar_t *), unsigned int uRestriction)
{
    while (*wszCmdBfr) {

        if (*wszCmdBfr != L' ' && *wszCmdBfr != L'\t') {

            break;
        }
        wszCmdBfr++;
    }

    int ilen = Asura_StringUtil::GetLength(wszCmdBfr);

    if (ilen < 1) {


        return false;
    }

    if (ilen > 2 && wszCmdBfr[0] == L'\\' && wszCmdBfr[1] == L'\\') {


        return false;
    }



    if (ilen >= 128) {

        ASURA_ASSERT(false, "");
        return false;
    }
    void (__cdecl *pfnOutputOverrideBackup)(const wchar_t *) = g_pfnOutputOverride;
    g_pfnOutputOverride = pfnOutputCallback;

    wchar_t wszCommandName[128];
    wchar_t wszParameter[128];


    if (bEcho) {

        Asura_CommandConsole::Printf(L"> %s", wszCmdBfr);
    }

    {
        enum PARSESTATE {
            PARSESTATE_BEFORE_CMD,
            PARSESTATE_INSIDE_CMD,
            PARSESTATE_BETWEEN_CMD_AND_VALUE,
            PARSESTATE_INSIDE_PARAMETER
        };



        PARSESTATE eParseState = PARSESTATE_BEFORE_CMD;
        wchar_t *wszCmdOut = wszCommandName;
        wchar_t *wszParamOut = wszParameter;

        for (unsigned int u = 0; u < 127 && wszCmdBfr[u]; u++) {

            const wchar_t wNext = wszCmdBfr[u];

            switch (eParseState) {
                case PARSESTATE_BEFORE_CMD:

                    if (iswspace(wNext)) { // RULE-EXCEPTION: R17, the target has an empty true branch



                    } else {

                        *wszCmdOut++ = wNext;
                        eParseState = PARSESTATE_INSIDE_CMD;
                    }
                    break;
                case PARSESTATE_INSIDE_CMD:


                    if (iswspace(wNext)) {

                        eParseState = PARSESTATE_BETWEEN_CMD_AND_VALUE;

                    } else {

                        *wszCmdOut++ = wNext;
                    }
                    break;
                case PARSESTATE_BETWEEN_CMD_AND_VALUE:

                    if (iswspace(wNext)) { // RULE-EXCEPTION: R17, the target has an empty true branch



                    } else {

                        *wszParamOut++ = wNext;
                        eParseState = PARSESTATE_INSIDE_PARAMETER;
                    }
                    break;
                case PARSESTATE_INSIDE_PARAMETER:

                    *wszParamOut++ = wNext;
                    break;
                default:

                    ASURA_ASSERT(false, "Invalid syntax position.");
            }

        }

        *wszCmdOut = L'\0';
        *wszParamOut = L'\0';
    }

    bool bValid = false;


    if (wszCommandName[0]) {


        Asura_StringUtil::StripWhitespace(wszParameter, 3);


        const Asura_CommandConsole_CmdList::Node *pxCmd = Asura_CommandConsole_CmdList::Find(wszCommandName, false);
        if (pxCmd) {


            if (Asura_CommandConsole_Restrictions::IsAllowed(uRestriction, pxCmd->GetRestrictions())) {

                bValid = Asura_CommandConsole_CmdList::Exec(wszCommandName, wszParameter, false, pbReturnValue);
            }
        }


        if (!bValid) {


            const Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(wszCommandName);
            if (pxVar) {


                if (Asura_CommandConsole_Restrictions::IsAllowed(uRestriction, pxVar->GetRestrictions())) {

                    if (wszParameter[0]) {

                        if (Asura_CommandConsole_VarRepository::IsVarReadOnly(wszCommandName)) {

                            bValid = true;
                            Asura_CommandConsole::Printf(L"Variable '%s' is read-only.", wszCommandName);

                        } else {

                            bValid = Asura_CommandConsole_VarRepository::SetValue(wszCommandName, wszParameter, pbReturnValue);
                        }

                    } else {

                        bValid = Asura_CommandConsole_VarRepository::ReportValue(wszCommandName);
                        if (pbReturnValue) { *pbReturnValue = bValid; }
                    }
                }
            }
        }


        if (!bValid) {

            if (g_pfnOutputOverride) {

                ASURA_ASSERTF(false, "Invalid command or variable '%S'.", wszCommandName);

            } else {

                Asura_CommandConsole::Printf(L"Invalid command or variable '%s'.", wszCommandName);
            }
        }

        if (bInputFromConsole) {

            MoveInputBufferIntoHistory();

            EmptyInputBuffer();
            EmptyTabCompletionBuffer();
        }

    } else {

        Asura_CommandConsole::Printf(L"Syntax error: command \"%ls\" found.", wszCmdBfr);
        bValid = false;
    }

    g_pfnOutputOverride = pfnOutputOverrideBackup;
    return bValid;
}
// match: 0x0100CB90
static void ShowConsole()
{
    ASURA_ASSERT(!g_bConsoleDown, "");

    g_bConsoleDown = true;
    g_pxIO->SetDown(true, false);
}
// match: 0x0100CC60
static void UpdateOutputBufferStateForNewLine()
{
    if (!g_uConsoleNumLinesUsed) {

        g_uConsoleNumLinesUsed = 1;
        g_uConsoleFirstLineUsed = 0;
        g_uConsoleLastLineUsed = 0;

    } else if (g_uConsoleNumLinesUsed == ASURA_COMMAND_CONSOLE_MAX_LINES) {



        ASURA_ASSERT(g_uConsoleLastLineUsed + 1 == g_uConsoleFirstLineUsed || (!g_uConsoleFirstLineUsed && ASURA_COMMAND_CONSOLE_MAX_LINES - 1 == g_uConsoleLastLineUsed), "");


        g_uConsoleFirstLineUsed++;
        if (g_uConsoleFirstLineUsed == ASURA_COMMAND_CONSOLE_MAX_LINES) {

            g_uConsoleFirstLineUsed = 0;
        }


        g_uConsoleLastLineUsed++;
        if (g_uConsoleLastLineUsed == ASURA_COMMAND_CONSOLE_MAX_LINES) {

            g_uConsoleLastLineUsed = 0;
        }



        ASURA_ASSERT(g_uConsoleLastLineUsed + 1 == g_uConsoleFirstLineUsed || (!g_uConsoleFirstLineUsed && ASURA_COMMAND_CONSOLE_MAX_LINES - 1 == g_uConsoleLastLineUsed), "");

    } else {


        ASURA_ASSERT(g_uConsoleNumLinesUsed < ASURA_COMMAND_CONSOLE_MAX_LINES, "");
        g_uConsoleNumLinesUsed++;


        g_uConsoleLastLineUsed++;
        if (g_uConsoleLastLineUsed == ASURA_COMMAND_CONSOLE_MAX_LINES) {

            g_uConsoleLastLineUsed = 0;
        }
    }
}
// match: 0x0100CEF0
static void UseInputHistoryEntry(INPUT_HISTORY_DELTA eDelta)
{
    if (!g_uConsoleNumInputHistoryLines) {


        return;
    }

    if (g_iConsoleCurInputHistoryEntry == -1) {

        if (eDelta == INPUT_HISTORY_DELTA_BACK) {

            g_iConsoleCurInputHistoryEntry = g_uConsoleFirstInputHistoryLine;

        } else {

            g_iConsoleCurInputHistoryEntry = g_uConsoleFirstInputHistoryLine + g_uConsoleNumInputHistoryLines - 1;
            if (static_cast<unsigned int>(g_iConsoleCurInputHistoryEntry) >= CONSOLE_INPUT_HISTORY_MAX_LINES) {

                g_iConsoleCurInputHistoryEntry -= CONSOLE_INPUT_HISTORY_MAX_LINES;
            }
        }

    } else {

        ASURA_ASSERT(g_iConsoleCurInputHistoryEntry >= 0, "");

        if (eDelta == INPUT_HISTORY_DELTA_BACK) {

            unsigned int uLastEntry = g_uConsoleFirstInputHistoryLine + g_uConsoleNumInputHistoryLines - 1;
            if (uLastEntry >= CONSOLE_INPUT_HISTORY_MAX_LINES) {

                uLastEntry -= CONSOLE_INPUT_HISTORY_MAX_LINES;
            }

            if (static_cast<unsigned int>(g_iConsoleCurInputHistoryEntry) == uLastEntry) {

                g_iConsoleCurInputHistoryEntry = -1;

            } else {

                g_iConsoleCurInputHistoryEntry++;
                if (static_cast<unsigned int>(g_iConsoleCurInputHistoryEntry) >= CONSOLE_INPUT_HISTORY_MAX_LINES) {

                    g_iConsoleCurInputHistoryEntry = 0;
                }
            }

        } else {

            if (static_cast<unsigned int>(g_iConsoleCurInputHistoryEntry) == g_uConsoleFirstInputHistoryLine) {

                g_iConsoleCurInputHistoryEntry = -1;

            } else {

                g_iConsoleCurInputHistoryEntry--;
                if (g_iConsoleCurInputHistoryEntry < 0) {

                    g_iConsoleCurInputHistoryEntry = CONSOLE_INPUT_HISTORY_MAX_LINES - 1;
                }
            }
        }
    }

    if (g_iConsoleCurInputHistoryEntry == -1) {

        EmptyInputBuffer();

    } else {

        wcscpy(g_wszConsoleInputBuffer, g_awszConsoleInputHistory[g_iConsoleCurInputHistoryEntry]);
        g_uConsoleInputCursorPosition = Asura_StringUtil::GetLength(g_wszConsoleInputBuffer);
    }

    EmptyTabCompletionBuffer();
}


// match: 0x0100D120
bool Asura_CommandConsole_Restrictions::IsAllowedInDVS(unsigned int uRestriction)
{
    unsigned int uAllowedFlags = 2;
    if (g_bAllowGUIMenuFromDVS) {

        uAllowedFlags |= 4;
    }
    return (uRestriction & uAllowedFlags) != 0;
}

// match: 0x0100D180
void Asura_CommandConsole_Restrictions::SetAllowDVSInConsole(bool bAllow)
{
    g_bAllowDVSFromConsole = bAllow;
}
// match: 0x0100D1C0
bool Asura_CommandConsole_Restrictions::GetAllowDVSInConsole() {
    return g_bAllowDVSFromConsole;
}
// match: 0x0100D200
void Asura_CommandConsole_Restrictions::SetAllowGUIMenuInDVS(bool bAllow) {
    g_bAllowGUIMenuFromDVS = bAllow;
}
// match: 0x0100D240
bool Asura_CommandConsole_Restrictions::GetAllowGUIMenuInDVS() {
    return g_bAllowGUIMenuFromDVS;
}


// match: 0x0100D280
bool Asura_CommandConsole_Restrictions::IsAllowedInConsole(unsigned int uRestriction)
{
    unsigned int uAllowedFlags = 1;

    if (g_bAllowDVSFromConsole) {

        uAllowedFlags |= 2;
        if (g_bAllowGUIMenuFromDVS) {

            uAllowedFlags |= 4;
        }
    }

    return (uRestriction & uAllowedFlags) != 0;
}
// match: 0x0100D300
bool Asura_CommandConsole_Restrictions::IsAllowed(unsigned int uActiveRestriction, unsigned int uCmdOrVarRestriction)
{
    switch (uActiveRestriction) {
        case 1: {


            return IsAllowedInConsole(uCmdOrVarRestriction);
        }
        case 2: {


            return IsAllowedInDVS(uCmdOrVarRestriction);
        }
        case 4: {


            return (uCmdOrVarRestriction & 4) != 0;
        }
    }

    return true;


}
// match: 0x0100D3B0
void Asura_CommandConsole::TimedShowOutputLine(float fDuration)
{
    if (fDuration <= 0.0f) { return; }
    if (IsConsoleDown()) { return; }

    if (g_uNumTimedLines < 14) {


        g_afLineTimers[g_uNumTimedLines] = fDuration;
        g_uNumTimedLines++;
        g_pxIO->SetPartiallyDown(g_uNumTimedLines, false);

    } else {


        float fMin = LargeFloat;
        int iBest = 0;
        for (unsigned int i = 0; i < 14; i++) {

            if (g_afLineTimers[i] < fMin) {

                fMin = g_afLineTimers[i];
                iBest = i;
            }
        }

        if (fDuration > fMin) {

            g_afLineTimers[iBest] = fMin;
        }
    }

}
// match: 0x0100D510
void Asura_CommandConsole::UpdateLineTimers()
{
    if (!g_uNumTimedLines) { return; }

    unsigned int uInitialLines = g_uNumTimedLines;
    float fTime = Asura_Timers::GetFrameTime();

    for (unsigned int u = 0; u < g_uNumTimedLines; u++) {

        g_afLineTimers[u] -= fTime;
        if (g_afLineTimers[u] <= 0.0f) {


            g_afLineTimers[u] = g_afLineTimers[g_uNumTimedLines - 1];
            g_uNumTimedLines--;
            u--;
        }
    }

    if (uInitialLines != g_uNumTimedLines) {


        g_pxIO->SetPartiallyDown(g_uNumTimedLines, false);
    }
}
// match: 0x0100D650
void Asura_CommandConsole::ResetLineTimers()
{
    g_uNumTimedLines = 0;
}
// match: 0x0100D690
float Asura_CommandConsole::GetBottomY()
{
    ASURA_ASSERT(g_pxIO, "");
    return g_pxIO->GetBottomY();
}




// match: 0x0100D750
Asura_DebugVariableSystem::DVS_Item::DVS_Item(wchar_t *wszName, Asura_CommandConsole_VarRepository::Var *pxVariable, Asura_CommandConsole_CmdList::Node *pxCommand)
    : m_wszName(wszName)
    , m_pxVariable(pxVariable)
    , m_pxCommand(pxCommand)
{
    DVS_Item *pxPrev = NULL;
    DVS_Item *pxNext = s_pxRootDVSItem;


    while (pxNext && wcsicmp(m_wszName, pxNext->m_wszName) > 0) {

        pxPrev = pxNext;
        pxNext = pxNext->m_pxNext;
    }

    if (pxPrev) {

        pxPrev->m_pxNext = this;

    } else {

        s_pxRootDVSItem = this;
    }
    m_pxNext = pxNext;
}
// match: 0x0100D840
Asura_DebugVariableSystem::DVS_Item::~DVS_Item()
{
    if (s_pxRootDVSItem == this) {


        s_pxRootDVSItem = m_pxNext;

    } else {


        DVS_Item *pxPrevNode = s_pxRootDVSItem;
        while (pxPrevNode->m_pxNext != this) {

            pxPrevNode = pxPrevNode->m_pxNext;
        }


        pxPrevNode->m_pxNext = m_pxNext;
    }
    delete[] m_wszName;
}
// match: 0x0100D900
bool Asura_DebugVariableSystem::DVS_Item::IsAllowed() const
{
    unsigned int uRestrictions = 0;
    if (m_pxVariable) {

        uRestrictions = m_pxVariable->GetRestrictions();

    } else if (m_pxCommand) {

        uRestrictions = m_pxCommand->GetRestrictions();
    }
    return Asura_CommandConsole_Restrictions::IsAllowedInDVS(uRestrictions);
}
// match: 0x0100D9A0
void Asura_DebugVariableSystem::AddVar(const wchar_t *wszName, Asura_CommandConsole_VarRepository::Var *pxVariable)
{
    wchar_t *wszConvertedName = ConvertName(wszName);
    DVS_Item *pxExisting = FindItem(wszConvertedName);
    if (pxExisting) {

        ASURA_ASSERTF(pxExisting->m_pxVariable, "DVS variable (%s) clashes with a DVS command", wszConvertedName);
        delete[] wszConvertedName;
        return;
    }

    DVS_Item *pxNewItem = new DVS_Item(wszConvertedName, pxVariable, NULL);
    char szName[128];
    Asura_PrintfToBfr(szName, "%S", 128, true, wszConvertedName);
    *s_xItemTree.AddNode(Asura_GetHashID(szName)) = pxNewItem;
}
// match: 0x0100DBC0
void Asura_DebugVariableSystem::AddCmd(const wchar_t *wszName, Asura_CommandConsole_CmdList::Node *pxCmd)
{
    if (pxCmd->IsAvailableFromDVS()) {

        if (!wcscmp(wszName, L"DVS")) {


            return;
        }
        wchar_t *wszConvertedName = ConvertName(wszName);
        DVS_Item *pxExisting = FindItem(wszConvertedName);
        if (pxExisting) {

            ASURA_ASSERTF(pxExisting->m_pxCommand, "DVS command (%s) clashes with a DVS variable", wszConvertedName);
            delete[] wszConvertedName;
            return;
        }

        DVS_Item *pxNewItem = new DVS_Item(wszConvertedName, NULL, pxCmd);
        char szName[128];
        Asura_PrintfToBfr(szName, "%S", 128, true, wszConvertedName);
        *s_xItemTree.AddNode(Asura_GetHashID(szName)) = pxNewItem;
    }
}
// match: 0x0100DE40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_DebugVariableSystem::DelVar(const wchar_t *wszName) {
    wchar_t *wszConvertedName = ConvertName(wszName);
    DVS_Item *pxNode = FindItem(wszConvertedName);
    if (pxNode && pxNode->m_pxVariable) {


        char szName[128];
        Asura_PrintfToBfr(szName, "%S", 128, true, wszConvertedName);
        s_xItemTree.DeleteNodeByHash(Asura_GetHashID(szName));

        delete pxNode;
    }
    delete[] wszConvertedName;
}
// match: 0x0100E030
void Asura_DebugVariableSystem::DelCmd(const wchar_t *wszName)
{
    wchar_t *wszConvertedName = ConvertName(wszName);
    DVS_Item *pxNode = FindItem(wszConvertedName);
    if (pxNode && pxNode->m_pxCommand) {


        char szName[128];
        Asura_PrintfToBfr(szName, "%S", 128, true, wszConvertedName);
        s_xItemTree.DeleteNodeByHash(Asura_GetHashID(szName));

        delete pxNode;
    }
    delete[] wszConvertedName;
}
// match: 0x0100E1B0
Asura_DebugVariableSystem::DVS_Item *Asura_DebugVariableSystem::FindItem(const wchar_t *wszName)
{
    char szName[128];
    Asura_PrintfToBfr(szName, "%S", 128, true, wszName);

    DVS_Item **pxNode = s_xItemTree.GetDataByHash(Asura_GetHashID(szName));
    if (pxNode) {

        return *pxNode;
    }
    return NULL;
}
// match: 0x0100E2B0
Asura_DebugVariableSystem::DVS_Item *Asura_DebugVariableSystem::FindItem(const unsigned int uHash)
{
    DVS_Item **pxNode = s_xItemTree.GetDataByHash(uHash);
    if (pxNode) {

        return *pxNode;
    }
    return NULL;
}
// match: 0x0100E320
wchar_t *Asura_DebugVariableSystem::ConvertName(const wchar_t *wszName)
{
    wchar_t *wszNameCopy;


    if (!wcschr(wszName, L'.')) {

        const wchar_t *wszPrefix = L"Unclassified.";

        unsigned int uNewBfrSize = Asura_StringUtil::GetLength(wszName) + Asura_StringUtil::GetLength(wszPrefix) + 1;
        wszNameCopy = new wchar_t[uNewBfrSize];

        if (wszNameCopy) {

            Asura_PrintfToBfr(wszNameCopy, L"%s%s", uNewBfrSize, true, wszPrefix, wszName);
        }

    } else {

        wszNameCopy = Asura_StringUtil::Duplicate(wszName);
    }
    return wszNameCopy;
}
// match: 0x0100E450
void Asura_DebugVariableSystem::EarlyInitialise()
{
    Asura_CommandConsole_Restrictions xAllowAlways(~0U);
    Asura_CommandConsole::AddCmd(L"DVS", ConsoleCmd_OpenDVS);
}
// match: 0x0100E580
void Asura_DebugVariableSystem::LateInitialise()
{

    s_xControlMap.CreateMappings(KEYMAP_NUMMAPPINGS);
    Platform_InitialiseDefaultControlMapping();
    Asura_CommandConsole::AddVar(L"DVS.RepeatFirstDelay", &s_fRepeatDelayFirst, 0.1f, 2.0f);
    Asura_CommandConsole::AddVar(L"DVS.RepeatLoopedDelay", &s_fRepeatDelay, 0.05f, 2.0f);
    Asura_CommandConsole::AddVar(L"DVS.CollapseEnabled", &s_bCollapseDVS);
}
// match: 0x0100E650
void Asura_DebugVariableSystem::Shutdown()
{
    s_xControlMap.DeleteMappings();
}
// match: 0x0100E6A0
void Asura_DebugVariableSystem::SetCurrentItem(const DVS_Item &xItem, unsigned int uDepth)
{

    ASURA_ASSERT(xItem.IsAllowed(), "Trying to set a DVS item that has restrictions associated with it, process aborted.");

    if (xItem.IsAllowed()) {

        unsigned int uStart = 0;
        unsigned int uLength = 0;

        bool bFoundDepth = Asura_StringUtil::FindStringPartByIndex(xItem.m_wszName, L'.', uDepth, uStart, uLength);

        if (bFoundDepth) {

            wcsncpy(s_wszSelectedPath, xItem.m_wszName, uStart + uLength);
            s_wszSelectedPath[uStart + uLength] = L'\0';
        }
    }
}

// match: 0x0100E830
void Asura_DebugVariableSystem::Update()
{
    if (Asura_CommandConsole::IsConsoleDown()) {

        CloseDisplayDVS();
        return;
    }

    if (!s_bShowDVS) {

        if (Project_ShouldOpen()) {

            OpenDisplayDVS();
        }

        if (!s_bShowDVS) {

            return;
        }

    } else {


        if (!s_xControlMap.IsActive() || s_xControlMap.GetValue(KEYMAP_CLOSE) != 0.0f) {

            CloseDisplayDVS();
            return;
        }
    }













    s_eCurrentKey = UpdateRepeatedKeys();

    switch (s_eCurrentKey) {
        case KEYMAP_CLOSE:
        default: {

            ASURA_ASSERT(0, "unhandled case");
        }
        case KEYMAP_NUMMAPPINGS: {

            break;
        }
        case KEYMAP_MOVERIGHT: {

            MoveRight();
            break;
        }
        case KEYMAP_MOVELEFT: {

            MoveLeft();
            break;
        }
        case KEYMAP_MOVEUP: {

            MoveUp();
            break;
        }
        case KEYMAP_MOVEDOWN: {

            MoveDown();
            break;
        }
        case KEYMAP_INCREASEVALUE: {

            IncreaseValue();
            break;
        }
        case KEYMAP_DECREASEVALUE: {

            DecreaseValue();
            break;
        }
        case KEYMAP_INCREASEVALUEINCREMENT: {

            IncreaseValueIncrement();
            break;
        }
        case KEYMAP_DECREASEVALUEINCREMENT: {

            DecreaseValueIncrement();
        }
        case KEYMAP_CURSOR_ACTION: {
            break;
        }
    }



}
// match: 0x0100EA60
void Asura_DebugVariableSystem::UpdatePostRender()
{


    if (s_eCurrentKey == KEYMAP_CURSOR_ACTION) {


        if (s_bCursorIsOnIncreaseValue) {

            IncreaseValue();

        } else if (s_bCursorIsOnDecreaseValue) {

            DecreaseValue();

        } else if (s_bCursorIsOnIncreaseIncrement) {

            IncreaseValueIncrement();

        } else if (s_bCursorIsOnDecreaseIncrement) {

            DecreaseValueIncrement();

        } else if (s_bCursorIsOnScrollUp) {

            MoveUp();

        } else if (s_bCursorIsOnScrollDown) {

            MoveDown();
        }
    }


    s_bCursorIsOnIncreaseValue = false;
    s_bCursorIsOnDecreaseValue = false;
    s_bCursorIsOnIncreaseIncrement = false;
    s_bCursorIsOnDecreaseIncrement = false;
    s_bCursorIsOnScrollUp = false;
    s_bCursorIsOnScrollDown = false;
}
// match: 0x0100EB70
Asura_DebugVariableSystem::KEYMAP Asura_DebugVariableSystem::UpdateRepeatedKeys()
{
    KEYMAP eCurrentKey = KEYMAP_NUMMAPPINGS;
    bool bKeyClash = false;
    unsigned int uCurrentKeys = 0;


    for (unsigned int u = 0; u < KEYMAP_NUMMAPPINGS; u++) {

        if (u == KEYMAP_CLOSE) {


            continue;
        }

        if (s_xControlMap.GetValue(u) != 0.0f) {

            if (eCurrentKey != KEYMAP_NUMMAPPINGS) {

                bKeyClash = true;
            }
            eCurrentKey = static_cast<KEYMAP>(u);
            uCurrentKeys |= 1 << u;
        }
    }
    if (bKeyClash) {


        eCurrentKey = KEYMAP_NUMMAPPINGS;
    }

    if (eCurrentKey != KEYMAP_NUMMAPPINGS) {

        if (!(s_uLastFrameKeys & (1 << eCurrentKey))) {


            s_eRepeatingKey = eCurrentKey;

            s_fRepeatTimer = s_fRepeatDelayFirst;

        } else if (eCurrentKey == s_eRepeatingKey) {

            s_fRepeatTimer -= Asura_Timers::GetFrameTime();
            if (s_fRepeatTimer <= 0.0f) {


                s_fRepeatTimer = s_fRepeatDelay;

            } else {


                eCurrentKey = KEYMAP_NUMMAPPINGS;
            }

        } else {


            s_eRepeatingKey = KEYMAP_NUMMAPPINGS;
        }
    }

    s_uLastFrameKeys = uCurrentKeys;
    return eCurrentKey;
}
// match: 0x0100ED00
void Asura_DebugVariableSystem::MoveRight()
{
    int iSelectedLength = Asura_StringUtil::GetLength(s_wszSelectedPath);
    ASURA_ASSERT(iSelectedLength < 1023, "DVS selected path is too long.");

    wchar_t wszNewPath[1024];

    for (const DVS_Item *pxItem = RootItem(); pxItem; pxItem = pxItem->m_pxNext) {


        if (!pxItem->IsAllowed()) {

            continue;
        }


        if (wcsicmp(pxItem->m_wszName, s_wszSelectedPath) && !wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, iSelectedLength)) {

            wcscpy(wszNewPath, pxItem->m_wszName);

            wchar_t *pwszDot = wcschr(&wszNewPath[iSelectedLength + 1], L'.');
            if (pwszDot) {

                *pwszDot = L'\0';
            }

            wcscpy(s_wszSelectedPath, wszNewPath);
            return;
        }
    }
}
// match: 0x0100EF90
void Asura_DebugVariableSystem::MoveLeft()
{
    ASURA_ASSERT(wcslen(s_wszSelectedPath) < 1023, "DVS selected path is too long.");

    wchar_t wszNewPath[1024] = L"";

    wchar_t *wszDot = wcsrchr(s_wszSelectedPath, L'.');
    if (wszDot) {

        int iLength = wszDot - s_wszSelectedPath;
        wcsncpy(wszNewPath, s_wszSelectedPath, iLength);
        wszNewPath[iLength] = L'\0';
    }

    wcscpy(s_wszSelectedPath, wszNewPath);
}
// match: 0x0100F1D0
void Asura_DebugVariableSystem::MoveUp()
{
    unsigned int uSelectedPathLength = Asura_StringUtil::GetLength(s_wszSelectedPath);
    ASURA_ASSERT(uSelectedPathLength < 1023, "DVS selected path is too long.");


    unsigned int uParentLength = 0;
    unsigned int uDepth = 0;
    bool bFoundDepth = false;
    while (!bFoundDepth) {

        unsigned int uStart = 0;
        unsigned int uLength = 0;
        bFoundDepth = !Asura_StringUtil::FindStringPartByIndex(s_wszSelectedPath, L'.', uDepth + 1, uStart, uLength);
        if (!bFoundDepth) {

            uDepth++;
            uParentLength = uStart;
        }
    }


    const DVS_Item *pxPreviousNodeInSection = NULL;
    const DVS_Item *pxLastNodeInSection = NULL;
    bool bFoundNode = false;
    for (const DVS_Item *pxItem = RootItem(); pxItem; pxItem = pxItem->m_pxNext) {

        const unsigned int uNameLength = Asura_StringUtil::GetLength(pxItem->m_wszName);

        if (!uParentLength || (uNameLength >= uParentLength && !wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, uParentLength))) {


            if (!pxItem->IsAllowed()) {

                continue;
            }

            pxLastNodeInSection = pxItem;



            if (!bFoundNode && uNameLength >= uSelectedPathLength && !wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, uSelectedPathLength)) {

                bFoundNode = true;
            }
            if (!bFoundNode) {

                pxPreviousNodeInSection = pxItem;
            }
        }
        else if (pxLastNodeInSection) {


            break;
        }
    }


    if (!pxPreviousNodeInSection && pxLastNodeInSection) {

        pxPreviousNodeInSection = pxLastNodeInSection;
    }


    if (pxPreviousNodeInSection) {

        unsigned int uStart = 0;
        unsigned int uLength = 0;
        if (Asura_StringUtil::FindStringPartByIndex(pxPreviousNodeInSection->m_wszName, L'.', uDepth, uStart, uLength)) {

            wcsncpy(s_wszSelectedPath, pxPreviousNodeInSection->m_wszName, uStart + uLength);
            s_wszSelectedPath[uStart + uLength] = L'\0';
        }
    }
}
// match: 0x0100F570
void Asura_DebugVariableSystem::MoveDown()
{
    unsigned int uSelectedPathLength = Asura_StringUtil::GetLength(s_wszSelectedPath);
    ASURA_ASSERT(uSelectedPathLength < 1023, "DVS selected path is too long.");


    unsigned int uParentLength = 0;
    unsigned int uDepth = 0;
    bool bFoundDepth = false;
    while (!bFoundDepth) {

        unsigned int uStart = 0;
        unsigned int uLength = 0;
        bFoundDepth = !Asura_StringUtil::FindStringPartByIndex(s_wszSelectedPath, L'.', uDepth + 1, uStart, uLength);
        if (!bFoundDepth) {

            uDepth++;
            uParentLength = uStart;
        }
    }


    const DVS_Item *pxFirstNodeInSection = NULL;
    const DVS_Item *pxNextNodeInSection = NULL;
    bool bFoundNode = false;
    for (const DVS_Item *pxItem = RootItem(); pxItem; pxItem = pxItem->m_pxNext) {


        if (!pxItem->IsAllowed()) {

            continue;
        }
        const unsigned int uNameLength = Asura_StringUtil::GetLength(pxItem->m_wszName);


        if (!pxFirstNodeInSection && (!uParentLength || (uNameLength >= uParentLength && !wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, uParentLength)))) {

            pxFirstNodeInSection = pxItem;
        }

        if (!bFoundNode) {


            if (uNameLength >= uSelectedPathLength && !wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, uSelectedPathLength)) {

                bFoundNode = true;
            }
        }
        else if (!pxNextNodeInSection) {



            if (uNameLength >= uParentLength && !wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, uParentLength)) {




                if (uNameLength < uSelectedPathLength || (uNameLength > uSelectedPathLength && pxItem->m_wszName[uSelectedPathLength] != L'.') || wcsnicmp(pxItem->m_wszName, s_wszSelectedPath, uSelectedPathLength)) {

                    pxNextNodeInSection = pxItem;

                    break;
                }

            } else {


                break;
            }
        }
    }


    if (!pxNextNodeInSection && pxFirstNodeInSection) {

        pxNextNodeInSection = pxFirstNodeInSection;
    }


    if (pxNextNodeInSection) {

        unsigned int uStart = 0;
        unsigned int uLength = 0;
        if (Asura_StringUtil::FindStringPartByIndex(pxNextNodeInSection->m_wszName, L'.', uDepth, uStart, uLength)) {

            wcsncpy(s_wszSelectedPath, pxNextNodeInSection->m_wszName, uStart + uLength);
            s_wszSelectedPath[uStart + uLength] = L'\0';
        }
    }
}
// match: 0x0100F9A0
void Asura_DebugVariableSystem::IncreaseValue()
{
    DVS_Item *pxItem = FindItem(s_wszSelectedPath);
    if (pxItem) {

        Asura_CommandConsole_VarRepository::Var *pxVar = pxItem->m_pxVariable;
        if (pxVar && !pxVar->IsReadOnly()) {

            bool bModified = false;
            switch (pxVar->GetType()) {
                case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN: {


                    *pxVar->m_xData.pbData = !*pxVar->m_xData.pbData;
                    bModified = true;
                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT: {

                    const float fValue = *pxVar->m_xData.pfData;
                    *pxVar->m_xData.pfData += s_fFloatIncrement;

                    if (*pxVar->m_xData.pfData > pxVar->m_xData.fUpperLimit) {

                        *pxVar->m_xData.pfData = pxVar->m_xData.fUpperLimit;
                    }
                    bModified = fValue != *pxVar->m_xData.pfData;
                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_INT: {

                    const int iValue = *pxVar->m_xData.piData;
                    *pxVar->m_xData.piData += s_uIntIncrement;

                    if (*pxVar->m_xData.piData > pxVar->m_xData.iUpperLimit) {

                        *pxVar->m_xData.piData = pxVar->m_xData.iUpperLimit;
                    }
                    bModified = iValue != *pxVar->m_xData.piData;
                }
            }







            if (bModified) {

                pxVar->SetModified();
            }
        }
        else if (pxItem->m_pxCommand) {

            pxItem->m_pxCommand->Execute(L"1", false);
        }
    }
}
// match: 0x0100FC00
void Asura_DebugVariableSystem::DecreaseValue() {
    DVS_Item *pxItem = FindItem(s_wszSelectedPath);
    if (pxItem) {

        Asura_CommandConsole_VarRepository::Var *pxVar = pxItem->m_pxVariable;
        if (pxVar && !pxVar->IsReadOnly()) {

            bool bModified = false;
            switch (pxVar->GetType()) {
                case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN: {


                    *pxVar->m_xData.pbData = !*pxVar->m_xData.pbData;
                    bModified = true;
                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT: {

                    const float fValue = *pxVar->m_xData.pfData;
                    *pxVar->m_xData.pfData -= s_fFloatIncrement;

                    if (*pxVar->m_xData.pfData < pxVar->m_xData.fLowerLimit) {

                        *pxVar->m_xData.pfData = pxVar->m_xData.fLowerLimit;
                    }
                    bModified = fValue != *pxVar->m_xData.pfData;
                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_INT: {

                    const int iValue = *pxVar->m_xData.piData;
                    *pxVar->m_xData.piData -= s_uIntIncrement;

                    if (*pxVar->m_xData.piData < pxVar->m_xData.iLowerLimit) {

                        *pxVar->m_xData.piData = pxVar->m_xData.iLowerLimit;
                    }
                    bModified = iValue != *pxVar->m_xData.piData;
                }
            }







            if (bModified) {

                pxVar->SetModified();
            }
        }
        else if (pxItem->m_pxCommand) {

            pxItem->m_pxCommand->Execute(L"0", false);
        }
    }
}
// match: 0x0100FE60
void Asura_DebugVariableSystem::IncreaseValueIncrement() {
    DVS_Item *pxItem = FindItem(s_wszSelectedPath);
    if (pxItem) {

        Asura_CommandConsole_VarRepository::Var *pxVar = pxItem->m_pxVariable;
        if (pxVar) {

            switch (pxVar->GetType()) {
                case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN: {


                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT: {



                    float fStep = Asura_Maths::Power(10.0f, static_cast<float>(s_iFloatMagnitude));
                    s_fFloatIncrement += fStep;
                    if (s_fFloatIncrement + fStep * 0.5f > fStep * 10.0f) {

                        s_fFloatIncrement = fStep * 10.0f;
                        s_iFloatMagnitude++;
                    }
                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_INT: {

                    s_uIntIncrement++;
                }
            }
        }
    }






}
// match: 0x01010030
void Asura_DebugVariableSystem::DecreaseValueIncrement() {
    DVS_Item *pxItem = FindItem(s_wszSelectedPath);
    if (pxItem) {

        Asura_CommandConsole_VarRepository::Var *pxVar = pxItem->m_pxVariable;
        if (pxVar) {

            switch (pxVar->GetType()) {
                case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN: {


                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT: {



                    float fLastStep = Asura_Maths::Power(10.0f, static_cast<float>(s_iFloatMagnitude));
                    if (s_fFloatIncrement - fLastStep * 0.5f < fLastStep) {

                        s_fFloatIncrement = fLastStep;
                        s_iFloatMagnitude--;
                    }
                    float fStep = Asura_Maths::Power(10.0f, static_cast<float>(s_iFloatMagnitude));
                    s_fFloatIncrement -= fStep;
                    break;
                }
                case Asura_CommandConsole_VarRepository::Var::TYPE_INT: {

                    if (s_uIntIncrement) { s_uIntIncrement--; }
                }
            }
        }
    }






}


// match: 0x010101C0
void Asura_DebugVariableSystem::OpenDisplayDVS()
{
    if (!s_bShowDVS) {

        s_bShowDVS = true;

        Asura_ControlManager::PushOverrideControls(&s_xControlMap);
    }

}


// match: 0x01010230
void Asura_DebugVariableSystem::CloseDisplayDVS()
{
    if (s_bShowDVS == true) {

        s_bShowDVS = false;

        Asura_ControlManager::RemoveOverrideControls(&s_xControlMap);
    }

}


// match: 0x010102A0
void Asura_DebugVariableSystem::GetVariableValue(const Asura_CommandConsole_VarRepository::Var *pxVariable, wchar_t *wszBuffer, unsigned int uBufferSize)
{
    switch (pxVariable->GetType()) {
        case Asura_CommandConsole_VarRepository::Var::TYPE_INT: {


            Asura_PrintfToBfr(wszBuffer, L" : %i", uBufferSize, true, *pxVariable->m_xData.piData);
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN: {


            Asura_PrintfToBfr(wszBuffer, L" : %s", uBufferSize, true, *pxVariable->m_xData.pbData ? L"true" : L"false");
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT: {


            Asura_PrintfToBfr(wszBuffer, L" : %f", uBufferSize, true, Asura_Maths::FtoD(*pxVariable->m_xData.pfData));
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_STRING: {


            Asura_PrintfToBfr(wszBuffer, L" : %s", uBufferSize, true, pxVariable->m_xData.wszData);
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_INVALID: {


            Asura_StringUtil::Copy(wszBuffer, L" : Invalid", uBufferSize);
        }
    }

}







// data: 0x01BAE410
Asura_ControlMap Asura_DebugVariableSystem::s_xControlMap;


// data: 0x01BAE42C
Asura_TemplateHashTree<Asura_DebugVariableSystem::DVS_Item *> Asura_DebugVariableSystem::s_xItemTree;


// data: 0x01BADAC0
unsigned int Asura_DebugVariableSystem::s_auDebugVarCategoryLevelScrollY[20];
// data: 0x01BAE384
float Asura_DebugVariableSystem::s_fDebugVarScrollX = 0.0f;
// data: 0x01BADB80
wchar_t Asura_DebugVariableSystem::s_wszSelectedPath[1024];
// data: 0x01BAE380
bool Asura_DebugVariableSystem::s_bShowDVS = false;
// data: 0x01A2EE78
float Asura_DebugVariableSystem::s_fFloatIncrement = 0.1f;
// data: 0x01A2EE7C
int Asura_DebugVariableSystem::s_iFloatMagnitude = -1;
// data: 0x01A2EE80
unsigned int Asura_DebugVariableSystem::s_uIntIncrement = 1;
// data: 0x01A2EE84
float Asura_DebugVariableSystem::s_fRepeatDelayFirst = 0.4f;
// data: 0x01A2EE88
float Asura_DebugVariableSystem::s_fRepeatDelay = 0.05f;
// data: 0x01BAE38C
float Asura_DebugVariableSystem::s_fRepeatTimer = 0.0f;
// data: 0x01BAE381
bool Asura_DebugVariableSystem::s_bCollapseDVS = false;
// data: 0x01A2EE8C
Asura_DebugVariableSystem::KEYMAP Asura_DebugVariableSystem::s_eRepeatingKey = Asura_DebugVariableSystem::KEYMAP_NUMMAPPINGS;
// data: 0x01A2EE90
Asura_DebugVariableSystem::KEYMAP Asura_DebugVariableSystem::s_eCurrentKey = Asura_DebugVariableSystem::KEYMAP_NUMMAPPINGS;
// data: 0x01BAE390
unsigned int Asura_DebugVariableSystem::s_uLastFrameKeys = 0;
// data: 0x01BADB10
bool Asura_DebugVariableSystem::s_bCursorIsOnIncreaseValue = false;
// data: 0x01BADABF
bool Asura_DebugVariableSystem::s_bCursorIsOnDecreaseValue = false;
// data: 0x01BADABE
bool Asura_DebugVariableSystem::s_bCursorIsOnIncreaseIncrement = false;
// data: 0x01BADABD
bool Asura_DebugVariableSystem::s_bCursorIsOnDecreaseIncrement = false;
// data: 0x01BADABC
bool Asura_DebugVariableSystem::s_bCursorIsOnScrollUp = false;
// data: 0x01BAD04B
bool Asura_DebugVariableSystem::s_bCursorIsOnScrollDown = false;
// data: 0x01BAE388
Asura_DebugVariableSystem::DVS_Item *Asura_DebugVariableSystem::s_pxRootDVSItem = NULL;
// data: 0x01BADB18
Asura_CommandConsole_CmdList::Node *Asura_CommandConsole_CmdList::s_pxRoot = NULL;
// data: 0x01BADB14
Asura_CommandConsole_VarRepository::Var *Asura_CommandConsole_VarRepository::s_pxRoot = NULL;
// data: 0x01BADB28
unsigned int Asura_CommandConsole_VarRepository::s_uVersionCount = 0;










// match: 0x01010440
void Asura_CommandConsole::LateInitialise()
{

    Asura_Network::AddConsoleCmdsAndVars();


    Asura_InternetSimulation::AddConsoleCmdsAndVars();


    Asura_NetTransport_System::AddConsoleCmdsAndVars();







    Asura_ScreenShot_System::AddConsoleCommands();



    Asura_Carpet_MeshManager::AddConsoleCommands();













    Asura_ServerEntity_DebugWaypointTrigger::AddConsoleCommands();







    Asura_DebugVariableSystem::LateInitialise();

    Asura_ClientEntity_Objective::AddConsoleCommands();


    Asura_Animation_IK_Chain::AddConsoleVars();
    Asura_Animation_IK_Chain_LOS::AddConsoleVars();
    Asura_Animation_IK_Chain_MarkerPoint::AddConsoleVars();
    Asura_Animation_IK_Solver::AddConsoleVars();


    Asura_Camera::AddConsoleVars();
}
// match: 0x010104D0
Asura_CommandConsole::VarBase &Asura_CommandConsole::VarBase::SetHelpText(const char *szDesc)
{
    ASURA_ASSERTF(!m_szDesc, "help text already set");
    if (!m_szDesc) {

        m_szDesc = Asura_StringUtil::Duplicate(szDesc);
    }

    return *this;
}

// match: 0x010105C0
void Asura_CommandConsole_VarRepository::Var::SetData(bool *pbData)
{
    if (GetType() == TYPE_BOOLEAN) {

        m_xData.pbData = pbData;

    } else {

        ASURA_ASSERT(false, "Mismatch between variable-type and data-type");
    }
}
// match: 0x01010690
void Asura_CommandConsole_VarRepository::Var::SetData(int *piData)
{
    if (GetType() == TYPE_INT) {

        m_xData.piData = piData;

    } else {

        ASURA_ASSERT(false, "Mismatch between variable-type and data-type");
    }
}
// match: 0x01010760
void Asura_CommandConsole_VarRepository::Var::SetData(unsigned int *puData)
{
    if (GetType() == TYPE_INT) {

        m_xData.uPtrVal = reinterpret_cast<unsigned int>(puData); // RULE-EXCEPTION: R4, the union has no unsigned int pointer member

    } else {

        ASURA_ASSERT(false, "Mismatch between variable-type and data-type");
    }
}
// match: 0x01010830
void Asura_CommandConsole_VarRepository::Var::SetData(float *pfData)
{
    if (GetType() == TYPE_FLOAT) {

        m_xData.pfData = pfData;

    } else {

        ASURA_ASSERT(false, "Mismatch between variable-type and data-type");
    }
}
// match: 0x01010900
void Asura_CommandConsole_VarRepository::Var::SetData(wchar_t *wszData)
{
    if (GetType() == TYPE_STRING) {

        m_xData.wszData = wszData;

    } else {

        ASURA_ASSERT(false, "Mismatch between variable-type and data-type");
    }
}


// match: 0x010109D0
Asura_CommandConsole_Restrictions::Asura_CommandConsole_Restrictions(unsigned int uRestriction)
    : Asura_CommandConsole_HelperObject<unsigned int>(uASURA_CONSOLE_DEFAULT_RESTRICTIONS, g_uRestrictFlags, g_pxCurRestrictionHelper, g_uNumRestrictionHelpers, uRestriction) {}

// match: 0x01010A50
Asura_CommandConsole_RemoveType::Asura_CommandConsole_RemoveType(Asura_CommandConsole::REMOVE eRemove)
    : Asura_CommandConsole_HelperObject<Asura_CommandConsole::REMOVE>(eASURA_REMOVE_DEFAULT, g_eRemoveType, g_pxCurRemoveHelper, g_uNumRemoveHelpers, eRemove) {}







// match: 0x01018700
template <class TYPE>
Asura_CommandConsole_HelperObject<TYPE>::Asura_CommandConsole_HelperObject(const TYPE &xDefaultValue, TYPE &xGlobalValue, Asura_CommandConsole_HelperObject *&pxCurHelper, unsigned int &uNumHelpers, TYPE xScopedValue)
    : m_pxParent(NULL), m_xLocalValue(xScopedValue), m_xDefaultValue(xDefaultValue), m_xGlobalValue(xGlobalValue), m_pxCurHelper(pxCurHelper), m_uNumHelpers(uNumHelpers) {
    m_pxParent = m_pxCurHelper;
    m_pxCurHelper = this;
    m_xGlobalValue = m_xLocalValue;
    m_uNumHelpers++;
}
// match: 0x010187E0
template <class TYPE>
Asura_CommandConsole_HelperObject<TYPE>::~Asura_CommandConsole_HelperObject()
{
    ASURA_ASSERT(m_uNumHelpers, "mismatching ctor/dtor");
    m_uNumHelpers--;

    if (!m_uNumHelpers) {


        m_xGlobalValue = m_xDefaultValue;
        m_pxCurHelper = NULL;

    } else if (m_pxCurHelper == this) {


        m_pxCurHelper = m_pxParent;


        if (m_pxParent) {

            m_xGlobalValue = m_pxParent->m_xLocalValue;

        } else {

            m_xGlobalValue = m_xDefaultValue;
        }
    }


    Asura_CommandConsole_HelperObject *pxCur = m_pxCurHelper;
    while (pxCur) {

        if (pxCur->m_pxParent == this) {

            pxCur->m_pxParent = NULL;
        }
        pxCur = pxCur->m_pxParent;
    }
}

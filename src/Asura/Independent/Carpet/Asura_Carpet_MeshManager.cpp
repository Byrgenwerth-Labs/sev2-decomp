#include "Carpet/Asura_Carpet_MeshManager.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Render.h"


































// data: 0x01A2C60C
float Asura_Carpet_MeshManager::s_fFade = 1.0f;

// data: 0x01A2C610
float Asura_Carpet_MeshManager::s_fMovementSpeed = 1.0f;



// match: 0x00C146D0
void Asura_Carpet_MeshManager::Initialise()
{



    Platform_Initialise();
}

// match: 0x00C14720
void Asura_Carpet_MeshManager::Shutdown()
{
    Platform_Shutdown();



}

// match: 0x00C14770
void Asura_Carpet_MeshManager::Reset()
{



    Platform_Reset();
}

// match: 0x00C147C0
void Asura_Carpet_MeshManager::AddConsoleCommands()
{

    Asura_CommandConsole::AddCmd(L"CarpetFade", ConsoleCmd_SetFade);

}
// match: 0x00C14820
bool Asura_Carpet_MeshManager::ConsoleCmd_SetFade(float fFade, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Sets the fade value 0.0->1.0");
        Asura_CommandConsole::Printf(L"Only 0.0 & 1.0 currently supported");
    }
    else if (bInterrogate) {

        const float fCurrentFade = GetFade();
        Asura_CommandConsole::Printf(L"Current fade is %f", Asura_Maths::FtoD(fCurrentFade));
    }
    else {

        if (fFade >= 0.0f && fFade <= 1.0f) {

            SetFade(fFade);
            Asura_CommandConsole::Printf(L"Fade set %f", Asura_Maths::FtoD(fFade));
            ConsoleCmd_SetFade(0.0f, true, false);
            return true;
        }
        else {

            Asura_CommandConsole::Printf(L"failed to set fade to %f, allowed range is 0.0f -> 1.0f", Asura_Maths::FtoD(fFade));
            return false;
        }
    }
    return true;
}







































































// match: 0x00C14A40
void Asura_Carpet_MeshManager::Render()
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_CARPET)) {

        return;
    }








    ASURA_CPU_PROFILE_START(62, "Carpet");

    const float fFade = GetFade();
    if (fFade > 0.0f) {

        Platform_Render(fFade);
    }

    Asura_CPUProfile_Renderer::StopProfile(62);
}

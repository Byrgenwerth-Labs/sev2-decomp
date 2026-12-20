#include "Debugging/Asura_RenderAnalysis.h"
#include "Interface/Asura_CommandConsole.h"

// match: 0x013E62A0
// Asura_RenderAnalysis::Platform_Initialise
void Asura_RenderAnalysis::Platform_Initialise()
{
    Asura_CommandConsole::AddVar(L"Render.Analysis.Off", &s_abModeFlags[OFF]);
    Asura_CommandConsole::AddVar(L"Render.Analysis.DeferredBuffers", &s_abModeFlags[DEFERRED_BUFFERS]);
}

// match: 0x013E6310
// Asura_RenderAnalysis::Platform_ChangeMode
void Asura_RenderAnalysis::Platform_ChangeMode(Asura_RenderAnalysis::ModeEnum eNewMode)
{
}

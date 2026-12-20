#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_Trail.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"










// match: 0x013E42F0
// Asura_PFX_System::Platform_Initialise
void Asura_PFX_System::Platform_Initialise() { }
// match: 0x013E4320
// Asura_PFX_System::Platform_Shutdown
void Asura_PFX_System::Platform_Shutdown() { }
// match: 0x013E4350
// Asura_PFX_System::Platform_Reset
void Asura_PFX_System::Platform_Reset() { }
// match: 0x013E4380
// Asura_PFX_System::Platform_BeginRender
void Asura_PFX_System::Platform_BeginRender() { }
// match: 0x013E43B0
// Asura_PFX_System::Platform_EndRender
void Asura_PFX_System::Platform_EndRender() { }
// match: 0x013E43E0
// Asura_PFX_System::Platform_BeginUpdate
void Asura_PFX_System::Platform_BeginUpdate() { }
// match: 0x013E4410
// Asura_PFX_System::Platform_EndUpdate
void Asura_PFX_System::Platform_EndUpdate() { }
// match: 0x013E4440
// Asura_PFX_System::Platform_SupportsHeatHaze
bool Asura_PFX_System::Platform_SupportsHeatHaze() { return false; }
// match: 0x013E4470
// Asura_PFX_System::Platform_MultithreadedUpdateTaskFinish
void Asura_PFX_System::Platform_MultithreadedUpdateTaskFinish(unsigned int uSlot, void *pUserData) { }
// match: 0x013E44A0
// Asura_PFX_Effect::Platform_RenderParticles
void Asura_PFX_Effect::Platform_RenderParticles(const Asura_PFX_Particle *const pxParticles, unsigned int uNumParticles, const Asura_PFX_Particle_Template *pxTemplate, const Asura_RGBA &xLightColour, void *pPlatformRenderData) const { }
// match: 0x013E44E0
// Asura_PFX_Effect::Platform_RenderTrail
void Asura_PFX_Effect::Platform_RenderTrail(const Asura_PFX_Trail *pxTrail) const { }
// match: 0x013E4520
// Asura_PFX_Trail::Platform_PrepareRenderData
void Asura_PFX_Trail::Platform_PrepareRenderData(const unsigned int uCameraFlags, ASURA_PFX_RENDER_TYPE eRenderType, const Asura_RGBA &xLightColour) { }
// match: 0x013E4560
// Asura_PFX_Particle_Source::Platform_PrepareRenderData
void Asura_PFX_Particle_Source::Platform_PrepareRenderData() { }

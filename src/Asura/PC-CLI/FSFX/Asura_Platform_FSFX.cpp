#include "FSFX/Asura_FSFX_System.h"
#include "FSFX/Asura_FSFX_Template.h"
#include "FSFX/Asura_FSFX_Component.h"



















// match: 0x013E6DC0
void Asura_FSFX_System::Platform_Initialise() { }
// match: 0x013E6DF0
void Asura_FSFX_System::Platform_Reset() { }
// match: 0x013E6E20
void Asura_FSFX_System::Platform_Shutdown() { }
// match: 0x013E6E50
void Asura_FSFX_System::Platform_BeginRender() { }
// match: 0x013E6E80
void Asura_FSFX_System::Platform_EndRender() { }
// match: 0x013E6EB0
void Asura_FSFX_System::Platform_SetViewport(float, float, float, float) { }
// match: 0x013E6EE0
int Asura_FSFX_Template::Platform_GetPlatformFlag() {
    return 0;
}





// match: 0x013E6F10
void Asura_FSFX_Component_Test::Platform_Render(const float fIntensity) { }
// match: 0x013E6F50
void Asura_FSFX_Component_BrightnessAndContrast::Platform_Render(float) { }
// match: 0x013E6F90
void Asura_FSFX_Component_DesaturateAndTint::Platform_Render(float) { }
// match: 0x013E6FD0
void Asura_FSFX_Component_RadialBlur::Platform_Render(float) { }
// match: 0x013E7010
void Asura_FSFX_Component_Gamma::Platform_Render(float) { }
// match: 0x013E7050
void Asura_FSFX_Component_RGBGamma::Platform_Render(float) { }
// match: 0x013E7090
void Asura_FSFX_Component_SM30_Bloom::Platform_Render(float) { }
// match: 0x013E70D0
void Asura_FSFX_Component_SM30_DepthOfField::Platform_Render(float) { }
// match: 0x013E7110
void Asura_FSFX_Component_SM30_DoubleVision::Platform_Render(float) { }
// match: 0x013E7150
void Asura_FSFX_Component_SM30_FishEye::Platform_Render(float) { }
// match: 0x013E7190
void Asura_FSFX_Component_ColourMap::Platform_Render(float) { }
// match: 0x013E71D0
void Asura_FSFX_Component_ColourCorrection::Platform_Render(float) { }
// match: 0x013E7210
void Asura_FSFX_Component_SM30_MotionBlur::Platform_Render(float) { }
// match: 0x013E7250
void Asura_FSFX_Component_TextureBlend::Platform_Render(float) { }
// match: 0x013E7290
void Asura_FSFX_Component_Noise::Platform_Render(float) { }

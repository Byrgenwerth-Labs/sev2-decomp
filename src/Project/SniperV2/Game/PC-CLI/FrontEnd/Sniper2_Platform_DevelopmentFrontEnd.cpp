#include "FrontEnd/Sniper2_DevelopmentFrontEnd.h"
#include "Core/Asura_UserInput.h"





















// data: 0x01A3ADA8
static float dbg_fFontSize = 0.001f;
// data: 0x01A3ADAC
static float dbg_fYPositionSpacing = 0.1f;

// data: 0x01E6ACBC
Asura_List<Asura_String> *g_pxFileList;
// data: 0x01E6ACC0
unsigned int Sniper2_DevelopmentFrontEnd::s_auDFEControls[NUM_SNIPER2_DFE_BUTTON];





// match: 0x017D84A0
void Sniper2_DevelopmentFrontEnd::Platform_Initialise()
{
}
// match: 0x017D84D0
void Sniper2_DevelopmentFrontEnd::Platform_Shutdown()
{
}
// match: 0x017D8500
void Sniper2_DevelopmentFrontEnd::Platform_Update_KeyControls()
{
}

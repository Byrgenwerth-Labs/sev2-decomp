#include "Debugging/Asura_ScreenShot_System.h"




















// match: 0x013E6340
void Asura_ScreenShot_System::Platform_RenderProgressBar(const Asura_Vector_2 &xPosition, const Asura_Vector_2 &xSize, const unsigned int uARGB) {}
// match: 0x013E6370
void Asura_ScreenShot_System::Platform_WriteScreenAs24Bit(Asura_Stream &xStream, const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat) {}
// match: 0x013E63A0
void Asura_ScreenShot_System::Platform_WriteScreenSectionAs24Bit(Asura_Stream &xStream, const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat) {}
// match: 0x013E63D0
void Asura_ScreenShot_System::Platform_NotTakingScreenShot() {}
// match: 0x013E6400
void Asura_ScreenShot_System::Platform_AddScreenToFPBuffer(const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat, float *pfFPBuffer) {}
// match: 0x013E6430
void Asura_ScreenShot_System::Platform_GetScreenDimensions(Asura_IntVector_2 *pxPosition, Asura_IntVector_2 *pxSize, unsigned int *puFormat) {}
// match: 0x013E6460
void Asura_ScreenShot_System::Platform_RenderPrompt() {}
// match: 0x013E6490
void Asura_ScreenShot_System::Platform_EndHiResRender() {}
// match: 0x013E64C0
void Asura_ScreenShot_System::Platform_FreeFloatBuffer(float *pfBuffer) {}
// match: 0x013E64F0
float *Asura_ScreenShot_System::Platform_AllocateFloatBuffer(unsigned int uNumFloats) { return 0; }
// match: 0x013E6520
void Asura_ScreenShot_System::Platform_BeginHiResRender() {}
// match: 0x013E6550
void Asura_ScreenShot_System::Platform_WriteScreenAs32Bit(Asura_Stream &xStream, const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat) {}
// match: 0x013E6580
void Asura_ScreenShot_System::Platform_WriteScreenSectionAs32Bit(Asura_Stream &xStream, const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat) {}

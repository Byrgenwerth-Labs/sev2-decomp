#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Texture_Streaming.h"
#include "FileAccess/Asura_FileAccess.h"




















// match: 0x013E51A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::Platform_LoadTexture(const Asura_String &, int) {}
// match: 0x013E51D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::Platform_DestroyTexture(int) {}
// match: 0x013E5200
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::Platform_Initialise() {}
// match: 0x013E5230
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::Platform_Reset() {}
// match: 0x013E5260
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::Platform_Shutdown() {}
// match: 0x013E5290
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::ReloadTexture(int) {}

// match: 0x013E52C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Management::Platform_LoadTextureFromResource(int iFileHandle, int iFileSize, int, unsigned int)
{
    Asura_FileAccess::SkipData(iFileHandle, iFileSize, false);
}

// match: 0x013E5320
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Streaming_System::Platform_Initialise() {}
// match: 0x013E5350
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Streaming_System::Platform_Shutdown() {}

// match: 0x013E5380
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Asura_Texture_Streaming_System::Platform_StartStreaming()
{
    return true;
}

// match: 0x013E53B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Streaming_System::Platform_StreamTexture(Asura_Streaming_Texture &xTexture) {}
// match: 0x013E53E0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Streaming_System::Platform_EndStreaming() {}
// match: 0x013E5410
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Streaming_System::Platform_UnloadTexture(unsigned int uTextureID) {}
// match: 0x013E5440
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Texture_Streaming_System::Platform_SetTexturePriority(Asura_Animation *pxAnimation, unsigned int uBasePriority) {}
// match: 0x013E5470
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
int Asura_Texture_Streaming_System::Platform_GetLargestFreeBlock() { return -1; }

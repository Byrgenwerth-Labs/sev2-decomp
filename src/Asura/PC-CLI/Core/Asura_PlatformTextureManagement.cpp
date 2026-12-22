#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Texture_Streaming.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"

















// match: 0x013E51A0
void Asura_Texture_Management::Platform_LoadTexture(const Asura_String &, int) {}
// match: 0x013E51D0
void Asura_Texture_Management::Platform_DestroyTexture(int) {}
// match: 0x013E5200
void Asura_Texture_Management::Platform_Initialise() {}
// match: 0x013E5230
void Asura_Texture_Management::Platform_Reset() {}
// match: 0x013E5260
void Asura_Texture_Management::Platform_Shutdown() {}
// match: 0x013E5290
void Asura_Texture_Management::ReloadTexture(int) {}

// match: 0x013E52C0
void Asura_Texture_Management::Platform_LoadTextureFromResource(int iFileHandle, int iFileSize, int, unsigned int)
{
    Asura_FileAccess::SkipData(iFileHandle, iFileSize, false);
}

// match: 0x013E5320
void Asura_Texture_Streaming_System::Platform_Initialise() {}
// match: 0x013E5350
void Asura_Texture_Streaming_System::Platform_Shutdown() {}

// match: 0x013E5380
bool Asura_Texture_Streaming_System::Platform_StartStreaming()
{
    return true;
}

// match: 0x013E53B0
void Asura_Texture_Streaming_System::Platform_StreamTexture(Asura_Streaming_Texture &xTexture) {}
// match: 0x013E53E0
void Asura_Texture_Streaming_System::Platform_EndStreaming() {}
// match: 0x013E5410
void Asura_Texture_Streaming_System::Platform_UnloadTexture(unsigned int uTextureID) {}
// match: 0x013E5440
void Asura_Texture_Streaming_System::Platform_SetTexturePriority(Asura_Animation *pxAnimation, unsigned int uBasePriority) {}
// match: 0x013E5470
int Asura_Texture_Streaming_System::Platform_GetLargestFreeBlock() { return -1; }

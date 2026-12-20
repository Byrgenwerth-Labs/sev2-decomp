#include "FMV/Asura_VideoToTexture.h"












// match: 0x013E6710
bool Asura_VideoToTexture::Platform_Initialise() { return true; }
// match: 0x013E6750
void Asura_VideoToTexture::Platform_Shutdown() { }
// match: 0x013E6790
bool Asura_VideoToTexture::Platform_Open(const char *, void *, unsigned int, int, unsigned int) { return true; }
// match: 0x013E67D0
void Asura_VideoToTexture::Platform_Update() { }
// match: 0x013E6810
bool Asura_VideoToTexture::Platform_Play() { return true; }
// match: 0x013E6850
bool Asura_VideoToTexture::Platform_Pause() { return true; }
// match: 0x013E6890
bool Asura_VideoToTexture::Platform_SetPlaySpeed(float fSpeed) { return true; }
// match: 0x013E68D0
bool Asura_VideoToTexture::Platform_SetPlayPosition(float fTime) { return true; }
// match: 0x013E6910
void Asura_VideoToTexture::Platform_Render() { }
// match: 0x013E6950
float Asura_VideoToTexture::Platform_GetPlayedTimeInSeconds() { return 0.0f; }
// match: 0x013E6990
void Asura_VideoToTexture::Platform_Destroy() { }
// match: 0x013E69D0
void Asura_VideoToTexture::Platform_PostOpen() { }
// match: 0x013E6A10
void Asura_VideoToTexture::Platform_GetCodecVersionString(Asura_String &xCodecStr) { xCodecStr = "Not supported"; }
// match: 0x013E6A60
float Asura_VideoToTexture::Platform_GetIOBufferUsed() const { return 0.0f; }
// match: 0x013E6AA0
void Asura_VideoToTexture::Platform_GetAudioBufferInfo(float &fUsed, float &fCapacity)
{
    fUsed = 0.0f;
    fCapacity = 0.0f;
}
// match: 0x013E6B00
unsigned int Asura_VideoToTexture::Platform_GetAverageBitrate() { return 0u; }

// match: 0x013E6B40
void Asura_VideoToTexture::Platform_VideoThreadDoWork() { }

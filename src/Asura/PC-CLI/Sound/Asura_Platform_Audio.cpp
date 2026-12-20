#include "Sound/Asura_Audio_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






























// match: 0x013EA850
bool Asura_Audio_System::Platform_Initialise() { return true; }
// match: 0x013EA880
void Asura_Audio_System::Platform_Reset() {}
// match: 0x013EA8B0
void Asura_Audio_System::Platform_Shutdown() {}
// match: 0x013EA8E0
void Asura_Audio_System::Platform_Update() {}
// match: 0x013EA910
void Asura_Audio_System::Platform_DestroyVoice(const int iVoiceHandle) {}
// match: 0x013EA940
void Asura_Audio_System::Platform_SetMasterDSP(const unsigned int uDSPChain, const float fFadeTime) {}
// match: 0x013EA970
int Asura_Audio_System::Platform_CreateVoice(const unsigned int uWave, const bool bFilter, const bool bMusic, const unsigned int uDSPChain) {
    return 0;
}
// match: 0x013EA9A0
int Asura_Audio_System::Platform_CreateStreamingVoice(const unsigned int uStreamHash, const bool bMusic, const bool bFilter, const float fTimeOffset, const unsigned int uDSPChain) {
    return 0;
}
// match: 0x013EA9D0
int Asura_Audio_System::Platform_CreateSubmixVoice(const bool bFilter, const bool bMusic, const unsigned int uDSPChain)
{
    return 0;
}
// match: 0x013EAA00
Asura_Audio_Voice *Asura_Audio_System::Platform_GetVoice(const int iVoiceHandle)
{
    return NULL;
}

// match: 0x013EAA30
bool Asura_Audio_System::Platform_LoadWave(Asura_Chunk_Stream &xStream, const unsigned int uFileSize, const unsigned int uSubType, const unsigned int uFlags, const char *const szFilename)
{
    return false;
}
// match: 0x013EAA60
Asura_Audio_Buffer *Asura_Audio_System::Platform_GetAudioBuffer(const unsigned int uWave)
{
    return NULL;
}


// match: 0x013EAA90
void Asura_Audio_System::Platform_GetDebugInfo(unsigned int &uChannels, unsigned int &uActiveVoices, unsigned int &uActiveStreams, unsigned int &uMaxVoices, char *const szAPIName, unsigned int uAPIBufferSize)
{
}
// match: 0x013EAAC0
bool Asura_Audio_System::Platform_GetDebugStreamFileNameByIndex(unsigned int uIndex, char *const szName, unsigned int uBufferSize)
{
    return false;
}
// match: 0x013EAAF0
void Asura_Audio_System::Platform_DebugRenderOccludedVoices(unsigned int &uNumOccluded)
{
    uNumOccluded = 0;
}



// match: 0x013EAB30
const char *Asura_Audio_System::Platform_GetWaveFilename(const unsigned int uWave)
{
    return NULL;
}

#include "Shadows/Asura_Shadow_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"















// match: 0x013EA260
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_ShadowParameters::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    ASURA_ASSERT(uVersion <= CURRENT_VERSION, "Unknown chunk version!");




    xStream >> m_uFlags;
    xStream >> m_fShadowStrength;
    xStream >> m_fVerticalOffset;

    if (uVersion >= 1) {
        xStream >> m_fShadowSoftness;
    } else {
        m_fShadowSoftness = 1.0f;
    }
}



// match: 0x013EA3C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_ShadowParameters::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    unsigned int uVersion = CURRENT_VERSION;
    xStream << uVersion;
    xStream << m_uFlags;
    xStream << m_fShadowStrength;
    xStream << m_fVerticalOffset;
    xStream << m_fShadowSoftness;
}




// data: 0x01E5F764
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_Shadow_System_Config Asura_Shadow_System::s_xConfig;

// match: 0x013EA480
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Initialise() {}
// match: 0x013EA4B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Reset() {}
// match: 0x013EA4E0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Shutdown() {}
// match: 0x013EA510
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::RegisterShadowCaster(Asura_Animation *pxAnimation, unsigned int uRenderFlags) {}
// match: 0x013EA540
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Asura_Shadow_System::AreShadowsEnabled() { return false; }
// match: 0x013EA570
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Update() {}
// match: 0x013EA5A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::FindShadowCastersForPhoton(Asura_RenderPhotonData *pxData) {}
// match: 0x013EA5D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::FindShadowCastersForProjector(Asura_RenderPhotonData *pxData) {}
// match: 0x013EA600
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Platform_Initialise() {}
// match: 0x013EA630
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Platform_Reset() {}
// match: 0x013EA660
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Asura_Shadow_System::Platform_Shutdown() {}

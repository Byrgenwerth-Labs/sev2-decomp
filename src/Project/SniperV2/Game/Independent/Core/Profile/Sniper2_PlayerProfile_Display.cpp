#include "Sniper2_PlayerProfile_Display.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01E63E06
bool Sniper2_DisplaySettings::s_bBrightnessChanged = false;















// match: 0x01509E50
Sniper2_DisplaySettings::Sniper2_DisplaySettings()
{
}
// match: 0x01509EA0
void Sniper2_DisplaySettings::AddConsoleCommands()
{
}
// match: 0x01509EE0
void Sniper2_DisplaySettings::SetLocalToDefaults()
{
    m_fBrightness = 0.5f;
    s_bBrightnessChanged = true;
}
// match: 0x01509F40
void Sniper2_DisplaySettings::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    switch (iVersion) {

    case 3:
        {
            xStream >> m_fBrightness;
            break;
        }
    case 2:
        {
            xStream >> m_fBrightness;
            unsigned int uTextureQuality;
            xStream >> uTextureQuality;
            unsigned int uShadowQuality;
            xStream >> uShadowQuality;
            unsigned int uAnisotropicFiltering;
            xStream >> uAnisotropicFiltering;
            int iResWidth;
            xStream >> iResWidth;
            int iResHeight;
            xStream >> iResHeight;
            bool bAmbientOcclusion;
            xStream >> bAmbientOcclusion;
            bool bVerticalSync;
            xStream >> bVerticalSync;
            bool bTessellation;
            xStream >> bTessellation;
            bool bAdvancedShadows;
            xStream >> bAdvancedShadows;
            unsigned int uMSAASampleCount;
            xStream >> uMSAASampleCount;
            bool bFullscreenMotionBlur;
            xStream >> bFullscreenMotionBlur;
            bool bMLAA;
            xStream >> bMLAA;
            unsigned int uCSMSunlightShadows;
            xStream >> uCSMSunlightShadows;
            break;
        }
    case 1:
        {
            xStream >> m_fBrightness;
            break;
        }

    default:
        {
            ASURA_ASSERT((iVersion <= CURRENT_CHUNK_VERSION) && (iVersion > INVALID_CHUNK_VERSION), "Unhandled Game General Settings Cloud Version.");
            break;
        }
    }
}
// match: 0x0150A350
void Sniper2_DisplaySettings::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << CURRENT_CHUNK_VERSION;

    xStream << m_fBrightness;
}
// match: 0x0150A3C0
void Sniper2_DisplaySettings::ApplySettings()
{
}

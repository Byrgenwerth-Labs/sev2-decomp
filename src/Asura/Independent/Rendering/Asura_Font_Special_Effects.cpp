#include "Rendering/Asura_Font_Special_Effects.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
















// guess: the inactive count makes every character visible.
#define ASURA_FONT_ALL_CHARS 200000

// match: 0x01151FF0
Asura_Font_Special_Effects::Asura_Font_Special_Effects()
{


    m_fTime = 0.0f;
    m_bRunning = false;
    m_uLastFrame = 0;
    m_fDelayTime = 0.0f;

    m_bTeletypeEnabled = false;
    m_fAlphaFadeTime = 0.0f;
    m_uCharsPerSecond = 100;
    m_fTimePerChar = 1.0f / static_cast<float>(m_uCharsPerSecond);

    m_uNumChars = ASURA_FONT_ALL_CHARS;
    m_eTeletypeDir = ASURA_GUIMENU_TELETYPE_TOP_LEFT;

    m_bDecryptEnabled = false;
    m_fDecryptChangeCharTime = 0.0f;
    m_fDecryptTime = 0.0f;

    m_bCursor = false;
    m_fCursorFlashTime = 0.0f;
    m_fCursorStopTime = 0.0f;
}
// match: 0x01152200
void Asura_Font_Special_Effects::Copy(const Asura_Font_Special_Effects *pxSource)
{
    m_fTime = pxSource->m_fTime;
    m_bRunning = pxSource->m_bRunning;
    m_uLastFrame = pxSource->m_uLastFrame;
    m_fDelayTime = pxSource->m_fDelayTime;

    m_bTeletypeEnabled = pxSource->m_bTeletypeEnabled;
    m_fAlphaFadeTime = pxSource->m_fAlphaFadeTime;
    m_fTimePerChar = pxSource->m_fTimePerChar;
    m_uCharsPerSecond = pxSource->m_uCharsPerSecond;

    m_uNumChars = pxSource->m_uNumChars;
    m_eTeletypeDir = pxSource->m_eTeletypeDir;

    m_bDecryptEnabled = pxSource->m_bDecryptEnabled;
    m_fDecryptChangeCharTime = pxSource->m_fDecryptChangeCharTime;
    m_fDecryptTime = pxSource->m_fDecryptTime;

    m_bCursor = pxSource->m_bCursor;
    m_fCursorFlashTime = pxSource->m_fCursorFlashTime;
    m_fCursorStopTime = pxSource->m_fCursorStopTime;
}

// match: 0x01152330
void Asura_Font_Special_Effects::Start()
{

    m_fTime = 0.0f;
    m_uNumChars = 0;
    m_bRunning = true;
    m_uLastFrame = Asura_Timers::GetFrameNumber();
}

// match: 0x011523B0
void Asura_Font_Special_Effects::Stop()
{
    m_bRunning = false;
    m_uNumChars = ASURA_FONT_ALL_CHARS;
    m_uLastFrame = 0;
}
// match: 0x01152410
unsigned int Asura_Font_Special_Effects::Update()
{
    if (m_bRunning == true) {


        m_uLastFrame = Asura_Timers::GetFrameNumber();


        m_fTime += Asura_Timers::GetFrameTime();

        if (m_bTeletypeEnabled) {


            m_uNumChars = static_cast<unsigned int>((m_fTime - m_fDelayTime) / m_fTimePerChar);

        } else {

            m_uNumChars = ASURA_FONT_ALL_CHARS;
        }
    }
    return m_uNumChars;
}






// match: 0x01152510
// stop: relocation CRC: ucIgnore scope 17, ours 11; six more scopes before the assert, no PDB block or line entry shows whose
float Asura_Font_Special_Effects::CalcCharacterAge(unsigned int uCharPos, unsigned int uStringLength,
                                                   unsigned int uLineStartPos, unsigned int uLineEndPos) const
{
    if (!m_bRunning) {

        return 86400.0f;
    }

    if (!m_bTeletypeEnabled) {

        return m_fTime - m_fDelayTime;
    }






    unsigned int uCharRenderPos = ASURA_FONT_ALL_CHARS;



    switch (m_eTeletypeDir) {


    case ASURA_GUIMENU_TELETYPE_TOP_LEFT:

        uCharRenderPos = uCharPos;

        break;

    case ASURA_GUIMENU_TELETYPE_TOP_RIGHT:

        uCharRenderPos = uLineStartPos;


        uCharRenderPos += uLineEndPos - uCharPos;

        break;

    case ASURA_GUIMENU_TELETYPE_BOTTOM_LEFT:

        uCharRenderPos = uStringLength - uLineEndPos;

        uCharRenderPos += uCharPos - uLineStartPos;

        break;

    case ASURA_GUIMENU_TELETYPE_BOTTOM_RIGHT:

        uCharRenderPos = uStringLength - uCharPos;

        break;

    case ASURA_GUIMENU_TELETYPE_SWEEP_LEFT:

        uCharRenderPos = uCharPos - uLineStartPos;

        break;

    case ASURA_GUIMENU_TELETYPE_SWEEP_RIGHT:

        uCharRenderPos = uLineEndPos - uCharPos;

        break;
    default:
        ASURA_ASSERT(false, "Unknown Teletype direction");
        break;
    }

    float fCharAge = (m_fTime - m_fDelayTime) - static_cast<float>(uCharRenderPos) * m_fTimePerChar;

    return fCharAge;
}

// match: 0x01152700
float Asura_Font_Special_Effects::GetAlpha(float fCharAge) const
{


    if (m_fAlphaFadeTime > 0.0f) {


        float fAlpha = Asura_Maths::Min(1.0f, fCharAge / m_fAlphaFadeTime);
        return fAlpha;
    }

    return 1.0f;
}
// match: 0x011527C0
void Asura_Font_Special_Effects::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;

    xStream >> m_fDelayTime;


    xStream >> m_bTeletypeEnabled;

    unsigned int uCharsPerSecond;
    xStream >> uCharsPerSecond;
    SetCharsPerSecond(uCharsPerSecond);

    xStream >> m_fAlphaFadeTime;

    unsigned int uTeletypeDir;
    xStream >> uTeletypeDir;
    m_eTeletypeDir = static_cast<TeletypeDir>(uTeletypeDir);


    xStream >> m_bDecryptEnabled;
    xStream >> m_fDecryptChangeCharTime;
    xStream >> m_fDecryptTime;

    xStream >> m_bCursor;
    xStream >> m_fCursorFlashTime;
    xStream >> m_fCursorStopTime;

}

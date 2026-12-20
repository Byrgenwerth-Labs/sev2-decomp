#include "ChunkSystem/Asura_Chunk_ReverbPresets.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Sound/Asura_Audio_System.h"

// data: 0x0192D2A0
const int Asura_Chunk_ReverbPresets::iCURRENT_VERSION = 0;






































// match: 0x00C560F0
// Asura_Chunk_ReverbPresets::Process
bool Asura_Chunk_ReverbPresets::Process(Asura_Chunk_Stream &xStream)
{
    if (Version > iCURRENT_VERSION) {


        ASURA_ASSERTF(false, "Reverb presets chunk version (%d) is too new. You may need new code.", Version);

        return false;
    }

    unsigned int uNumReverbs;
    xStream >> uNumReverbs;

    for (unsigned int u = 0; u < uNumReverbs; ++u) {

        Asura_String xName;
        xStream >> xName;

        bool bAlreadyExists;
        Asura_Audio_Reverb *const pxReverb = Asura_Audio_System::AddReverb(xName.GetString(), bAlreadyExists);
        if (bAlreadyExists || pxReverb == NULL) {

            xStream.Skip(44);
        }
        else {
            xStream >> pxReverb->m_iRoom;
            xStream >> pxReverb->m_iRoomHF;
            xStream >> pxReverb->m_fRoomRolloffFactor;
            xStream >> pxReverb->m_fDecayTime;
            xStream >> pxReverb->m_fDecayHFRatio;
            xStream >> pxReverb->m_iReflections;
            xStream >> pxReverb->m_fReflectionsDelay;
            xStream >> pxReverb->m_iReverb;
            xStream >> pxReverb->m_fDiffusion;
            xStream >> pxReverb->m_fDensity;
            xStream >> pxReverb->m_fHFReference;
        }
    }

    return true;
}

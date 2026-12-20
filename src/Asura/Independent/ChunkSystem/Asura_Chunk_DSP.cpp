#include "ChunkSystem/Asura_Chunk_DSP.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Sound/Asura_Audio_DSP.h"
#include "Sound/Asura_Audio_System.h"

// data: 0x01927AF0
const int Asura_Chunk_DSP::iCURRENT_VERSION = 1;














































// match: 0x00C236A0
// Asura_Chunk_DSP::Process
bool Asura_Chunk_DSP::Process(const int iFileHandle)
{

    ASURA_ASSERTF(Version >= 0 && Version <= iCURRENT_VERSION, "Invalid DSP chunk version %d. You may need new code.", Version);

    if (Version <= 0 || Version > iCURRENT_VERSION) return false;

    Asura_Chunk_File_Stream xStream(iFileHandle);

    unsigned int uNumChains;
    xStream >> uNumChains;

    for (unsigned int u = 0; u < uNumChains; ++u) {

        Asura_Audio_DSPChain xChain;

        xStream >> xChain.m_xName;
        const unsigned int uChainHash = xChain.m_xName.GetHash();

        xStream >> xChain.m_uNumEffects;
        xChain.m_ppxEffects = new Asura_DSP_Params *[xChain.m_uNumEffects];

        ASURA_ASSERT(xChain.m_ppxEffects, "Failed to allocate effect chain.");
        if (!xChain.m_ppxEffects) return false;

        const unsigned int uSize = sizeof(Asura_DSP_Params *) * xChain.m_uNumEffects;
        if (xChain.m_uNumEffects > 0) {

            Asura_Mem::Set(xChain.m_ppxEffects, 0, uSize);
        }


        for (unsigned int uEffect = 0; uEffect < xChain.m_uNumEffects; ++uEffect) {


            unsigned int uDSPType;
            xStream >> uDSPType;

            Asura_DSP_Params *pxEffect = Asura_DSP_Params::CreateEffect((Asura_Audio_DSPType)uDSPType);

            if (pxEffect) {

                pxEffect->ReadFromChunkStream(xStream);

                xChain.m_ppxEffects[uEffect] = pxEffect;
            }
            else {

                return false;
            }
        }
        Asura_Audio_System::AddDSPChain(uChainHash, &xChain);
    }

    return true;
}

#include "ChunkSystem/Asura_Chunk_GI_Solution.h"
#include "Light/Asura_GI_Solution.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Debugging/Asura_Logfile.h"























// match: 0x00C2DAC0
bool Asura_Chunk_GI_Solution::Process(int hFile) const
{



    if (Version > CHUNK_VERSION) {

        ASURA_ASSERT(false, "Chunk version is too new. You need a new executable.");
        return false;
    }


    if (Version < 2) {

        ASURA_OUTPUT_TO_DEBUGGER("INFO: Loading chunk v%i (current version is v%i.)\n", Version, CHUNK_VERSION);
    }




    const bool bNextGen = true;

    const bool bUncompressed = (Flags & ChunkFlag_SamplesUncompressed) != 0;

    if (bUncompressed != bNextGen) {

        ASURA_ASSERT(false, "Mixing current-gen and next-gen GI solution chunks. Recalc and resave.");
        return false;
    }

    float afDecompressCoefficientMinimum[12];
    float afDecompressCoefficientScale[12];

    if (!bUncompressed) {


        Asura_FileAccess::ReadData(hFile, afDecompressCoefficientMinimum, sizeof(afDecompressCoefficientMinimum), false);
        Asura_FileAccess::ReadData(hFile, afDecompressCoefficientScale, sizeof(afDecompressCoefficientScale), false);
    }

    // RULE-EXCEPTION: R35, braces change the scope number of the samples assertion.
    if (m_uNumberOfSamples == 0) return false;

    unsigned int uLightSets = 0;
    if (Version > 2) {

        Asura_FileAccess::ReadData(hFile, &uLightSets, sizeof(uLightSets), false);
    }

















    if (Asura_GI_Solution::GetCurrentHandler().m_pxSamples) {











        ASURA_ASSERT(false, "Samples already loaded?");

        Asura_GI_Solution::GetCurrentHandler().Reset();
    }

    Asura_GI_Solution::GetCurrentHandler().m_uNumberOfSamples = m_uNumberOfSamples;

    Asura_GI_Solution::GetCurrentHandler().m_pxSamples = m_uNumberOfSamples > 0 ? new Asura_GI_IrradianceSample[m_uNumberOfSamples] : NULL;

    if (!Asura_GI_Solution::GetCurrentHandler().m_pxSamples) {


        return false;
    }







    Asura_FileAccess::ReadData(hFile, Asura_GI_Solution::GetCurrentHandler().m_pxSamples, m_uNumberOfSamples * sizeof(Asura_GI_IrradianceSample), false);














    return true;
}
// match: 0x00C2DEF0
bool Asura_Chunk_GI_Solution::Create(Asura_SaveBlock &xSaveBlock)
{








    return true;


}


// match: 0x00C2DF20
bool Asura_Chunk_GI_Solution::Create(Asura_Chunk_Stream &xStream)
{























































    return true;

}

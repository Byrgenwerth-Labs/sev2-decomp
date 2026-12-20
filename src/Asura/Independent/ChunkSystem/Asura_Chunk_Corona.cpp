#include "ChunkSystem/Asura_Chunk_Corona.h"
#include "Core/Asura_TextureManagement.h"
#include "FileAccess/Asura_FileAccess.h"
#include "SpecialFX/Asura_Corona_System.h"
#include "SpecialFX/Asura_StaticCorona_System.h"





























// match: 0x00C1A060
bool Asura_Chunk_Corona::Process(int iFileHandle) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_CORONA_VERSION, "Unknown chunk version");
    // RULE-EXCEPTION: R35, braces change the second ucIgnore's scope and relocation CRC.
    if (m_iNumberOfCoronas == 0) return false;

    int iFirstCorona = Asura_StaticCorona_System::AllocateOnLoad(m_iNumberOfCoronas);

    if (Version > 0) {






        Asura_FileAccess::SkipData(iFileHandle, sizeof(int), false);
    }


    for (int i = 0; i < m_iNumberOfCoronas; ++i) {

        Asura_StaticCorona *pxCorona = Asura_StaticCorona_System::GetCorona(i + iFirstCorona);
        ASURA_ASSERT(pxCorona, "");

        if (Version >= 1) {






            Asura_FileAccess::SkipData(iFileHandle, 12, false);
        }














        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_fRed, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_fGreen, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_fBlue, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_fRadius, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_iTextureID, sizeof(int), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_xPosition, sizeof(Asura_Vector_3), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_xDirection, sizeof(Asura_Vector_3), false);
        Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_uFlags, sizeof(unsigned int), false);

        if (Version >= 2) {






            Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);
        }


        if (Version >= 3) {




            Asura_FileAccess::SkipData(iFileHandle, sizeof(int), false);
        }








        if (Version >= 4) {

            Asura_FileAccess::ReadData(iFileHandle, &pxCorona->m_fVolumetricDepthScale, sizeof(float), false);

        } else {

            pxCorona->m_fVolumetricDepthScale = Asura_Corona_System::GetDefaultVolumetricDepthScale();
        }



        if (pxCorona->m_iTextureID != -1) {

            pxCorona->m_iTextureID = Asura_Texture_Management::ConvertIndex(pxCorona->m_iTextureID);
        }


        pxCorona->UpdateCorona();

    }
    return true;
}

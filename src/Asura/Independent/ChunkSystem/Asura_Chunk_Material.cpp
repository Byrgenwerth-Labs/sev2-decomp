#include "ChunkSystem/Asura_Chunk_Material.h"
#include "Core/Asura_Material_System.h"
#include "Core/Asura_TextureManagement.h"
#include "FileAccess/Asura_FileAccess.h"









































// match: 0x00C3CB50
// stop: MATCH? repeated ucIgnore statics (tool gap)
bool Asura_Chunk_Material::Process(int iFileHandle) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_MATERIAL_VERSION, "Unknown chunk version");
    Asura_Material_System::NewConversionList(m_iNumberOfMaterials);

    ASURA_ASSERTF(static_cast< u_int>( m_iNumberOfMaterials) <= Asura_Material_System::GetFreeMaterialCount(), "Not enough Material Slots. %d needed. %d free. %d used", m_iNumberOfMaterials, Asura_Material_System::GetFreeMaterialCount(), Asura_Material_System::GetActiveMaterialCount());

    for (int i = 0; i < m_iNumberOfMaterials; ++i) {


        int iMaterialIndex = Asura_Material_System::CreateMaterial(i);
        if (iMaterialIndex == -1)
            return false;

        Asura_Material *pxMaterial = Asura_Material_System::GetMaterial(iMaterialIndex);
        ASURA_ASSERT(pxMaterial, "");

        int iNumTextures = Version >= 2 ? 2 : 1;
        for (int iTexture = 0; iTexture < iNumTextures; ++iTexture) {

            Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_iTextureID[iTexture], sizeof(int), false);

            if (Version >= 3) {

                Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_iNormalMapID[iTexture], sizeof(int), false);
            }


            if (Version >= 5) {

                Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_iSpecularMapID[iTexture], sizeof(int), false);
            }
        }
        Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_uMaterialFlags, sizeof(unsigned int), false);
        if (Version < 1) {

            pxMaterial->m_uProjectFlags = 0;

        } else {

            Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_uProjectFlags, sizeof(unsigned int), false);
        }

        if (Version < 4) {

            pxMaterial->m_uAnimHash = 0;

        } else {

            Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_uAnimHash, sizeof(unsigned int), false);
        }

        if (Version < 6) {

            pxMaterial->m_uSpecularColour = 0xFFFFFFFF;

        } else {

            Asura_FileAccess::ReadData(iFileHandle, &pxMaterial->m_uSpecularColour, sizeof(unsigned int), false);
        }



        for (int j = 0; j < 2; ++j) {

            if (pxMaterial->m_iTextureID[j] != -1) {

                pxMaterial->m_iTextureID[j] = Asura_Texture_Management::ConvertIndex(pxMaterial->m_iTextureID[j]);
            }
            if (pxMaterial->m_iNormalMapID[j] != -1) {

                pxMaterial->m_iNormalMapID[j] = Asura_Texture_Management::ConvertIndex(pxMaterial->m_iNormalMapID[j]);
            }


            if (pxMaterial->m_iSpecularMapID[j] != -1) {

                pxMaterial->m_iSpecularMapID[j] = Asura_Texture_Management::ConvertIndex(pxMaterial->m_iSpecularMapID[j]);
            }

        }



































        Asura_ChunkLoading_System::YieldBackgroundProcessing();
    }
    return true;
}



















































// match: 0x00C3D210
bool Asura_Chunk_MaterialNames::Process(int iFileHandle) const
{


















    return false;

}

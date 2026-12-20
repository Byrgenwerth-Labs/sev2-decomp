#include "ChunkSystem/Asura_Chunk_Texture.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Material_System.h"


























































// match: 0x00C643A0
bool Asura_Chunk_TextureNames::Process(Asura_Chunk_Stream &xStream) const
{
    int iTextureResetGroup = Asura_Texture_Management::GetTextureResetGroup();


















    return Process(xStream, iTextureResetGroup);

}
// match: 0x00C64450
bool Asura_Chunk_TextureNames::Process(Asura_Chunk_Stream &xStream, int iTextureResetGroup) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_TEXTURENAMES_VERSION, "Unknown chunk version");

    Asura_Texture_Management::NewConversionList(NumberOfTextures);


    if (Version < 3) {


        Asura_Material_System::NewConversionList(NumberOfTextures);
    }

    for (int i = 0; i < NumberOfTextures; ++i) {
        char acTextureName[200];

        xStream.ReadString(acTextureName, sizeof(acTextureName));







        int iTextureID = Asura_Texture_Management::AddTexture(acTextureName, i, iTextureResetGroup);


        if (Version < 3) {


            int iMaterialID = Asura_Material_System::CreateMaterial(i);
            if (iMaterialID != -1) {

                Asura_Material *pxMaterial = Asura_Material_System::GetMaterial(iMaterialID);
                ASURA_ASSERT(pxMaterial, "");

                pxMaterial->m_iTextureID[0] = iTextureID;
            }
        }

        Asura_ChunkLoading_System::YieldBackgroundProcessing();
    }
    return true;
}


















































// guess: Version 0 stored these material bits in each texture's flags.
#define ASURA_LEGACY_MATERIAL_FLAGS 0x5E87

// match: 0x00C646C0
bool Asura_Chunk_TextureFlags::Process(Asura_Chunk_Stream &xStream) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_TEXTUREFLAGS_VERSION, "Unknown chunk version");










    for (int i = 0; i < NumberOfTextures; ++i) {
        int iFlags;


        xStream >> iFlags;
        if (iFlags) {

            if (Version == 0) {


                int iMaterialID = Asura_Material_System::ConvertIndex(i);
                Asura_Material *pxMaterial = Asura_Material_System::GetMaterial(iMaterialID);

                if (pxMaterial) pxMaterial->m_uMaterialFlags |= iFlags & ASURA_LEGACY_MATERIAL_FLAGS;
                iFlags &= ~ASURA_LEGACY_MATERIAL_FLAGS;
            }






            int iNewIndex = Asura_Texture_Management::ConvertIndex(i);



























            iFlags |= Asura_Texture_Management::GetTextureFlags(iNewIndex);
            Asura_Texture_Management::SetTextureFlags(iNewIndex, iFlags);










        }
    }
    return true;
}

#include "ChunkSystem/Asura_Chunk_TiledTexture.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TiledTextureManagement.h"
#include "Core/Asura_TextureManagement.h"

#define ASURA_CHUNK_TILEDTEXTURE_VERSION 3





























// match: 0x00C654D0
bool Asura_Chunk_TiledTexture::Process(int xFileHandle) const
{
    Asura_Chunk_File_Stream xStream(xFileHandle);

    return Process(xStream, NULL, NULL);
}
// match: 0x00C655B0
bool Asura_Chunk_TiledTexture::Process(Asura_Chunk_Stream &xStream, Asura_String *const pxTileNameBegin, Asura_String *const pxTileNameEnd) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_TILEDTEXTURE_VERSION, "Tiled Texture - Unsupported Chunk version!");

    Asura_TiledTextureInfo xTileToAdd;
    Asura_String xNameOfParentTexture;
    unsigned int uTextureHashID;


    xStream >> xNameOfParentTexture;

    if (Version > 1) {

        xStream >> uTextureHashID;

    } else {

        uTextureHashID = Asura_GetHashID_IgnoreExtension(xNameOfParentTexture.GetString());
    }









    for (int i = 0; i < m_iNTiles; ++i) {


        xStream >> xTileToAdd;

        if (Version < 3) {


            const float fOffset = 0.5f;
            const float fTiledToWidth = xTileToAdd.m_TiledToWidth;
            const float fTiledToHeight = xTileToAdd.m_TiledToHeight;
            xTileToAdd.m_fu1 -= fOffset / fTiledToWidth;
            xTileToAdd.m_fv1 -= fOffset / fTiledToHeight;
            xTileToAdd.m_fu2 -= fOffset / fTiledToWidth;
            xTileToAdd.m_fv2 -= fOffset / fTiledToHeight;
        }

        xTileToAdd.m_uTextureHashID = uTextureHashID;

        if (Version > 1) {




            xStream.SkipString();



            xStream >> xTileToAdd.m_uTileHashID;



            xTileToAdd.m_iIndexOfTextureUsed = Asura_Texture_Management::GetIndexFromHashID(xTileToAdd.m_uTextureHashID);

        } else {






            Asura_String xTileTextureName;
            xStream >> xTileTextureName;
            xTileToAdd.m_uTileHashID = Asura_GetHashID(xTileTextureName.GetString());




            xTileToAdd.m_iIndexOfTextureUsed = -1;
        }























        xTileToAdd.m_xNameOfTextureUsed = xNameOfParentTexture;


















        Asura_TiledTextureManagement::AddTile(xTileToAdd);

    }

    return true;
}

// match: 0x00C659F0
const Asura_TiledTextureInfo &operator>>(Asura_Chunk_Stream &xStream, Asura_TiledTextureInfo &xOut)
{
    xStream >> xOut.m_fu1;
    xStream >> xOut.m_fv1;
    xStream >> xOut.m_fu2;
    xStream >> xOut.m_fv2;
    xStream >> xOut.m_TiledToWidth;
    xStream >> xOut.m_TiledToHeight;

    return xOut;
}

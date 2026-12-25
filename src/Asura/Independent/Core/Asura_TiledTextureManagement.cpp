#include "Core/Asura_TiledTextureManagement.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Stream.h"
#include "Core/Asura_Hash.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Debugging/Asura_LogFile.h"

// data: 0x0193A204
const int Asura_TiledTextureManagement::ASURA_TILEDTEXTURE_UNKNOWN_FILE = -1;

// data: 0x0193A208
const int Asura_TiledTextureManagement::ASURA_TILEDTEXTURE_NONE = -1;

struct Asura_InternalTileGroupingInfo {
    unsigned int xTextureHashID;
    Asura_Collection_Vector<unsigned int> xTileHashIDList;
};




































// match: 0x00CEFC50
Asura_InternalTiledTextureInfo::Asura_InternalTiledTextureInfo()
{
    m_bInUse = false;
}

// data: 0x01B9A0F4
static Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> > g_xTiles(64);





// match: 0x00CF00D0
static unsigned int CountTiles()
{
    return g_xTiles.GetSize();
}






// match: 0x00CEFCB0
void Asura_TiledTextureManagement::Initialise()
{


    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {






        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        ASURA_ASSERT(!pxTile->m_bInUse, "");
        xIter.Next();
    }

    PlatformProject_Initialise();
}
// match: 0x00CEFDD0
void Asura_TiledTextureManagement::Shutdown()
{
    ResetInternal(0u, static_cast<unsigned int>(-1));


    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {

        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        ASURA_ASSERT(!pxTile->m_bInUse, "");
        xIter.Next();
    }

}

// match: 0x00CEFF00
void Asura_TiledTextureManagement::Reset()
{
    ResetInternal(2u, static_cast<unsigned int>(-1));
}

// match: 0x00CEFF50
void Asura_TiledTextureManagement::Reset(unsigned int uResetGroup)
{
    ResetInternal(uResetGroup, uResetGroup);
}

// match: 0x00CEFFB0
void Asura_TiledTextureManagement::ResetInternal(unsigned int uMinResetGroup, unsigned int uMaxResetGroup)
{
    ASURA_OUTPUT_TO_DEBUGGER("Asura_TiledTextureManagement::Reset(): %u tiles at reset\n", CountTiles());
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        if (!pxTile->m_bInUse) {
            xIter.Next();
            continue;
        }
        const unsigned int uResetGroup = pxTile->m_uResetGroup;
        if (uMinResetGroup > uResetGroup || uResetGroup > uMaxResetGroup) {
            xIter.Next();
            continue;
        }
        DeleteTileInternal(xIter, true);
    }
}

// match: 0x00CF0120
bool Asura_TiledTextureManagement::AddTile(const unsigned int uHashIDOfTile, Asura_TiledTextureInfo &xNewTile)
{
    xNewTile.m_uTileHashID = uHashIDOfTile;
    return AddTileInternal(xNewTile);
}

// match: 0x00CF0180
bool Asura_TiledTextureManagement::AddTile(const Asura_TiledTextureInfo &xNewTile)
{
    return AddTileInternal(xNewTile);
}

// match: 0x00CF01D0
void Asura_TiledTextureManagement::DeleteTile(unsigned int uHashIDOfTile)
{
    DeleteTileInternal(uHashIDOfTile, true);
}

// match: 0x00CF0220
bool Asura_TiledTextureManagement::DestroyTexture(const unsigned int uTextureHashID)
{
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        if (pxTile->m_bInUse && pxTile->m_uTextureHashID == uTextureHashID) {
            DeleteTileInternal(xIter, true);
        } else {
            xIter.Next();
        }
    }
    const int iTextureID = Asura_Texture_Management::GetIndexFromHashID(uTextureHashID);
    bool bSuccess = !IsTextureUsedByAnyTile(iTextureID);
    if (bSuccess) {
        Asura_Texture_Management::DestroyTexture(iTextureID);
    }
    return bSuccess;
}

// match: 0x00CF0360
bool Asura_TiledTextureManagement::DestroyTexture(const char *szTextureName)
{
    return DestroyTexture(Asura_GetHashID_IgnoreExtension(szTextureName));
}

// match: 0x00CF03C0
bool Asura_TiledTextureManagement::Render(const unsigned int uTileHash, const Asura_Vector_2 &xPosition, const unsigned int uColour, ASURA_TRANSLUCENCY_MODE eTranslucency)
{
    const Asura_TiledTextureInfo *pxTile = GetTileInfoByHash(uTileHash);
    if (pxTile == NULL) {
        return false;
    } else {
        const float fWidth = pxTile->GetWidthInPixels();
        const float fHeight = pxTile->GetHeightInPixels();
        Asura_Overlay_Quad xQuad;
        xQuad.Colour = uColour;
        xQuad.TextureIndex = pxTile->m_iIndexOfTextureUsed;
        xQuad.TranslucencyMode = eTranslucency;
        xQuad.SetRectUV(pxTile->m_fu1, pxTile->m_fv1, pxTile->m_fu2 - pxTile->m_fu1, pxTile->m_fv2 - pxTile->m_fv1);
        xQuad.SetRectXY(xPosition[0], xPosition[1], fWidth, fHeight);
        xQuad.Render(true);
        return true;
    }
}

// match: 0x00CF06B0
bool Asura_TiledTextureManagement::Render(const unsigned int uTileHash, const Asura_Vector_2 &xPosition, const unsigned int uColour, const float fRotateTheta, ASURA_TRANSLUCENCY_MODE eTranslucency, const float fU1, const float fV1, const float fU2, const float fV2)
{
    const Asura_TiledTextureInfo *pxTile = GetTileInfoByHash(uTileHash);
    if (pxTile == NULL) {
        return false;
    } else {
        const float fWidth = pxTile->GetWidthInPixels();
        const float fHeight = pxTile->GetHeightInPixels();
        Asura_Overlay_Quad xQuad;
        xQuad.Colour = uColour;
        xQuad.TextureIndex = pxTile->m_iIndexOfTextureUsed;
        xQuad.TranslucencyMode = eTranslucency;
        const float fFinalU1 = (pxTile->m_fu2 - pxTile->m_fu1) * fU1 + pxTile->m_fu1;
        const float fFinalU2 = (pxTile->m_fu2 - pxTile->m_fu1) * fU2 + pxTile->m_fu1;
        const float fFinalV1 = (pxTile->m_fv2 - pxTile->m_fv1) * fV1 + pxTile->m_fv1;
        const float fFinalV2 = (pxTile->m_fv2 - pxTile->m_fv1) * fV2 + pxTile->m_fv1;
        xQuad.SetRectUV(fFinalU1, fFinalV1, fFinalU2 - fFinalU1, fFinalV2 - fFinalV1);
        xQuad.SetRotatedRectXY(xPosition[0], xPosition[1], fWidth, fHeight, fRotateTheta);
        xQuad.Render(true);
        return true;
    }
}

// match: 0x00CF0910
bool Asura_TiledTextureManagement::Render(const unsigned int uTileHash, const Asura_Vector_2 &xPosition, const Asura_Vector_2 &xSize, const unsigned int uColour, ASURA_TRANSLUCENCY_MODE eTranslucency, const float fU1, const float fV1, const float fU2, const float fV2)
{
    const Asura_TiledTextureInfo *pxTile = GetTileInfoByHash(uTileHash);
    if (pxTile == NULL) {
        return false;
    } else {
        Asura_Overlay_Quad xQuad;
        xQuad.Colour = uColour;
        xQuad.TextureIndex = pxTile->m_iIndexOfTextureUsed;
        xQuad.TranslucencyMode = eTranslucency;
        const float fFinalU1 = (pxTile->m_fu2 - pxTile->m_fu1) * fU1 + pxTile->m_fu1;
        const float fFinalU2 = (pxTile->m_fu2 - pxTile->m_fu1) * fU2 + pxTile->m_fu1;
        const float fFinalV1 = (pxTile->m_fv2 - pxTile->m_fv1) * fV1 + pxTile->m_fv1;
        const float fFinalV2 = (pxTile->m_fv2 - pxTile->m_fv1) * fV2 + pxTile->m_fv1;
        xQuad.SetRectUV(fFinalU1, fFinalV1, fFinalU2 - fFinalU1, fFinalV2 - fFinalV1);
        xQuad.SetRectXY(xPosition[0], xPosition[1], xSize[0], xSize[1]);
        xQuad.Render(true);
        return true;
    }
}

// match: 0x00CF0B40
bool Asura_TiledTextureManagement::Render(const unsigned int uTileHash, const Asura_Bounding_Rectangle &xRect, const unsigned int uColour, ASURA_TRANSLUCENCY_MODE eTranslucency)
{
    const Asura_TiledTextureInfo *pxTile = GetTileInfoByHash(uTileHash);
    if (pxTile == NULL) {
        return false;
    } else {
        Asura_Overlay_Quad xQuad;
        xQuad.Colour = uColour;
        xQuad.TextureIndex = pxTile->m_iIndexOfTextureUsed;
        xQuad.TranslucencyMode = eTranslucency;
        xQuad.SetRectUV(pxTile->m_fu1, pxTile->m_fv1, pxTile->m_fu2 - pxTile->m_fu1, pxTile->m_fv2 - pxTile->m_fv1);
        xQuad.SetRectXY(xRect.MinX, xRect.MinY, xRect.GetWidth(), xRect.GetHeight());
        xQuad.Render(true);
        return true;
    }
}

// match: 0x00CF0D90
const Asura_TiledTextureInfo *Asura_TiledTextureManagement::GetTileInfoByHash(unsigned int uHashIDOfTile)
{
    Asura_InternalTiledTextureInfo **ppxInfo = g_xTiles.Find(uHashIDOfTile);
    if (ppxInfo != NULL) {
        return *ppxInfo;
    }
    return NULL;
}

// match: 0x00CF0E00
void Asura_TiledTextureManagement::SetTextureHandlesFromNames()
{
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        if (pxTile->m_bInUse) {
            pxTile->m_iIndexOfTextureUsed = Asura_Texture_Management::GetTextureIndex(pxTile->m_xNameOfTextureUsed);
        }
        xIter.Next();
    }
}

// match: 0x00CF0F40
void Asura_TiledTextureManagement::SetTextureHandlesFromHash()
{
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        if (pxTile->m_bInUse) {
            pxTile->m_iIndexOfTextureUsed = Asura_Texture_Management::GetIndexFromHashID(pxTile->m_uTextureHashID);
        }
        xIter.Next();
    }
}

// match: 0x00CF1020
void Asura_TiledTextureManagement::SetResetGroup(unsigned int uHash, unsigned int uResetGroup)
{
    Asura_InternalTiledTextureInfo **ppxTileInfo = g_xTiles.Find(uHash);
    if (ppxTileInfo != NULL && *ppxTileInfo != NULL) {
        (*ppxTileInfo)->m_uResetGroup = uResetGroup;
    }
}






















































































// match: 0x00CF10A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations; 0 structural line diffs, only temp layout left)
int Asura_TiledTextureManagement::MakeTileIDList(unsigned int *puContainer, const int iSize)
{
    int iID = 0;



    Asura_Collection_HashTable<unsigned int, Asura_InternalTileGroupingInfo *, Asura_Default_Hash<unsigned int> > xTextureBuckets(4u, NULL);

    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {

        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();




        if (pxTile != NULL && pxTile->m_bInUse) {


            Asura_InternalTileGroupingInfo **ppxTileInfo = xTextureBuckets.Find(pxTile->m_uTextureHashID);

            if (ppxTileInfo != NULL) {

                (*ppxTileInfo)->xTileHashIDList.PushBack(pxTile->m_uTileHashID);

            } else {

                Asura_InternalTileGroupingInfo *pxTileInfo = new Asura_InternalTileGroupingInfo;
                pxTileInfo->xTextureHashID = pxTile->m_uTextureHashID;
                pxTileInfo->xTileHashIDList.Reserve(iSize);
                pxTileInfo->xTileHashIDList.PushBack(pxTile->m_uTileHashID);
                xTextureBuckets.Insert(pxTile->m_uTextureHashID, pxTileInfo);
            }
        }

        xIter.Next();
    }


    for (Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTileGroupingInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTileGroupingInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTileGroupingInfo *> > xBucketIter = xTextureBuckets.BeginIteration(); xBucketIter.IsIterating(); xBucketIter.Next()) {
        Asura_InternalTileGroupingInfo *pxTileInfo = xBucketIter.GetData();

        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xGroupIter = pxTileInfo->xTileHashIDList.BeginIteration(); xGroupIter.IsIterating(); xGroupIter.Next()) {
            const unsigned int uTileHashID = xGroupIter.GetData();
            if (iID < iSize) {
                puContainer[iID++] = uTileHashID;
            }
        }
        delete pxTileInfo;
    }
    return iID;
}

// match: 0x00CF1550
void Asura_TiledTextureManagement::WriteResetGroupReport(unsigned int uGroup, Asura_Stream &xLog)
{
    const unsigned int uLOGBUFFERSIZE = 96u;
    char szLogBuffer[uLOGBUFFERSIZE];
    bool bFirst = true;
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        if (pxTile != NULL && pxTile->m_bInUse && pxTile->m_uResetGroup == uGroup) {
            Asura_PrintfToBfr(szLogBuffer, "TiledTexture:\t(0x%08x)\t%s\n", uLOGBUFFERSIZE, true, pxTile->m_uTileHashID, pxTile->m_xNameOfTextureUsed.GetString());
            xLog << szLogBuffer;
            if (bFirst) {
                bFirst = false;
            }
        }
    }
    if (bFirst) {
        xLog << "TextureTile:\t\t\tNone\n";
    }
}

// match: 0x00CF1700
bool Asura_TiledTextureManagement::IsTileInUse(unsigned int uHash)
{
    Asura_InternalTiledTextureInfo **ppxTileInfo = g_xTiles.Find(uHash);
    return (ppxTileInfo != NULL && *ppxTileInfo != NULL && (*ppxTileInfo)->m_bInUse);
}









// match: 0x00CF17A0
bool Asura_TiledTextureManagement::AddTileInternal(const Asura_TiledTextureInfo &xNewTile)
{
    Asura_InternalTiledTextureInfo *pxTile = NULL;

    Asura_InternalTiledTextureInfo **ppxTileInfo = g_xTiles.Find(xNewTile.m_uTileHashID);
    if (ppxTileInfo != NULL) {

        pxTile = *ppxTileInfo;
    }


    if (pxTile != NULL) {





        return false;
    }



    if (pxTile == NULL) {
        pxTile = new Asura_InternalTiledTextureInfo;
        if (pxTile == NULL) {
            return false;
        }
    }
    *static_cast<Asura_TiledTextureInfo *>(pxTile) = xNewTile;
    pxTile->m_uResetGroup = Asura_Texture_Management::GetTextureResetGroup();
    pxTile->m_bInUse = true;
    g_xTiles.Insert(xNewTile.m_uTileHashID, pxTile);
    return true;
}

// match: 0x00CF19D0
int Asura_TiledTextureManagement::Size()
{
    return g_xTiles.GetSize();
}

// match: 0x00CF1A20
void Asura_TiledTextureManagement::DeleteTileInternal(unsigned int uHash, bool bDestroyUnusedTextures)
{
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xFindIter = g_xTiles.FindIterator(uHash);
    DeleteTileInternal(xFindIter, bDestroyUnusedTextures);
}

// match: 0x00CF1AD0
void Asura_TiledTextureManagement::DeleteTileInternal(Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > &xIter, bool bDestroyUnusedTextures)
{
    if (xIter.IsValid()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        pxTile->m_bInUse = false;
        if (bDestroyUnusedTextures) {
            if (!IsTextureUsedByAnyTile(pxTile->m_iIndexOfTextureUsed)) {
                Asura_Texture_Management::DestroyTexture(pxTile->m_iIndexOfTextureUsed);
            }
        }
        g_xTiles.Erase(xIter);
        delete pxTile;
    }
}

// match: 0x00CF1CA0
bool Asura_TiledTextureManagement::IsTextureUsedByAnyTile(int iTexID)
{
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > xIter = g_xTiles.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_InternalTiledTextureInfo *pxTile = xIter.GetData();
        if (pxTile->m_bInUse && pxTile->m_iIndexOfTextureUsed == iTexID) {
            return true;
        }
        xIter.Next();
    }
    return false;
}

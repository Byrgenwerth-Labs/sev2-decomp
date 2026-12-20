#pragma once

#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "Rendering/Asura_RenderStates.h"

class Asura_Stream;
class Asura_Bounding_Rectangle;

template<typename T> struct Asura_Default_Hash;
template<typename TKey, typename TVal> class Asura_CollectionNode_HashTable;
template<typename TKey, typename TVal, typename THash> class Asura_Collection_HashTable;
template<typename TCol, typename TVal, typename TNode> class Asura_Iterator_HashTable;

class Asura_TiledTextureInfo {
public:
    // match: 0x00CF05B0
    // Asura_TiledTextureInfo::GetHeightInPixels
    float GetHeightInPixels() const { return (m_fv2 - m_fv1) * m_TiledToHeight; }

    // match: 0x00CF0600
    // Asura_TiledTextureInfo::GetWidthInPixels
    float GetWidthInPixels() const { return (m_fu2 - m_fu1) * m_TiledToWidth; }

    // match: 0x00F86F90
    // Asura_TiledTextureInfo::GetSizeInPixels
    Asura_Vector_2 GetSizeInPixels() const { return Asura_Vector_2(GetWidthInPixels(), GetHeightInPixels()); }

    Asura_String m_xNameOfTextureUsed;
    int m_iIndexOfTextureUsed;
    float m_fu1;
    float m_fv1;
    float m_fu2;
    float m_fv2;
    float m_TiledToWidth;
    float m_TiledToHeight;
    unsigned int m_uTileHashID;
    unsigned int m_uTextureHashID;
    unsigned int m_uResetGroup;
};

class Asura_InternalTiledTextureInfo : public Asura_TiledTextureInfo {
public:
    Asura_InternalTiledTextureInfo();

    bool m_bInUse;
};

class Asura_TiledTextureManagement {
public:
    static const int ASURA_TILEDTEXTURE_UNKNOWN_FILE;
    static const int ASURA_TILEDTEXTURE_NONE;

    static void Initialise();
    static void Reset();
    static void Reset(unsigned int uResetGroup);
    static void Shutdown();
    static bool AddTile(const unsigned int uHashID, Asura_TiledTextureInfo &xInfo);
    static bool AddTile(const Asura_TiledTextureInfo &xInfo);
    static void DeleteTile(unsigned int uHashID);
    static bool DestroyTexture(const unsigned int uHashID);
    static bool DestroyTexture(const char *szName);
    static bool Render(const unsigned int uHashID, const Asura_Vector_2 &vPos, const unsigned int uColour, const ASURA_TRANSLUCENCY_MODE eMode);
    static bool Render(const unsigned int uHashID, const Asura_Vector_2 &vPos, const Asura_Vector_2 &vSize, const unsigned int uColour, const ASURA_TRANSLUCENCY_MODE eMode, const float fAngle, const float fScaleX, const float fScaleY, const float fZ);
    static bool Render(const unsigned int uHashID, const Asura_Bounding_Rectangle &xRect, const unsigned int uColour, const ASURA_TRANSLUCENCY_MODE eMode);
    static bool Render(const unsigned int uHashID, const Asura_Vector_2 &vPos, const unsigned int uColour, const float fScale, const ASURA_TRANSLUCENCY_MODE eMode, const float fAngle, const float fScaleX, const float fScaleY, const float fZ);
    static void SetTextureHandlesFromNames();
    static void SetTextureHandlesFromHash();
    static const Asura_TiledTextureInfo *GetTileInfoByHash(unsigned int uHashID);
    static void SetResetGroup(unsigned int uHashID, unsigned int uResetGroup);
    static int Size();
    static int MakeTileIDList(unsigned int *puList, const int iMaxSize);
    static void WriteResetGroupReport(unsigned int uResetGroup, Asura_Stream &xStream);
    static bool IsTileInUse(unsigned int uHashID);

private:
    static bool AddTileInternal(const Asura_TiledTextureInfo &xInfo);
    static void DeleteTileInternal(unsigned int uHashID, bool bDestroyTexture);
    static void DeleteTileInternal(Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_InternalTiledTextureInfo *, Asura_Default_Hash<unsigned int> >, Asura_InternalTiledTextureInfo *, Asura_CollectionNode_HashTable<unsigned int, Asura_InternalTiledTextureInfo *> > &xIter, bool bDestroyTexture);
    static bool IsTextureUsedByAnyTile(int iTextureIndex);
    static void ResetInternal(unsigned int uResetGroup, unsigned int uMask);
    static void PlatformProject_Initialise();
};

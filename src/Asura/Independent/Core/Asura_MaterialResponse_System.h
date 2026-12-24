#pragma once

#include "Rendering/Asura_Colour.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_BinaryTree.h"
#include "Core/Asura_Maths.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
class Asura_Animation;
template <typename T> class Asura_ConstReferenceWrapper;
class Asura_TextureAnimationController;

#define uASURA_MRPS_HASH_BITMASK_TERMINATOR 0x8000000000000000ULL

// pdbx: 0x6212, 344 bytes
class Asura_MaterialResponse {
    friend class Asura_MaterialResponse_System;
    friend class Asura_Chunk_MaterialResponse;
public:
    enum TEXTURE_SLOT_ID {
        ALBEDO_TEXTURE = 0,
        NORMAL_MAP = 1,
        SPECULAR_MAP = 2,
        TRANSPARENCY_MAP = 3,
        SELFILLUMINATION_MAP = 4,
        ENVIRONMENT_MAP = 5,
        REFLECTIVITY_MASK = 6,
        PARALLAX_MAP = 7,
        DETAIL_MAP = 8,
        DETAIL_NORMAL_MAP = 9,
        NUMBER_OF_TEXTURE_SLOTS = 10,
    };
    enum UV_SET_ID {
        UV_SET_1 = 0,
        UV_SET_2 = 1,
        NUMBER_OF_UV_SETS = 2,
    };
    enum BLEND_MODE {
        BLEND_MODE_OPAQUE = 0,
        BLEND_MODE_ADDITIVE = 1,
        BLEND_MODE_BACKGROUNDBLEND = 2,
        NUMBER_OF_BLEND_MODES = 3,
    };
    enum RENDER_TYPE {
        RENDER_TYPE_DEFAULT = 0,
        RENDER_TYPE_RENDER_BUT_DONT_CAST_SHADOW = 1,
        RENDER_TYPE_DONT_RENDER_BUT_CAST_SHADOW = 2,
        NUMBER_OF_RENDER_TYPES = 3,
    };
    enum SPECIALFX_MODE {
        SPECIALFX_MODE_NONE = 0,
        SPECIALFX_MODE_WATER = 1,
        NUMBER_OF_SPECIALFX_MODES = 2,
    };
    Asura_MaterialResponse();
    ~Asura_MaterialResponse();
    unsigned int GetHashID() const;
    const Asura_RGBA &GetSpecularColourisation() const;
    float GetSpecularPower() const;
    float GetRimLightingIntensity() const;



























































































    // match: 0x00CB8670
    const Asura_RGBA &GetAlbedoModifierColour() const { return m_xAlbedoModifierColour; }
    float GetReflectivity() const;
    float GetRefractivity() const;
    void GetSelfIllumination(const Asura_TextureAnimationController *const pxTextureAnimationController, float &fContribution, float &fColourise, Asura_RGBA &xColour) const;
    float GetParallaxScale() const;
    float GetPrelightDiffuseStrength() const;
    // match: 0x00CEB220
    int GetTexture(Asura_MaterialResponse::TEXTURE_SLOT_ID eSlot) const { return m_aiTextures[eSlot]; }
    int GetMaterialIndex() const;
    // match: 0x00BBF3D0
    unsigned int GetTextureAnim() const { return m_uTextureAnimHashID; }
    // match: 0x00BBF250
    Asura_MaterialResponse::BLEND_MODE GetBlendMode() const { return m_eBlendMode; }





    // match: 0x00CB7AE0
    Asura_MaterialResponse::RENDER_TYPE GetRenderType() const { return m_eRenderType; }
    // match: 0x0114C850
    Asura_MaterialResponse::SPECIALFX_MODE GetSpecialFXMode() const { return m_eSpecialFXMode; }
    const Asura_RGBA &GetWaterReflectionColour() const;
    const Asura_RGBA &GetWaterRefractionColour() const;
    const Asura_RGBA &GetWaterFogColour() const;
    float GetWaterFogStrength() const;
    float GetWaterDistortionScale() const;
    float GetWaterRippleScale() const;
    float GetWaterEdgeSoftness() const;
    float GetWaterUVControl(int) const;
    float GetWaterWaveControl(int) const;
    // match: 0x00CB7180
    bool GetRemoveOnReset() const { return m_bRemoveOnReset; }
    bool GetDontRender() const;
    bool GetDontCastShadow() const;
    bool GetIgnoreLOS() const;
    bool GetNoCollisions() const;
    // match: 0x00BBF290
    bool GetIsDecal() const { return m_bDecal; }
    bool GetZPrePass() const;
    bool GetIgnoreSpecularPrelighting() const;
    // match: 0x0114D8D0
    bool GetIsRefractive() const { return m_bRefractive && IsTransparent(); }
    bool GetUseSelfIlluminationGraph() const;
    float GetAlbedoDetailMapUVScale() const;
    float GetAlbedoDetailMapValueScale() const;
    float GetNormalDetailMapUVScale() const;
    float GetNormalDetailMapValueScale() const;
    unsigned int GetSurfaceTypeHash() const;
    // match: 0x00BBF1C0
    bool IsTransparent() const { return GetBlendMode() != 0 && !GetIsDecal(); }
    unsigned int GetStreamedTextureCount() const;
    unsigned int GetLoadedTextureCount() const;
    float GetLoadedTexturesRatio() const;
    float GetDiffuseGraphScale() const;






    // match: 0x00CB86B0
    unsigned int GetProjectContext() const { return m_uProjectContext; }
    // match: 0x00CB8380
    unsigned __int64 GetPartialShaderHash() const { return m_uPartialShaderHash; }
protected:
    void ValidateTextureIDs();
    bool GetAnimatedFlags(unsigned int &uFlags) const;
    bool GetAnimatedFlagState(const unsigned int uMaterialFlags) const;
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ int m_iMaterialIndex;
    /* 0x0008 */ unsigned int m_auTextureHashes[10];
    /* 0x0030 */ int m_aiTextures[10];
    /* 0x0058 */ Asura_RGBA m_xSpecularColourisation;
    /* 0x0068 */ float m_fSpecularPower;
    /* 0x006C */ float m_fRimLightingIntensity;
    /* 0x0070 */ float m_fReflectivity;
    /* 0x0074 */ float m_fRefractivity;
    /* 0x0078 */ float m_fSelfIlluminationContribution;
    /* 0x007C */ Asura_RGBA m_xSelfIlluminationColour;
    /* 0x008C */ float m_fSelfIlluminationColourise;
    /* 0x0090 */ float m_fParallaxScale;
    /* 0x0094 */ float m_fDiffuseGraphScale;
    /* 0x0098 */ float m_fAlbedoDetailMapUVScale;
    /* 0x009C */ float m_fAlbedoDetailMapValueScale;
    /* 0x00A0 */ float m_fNormalDetailMapUVScale;
    /* 0x00A4 */ float m_fNormalDetailMapValueScale;
    /* 0x00A8 */ unsigned int m_uTextureAnimHashID;
    /* 0x00AC */ Asura_MaterialResponse::BLEND_MODE m_eBlendMode;
    /* 0x00B0 */ Asura_MaterialResponse::RENDER_TYPE m_eRenderType;
    union {
        /* 0x00B4 */ unsigned int m_uNonChunkedFlags;
        struct {
            /* 0x00B4:0 */ unsigned int m_bRemoveOnReset : 1;
        };
    };
    union {
        /* 0x00B8 */ unsigned int m_uChunkedFlags;
        struct {
            /* 0x00B8:0 */ unsigned int m_bDecal : 1;
            /* 0x00B8:1 */ unsigned int m_bZPrePass : 1;
            /* 0x00B8:2 */ unsigned int m_bIgnoreSpecularPrelighting : 1;
            /* 0x00B8:3 */ unsigned int m_bUseSelfIlluminationGraph : 1;
            /* 0x00B8:4 */ unsigned int m_bRefractive : 1;
        };
    };
    /* 0x00BC */ unsigned int m_uProjectContext;
    /* 0x00C0 */ Asura_MaterialResponse::SPECIALFX_MODE m_eSpecialFXMode;
    /* 0x00C4 */ Asura_RGBA m_xWaterReflectionColour;
    /* 0x00D4 */ Asura_RGBA m_xWaterRefractionColour;
    /* 0x00E4 */ Asura_RGBA m_xWaterFogColour;
    /* 0x00F4 */ float m_fWaterFogStrength;
    /* 0x00F8 */ float m_afWaterUVControl[6];
    /* 0x0110 */ float m_fWaterRippleScale;
    /* 0x0114 */ float m_fWaterDistortionScale;
    /* 0x0118 */ float m_fWaterEdgeSoftness;
    /* 0x011C */ float m_afWaterWaveControl[6];
    /* 0x0134 */ unsigned int m_uSurfaceTypeHash;
    /* 0x0138 */ unsigned __int64 m_uPartialShaderHash;
    /* 0x0140 */ Asura_RGBA m_xAlbedoModifierColour;
    /* 0x0150 */ float m_fPrelightDiffuseStrength;
};

// pdbx: 0x6233, 8 bytes
class Asura_MaterialResponse_Override {
public:























































    // match: 0x00CB9810
    Asura_MaterialResponse_Override() {}
    // match: 0x00CBFE50
    Asura_MaterialResponse_Override(const Asura_MaterialResponse_Override &xOther) { operator=(xOther); }
    // match: 0x00CBFEB0
    Asura_MaterialResponse_Override &operator=(const Asura_MaterialResponse_Override &xOther)
    {
        m_uMaterialHashIDToOverride = xOther.m_uMaterialHashIDToOverride;
        m_uOverrideHashID = xOther.m_uOverrideHashID;
        return *this;
    }









    // match: 0x00CB9AC0
    void SetMaterialHashIDToOverride(const unsigned int uHashID) { m_uMaterialHashIDToOverride = uHashID; }
    unsigned int GetMaterialHashIDToOverride() const { return m_uMaterialHashIDToOverride; }
    void SetOverrideHashID(const unsigned int uHashID) { m_uOverrideHashID = uHashID; } // match: 0x00C40030
    // match: 0x00CB7850
    unsigned int GetOverrideHashID() const { return m_uOverrideHashID; }
protected:
    /* 0x0000 */ unsigned int m_uMaterialHashIDToOverride;
    /* 0x0004 */ unsigned int m_uOverrideHashID;
};

// pdbx: 0x6241, 8 bytes
class Asura_MaterialResponse_Override_HashTableWrapper : public Asura_MaterialResponse_Override {
public:
    unsigned int GetHashID() const { return GetMaterialHashIDToOverride(); }
};

// pdbx: 0x6258, 8 bytes
class Asura_MaterialResponse_OverrideMap {
public:




















    // match: 0x00CB7CB0
    Asura_MaterialResponse_OverrideMap()
        : m_pxOverrides(NULL), m_pxDefaultOverride(NULL)
    {
    }
    ~Asura_MaterialResponse_OverrideMap();

    // match: 0x00CB7D00
    void AllocateHashTable(unsigned int uExpectedNumOverrides)
    {
        ASURA_ASSERT(!m_pxOverrides, "");
        m_pxOverrides = new OverrideCollection(1 << Asura_Maths::GetFloorLog2(uExpectedNumOverrides), NULL);
    }
    Asura_MaterialResponse_Override *CreateDefaultOverride();
    bool DestroyDefaultOverride();








    // match: 0x00CB7920
    Asura_MaterialResponse_Override *GetDefaultOverride() { return m_pxDefaultOverride; }
    const Asura_MaterialResponse_Override *GetDefaultOverride() const { return m_pxDefaultOverride; }
    Asura_MaterialResponse_Override *CreateOverride(const unsigned int uMaterialHashIDToOverride);
    bool DestroyOverride(const unsigned int uMaterialHashIDToOverride);
    Asura_MaterialResponse_Override *GetOverride(const unsigned int uHash);
    const Asura_MaterialResponse_Override *GetOverride(const unsigned int) const;
    unsigned int GetNumOverrides() const;
    typedef Asura_Collection_HashTable<unsigned int,Asura_MaterialResponse_Override_HashTableWrapper,Asura_Default_Hash<unsigned int> > OverrideCollection;
private:
    /* 0x0000 */ Asura_Collection_HashTable<unsigned int,Asura_MaterialResponse_Override_HashTableWrapper,Asura_Default_Hash<unsigned int> > *m_pxOverrides;
    /* 0x0004 */ Asura_MaterialResponse_Override *m_pxDefaultOverride;
};

// pdbx: 0x24623, 1 bytes
class Asura_MaterialResponse_System {
public:
    enum {
        EXPORTED_TEXTURE_VERSION = 2,
    };
    typedef void (__cdecl *MaterialProjectContextCallback)(unsigned int, unsigned int);
    typedef void (__cdecl *AlbedoModifierCallback)(const Asura_Animation *const, const unsigned int, Asura_RGBA &);
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_MaterialResponse_OverrideMap,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > OverrideMapCollection;
    static void Initialise();
    static void Reset(const bool bFullReset);
    static void Shutdown();
    static void Update();
    // match: 0x016FB840
    static void SetMaterialProjectContextCallback(void (__cdecl *pfnMaterialProjectContextCallback)(unsigned int, unsigned int)) { s_pfnMaterialProjectContextCallback = pfnMaterialProjectContextCallback; }
































































































































































    // match: 0x014F4790
    static void SetAlbedoModifierCallback(void (__cdecl *pfnCallback)(const Asura_Animation *const, const unsigned int, Asura_RGBA &))
    {
        s_pfnAlbedoModifierCallback = pfnCallback;
    }
    static void (__cdecl *GetMaterialProjectContextCallback())(unsigned int, unsigned int);

    static void (__cdecl *GetAlbedoModifierCallback())(const Asura_Animation *const, const unsigned int, Asura_RGBA &);
    static Asura_RGBA GetAlbedoModifier(const Asura_MaterialResponse &xMaterial, const Asura_Animation *pxAnim);
    static Asura_MaterialResponse *CreateNewMaterial(const unsigned int uHashID, Asura_MaterialResponse **ppxExistingMaterial);
    static const Asura_MaterialResponse *GetMaterialByHashID(const unsigned int uNameHashID, const bool bCheckForOverrides);








































    // match: 0x00C3E770
    static void InitialiseMaterial(const Asura_MaterialResponse &xMaterial)
    {
        s_bMaterialChanged = true;
        Platform_InitialiseMaterial(xMaterial);
    }
    static Asura_MaterialResponse_OverrideMap *CreateOverrideMap(const unsigned int uHashID, unsigned int uExpectedNumOverrides);
    static bool DestroyOverrideMap(const unsigned int uHash);
    static Asura_MaterialResponse_OverrideMap *GetOverrideMap(const unsigned int uHash);
    static unsigned int GetNumOverrideMaps();
    static void ResetCurrentOverrideMap();
    static void SetCurrentOverrideMap(const unsigned int uHash);
    static Asura_MaterialResponse_OverrideMap *GetCurrentOverrideMap();
    static unsigned int GetCurrentOverrideMapHash();
    static void SetDefaultSurfaceTypeHash(const unsigned int);




    // match: 0x00CB8C30
    static unsigned int GetDefaultSurfaceTypeHash() { return s_uDefaultSurfaceTypeHash; }
    static int GetNumGlobalMaterials();
    static bool IsGlobalResetPointHit();
    static void SetGlobalResetPointHit();















    // match: 0x00C3E7D0
    static unsigned int GetNumMaterialsTextureLines() { return s_uNumMaterialsTextureLines; }
    static void SetNumMaterialsTextureLines(const unsigned int);
    static unsigned __int64 CombineShaderHashes(const Asura_MaterialResponse *const pxMaterial1, const Asura_MaterialResponse *const pxMaterial2, const bool bSkin);
    static unsigned int GetOverriddenHash(const unsigned int uNameHashID);
    static bool ShaderUsesParallaxMapping(const unsigned __int64 uShaderHash);
    static unsigned __int64 StripParallaxBits(const unsigned __int64 uShaderHash);
    static unsigned short GetCurrentPolygonFlags(const unsigned int uMaterialHash);
protected:
    static bool s_bGlobalResetPointHit;
    static int s_iNumGlobalMaterials;
    static int s_iNumTextureLinesForReset;
    static void Platform_Initialise();
    static void Platform_Reset(const bool bFullReset);
    static void Platform_Shutdown();
    static void Platform_InitialiseMaterial(const Asura_MaterialResponse &xMaterial);
    static Asura_MaterialResponse_Override *GetMaterialResponseOverride(const unsigned int uNameHashID);
    static unsigned short GetPolygonFlags(const Asura_MaterialResponse &xMaterial);
public:
    typedef Asura_Collection_HashTable<unsigned int,Asura_MaterialResponse,Asura_Default_Hash<unsigned int> > MaterialCollection;
    typedef Asura_Collection_HashTable<unsigned int,Asura_ConstReferenceWrapper<Asura_MaterialResponse>,Asura_Default_Hash<unsigned int> > AnimatedMaterialCollection;
    typedef Asura_Collection_HashTable<unsigned int,unsigned short,Asura_Default_Hash<unsigned int> > PolygonFlagCollection;
private:
    static bool s_bMaterialChanged;
    static Asura_Collection_HashTable<unsigned int,Asura_MaterialResponse,Asura_Default_Hash<unsigned int> > s_xMaterialResponses;
    static Asura_Collection_HashTable<unsigned int,Asura_ConstReferenceWrapper<Asura_MaterialResponse>,Asura_Default_Hash<unsigned int> > s_xAnimatedMaterials;
    static Asura_Collection_HashTable<unsigned int,unsigned short,Asura_Default_Hash<unsigned int> > s_xMaterialPolygonFlags;
    static Asura_Collection_BinaryTree<unsigned int,Asura_MaterialResponse_OverrideMap,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > s_xOverrideMaps;
    static unsigned int s_uCurrentOverrideMapHash;
    static Asura_MaterialResponse_OverrideMap *s_pxCurrentOverrideMap;
    static const Asura_MaterialResponse *s_pxDefaultMaterial;
    static unsigned int s_uNumMaterialsTextureLines;
    static unsigned int s_uDefaultSurfaceTypeHash;
    static void (__cdecl *s_pfnMaterialProjectContextCallback)(unsigned int, unsigned int);
    static void (__cdecl *s_pfnAlbedoModifierCallback)(const Asura_Animation *const, const unsigned int, Asura_RGBA &);
};
// match: 0x00CB7890
inline Asura_MaterialResponse_Override *Asura_MaterialResponse_System::GetMaterialResponseOverride(const unsigned int uNameHashID)
{
    Asura_MaterialResponse_OverrideMap *pxCurrentOverrideMap = s_pxCurrentOverrideMap;
    if (pxCurrentOverrideMap != NULL) {
        Asura_MaterialResponse_Override *pxOverride = pxCurrentOverrideMap->GetOverride(uNameHashID);
        if (pxOverride != NULL) {
            return pxOverride;
        } else {
            return pxCurrentOverrideMap->GetDefaultOverride();
        }
    } else {
        return NULL;
    }
}







// match: 0x00CB77E0
inline unsigned int Asura_MaterialResponse_System::GetOverriddenHash(const unsigned int uNameHashID)
{
    const Asura_MaterialResponse_Override *pxOverride = GetMaterialResponseOverride(uNameHashID);
    if (pxOverride != NULL) {
        return pxOverride->GetOverrideHashID();
    } else {
        return uNameHashID;
    }
}
// match: 0x00C40080
inline Asura_MaterialResponse_Override *Asura_MaterialResponse_OverrideMap::GetOverride(const unsigned int uHash)
{
    return m_pxOverrides->Find(uHash);
}
// match: 0x00C400E0
inline Asura_MaterialResponse_OverrideMap *Asura_MaterialResponse_System::GetOverrideMap(const unsigned int uHash)
{
    OverrideMapCollection::Iterator xIterator = s_xOverrideMaps.FindIterator(uHash);
    if (xIterator.IsValid()) {
        return xIterator.GetDataPointer();
    } else {
        return NULL;
    }
}


// match: 0x014E64F0
inline unsigned int Asura_MaterialResponse::GetSurfaceTypeHash() const
{
    return m_uSurfaceTypeHash == 0 ? Asura_MaterialResponse_System::GetDefaultSurfaceTypeHash() : m_uSurfaceTypeHash;
}




// match: 0x00BD3640
inline unsigned short Asura_MaterialResponse_System::GetCurrentPolygonFlags(const unsigned int uMaterialHash)
{
    unsigned short *pusData = s_xMaterialPolygonFlags.Find(uMaterialHash);

    if (pusData)
    {
        return *pusData;

    } else {

        return 0;
    }
}

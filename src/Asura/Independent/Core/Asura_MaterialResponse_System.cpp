#include "Core/Asura_MaterialResponse_System.h"
#include "Animation/Asura_TextureAnimation.h"
#include "Core/Asura_MaterialFlags.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"

#ifndef ASURA_HASH_ID_UNSET
#define ASURA_HASH_ID_UNSET 0ui64
#endif

static const unsigned __int64 uASURA_MRPS_HASH_BITMASK_TERMINATOR = 0x8000000000000000ui64;

// data: 0x01A487E8
void (__cdecl *Asura_MaterialResponse_System::s_pfnAlbedoModifierCallback)(const Asura_Animation *const, const unsigned int, Asura_RGBA &) = NULL;
// data: 0x01A487EC
void (__cdecl *Asura_MaterialResponse_System::s_pfnMaterialProjectContextCallback)(unsigned int, unsigned int) = NULL;
// data: 0x01A487F0
bool Asura_MaterialResponse_System::s_bMaterialChanged = false;
// data: 0x01A487F1
bool Asura_MaterialResponse_System::s_bGlobalResetPointHit = false;
// data: 0x01A487F4
unsigned int Asura_MaterialResponse_System::s_uCurrentOverrideMapHash = 0;
// data: 0x01A487F8
Asura_MaterialResponse_OverrideMap *Asura_MaterialResponse_System::s_pxCurrentOverrideMap = NULL;
// data: 0x01A487FC
int Asura_MaterialResponse_System::s_iNumGlobalMaterials = 0;
// data: 0x01A48800
int Asura_MaterialResponse_System::s_iNumTextureLinesForReset = 0;
// data: 0x01A48804
unsigned int Asura_MaterialResponse_System::s_uNumMaterialsTextureLines = 0;
// data: 0x01A48808
unsigned int Asura_MaterialResponse_System::s_uDefaultSurfaceTypeHash = 0;
// data: 0x01A4880C
const Asura_MaterialResponse *Asura_MaterialResponse_System::s_pxDefaultMaterial = NULL;

// data: 0x01A4881C
Asura_Collection_HashTable<unsigned int, Asura_MaterialResponse, Asura_Default_Hash<unsigned int> > Asura_MaterialResponse_System::s_xMaterialResponses(1024);
// data: 0x01A48830
Asura_Collection_HashTable<unsigned int, Asura_ConstReferenceWrapper<Asura_MaterialResponse>, Asura_Default_Hash<unsigned int> > Asura_MaterialResponse_System::s_xAnimatedMaterials(1024);
// data: 0x01A48844
Asura_Collection_BinaryTree<unsigned int, Asura_MaterialResponse_OverrideMap, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > Asura_MaterialResponse_System::s_xOverrideMaps;
// data: 0x01A48854
Asura_Collection_HashTable<unsigned int, unsigned short, Asura_Default_Hash<unsigned int> > Asura_MaterialResponse_System::s_xMaterialPolygonFlags(1024);






























// match: 0x00CB6F50
void Asura_MaterialResponse_System::Initialise()
{
    s_uNumMaterialsTextureLines = 0u;
    Platform_Initialise();
}





// match: 0x00CB6FB0
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering
void Asura_MaterialResponse_System::Reset(const bool bFullReset)
{
    Platform_Reset(bFullReset);
    MaterialCollection::Iterator xIt = s_xMaterialResponses.GetBegin();
    while (xIt.IsIterating()) {
        Asura_MaterialResponse &xMR = xIt.GetData();
        if (bFullReset || xMR.GetRemoveOnReset()) {
            if (&xMR == s_pxDefaultMaterial) {
                s_pxDefaultMaterial = NULL;
            }
            const unsigned int uKey = xIt.GetKey();
            s_xMaterialPolygonFlags.Erase(uKey);
            s_xMaterialResponses.Erase(xIt);
        } else {
            xIt.Next();
        }
    }
    ResetCurrentOverrideMap();
    if (bFullReset) {























        ASURA_ASSERT(s_xMaterialResponses.IsEmpty(), "");
        s_xOverrideMaps.Clear();
    }
    s_uNumMaterialsTextureLines = s_iNumTextureLinesForReset;
    s_xAnimatedMaterials.Clear();
}


// match: 0x00CB71D0
void Asura_MaterialResponse_System::Shutdown()
{
    Reset(true);
    Platform_Shutdown();
}




// match: 0x00CB7230
void Asura_MaterialResponse_System::Update()
{
    if (s_bMaterialChanged) {
        s_xAnimatedMaterials.Clear();
        MaterialCollection::ConstIterator xIterator(s_xMaterialResponses.GetBegin());
        for (; xIterator.IsIterating(); xIterator.Next()) {
            const Asura_MaterialResponse &xMaterial = xIterator.GetData();
            const unsigned int uAnimationHash = xMaterial.GetTextureAnim();
            if (uAnimationHash != 0ui64) {
                const unsigned int uMaterialHash = xIterator.GetKey();
                s_xAnimatedMaterials.Insert(uMaterialHash, Asura_ConstReferenceWrapper<Asura_MaterialResponse>(xMaterial));
            }
        }
        s_bMaterialChanged = false;
    }

    AnimatedMaterialCollection::Iterator xMaterialIt = s_xAnimatedMaterials.GetBegin();
    for (; xMaterialIt.IsIterating(); xMaterialIt.Next()) {
        const unsigned int uKey = xMaterialIt.GetKey();
        const Asura_MaterialResponse &xMaterial = xMaterialIt.GetData();
        unsigned short *pusPolyFlags = s_xMaterialPolygonFlags.Find(uKey);
        if (pusPolyFlags != NULL) {
            const unsigned short usFlags = GetPolygonFlags(xMaterial);
            *pusPolyFlags = usFlags;
        } else {





















            ASURA_ASSERTF(false, "Cannot find polygon-flags for material %08X", uKey);
        }
    }
}

// match: 0x00CB74D0
Asura_MaterialResponse *Asura_MaterialResponse_System::CreateNewMaterial(const unsigned int uHashID, Asura_MaterialResponse **ppxExistingMaterial)
{
    Asura_MaterialResponse *pxExistingMR = s_xMaterialResponses.Find(uHashID);
    if (pxExistingMR != NULL) {
        *ppxExistingMaterial = pxExistingMR;
        return NULL;
    } else {
        Asura_MaterialResponse xNewMR;
        xNewMR.m_uHashID = uHashID;
        MaterialCollection::Iterator xIterator = s_xMaterialResponses.InsertReturningIterator(uHashID, xNewMR);
        if (xIterator.IsValid()) {
            Asura_MaterialResponse *pxNewMR = xIterator.GetDataPointer();
            if (uHashID == 0x5C13D641u) {
                s_pxDefaultMaterial = pxNewMR;
            }
            s_xMaterialPolygonFlags.Insert(uHashID, GetPolygonFlags(xNewMR));
            return pxNewMR;
        } else {
            return NULL;
        }
    }
}
















// match: 0x00CB76A0
const Asura_MaterialResponse *Asura_MaterialResponse_System::GetMaterialByHashID(const unsigned int uNameHashID, const bool bCheckForOverrides)
{
    unsigned int uSearchHash;
    if (bCheckForOverrides) {
        uSearchHash = GetOverriddenHash(uNameHashID);
    } else {
        uSearchHash = uNameHashID;
    }
    if (uSearchHash == 0u) {
        if (s_pxDefaultMaterial != NULL) {
            return s_pxDefaultMaterial;
        } else {
            uSearchHash = 0x5C13D641u;
        }
    }
    Asura_MaterialResponse *pxMaterial = s_xMaterialResponses.Find(uSearchHash);
    if (pxMaterial == NULL) {
        pxMaterial = s_xMaterialResponses.Find(0x5C13D641u);
    }
    if (pxMaterial != NULL) {
        return pxMaterial;
    } else {
























        ASURA_ASSERT(false, "Cannot find either specified material OR default-material");
        return NULL;
    }
}




















// match: 0x00CB7960
unsigned short Asura_MaterialResponse_System::GetPolygonFlags(const Asura_MaterialResponse &xMaterial)
{
    Asura_MaterialResponse::RENDER_TYPE eRenderType = xMaterial.GetRenderType();
    unsigned short usFlags = 0;
    unsigned int uAnimatedFlags;
    if (xMaterial.GetAnimatedFlags(uAnimatedFlags)) {
        const bool bDontRender = (eRenderType == Asura_MaterialResponse::RENDER_TYPE_DONT_RENDER_BUT_CAST_SHADOW) || ((uAnimatedFlags & 0x80000u) != 0);
        const bool bIgnoreLOS = (uAnimatedFlags & 0x400000u) != 0;
        const bool bNoCollisions = (uAnimatedFlags & 0x200000u) != 0;
        if (bDontRender) {
            usFlags |= 2;
        }
        if (bNoCollisions) {
            usFlags |= 4;
        }
        if (bIgnoreLOS) {
            usFlags |= 40;
        }
        return usFlags;
    } else {
        usFlags = (eRenderType == Asura_MaterialResponse::RENDER_TYPE_DONT_RENDER_BUT_CAST_SHADOW) ? 2 : 0;
        return usFlags;
    }
}









// match: 0x00CB7B20
Asura_MaterialResponse_OverrideMap *Asura_MaterialResponse_System::CreateOverrideMap(const unsigned int uHashID, unsigned int uExpectedNumOverrides)
{
    OverrideMapCollection::Iterator xIterator = s_xOverrideMaps.InsertReturningIterator(uHashID, Asura_MaterialResponse_OverrideMap());
    if (xIterator.IsValid()) {
        Asura_MaterialResponse_OverrideMap &xNewOverrideMap = xIterator.GetData();
        xNewOverrideMap.AllocateHashTable(uExpectedNumOverrides);
        return &xNewOverrideMap;
    } else {





        ASURA_ASSERTF(false, "Failed to create material-response override-map for hash ID 0x%08X. Duplicate?", uHashID);
        return NULL;
    }
}







// match: 0x00CB7E90
bool Asura_MaterialResponse_System::DestroyOverrideMap(const unsigned int uHash)
{
    if (s_xOverrideMaps.Erase(uHash)) {
        if (uHash == s_uCurrentOverrideMapHash) {
            ResetCurrentOverrideMap();
        }
        return true;
    } else {




        ASURA_ASSERTF(false, "Failed to delete material-response override-map for hash-ID %08X", uHash);
        return false;
    }
}








// match: 0x00CB7F90
int Asura_MaterialResponse_System::GetNumGlobalMaterials()
{
    return s_iNumGlobalMaterials;
}
// match: 0x00CB7FD0
bool Asura_MaterialResponse_System::IsGlobalResetPointHit()
{
    return s_bGlobalResetPointHit;
}
// match: 0x00CB8010
void Asura_MaterialResponse_System::SetGlobalResetPointHit()
{
    s_bGlobalResetPointHit = true;
    s_iNumGlobalMaterials = s_xMaterialResponses.GetSize();
    s_iNumTextureLinesForReset = s_uNumMaterialsTextureLines;
}


// match: 0x00CB8080
unsigned __int64 Asura_MaterialResponse_System::CombineShaderHashes(const Asura_MaterialResponse *const pxMaterial1, const Asura_MaterialResponse *const pxMaterial2, const bool bSkin)
{
    const unsigned __int64 uPartialHash1 = pxMaterial1 != NULL ? pxMaterial1->GetPartialShaderHash() : ASURA_HASH_ID_UNSET;
    const unsigned __int64 uPartialHash2 = pxMaterial2 != NULL ? pxMaterial2->GetPartialShaderHash() : ASURA_HASH_ID_UNSET;





    ASURA_ASSERT((uPartialHash1 == ASURA_HASH_ID_UNSET) || ((uPartialHash1 & uASURA_MRPS_HASH_BITMASK_TERMINATOR) != 0), "Invalid 64bit shader HashID");

    ASURA_ASSERT((uPartialHash2 == ASURA_HASH_ID_UNSET) || ((uPartialHash2 & uASURA_MRPS_HASH_BITMASK_TERMINATOR) != 0), "Invalid 64bit shader HashID");
    const unsigned __int64 uSecondaryTextures = uPartialHash2 & 0xFFFFFui64;
    unsigned __int64 uCombinedHash = uPartialHash1 | (uSecondaryTextures << 1);
    if (bSkin) {
        uCombinedHash |= 0x10000000ui64;
    }









    ASURA_ASSERT((uCombinedHash == ASURA_HASH_ID_UNSET) || ((uPartialHash1 & uASURA_MRPS_HASH_BITMASK_TERMINATOR) != 0), "Invalid 64bit shader HashID");
    return uCombinedHash;
}



























































































































// match: 0x00CB83D0
void Asura_MaterialResponse_System::ResetCurrentOverrideMap()
{
    s_uCurrentOverrideMapHash = 0u;
    s_pxCurrentOverrideMap = NULL;
}

// match: 0x00CB8420
void Asura_MaterialResponse_System::SetCurrentOverrideMap(const unsigned int uHash)
{
    s_uCurrentOverrideMapHash = uHash;
    s_pxCurrentOverrideMap = GetOverrideMap(uHash);
}
// match: 0x00CB8480
bool Asura_MaterialResponse_System::ShaderUsesParallaxMapping(const unsigned __int64 uShaderHash)
{
    const unsigned __int64 uPlxBitNumber = 14;
    const unsigned __int64 uPlxBitMask = 3ui64 << uPlxBitNumber;
    return (uShaderHash & uPlxBitMask) != 0;
}


// match: 0x00CB8530
unsigned __int64 Asura_MaterialResponse_System::StripParallaxBits(const unsigned __int64 uShaderHash)
{
    const unsigned __int64 uPlxBitNumber = 14;
    const unsigned __int64 uPlxBitMask = 3ui64 << uPlxBitNumber;
    return uShaderHash & ~uPlxBitMask;
}















// match: 0x00CB8590
Asura_RGBA Asura_MaterialResponse_System::GetAlbedoModifier(const Asura_MaterialResponse &xMaterial, const Asura_Animation *pxAnim)
{
    Asura_RGBA xColour(xMaterial.GetAlbedoModifierColour());
    if (s_pfnAlbedoModifierCallback != NULL) {
        s_pfnAlbedoModifierCallback(pxAnim, xMaterial.GetProjectContext(), xColour);
    }
    return xColour;
}






// match: 0x00CB86F0
Asura_MaterialResponse::Asura_MaterialResponse()
    : m_uHashID(0u),
      m_iMaterialIndex(-1),
      m_xSpecularColourisation(0.0f, 0.0f, 0.0f, 0.0f),
      m_fSpecularPower(0.0f),
      m_fRimLightingIntensity(0.0f),
      m_fReflectivity(0.0f),
      m_fRefractivity(0.0f),
      m_fSelfIlluminationContribution(0.0f),
      m_xSelfIlluminationColour(0.0f, 0.0f, 0.0f, 0.0f),
      m_fSelfIlluminationColourise(0.0f),
      m_fParallaxScale(0.04f),
      m_fDiffuseGraphScale(1.0f),
      m_fAlbedoDetailMapUVScale(4.0f),
      m_fAlbedoDetailMapValueScale(0.25f),
      m_fNormalDetailMapUVScale(4.0f),
      m_fNormalDetailMapValueScale(0.25f),
      m_uTextureAnimHashID(0u),
      m_eBlendMode(BLEND_MODE_OPAQUE),
      m_eRenderType(RENDER_TYPE_DEFAULT),
      m_uNonChunkedFlags(0u),
      m_uChunkedFlags(0u),
      m_uProjectContext(0u),
      m_eSpecialFXMode(SPECIALFX_MODE_NONE),
      m_xWaterReflectionColour(0.5f, 0.5f, 0.5f, 0.5f),
      m_xWaterRefractionColour(0.5f, 0.5f, 0.5f, 0.5f),
      m_xWaterFogColour(0.25f, 0.25f, 0.25f, 0.25f),
      m_fWaterFogStrength(1.0f),
      m_fWaterRippleScale(1.0f),
      m_fWaterDistortionScale(1.0f),
      m_fWaterEdgeSoftness(1.0f),
      m_uSurfaceTypeHash(Asura_MaterialResponse_System::GetDefaultSurfaceTypeHash()),
      m_uPartialShaderHash(0),
      m_xAlbedoModifierColour(1.0f, 1.0f, 1.0f, 0.0f),
      m_fPrelightDiffuseStrength(1.0f)
{
    for (unsigned int u = 0u; u < NUMBER_OF_TEXTURE_SLOTS; ++u) {
        m_auTextureHashes[u] = 0u;
        m_aiTextures[u] = -1;
    }
    for (unsigned int u = 0u; u < 2u; ++u) {
        m_afWaterUVControl[u * 3] = 0.0f;
        m_afWaterUVControl[u * 3 + 1] = 0.0f;
        m_afWaterUVControl[u * 3 + 2] = 1.0f;
        m_afWaterWaveControl[u * 3] = 0.0f;
        m_afWaterWaveControl[u * 3 + 1] = 1.0f;
        m_afWaterWaveControl[u * 3 + 2] = 1.0f;
    }
    m_bRemoveOnReset = Asura_MaterialResponse_System::IsGlobalResetPointHit();
}





// match: 0x00CB8C70
Asura_MaterialResponse::~Asura_MaterialResponse()
{
}
























































































// match: 0x00CB8CB0
void Asura_MaterialResponse::ValidateTextureIDs()
{
    for (unsigned int u = 0u; u < NUMBER_OF_TEXTURE_SLOTS; ++u) {
        m_aiTextures[u] = Asura_Texture_Management::GetIndexFromHashID(m_auTextureHashes[u]);
    }
}


// match: 0x00CB8D40
bool Asura_MaterialResponse::GetAnimatedFlags(unsigned int &uFlags) const
{
    const unsigned int uTextureAnimHash = GetTextureAnim();
    if (uTextureAnimHash == 0u) {
        return false;
    } else {
        uFlags = Asura_TextureAnimation_System::GetMaterialFlags(uTextureAnimHash, NULL, 0u);
        return true;
    }
}



// match: 0x00CB8DC0
bool Asura_MaterialResponse::GetAnimatedFlagState(const unsigned int uMaterialFlags) const
{
    const unsigned int uTextureAnimHash = GetTextureAnim();
    if (uTextureAnimHash != 0u) {
        const unsigned int uAnimatedFlags = Asura_TextureAnimation_System::GetMaterialFlags(uTextureAnimHash, NULL, 0u);
        return (uAnimatedFlags & uMaterialFlags) != 0;
    }
    return false;
}



// match: 0x00CB8E50
bool Asura_MaterialResponse::GetDontRender() const
{
    return (m_eRenderType == RENDER_TYPE_DONT_RENDER_BUT_CAST_SHADOW) || GetAnimatedFlagState(0x80000u);
}
// match: 0x00CB8EE0
bool Asura_MaterialResponse::GetDontCastShadow() const
{
    return (m_eRenderType == RENDER_TYPE_RENDER_BUT_DONT_CAST_SHADOW) || GetAnimatedFlagState(0x80000u);
}
// match: 0x00CB8F70
bool Asura_MaterialResponse::GetIgnoreLOS() const
{
    return GetAnimatedFlagState(0x400000u);
}
// match: 0x00CB8FD0
bool Asura_MaterialResponse::GetNoCollisions() const
{
    return GetAnimatedFlagState(0x200000u);
}

// match: 0x00CB9030
// stop: byte-identical; relocation CRC differs on internal label/symbol numbering
void Asura_MaterialResponse::GetSelfIllumination(const Asura_TextureAnimationController *const pxTextureAnimationController, float &fContribution, float &fColourise, Asura_RGBA &xColour) const
{
    const Asura_TextureAnimationController_SelfIllumination *pxSelf = pxTextureAnimationController != NULL ? pxTextureAnimationController->GetSelfIllumination() : NULL;
    if (pxSelf != NULL && pxSelf->IsEnabled()) {
        fContribution = pxSelf->GetContribution();
        fColourise = pxSelf->GetColourise();
        xColour = pxSelf->GetColour();
        return;
    }
    fContribution = m_fSelfIlluminationContribution;
    fColourise = m_fSelfIlluminationColourise;
    xColour = m_xSelfIlluminationColour;
    if (m_uTextureAnimHashID != 0u) {
        unsigned int uAddedFlags;
        unsigned int uRemovedFlags;
        if (Asura_TextureAnimation_System::GetChangedMaterialFlags(m_uTextureAnimHashID, pxTextureAnimationController, &uAddedFlags, &uRemovedFlags) && (uRemovedFlags & 1u) != 0) {
            fContribution = 0.0f;
        }
    }
}









// match: 0x00CB93A0
unsigned int Asura_MaterialResponse::GetStreamedTextureCount() const
{
    unsigned int uCount = 0u;
    for (unsigned int u = 0u; u < NUMBER_OF_TEXTURE_SLOTS; ++u) {
        uCount += Asura_Texture_Streaming_System::IsTextureStreamed(m_aiTextures[u]);
    }
    return uCount;
}

// match: 0x00CB9440
unsigned int Asura_MaterialResponse::GetLoadedTextureCount() const
{
    unsigned int uCount = 0u;
    for (unsigned int u = 0u; u < NUMBER_OF_TEXTURE_SLOTS; ++u) {
        uCount += Asura_Texture_Streaming_System::IsTextureLoaded(m_aiTextures[u]);
    }
    return uCount;
}
// match: 0x00CB94E0
float Asura_MaterialResponse::GetLoadedTexturesRatio() const
{
    unsigned int uStreamedTextureCount = GetStreamedTextureCount();
    return uStreamedTextureCount == 0u ? 1.0f : static_cast<float>(GetLoadedTextureCount()) / static_cast<float>(uStreamedTextureCount);
}






// match: 0x00CB95B0
Asura_MaterialResponse_OverrideMap::~Asura_MaterialResponse_OverrideMap()
{
    delete m_pxOverrides;
    delete m_pxDefaultOverride;
}

// match: 0x00CB96E0
Asura_MaterialResponse_Override *Asura_MaterialResponse_OverrideMap::CreateDefaultOverride()
{
    if (m_pxDefaultOverride == NULL) {

        m_pxDefaultOverride = new Asura_MaterialResponse_Override;
        return m_pxDefaultOverride;
    } else {


        ASURA_ASSERT(false, "Already have a default material-response override for this override-map, cannot create a second one.");
        return NULL;
    }
}









// match: 0x00CB9850
bool Asura_MaterialResponse_OverrideMap::DestroyDefaultOverride()
{
    if (m_pxDefaultOverride == NULL) {
        return false;
    } else {
        delete m_pxDefaultOverride;
        m_pxDefaultOverride = NULL;
        return true;
    }
}




// match: 0x00CB98E0
Asura_MaterialResponse_Override *Asura_MaterialResponse_OverrideMap::CreateOverride(const unsigned int uMaterialHashIDToOverride)
{
    ASURA_ASSERT(m_pxOverrides, "");
    if (m_pxOverrides->Contains(uMaterialHashIDToOverride)) {



        ASURA_ASSERTF(false, "Attemping to create duplicate material response override (hash ID 0x%08X)", uMaterialHashIDToOverride);
        return NULL;
    }
    OverrideCollection::Iterator xIterator = m_pxOverrides->InsertReturningIterator(uMaterialHashIDToOverride, Asura_MaterialResponse_Override_HashTableWrapper());
    if (xIterator.IsValid()) {
        Asura_MaterialResponse_Override &xNewOverride = xIterator.GetData();
        xNewOverride.SetMaterialHashIDToOverride(uMaterialHashIDToOverride);
        return &xNewOverride;
    } else {
        return NULL;
    }
}







// match: 0x00CB9B70
bool Asura_MaterialResponse_OverrideMap::DestroyOverride(const unsigned int uMaterialHashIDToOverride)
{
    if (m_pxOverrides->Erase(uMaterialHashIDToOverride)) {
        return true;
    } else {



        ASURA_ASSERTF(false, "No material response override with hash ID 0x%08X", uMaterialHashIDToOverride);
        return false;
    }
}

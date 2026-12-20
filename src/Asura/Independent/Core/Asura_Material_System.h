#pragma once

#include "Core/Asura_Handle.h"
#include "Core/Asura_MaterialFlags.h"

class Asura_TextureAnimationController;
struct Asura_TextureAnimationOutput;
class Asura_Stream;

class Asura_Material {
public:
    int m_iTextureID[2];
    int m_iNormalMapID[2];
    int m_iSpecularMapID[2];
    unsigned int m_uMaterialFlags;
    unsigned int m_uProjectFlags;
    unsigned int m_uAnimHash;
    unsigned int m_uSpecularColour;
    void Initialise();
    void SetTextureAnim(unsigned int);
};

class Asura_Material_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset(int);
    static void Reset();
    static Asura_Material *GetMaterial(int);
    static void SetMaterial(int, const Asura_Material &);
    static int GetTextureID(int, int);
    static int GetNormalMapID(int, int);
    static int GetSpecularMapID(int, int);
    static unsigned int GetMaterialFlags(int);
    static unsigned int GetMaterialFlagsIgnoringAnim(int);
    static unsigned int GetProjectFlags(int);
    static int CreateMaterial(int);
    static int CreateMaterial();
    static int GetMaterialIDForTexture(int, bool);
    static void DestroyMaterial(int);
    static void NewConversionList(int);
    static int ConvertIndex(int);
    static bool IsMaterialSelfIlluminating(int);
    static bool IsMaterialTransparent(int);
    static bool IsMaterialReflective(int);
    static bool IsMaterialFMV(int);
    static bool IsMaterialUsingDetailMap(int);
    static bool IsMaterialFlowingWater(int);
    static bool IsMaterialWaterfall(int);
    static bool IsMaterialSubdividePolygon(int);
    static bool IsMaterial3dDecal(int);
    static bool IsMaterialPS2AdditiveAlpha(int);
    static bool IsMaterialRainSplashes(int);
    static bool IsMaterialSpecularSoft(int);
    static bool IsMaterialSpecularSharp(int);
    static bool IsMaterialAlphaDecal(int);
    static bool IsMaterialParallaxMapping(int);
    static bool IsMaterialTextureAnim(int);
    static bool IsMaterialDontRender(int);
    static bool IsMaterialNoCollisions(int);
    static bool IsMaterialNormalMapped(int);
    static bool IsMaterialDualNormalMap(int);
    static bool IsMaterialDualTexture(int);
    static bool IsMaterialSpecularMapped(int);
    static bool IsMaterialDualSpecularMap(int);
    static int TranslateMaterialIDToArrayIdx(int);
    static int TranslateArrayIdxToMaterialID(int);
    static bool GetTextureAnimationState(int, const Asura_TextureAnimationController *, Asura_TextureAnimationOutput *);
    static unsigned int GetTextureAnimation(int);
    static int CompareMaterials(const int, const int);
    static unsigned int GetActiveMaterialCount();
    static unsigned int GetFreeMaterialCount();
    static void WriteResetGroupReport(unsigned int, Asura_Stream &);

private:
    static unsigned int GetAnimatedMaterialFlags(const Asura_Material *);
    static Asura_Material *s_pxMaterials;
    static Asura_Handle_List *s_pxHandleList;
    static int *s_piLoadGroups;
    static int *s_piConversionArray;
    static int s_iConversionArraySize;
};





















































































































































































































// match: 0x00C3CFB0
inline unsigned int Asura_Material_System::GetActiveMaterialCount()
{
    ASURA_ASSERT(NULL != s_pxHandleList, "Missing Material Handle List");
    const unsigned int uCount = s_pxHandleList->GetNumberOfActiveHandles();
    return uCount;
}
// match: 0x00C3D0A0
inline unsigned int Asura_Material_System::GetFreeMaterialCount()
{
    ASURA_ASSERT(NULL != s_pxHandleList, "Missing Material Handle List");
    const unsigned int uCountTotal = s_pxHandleList->GetTotalNumberOfHandles();
    const unsigned int uCountActive = s_pxHandleList->GetNumberOfActiveHandles();
    ASURA_ASSERT(uCountActive <= uCountTotal, "Material Handle list size problem");
    const unsigned int uCount = uCountTotal - uCountActive;
    return uCount;
}

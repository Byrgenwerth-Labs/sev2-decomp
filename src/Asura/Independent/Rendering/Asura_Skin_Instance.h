#pragma once

#include "Light/Asura_Lighting_Solution.h"
#include "Visibility/Asura_Visibility_System.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// guess: the PDB's skin instance flag constants (int), placed with the class whose flag words they set
const int ASURA_SKIN_INSTANCE_AMBIENT_ONLY = 1;
const int ASURA_SKIN_INSTANCE_NO_SHADOW = 2;
const int ASURA_SKIN_INSTANCE_NO_CSM_SHADOW = 4;
const int ASURA_SKIN_INSTANCE_FLAT_LIGHTING = 16;
const int ASURA_SKIN_INSTANCE_USES_DEFAULT_AMBIENT = 32;
const int ASURA_SKIN_INSTANCE_FULLBRIGHT = 128;
const int ASURA_SKIN_INSTANCE_JUST_LIGHT_ONCE = 256;
const int ASURA_SKIN_INSTANCE_USE_ANIM_MOVEMENT = 512;
const int ASURA_SKIN_INSTANCE_BONES_IN_WORLDSPACE = 1024;
const int ASURA_SKIN_INSTANCE_NO_FRUSTUM_TEST = 2048;
const int ASURA_SKIN_INSTANCE_LIGHT_FROM_COMPASS = 4096;

// vtable: 0x01999C7C
class Asura_Skin_Instance {
public:
    Asura_Skin_Instance();
private:
    Asura_Skin_Instance(const Asura_Skin_Instance &);
public:
    virtual ~Asura_Skin_Instance(); // vtable +0x00
    void SetAnimationPointer(Asura_Animation *pxAnimation);
    void SetSkinAndAnimID(const unsigned int uSkinID, const unsigned int uAnimID, const int iAnimFlags, float fInitialAnimTime);
    void SetSkinID(unsigned int uSkinID, unsigned int uSkinIndex);






    // match: 0x00E16390
    void SetAmbientRGB(unsigned char ucR, unsigned char ucG, unsigned char ucB, unsigned char ucA) { m_uAmbientARGB = (ucA << 24) | (ucR << 16) | (ucG << 8) | ucB; m_uFlags &= ~ASURA_SKIN_INSTANCE_USES_DEFAULT_AMBIENT; }
    // match: 0x00E168E0
    void SetAmbientARGB(unsigned int uARGB) { m_uAmbientARGB = uARGB; m_uFlags &= ~ASURA_SKIN_INSTANCE_USES_DEFAULT_AMBIENT; }
    void ChangeAnimation(const unsigned int uAnimID, const int iAnimFlags, float fTweenDuration);
    void ChangeAnimation(const unsigned int uAnimID, const int iAnimFlags, float fTweenDuration, float fStartPos, float fEndPos);


    // match: 0x0116D190
    void SetDefaultAmbientRGB() { m_uFlags |= ASURA_SKIN_INSTANCE_USES_DEFAULT_AMBIENT; }
    void SetFlags(const unsigned int);

    // match: 0x00E14F00
    void AddFlags(const unsigned int uFlags) { m_uFlags |= uFlags; }
    // match: 0x00E14F50
    void RemoveFlags(const unsigned int uFlags) { m_uFlags &= ~uFlags; }


    void SetNewPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri);
    void SetIgnoreForPlayer(unsigned int);
    void SetRenderOnlyForPlayer(unsigned int);
    unsigned int GetSkinHashID() const;
    // match: 0x00E10D60
    // Asura_Skin_Instance::GetAnimation
    Asura_Animation *GetAnimation() const { return m_pxAnimation; }
    unsigned int GetCurrentHierarchyAnimID() const;
    // match: 0x00E16520
    unsigned int GetFlags() const { return m_uFlags; }
    const Asura_Bounding_Box &GetBB() const;


    // match: 0x0116F010
    unsigned int GetAmbientARGB() const { return m_uAmbientARGB; }
    void Render(unsigned int uCamVisFlags);
    void RenderShadow(const unsigned int uCamVisFlags);
    bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput);
    int GetTextureIndex() const;
    void SetAlpha(const float);
    float GetAlpha() const;
    // match: 0x014D8580
    void SetAnimTimestep(const float fAnimTimestep) { m_fAnimTimestep = fAnimTimestep; }
    // match: 0x01554550
    float GetAnimTimestep() const { return m_fAnimTimestep; }
    void SetAnimEndTime(const float fAnimEndTime);
    float GetAnimEndTime() const;
    int GetAnimFlags() const;
    bool HasAnimFinished() const;
    bool GetMarkerLocationFromHash(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace, int iAttachID, const bool bUseCachedData) const;
    void UpdateLighting() const;
    void InvalidateLighting();
    void SetParentAnimation(Asura_Animation *pxParentAnimation);
    Asura_Animation *GetParentAnimation() const;
    void SetTextureAnimSequence(unsigned int uSequence);
    void SetTextureAnimSpeed(float fSpeed);














    // match: 0x00E18880
    Asura_Bounding_Box &GetBB() { return m_xRotatedDisplacedBB; }
private:
    /* 0x0004 */ Asura_Animation *m_pxAnimation;
    /* 0x0008 */ Asura_Animation *m_pxParentAnimation;
    /* 0x000C */ unsigned int m_uAnimationControllerID;
    /* 0x0010 */ Asura_Visibility_Query m_xVisibilityQuery;
    /* 0x0014 */ Asura_Bounding_Box m_xRotatedDisplacedBB;
    /* 0x002C */ unsigned int m_uAmbientARGB;
    /* 0x0030 */ float m_fAlpha;
    /* 0x0034 */ float m_fAnimTimestep;
    /* 0x0038 */ unsigned int m_uFlags;
    /* 0x003C */ unsigned int m_uIgnoreForThisPlayer;
    /* 0x0040 */ unsigned int m_uRenderOnlyForThisPlayer;
    /* 0x0044 */ mutable Asura_Lighting_Solution m_xLightingSolution;
};

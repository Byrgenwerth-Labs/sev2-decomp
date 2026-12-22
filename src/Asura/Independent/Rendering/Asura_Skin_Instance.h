#pragma once

#include "Light/Asura_Lighting_Solution.h"
#include "Visibility/Asura_Visibility_System.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Vector_3;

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
    void ChangeAnimation(const unsigned int uAnimID, const int iAnimFlags, float fTweenDuration);
    void ChangeAnimation(const unsigned int uAnimID, const int iAnimFlags, float fTweenDuration, float fStartPos, float fEndPos);
    void SetAmbientRGB(unsigned char ucR, unsigned char ucG, unsigned char ucB, unsigned char ucA);
    void SetAmbientARGB(unsigned int uARGB);
    // match: 0x0116D190
    void SetDefaultAmbientRGB() { m_uFlags |= 0x20; }
    void SetFlags(const unsigned int);
    void AddFlags(const unsigned int uFlags);
    void RemoveFlags(const unsigned int uFlags);
    void SetNewPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri);
    void SetIgnoreForPlayer(unsigned int);
    void SetRenderOnlyForPlayer(unsigned int);
    unsigned int GetSkinHashID() const;
    // match: 0x00E10D60
    // Asura_Skin_Instance::GetAnimation
    Asura_Animation *GetAnimation() const { return m_pxAnimation; }
    unsigned int GetCurrentHierarchyAnimID() const;
    const Asura_Bounding_Box &GetBB() const;
    Asura_Bounding_Box &GetBB();
    unsigned int GetFlags() const;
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
    float GetAnimTimestep() const { return m_fAnimTimestep; } // match: 0x01554550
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

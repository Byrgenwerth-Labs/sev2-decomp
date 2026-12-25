#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Callback.h"
#include "Rendering/Asura_Colour.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Visibility/Asura_Visibility_System.h"

class Asura_AVector3;
class Asura_Bounding_Box;
template <typename T1, typename T2> class Asura_Callback_Base_1Arg;
template <typename T1, typename T2> class Asura_Callback_Wrapper_1Arg;
class Asura_Matrix_3x3;
class Asura_PFX_Effect;
class Asura_PFX_Effect_Template;
class Asura_PFX_Lighting;
class Asura_PFX_Particle;
class Asura_PFX_Particle_Source;
class Asura_PFX_Particle_Template;
struct Asura_PFX_SetPosAndOri_Command;
class Asura_PFX_Source;
class Asura_PFX_Source_Template;
class Asura_PFX_Trail;
class Asura_PFX_Trail_Template;
class Asura_PFX_Volume;
class Asura_Photon;
class Asura_RandomGenerator;
template <typename T> class Asura_Spline;
class Asura_Vector_2;
class Asura_Vector_3;

#define ASURA_PFX_INVALID_EFFECT_ID 0

// pdbx: 0x92D9, 4 bytes, vtable 0x01950674


// vtable: 0x01950674
class Asura_PFX_Effect_PostCreateFunctor {
public:
    virtual ~Asura_PFX_Effect_PostCreateFunctor() {} // match: 0x00E0C8C0
    virtual void PostCreate(Asura_PFX_Effect *) = 0; // vtable +0x04
};

// vtable: 0x019E6C64
class Asura_PFX_Effect_PostCreateFunctor_Scale : public Asura_PFX_Effect_PostCreateFunctor {
public:
    Asura_PFX_Effect_PostCreateFunctor_Scale(float fScale) { m_fScale = fScale; } // match: 0x015BF270
    virtual void PostCreate(Asura_PFX_Effect *pxEffect);
private:
    /* 0x0004 */ float m_fScale;
};

// vtable: 0x019A1DB0
// pdbx: 0x24713, 308 bytes, vtable 0x019A1DB0
class Asura_PFX_Effect {
public:
    virtual ~Asura_PFX_Effect(); // vtable +0x00
    static unsigned int Create(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride, unsigned short usPFXFlags, unsigned int uCreatorGuid, Asura_PFX_Effect_PostCreateFunctor *pxPostCreateFunctor);
    static unsigned int Create(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride, unsigned short usPFXFlags, unsigned int uCreatorGuid, Asura_PFX_Effect_PostCreateFunctor *pxPostCreateFunctor);
    virtual void Render(); // vtable +0x04
    virtual void Update(); // vtable +0x08
    virtual bool UpdatePhotons(); // vtable +0x0C
    void UpdateSound();
    void UpdateLighting();
    void UpdateThreadSafeBB();
    void Start();
    void Stop(bool bImmediate);
    void Destroy();
    void SetPosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, bool bTeleport);
    void SetPosition(const Asura_Vector_3 &xPosition, bool bTeleport);
    void ProcessSetPosAndOriCommand(const Asura_PFX_SetPosAndOri_Command &xCommand);
    void SetTrailRay(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xPath);
    void SetTrailPath(const Asura_Vector_3 *pxPositions, const unsigned int uNumPositions, const Asura_Vector_3 *pxDirections);
    void SetTrailAlpha(const float fAlpha);
    const Asura_Vector_3 &GetPosition() const;
    const Asura_Matrix_3x3 *GetOrientation() const;
    void DumpStats();
    // match: 0x01200AD0
    const Asura_PFX_Effect_Template *GetTemplate() const { return m_pxTemplate; }
    const Asura_PFX_Source *GetSource(unsigned int uSourceNum) const;
    Asura_PFX_Source *GetSource(unsigned int uSourceNum);
    void SetAge(float fAge);
    // match: 0x012041E0
    float GetAge() const { return m_fAge; }
    void SetSpline(Asura_Spline<Asura_Vector_3> *pxSpline, bool bTakeOwnership);
    void SetCollisionPlane(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection);
    bool GetCollisionPlane(Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection) const;
    virtual bool GetGravityPosition(Asura_Vector_3 *pxPosition) const; // vtable +0x10
    void SetRenderType(ASURA_PFX_RENDER_TYPE eRenderType) { m_eRenderType = eRenderType; } // match: 0x00E0CE70
    void SetForceRenderOnMainThread(bool bSet);
    void SetInvisibleByAttachment(bool bInvisible);
    // match: 0x01214970
    ASURA_PFX_RENDER_TYPE GetRenderType() const { return m_eRenderType; }
    // match: 0x011EB5E0
    unsigned int GetID() const { return m_uEffectID; }
    // match: 0x011EB620
    ASURA_PFX_EFFECT_STATE GetState() const { return m_eState; }
    // match: 0x011FDBA0
    const Asura_Vector_3 &GetDelta() const { return m_xDelta; }
    // match: 0x011FDBE0
    float GetSpeedScale() const { return m_fSpeedScale; }
    void SetSpeedScale(float);
    // match: 0x011F04A0
    float GetSizeScale() const { return m_fSizeScale; }
    // match: 0x011F19F0
    void SetSizeScale(float fScale) { m_fSizeScale = fScale; }
    // match: 0x011FC4B0
    float GetReleaseRateScale() const { return m_fReleaseRateScale; }
    void SetReleaseRateScale(float fScale);
    const Asura_Bounding_Box *GetThreadSafeBB() const;
    // match: 0x016999F0
    const Asura_Bounding_Box &GetBoundingBox() const { return m_xBB; }
    float GetBoundingRadius() const;
    // match: 0x011EFD70
    unsigned int GetCameraFlags() { return m_ucCameraFlags; }
    void SetDesiredCameraFlags(unsigned char ucFlags);
    // match: 0x01698040
    bool IsRunning() const { return GetState() == ASURA_PFX_EFFECT_RUNNING; }
    // match: 0x016980A0
    bool IsStopping() const { return GetState() == ASURA_PFX_EFFECT_STOPPING; }
    bool IsStandingBy() const;
    // match: 0x01202100
    bool IsDestroyed() const { return GetState() == ASURA_PFX_EFFECT_DESTROYED; }
    void RenderParticles(const Asura_PFX_Particle *const pxParticles, unsigned int uNumParticles, const Asura_PFX_Particle_Template *pxTemplate, const Asura_RGBA &xLightColour, void *pPlatformRenderData);
    void RenderTrail(const Asura_PFX_Trail *pxTrail);
    static void UpdateParticles(Asura_PFX_Particle *pxParticles, unsigned int uNumParticles, const Asura_PFX_Source_Template *pxSourceTemplate, bool bUseCollisionPlane, const Asura_Vector_3 &xCollisionPosition, const Asura_Vector_3 &xCollisionDirection, bool bUsePointGravity, const Asura_Vector_3 &xGravityPosition, const Asura_Vector_3 &xAffectorVelocity, float fSizeScale, float fTimeSlice, float fTurbulencePhase, const Asura_PFX_Particle_Template *pxPcleTemp, const Asura_Spline<Asura_Vector_3> *pxSpline);
    void UpdateParticles(Asura_PFX_Particle *pxParticles, unsigned int uNumParticles, const Asura_PFX_Source_Template *pxSourceTemplate, const Asura_PFX_Particle_Template *pxParticleTemplate, const Asura_Vector_3 &xAffectorVelocity, const Asura_Spline<Asura_Vector_3> *pxSpline) const;
    void ProcessDeferredCommand(ASURA_PFX_DEFERRED_COMMAND_ID eCommand);
    void OnAddToThreadedUpdate();
    Asura_RandomGenerator *GetRNG() const;
    const Asura_RGBA &GetLightingColour() const;
    static void GetInitialParticleColour(const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate, Asura_RGBA &xColour);
    static float CalculateAirResistanceScale(const float fInputScale, const float fTimeSlice);
    static void CalculateParticleColour(const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate, const Asura_RGBA &xLightColour, Asura_RGBA &xColour, bool bIsPFXRenderSkybox, const Asura_Vector_3 &xCameraPosition);
    static float CalculateParticleSize(float fEffectSizeScale, const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate);
    static float CalculateParticleAngle(const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate);
    static void CalculateParticleDimensions(const Asura_Matrix_3x3 *pxEffectOrientation, const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate, const float fSize, const float fTheta, const Asura_Vector_3 &xCameraDeltaX, const Asura_Vector_3 &xCameraDeltaY, Asura_Vector_3 &xDeltaX, Asura_Vector_3 &xDeltaY);
    static void CalculateParticlePosition_Blurred(Asura_Vector_3 *pxVertexPos, const Asura_PFX_Particle *const pxParticle, const Asura_PFX_Particle_Template &xTemplate, const Asura_Vector_2 &xWidthHeight, const Asura_Vector_3 &xCameraForward, bool bIsPFXRenderSkybox, const Asura_Vector_3 &xCameraPosition);
    static void CalculateParticlePosition_Rotated(Asura_Vector_3 *pxVertexPos, const Asura_PFX_Particle *const pxParticle, const Asura_PFX_Particle_Template &xTemplate, const float fTheta, const Asura_Vector_2 &xWidthHeight, const Asura_Vector_3 &xDeltaX, const Asura_Vector_3 &xDeltaY, bool bIsPFXRenderSkybox, const Asura_Vector_3 &xCameraPosition);
    static void CalculateParticleTextureCoords(Asura_Vector_2 *pxUV, Asura_Vector_2 *pxUV2, float &fWeight, const Asura_PFX_Particle *const pxParticle, const Asura_PFX_Particle_Template &xTemplate, Asura_Vector_3 *pxDeltaX, Asura_Vector_2 *xWidthHeight, const Asura_Vector_3 &xCameraPosition);
    static void CalculateTrailElementPosition(Asura_AVector3 &xPos, const float fElementParametric, const float fTurbulenceTime, const Asura_PFX_Trail_Template *pxTemplate, const Asura_AVector3 &xSkyboxOffset);
    static void CalculateTrailElementColour(Asura_RGBA &xColour, const float fElementParametric, const float fTrailAge, const Asura_AVector3 &xElementPos, const Asura_AVector3 &xCameraPos, const Asura_RGBA &xLightColour, const Asura_PFX_Trail_Template *pxTemplate);
    static void CalculateTrailElementTexCoords(Asura_Vector_2 *pxUV, Asura_Vector_2 *pxUV2, float &fWeight, const float fElementAge, const float fTrailAge, const Asura_PFX_Trail_Template *pxTemplate);
    static void CalculateTrailElementVertexPositions(Asura_AVector3 *pxPositions, Asura_RGBA &xColour, const Asura_AVector3 &xElementPos, Asura_AVector3 &xAxis, const Asura_AVector3 &xCameraPos, const float fElementParametric, const float fTrailAge, const Asura_PFX_Trail_Template *pxTemplate);
    static void SetProjectCallback(const Asura_Callback_Base_1Arg<bool,Asura_PFX_Effect const *> &);
    static void InvalidateProjectCallback();
    static void SetGravityDirection(Asura_Vector_3);
    typedef Asura_Collection_Vector<Asura_Photon *> PhotonCollection;
    typedef Asura_Collection_Vector<Asura_PFX_Source *> SourceCollection;
protected:
    Asura_PFX_Effect(unsigned short usPFXFlags);
    void InitialiseFromTemplate(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, const unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride, unsigned short usPFXFlags, unsigned int uCreatorGuid);
    virtual Asura_PFX_Particle_Source *CreateParticleSource(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume); // vtable +0x14
    void SetPosAndOri(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 *pxOri, bool bTeleport);
    void OnStart();
    void OnFinish();
    void Pregenerate();
    void InitialisePhotons();
    void ShutdownPhotons();
    void StartSound();
    void StopSound(bool bImmediate);
    void CalculateBoundingBox();
    void SetBoundingBox(const Asura_Bounding_Box &xBB);
    unsigned int UpdateCameraFlags();
    void Platform_RenderParticles(const Asura_PFX_Particle *const pxParticles, unsigned int uNumParticles, const Asura_PFX_Particle_Template *pxTemplate, const Asura_RGBA &xLightColour, void *pPlatformRenderData) const;
    void Platform_RenderTrail(const Asura_PFX_Trail *pxTrail) const;
    /* 0x0004 */ Asura_PFX_Effect_Template *m_pxTemplate;
    /* 0x0008 */ Asura_Collection_Vector<Asura_PFX_Source *> m_xSources;
    /* 0x0018 */ unsigned int m_uEffectID;
    /* 0x001C */ ASURA_PFX_EFFECT_STATE m_eState;
    /* 0x0020 */ Asura_Vector_3 m_xDelta;
    /* 0x002C */ Asura_Vector_3 m_xPosition;
    /* 0x0038 */ Asura_Matrix_3x3 m_xDirection;
    /* 0x005C */ Asura_Vector_3 m_xCollisionPosition;
    /* 0x0068 */ Asura_Vector_3 m_xCollisionDirection;
    /* 0x0074 */ Asura_Collection_Vector<Asura_Photon *> m_xPhotons;
    /* 0x0084 */ int m_iSoundEventHandle;
    /* 0x0088 */ Asura_Spline<Asura_Vector_3> *m_pxSpline;
    /* 0x008C */ float m_fAge;
    /* 0x0090 */ unsigned int m_uCreatorGuid;
    /* 0x0094 */ float m_fMaxParticleLifespan;
    /* 0x0098 */ float m_fSpeedScale;
    /* 0x009C */ float m_fSizeScale;
    /* 0x00A0 */ float m_fReleaseRateScale;
    union {
        /* 0x00A4 */ unsigned int m_uDynamicFlags;
        struct {
            /* 0x00A4:0 */ unsigned int m_bSourceVolumeOverridden : 1;
            /* 0x00A4:1 */ unsigned int m_bHasCollisionPlane : 1;
            /* 0x00A4:2 */ unsigned int m_bUsingMovementBBs : 1;
            /* 0x00A4:3 */ unsigned int m_bNeedToPregenerate : 1;
            /* 0x00A4:4 */ unsigned int m_bNeedToStartSound : 1;
            /* 0x00A4:5 */ unsigned int m_bInvisibleByAttachment : 1;
            /* 0x00A4:6 */ unsigned int m_bWasVisible : 1;
            /* 0x00A4:7 */ unsigned int m_bDonePhotonKillCheck : 1;
            /* 0x00A4:8 */ unsigned int m_bBoundingBoxValid : 1;
            /* 0x00A4:9 */ unsigned int m_bOwnsSpline : 1;
            /* 0x00A4:10 */ unsigned int m_bAddedToThreadedUpdate : 1;
            /* 0x00A4:11 */ ASURA_PFX_RENDER_TYPE m_eRenderType : 4;
        };
    };
    /* 0x00A8 */ unsigned short m_usPFXFlags;
    /* 0x00AA */ unsigned char m_ucCameraFlags;
    /* 0x00AC */ Asura_Visibility_Query m_xVisibilityQuery;
    /* 0x00B0 */ Asura_Bounding_Box m_xBB;
    /* 0x00C8 */ Asura_Bounding_Box m_xRelativeStaticBB;
    /* 0x00E0 */ Asura_Bounding_Box m_xMovementBB;
    /* 0x00F8 */ Asura_Bounding_Box m_xPrevMovementBB;
    /* 0x0110 */ Asura_Bounding_Box m_xThreadSafeBB;
    /* 0x0128 */ float m_fMovementBBTimer;
    /* 0x012C */ float m_fBoundingRadius;
    /* 0x0130 */ Asura_PFX_Lighting *m_pxLighting;
public:
    static void ResetRenderedCount();
    static unsigned int GetRenderedCount();
private:
    static unsigned int s_uNumParticlesRendered;
    static Asura_Vector_3 s_xGravityDirection;
    static Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *> s_xProjectRenderCallback;
};

// guess: Asura_PFX_Effect_PostCreateFunctor_SetRay: out-of-line functions in Asura_PFX_Effect.cpp (1)
class Asura_PFX_Effect_PostCreateFunctor_SetRay : public Asura_PFX_Effect_PostCreateFunctor {
public:
    Asura_PFX_Effect_PostCreateFunctor_SetRay(const Asura_Vector_3 &, const Asura_Vector_3 &);
    virtual void PostCreate(Asura_PFX_Effect *pxEffect);
private:
    /* 0x0004 */ Asura_Vector_3 m_xStart;
    /* 0x0010 */ Asura_Vector_3 m_xPath;
};










// match: 0x011F5310
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
inline float Asura_PFX_Effect::CalculateAirResistanceScale(const float fInputScale, const float fTimeSlice)
{
    const float fIdealScaleFactor = Asura_Maths::Max<float>(0.0f, 1.0f - fInputScale * fASURA_PFX_PHYSICS_TIMESLICE);
    const float fExponent = fTimeSlice * fASURA_PFX_PHYSICS_FRAMERATE;
    const float fDivisor = fIdealScaleFactor + fExponent - fExponent * fIdealScaleFactor;
    return (fDivisor > 0.0f) ? (fIdealScaleFactor / fDivisor) : 0.0f;
}







// match: 0x01202160
inline void Asura_PFX_Effect::OnAddToThreadedUpdate() { m_bAddedToThreadedUpdate = true; }

// match: 0x017783B0
inline const Asura_Vector_3 &Asura_PFX_Effect::GetPosition() const { return m_xPosition; }

// match: 0x01774580
inline void Asura_PFX_Effect::InvalidateProjectCallback()
{
    s_xProjectRenderCallback.MakeNull();
}

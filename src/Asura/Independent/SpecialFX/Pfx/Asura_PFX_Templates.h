#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Graph.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_RenderStates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"

class Asura_Chunk_Stream;
class Asura_PFX_Group;
class Asura_PFX_Particle_Template;
class Asura_RGBA;
class Asura_String;
class Asura_Vector_3;

// pdbx: 0x9506, 20 bytes
struct Asura_PFX_TextureFrame {
    /* 0x0000 */ float m_afTextureUVs[4];
    /* 0x0010 */ float m_fTime;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
};

// match: 0x00C45890
// stop: match.exe cannot disambiguate multiple static operator>> lprocs in one module
static inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_PFX_TextureFrame &xTextureFrame)
{
    xTextureFrame.ReadFromChunkStream(xStream);
    return xStream;
}
// pdbx: 0x93C5, 104 bytes
class Asura_PFX_Effect_Template {
public:
    Asura_PFX_Effect_Template();
    Asura_PFX_Effect_Template(const Asura_PFX_Effect_Template &xOriginal);
    ~Asura_PFX_Effect_Template();
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &, bool) const;
    void CopySourceData(unsigned int uTargetIndex, const Asura_PFX_Effect_Template *pxSourceTemplate, unsigned int uSourceIndex);
    // match: 0x011ECAA0
    unsigned int GetNumInstances() const { return m_uNumInstances; }
    // match: 0x011EC490
    void IncrementNumInstances() { ++m_uNumInstances; }
    // match: 0x011ECAE0
    void DecrementNumInstances() { --m_uNumInstances; }
    // match: 0x01699C10
    unsigned int GetNumOfSources() const { return m_uNumSources; }
    // match: 0x01699C50
    unsigned int GetSourceHash(unsigned int uSourceNum) const { return (uSourceNum < GetNumOfSources()) ? m_pxSources[uSourceNum].m_uTemplate : 0u; }
    // match: 0x011F8A00
    void SetPFXGroup(Asura_PFX_Group *pxGroup) { m_pxPFXGroup = pxGroup; }
    // match: 0x011EC4E0
    Asura_PFX_Group *GetPFXGroup() { return m_pxPFXGroup; }
    /* 0x0000 */ unsigned int m_uNumSources;
    /* 0x0004 */ Asura_PFX_Effect_SourceProperties *m_pxSources;
    /* 0x0008 */ Asura_Graph<Asura_RGBA> m_xPhotonColour;
    /* 0x001C */ Asura_Graph<float> m_xPhotonRadius;
    /* 0x0030 */ int m_iPhotonPerParticleSource;
    /* 0x0034 */ float m_fPhotonFalloffPower;
    /* 0x0038 */ float m_fPhotonFalloffInnerRatio;
    /* 0x003C */ float m_fPhotonFadeoutStart;
    /* 0x0040 */ float m_fPhotonFadeoutDist;
    /* 0x0044 */ float m_fLifeTime;
    /* 0x0048 */ unsigned int m_uSoundEvent;
    /* 0x004C */ float m_fDesaturateLighting;
    union {
        struct {
            /* 0x0050:0 */ unsigned int m_bHasPhoton : 1;
            /* 0x0050:1 */ unsigned int m_bLooping : 1;
            /* 0x0050:2 */ unsigned int m_bOrderedRender_Unused : 1;
            /* 0x0050:3 */ unsigned int m_bMoveWithEffect : 1;
            /* 0x0050:4 */ unsigned int m_bAlwaysExport : 1;
            /* 0x0050:5 */ unsigned int m_bHasSound : 1;
            /* 0x0050:6 */ unsigned int m_bPregenerate : 1;
            /* 0x0050:7 */ unsigned int m_bSoundLoops : 1;
            /* 0x0050:8 */ unsigned int m_bParticlePhotons : 1;
            /* 0x0050:9 */ unsigned int m_bAlwaysOnTop : 1;
            /* 0x0050:10 */ unsigned int m_bUseSoundRadiusAndVolume : 1;
            /* 0x0050:11 */ unsigned int m_bForceRenderOnMainThread : 1;
            /* 0x0050:12 */ unsigned int m_bHudEffect : 1;
            /* 0x0050:13 */ unsigned int m_bProjectEffect : 1;
            /* 0x0050:14 */ unsigned int m_bUsePhotonDistanceFade : 1;
            /* 0x0050:15 */ unsigned int m_uUnused : 9;
            /* 0x0050:24 */ unsigned int m_bProjectFlag0 : 1;
            /* 0x0050:25 */ unsigned int m_bProjectFlag1 : 1;
            /* 0x0050:26 */ unsigned int m_bProjectFlag2 : 1;
            /* 0x0050:27 */ unsigned int m_bProjectFlag3 : 1;
            /* 0x0050:28 */ unsigned int m_bProjectFlag4 : 1;
            /* 0x0050:29 */ unsigned int m_bProjectFlag5 : 1;
            /* 0x0050:30 */ unsigned int m_bProjectFlag6 : 1;
            /* 0x0050:31 */ unsigned int m_bProjectFlag7 : 1;
        };
        /* 0x0050 */ unsigned int m_uFlags;
    };
    /* 0x0054 */ unsigned int m_uNumInstances;
    /* 0x0058 */ Asura_String m_xName;
private:
    /* 0x0064 */ Asura_PFX_Group *m_pxPFXGroup;
};
// guess: Asura_PFX_Particle: read by 4 modules; narrowest common header (53 readers)
// pdbx: 0x13502, 32 bytes
class Asura_PFX_Particle {
public:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Vector_3 m_xVelocity;
    /* 0x0018 */ float m_fAge;
    /* 0x001C */ float m_fSeed;
};

// guess: Asura_PFX_Source_Template: out-of-line functions in Asura_PFX_Templates.cpp (4)
// pdbx: 0x940A, 244 bytes
class Asura_PFX_Source_Template {
public:
    Asura_PFX_Source_Template();
    Asura_PFX_Source_Template(const Asura_PFX_Source_Template &xOriginal);
    Asura_PFX_Source_Template &operator=(const Asura_PFX_Source_Template &xTemplate);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &, bool) const;
    const Asura_PFX_Particle_Template *GetParticleTemplate(bool bCheckForOverrides) const;
    /* 0x0000 */ Asura_Graph<float> m_xSpeed;
    /* 0x0014 */ Asura_Graph<Asura_Vector_3> m_xAngle;
    /* 0x0028 */ Asura_Graph<float> m_xSpeedSpread;
    /* 0x003C */ Asura_Graph<Asura_Vector_3> m_xAngleSpread;
    /* 0x0050 */ Asura_Graph<float> m_xReleaseRate;
    /* 0x0064 */ Asura_Graph<float> m_xReleaseRand;
    /* 0x0078 */ Asura_Graph<float> m_xGravityStrength;
    /* 0x008C */ Asura_Graph<float> m_xTurbulenceStrength;
    /* 0x00A0 */ Asura_Vector_3 m_xGravityVector;
    /* 0x00AC */ unsigned int m_uParticleTemplateHash;
    /* 0x00B0 */ float m_fDuration;
    /* 0x00B4 */ float m_fAirResistance;
    /* 0x00B8 */ float m_fParticleBounce;
    /* 0x00BC */ float m_fParticleFriction;
    /* 0x00C0 */ float m_fTimeScale;
    /* 0x00C4 */ float m_fVelocityInheritance;
    /* 0x00C8 */ float m_fTurbulenceFrequency;
    /* 0x00CC */ float m_fRangeMin;
    /* 0x00D0 */ float m_fRangeMax;
    /* 0x00D4 */ float m_fRangeDelayTime;
    /* 0x00D8 */ float m_fAffectorScale;
    /* 0x00DC */ unsigned int m_uMaxParticles;
    /* 0x00E0 */ int m_iSpawnSourceIndex;
    union {
        struct {
            /* 0x00E4:0 */ unsigned int m_bUseGlobalDirectionalAffectors : 1;
            /* 0x00E4:1 */ unsigned int m_bUseParticleDynamics : 1;
            /* 0x00E4:2 */ unsigned int m_bUseSourceDynamics_Deprecated : 1;
            /* 0x00E4:3 */ unsigned int m_bUseTimeScale : 1;
            /* 0x00E4:4 */ unsigned int m_bMovePclesWithSource : 1;
            /* 0x00E4:5 */ unsigned int m_bBurst : 1;
            /* 0x00E4:6 */ unsigned int m_bLooping : 1;
            /* 0x00E4:7 */ unsigned int m_bUseTurbulence : 1;
            /* 0x00E4:8 */ unsigned int m_bARPTS : 1;
            /* 0x00E4:9 */ unsigned int m_bFixedAirResistance : 1;
            /* 0x00E4:10 */ unsigned int m_bDirectionalGravity : 1;
            /* 0x00E4:11 */ unsigned int m_bPointGravity : 1;
            /* 0x00E4:12 */ unsigned int m_bInheritVelocity : 1;
            /* 0x00E4:13 */ unsigned int m_bUseRange : 1;
            /* 0x00E4:14 */ unsigned int m_bPregenerate : 1;
            /* 0x00E4:15 */ unsigned int m_bUseSpeedScale : 1;
            /* 0x00E4:16 */ unsigned int m_bStopInstantly : 1;
            /* 0x00E4:17 */ unsigned int m_bRotatePclesWithSource : 1;
            /* 0x00E4:18 */ unsigned int m_bScaleReleaseRateWithVolume : 1;
            /* 0x00E4:19 */ unsigned int m_bUseSourceBBForVisibility : 1;
            /* 0x00E4:20 */ unsigned int m_bScaleReleaseRateWithSurfaceArea : 1;
        };
        /* 0x00E4 */ unsigned int m_uFlags;
    };
    /* 0x00E8 */ Asura_String m_xName;
};

// guess: Asura_PFX_TextureInfo: out-of-line functions in Asura_PFX_Templates.cpp (7)
// pdbx: 0x955D, 44 bytes
class Asura_PFX_TextureInfo {
public:
    enum {
        CHUNK_VERSION = 2,
        CHUNK_VERSION_SUPPORTED_BY_RETAIL = 1,
    };
    Asura_PFX_TextureInfo();
    Asura_PFX_TextureInfo(const Asura_PFX_TextureInfo &xOriginal);
    ~Asura_PFX_TextureInfo();
    Asura_PFX_TextureInfo &operator=(const Asura_PFX_TextureInfo &xTemplate);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void ReadFromOldChunkStream(Asura_Chunk_Stream &xStream, unsigned int uParticleChunkVersion);
    void SetTextureName(const Asura_String &xTextureName);
    void GetTextureFrames(float fTime, float fLifetime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight, unsigned int uFrameOffset) const;
    /* 0x0000 */ ASURA_TRANSLUCENCY_MODE m_eTranslucency;
    /* 0x0004 */ int m_iTextureHandle;
    /* 0x0008 */ Asura_String m_xTextureName;
    /* 0x0014 */ Asura_Collection_Vector<Asura_PFX_TextureFrame> m_xTextureFrames;
    /* 0x0024 */ float m_fFPS;
    /* 0x0028 */ bool m_bLoopAnimation;
    /* 0x0029 */ bool m_bUseFPS;
    /* 0x002A */ bool m_bCrossFade;
    /* 0x002B */ bool m_bRandomStartFrame;
private:
    const Asura_PFX_TextureFrame *GetTextureFrameAtTime(float fTime, float fLifetime, unsigned int uFrameOffset) const;
    void GetTextureFramesForCrossfadeAtTime(float fTime, float fLifetime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight, unsigned int uFrameOffset) const;
public:
};

// pdbx: 0x93FA, 184 bytes
class Asura_PFX_Particle_Template {
public:
    Asura_PFX_Particle_Template();
    Asura_PFX_Particle_Template(const Asura_PFX_Particle_Template &xOriginal);
    ~Asura_PFX_Particle_Template();
    Asura_PFX_Particle_Template &operator=(const Asura_PFX_Particle_Template &xTemplate);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &, bool) const;
    void GetTextureFrames(float fTime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight, unsigned int uFrameOffset) const;
    /* 0x0000 */ Asura_Graph<Asura_RGBA> m_xColour;
    /* 0x0014 */ Asura_Graph<float> m_xSize;
    /* 0x0028 */ Asura_Graph<float> m_xRotation;
    /* 0x003C */ Asura_Graph<float> m_xSizeVariation;
    /* 0x0050 */ float m_fMinLifetime;
    /* 0x0054 */ float m_fMaxLifetimeDiff;
    /* 0x0058 */ float m_fBlurLength;
    /* 0x005C */ float m_fFixedRotation;
    /* 0x0060 */ unsigned int m_uNumFixedRotations;
    /* 0x0064 */ float m_fNearFadeDistance;
    /* 0x0068 */ float m_fNearZeroDistance;
    /* 0x006C */ float m_fFarFadeDistance;
    /* 0x0070 */ float m_fFarZeroDistance;
    /* 0x0074 */ Asura_PFX_TextureInfo m_xTextureInfo;
    union {
        struct {
            /* 0x00A0:0 */ unsigned int m_bUseLighting : 1;
            /* 0x00A0:1 */ unsigned int m_bUseMotionBlur : 1;
            /* 0x00A0:2 */ unsigned int m_bUseRandomRotation_Unused : 1;
            /* 0x00A0:3 */ unsigned int m_bLoopAnimation_Unused : 1;
            /* 0x00A0:4 */ unsigned int m_bUseFPS_Unused : 1;
            /* 0x00A0:5 */ unsigned int m_bSpriteRotation : 1;
            /* 0x00A0:6 */ unsigned int m_bAlwaysVertical_Unused : 1;
            /* 0x00A0:7 */ unsigned int m_bFlipU : 1;
            /* 0x00A0:8 */ unsigned int m_bFlipV : 1;
            /* 0x00A0:9 */ unsigned int m_b3DRotation : 1;
            /* 0x00A0:10 */ unsigned int m_bMirrorRotation : 1;
            /* 0x00A0:11 */ unsigned int m_bAlwaysExport_Unused : 1;
            /* 0x00A0:12 */ unsigned int m_bAlignEffectX : 1;
            /* 0x00A0:13 */ unsigned int m_bAlignEffectY : 1;
            /* 0x00A0:14 */ unsigned int m_bAlignEffectZ : 1;
            /* 0x00A0:15 */ unsigned int m_bFixedRotation : 1;
            /* 0x00A0:16 */ unsigned int m_bNearCameraFade : 1;
            /* 0x00A0:17 */ unsigned int m_bRandomLifetime : 1;
            /* 0x00A0:18 */ unsigned int m_bUseSizeScale : 1;
            /* 0x00A0:19 */ unsigned int m_bPreLighting : 1;
            /* 0x00A0:20 */ unsigned int m_bFarCameraFade : 1;
            /* 0x00A0:21 */ unsigned int m_bCrossfadeTextureFrames_Unused : 1;
            /* 0x00A0:22 */ unsigned int m_bCanUseExpensiveClipping_Unused : 1;
            /* 0x00A0:23 */ unsigned int m_bBillboardJustX : 1;
            /* 0x00A0:24 */ unsigned int m_bBillboardJustY : 1;
            /* 0x00A0:25 */ unsigned int m_bUseUVAsAspect : 1;
            /* 0x00A0:26 */ unsigned int m_bLooped : 1;
            /* 0x00A0:27 */ unsigned int m_bUseFogging : 1;
            /* 0x00A0:28 */ unsigned int m_bRenderEarly : 1;
        };
        /* 0x00A0 */ unsigned int m_uFlags;
    };
    /* 0x00A4 */ float m_fVolumetricDepthScale;
    /* 0x00A8 */ unsigned int m_uSoundEvent;
    /* 0x00AC */ Asura_String m_xName;
    float GetLifetimeFromSeed(float fSeed) const;
    // match: 0x011EC400
    float GetMaxLifetime() const { return m_fMinLifetime + (m_bRandomLifetime ? m_fMaxLifetimeDiff : 0.0f); }
};

// pdbx: 0x941B, 276 bytes
class Asura_PFX_Trail_Template {
public:
    Asura_PFX_Trail_Template();
    Asura_PFX_Trail_Template(const Asura_PFX_Trail_Template &xOriginal);
    ~Asura_PFX_Trail_Template();
    Asura_PFX_Trail_Template &operator=(const Asura_PFX_Trail_Template &);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &, bool) const;
    void GetTextureFrames(float fTime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight) const;
    /* 0x0000 */ Asura_Graph<float> m_xGravityStrength;
    /* 0x0014 */ Asura_Vector_3 m_xGravityDirection;
    /* 0x0020 */ Asura_Graph<float> m_xTurbulenceStrength;
    /* 0x0034 */ float m_fTurbulenceFrequencyHorizontal;
    /* 0x0038 */ float m_fTurbulenceFrequencyVertical;
    /* 0x003C */ float m_fTurbulenceTimeScale;
    /* 0x0040 */ Asura_Graph<Asura_Vector_3> m_xInitialOffsetGraph;
    /* 0x0054 */ float m_fInitialOffsetFrequency;
    /* 0x0058 */ Asura_PFX_TextureInfo m_xTextureInfo;
    /* 0x0084 */ float m_fTextureScrollSpeed;
    /* 0x0088 */ Asura_Graph<Asura_RGBA> m_xColour;
    /* 0x009C */ Asura_Graph<float> m_xAlpha;
    /* 0x00B0 */ Asura_Graph<float> m_xWidth;
    /* 0x00C4 */ Asura_Graph<float> m_xWidthAnim;
    /* 0x00D8 */ float m_fWidthAnimSpeed;
    /* 0x00DC */ float m_fWidthAnimFrequency;
    /* 0x00E0 */ float m_fTotalLength;
    /* 0x00E4 */ float m_fSegmentLength;
    /* 0x00E8 */ float m_fElementDuration;
    /* 0x00EC */ float m_fTrailDuration;
    /* 0x00F0 */ float m_fReleaseRate;
    /* 0x00F4 */ float m_fNearZeroDistance;
    /* 0x00F8 */ float m_fNearFadeDistance;
    /* 0x00FC */ float m_fFarFadeDistance;
    /* 0x0100 */ float m_fFarZeroDistance;
    union {
        struct {
            /* 0x0104:0 */ unsigned int m_bUseLength : 1;
            /* 0x0104:1 */ unsigned int m_bUseGravity : 1;
            /* 0x0104:2 */ unsigned int m_bUseTurbulence : 1;
            /* 0x0104:3 */ unsigned int m_bSpawnFromSource : 1;
            /* 0x0104:4 */ unsigned int m_bCameraFacing : 1;
            /* 0x0104:5 */ unsigned int m_bNearCameraFade : 1;
            /* 0x0104:6 */ unsigned int m_bFarCameraFade : 1;
            /* 0x0104:7 */ unsigned int m_bUniform : 1;
            /* 0x0104:8 */ unsigned int m_bUseInitialOffset : 1;
            /* 0x0104:9 */ unsigned int m_bInstant : 1;
            /* 0x0104:10 */ unsigned int m_bUseWidthAnim : 1;
            /* 0x0104:11 */ unsigned int m_bProportionalMovement : 1;
            /* 0x0104:12 */ unsigned int m_bSmoothing : 1;
            /* 0x0104:13 */ unsigned int m_bDontAgeWhileActive : 1;
            /* 0x0104:14 */ unsigned int m_bFadeParallelToCamera : 1;
            /* 0x0104:15 */ unsigned int m_bUseLighting : 1;
            /* 0x0104:16 */ unsigned int m_bStopInstantly : 1;
        };
        /* 0x0104 */ unsigned int m_uFlags;
    };
    /* 0x0108 */ Asura_String m_xName;
};

// match: 0x00C48970
// stop: match.exe cannot disambiguate multiple static operator>> lprocs in one module
static inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_PFX_TextureInfo &xTextureInfo)
{
    xTextureInfo.ReadFromChunkStream(xStream);
    return xStream;
}

// match: 0x0120FE00
inline void Asura_PFX_Effect_Template::CopySourceData(unsigned int uTargetIndex, const Asura_PFX_Effect_Template *pxSourceTemplate, unsigned int uSourceIndex)
{
    m_pxSources[uTargetIndex] = pxSourceTemplate->m_pxSources[uSourceIndex];
}

// match: 0x011F6EF0
inline void Asura_PFX_Particle_Template::GetTextureFrames(float fTime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight, unsigned int uFrameOffset) const
{
    m_xTextureInfo.GetTextureFrames(fTime, m_fMinLifetime, pxFrame0, pxFrame1, fWeight, uFrameOffset);
}

// match: 0x011F5430
inline float Asura_PFX_Particle_Template::GetLifetimeFromSeed(float fSeed) const
{
    if (m_bRandomLifetime)
    {
        const float fSeed10 = fSeed * 10.0f;
        return m_fMinLifetime + (fSeed10 - Asura_Maths::FloatToInt_Chop(fSeed10)) * m_fMaxLifetimeDiff;
    }
    else
    {
        return m_fMinLifetime;
    }
}

// match: 0x011F7B60
inline void Asura_PFX_Trail_Template::GetTextureFrames(float fTime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight) const
{
    m_xTextureInfo.GetTextureFrames(fTime, m_fTrailDuration, pxFrame0, pxFrame1, fWeight, 0);
}

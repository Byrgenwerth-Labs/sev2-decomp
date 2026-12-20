#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"












































// match: 0x0120E2E0
Asura_PFX_Particle_Template::Asura_PFX_Particle_Template()
    : m_fMinLifetime(1.0f)
    , m_fMaxLifetimeDiff(0.0f)
    , m_fBlurLength(0.1f)
    , m_fFixedRotation(0.0f)
    , m_uNumFixedRotations(1)
    , m_fNearFadeDistance(1.0f)
    , m_fNearZeroDistance(0.5f)
    , m_fFarFadeDistance(100.0f)
    , m_fFarZeroDistance(200.0f)
    , m_uFlags(0)
    , m_fVolumetricDepthScale(0.0f)
    , m_uSoundEvent(0)
{
}

























// match: 0x0120E460
Asura_PFX_Particle_Template::Asura_PFX_Particle_Template(const Asura_PFX_Particle_Template &xOriginal)
    : m_xColour(xOriginal.m_xColour)
    , m_xSize(xOriginal.m_xSize)
    , m_xRotation(xOriginal.m_xRotation)
    , m_xSizeVariation(xOriginal.m_xSizeVariation)
    , m_fMinLifetime(xOriginal.m_fMinLifetime)
    , m_fMaxLifetimeDiff(xOriginal.m_fMaxLifetimeDiff)
    , m_fBlurLength(xOriginal.m_fBlurLength)
    , m_fFixedRotation(xOriginal.m_fFixedRotation)
    , m_uNumFixedRotations(xOriginal.m_uNumFixedRotations)
    , m_fNearFadeDistance(xOriginal.m_fNearFadeDistance)
    , m_fNearZeroDistance(xOriginal.m_fNearZeroDistance)
    , m_fFarFadeDistance(xOriginal.m_fFarFadeDistance)
    , m_fFarZeroDistance(xOriginal.m_fFarZeroDistance)
    , m_xTextureInfo(xOriginal.m_xTextureInfo)
    , m_uFlags(xOriginal.m_uFlags)
    , m_fVolumetricDepthScale(xOriginal.m_fVolumetricDepthScale)
    , m_uSoundEvent(xOriginal.m_uSoundEvent)
{
}

// match: 0x0120E5F0
Asura_PFX_Particle_Template::~Asura_PFX_Particle_Template()
{
}

// match: 0x0120E690
Asura_PFX_Particle_Template &Asura_PFX_Particle_Template::operator=(const Asura_PFX_Particle_Template &xTemplate)
{
    if (this != &xTemplate) {
        m_xColour = xTemplate.m_xColour;
        m_xSize = xTemplate.m_xSize;
        m_xRotation = xTemplate.m_xRotation;
        m_xSizeVariation = xTemplate.m_xSizeVariation;
        m_fMinLifetime = xTemplate.m_fMinLifetime;
        m_fMaxLifetimeDiff = xTemplate.m_fMaxLifetimeDiff;
        m_fBlurLength = xTemplate.m_fBlurLength;
        m_fFixedRotation = xTemplate.m_fFixedRotation;
        m_uNumFixedRotations = xTemplate.m_uNumFixedRotations;
        m_fNearFadeDistance = xTemplate.m_fNearFadeDistance;
        m_fNearZeroDistance = xTemplate.m_fNearZeroDistance;
        m_fFarFadeDistance = xTemplate.m_fFarFadeDistance;
        m_fFarZeroDistance = xTemplate.m_fFarZeroDistance;
        m_xTextureInfo = xTemplate.m_xTextureInfo;
        m_uFlags = xTemplate.m_uFlags;
        m_fVolumetricDepthScale = xTemplate.m_fVolumetricDepthScale;
        m_uSoundEvent = xTemplate.m_uSoundEvent;
    }
    return *this;
}

// match: 0x0120E820
Asura_PFX_TextureInfo::Asura_PFX_TextureInfo()
    : m_eTranslucency(ASURA_TRANSLUCENCY_NORMAL)
    , m_iTextureHandle(-2)
    , m_xTextureName("\\specialfx\\partclfx.tga")
    , m_fFPS(1.0f)
    , m_bLoopAnimation(false)
    , m_bUseFPS(false)
    , m_bCrossFade(false)
    , m_bRandomStartFrame(false)
{
}

// match: 0x0120E8E0
Asura_PFX_TextureInfo::Asura_PFX_TextureInfo(const Asura_PFX_TextureInfo &xOriginal)
    : m_eTranslucency(xOriginal.m_eTranslucency)
    , m_iTextureHandle(xOriginal.m_iTextureHandle)
    , m_xTextureName(xOriginal.m_xTextureName)
    , m_xTextureFrames(xOriginal.m_xTextureFrames)
    , m_fFPS(xOriginal.m_fFPS)
    , m_bLoopAnimation(xOriginal.m_bLoopAnimation)
    , m_bUseFPS(xOriginal.m_bUseFPS)
    , m_bCrossFade(xOriginal.m_bCrossFade)
{
}

// match: 0x0120E9B0
Asura_PFX_TextureInfo &Asura_PFX_TextureInfo::operator=(const Asura_PFX_TextureInfo &xTemplate)
{
    m_eTranslucency = xTemplate.m_eTranslucency;
    m_iTextureHandle = xTemplate.m_iTextureHandle;
    m_xTextureName = xTemplate.m_xTextureName;
    m_xTextureFrames = xTemplate.m_xTextureFrames;
    m_fFPS = xTemplate.m_fFPS;
    m_bLoopAnimation = xTemplate.m_bLoopAnimation;
    m_bUseFPS = xTemplate.m_bUseFPS;
    m_bCrossFade = xTemplate.m_bCrossFade;
    m_bRandomStartFrame = xTemplate.m_bRandomStartFrame;
    return *this;
}

// match: 0x0120EA90
Asura_PFX_TextureInfo::~Asura_PFX_TextureInfo()
{
}
















// match: 0x0120EAF0
void Asura_PFX_TextureInfo::GetTextureFrames(float fTime, float fLifetime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight, unsigned int uFrameOffset) const
{
    if (m_bCrossFade) {
        GetTextureFramesForCrossfadeAtTime(fTime, fLifetime, pxFrame0, pxFrame1, fWeight, uFrameOffset);
        return;
    }
    pxFrame0 = GetTextureFrameAtTime(fTime, fLifetime, uFrameOffset);
    pxFrame1 = pxFrame0;
    fWeight = 0.0f;
}

// match: 0x0120EBC0
const Asura_PFX_TextureFrame *Asura_PFX_TextureInfo::GetTextureFrameAtTime(float fTime, float fLifetime, unsigned int uFrameOffset) const
{
    const unsigned int uNumFrames = m_xTextureFrames.GetSize();
    if (m_bUseFPS) {
        const unsigned int uFrame = Asura_Maths::FloatToInt_Chop(fLifetime * fTime * m_fFPS);
        if (m_bLoopAnimation) {
            return &m_xTextureFrames[(uFrameOffset + uFrame) % uNumFrames];
        } else {
            return &m_xTextureFrames[Asura_Maths::ClampToRange<unsigned int>(uFrame, 0, uNumFrames - 1)];
        }
    }

    for (unsigned int uIndex = uNumFrames - 1; uIndex != 0; uIndex--) {
        if (fTime >= m_xTextureFrames[uIndex].m_fTime) {
            return &m_xTextureFrames[uIndex];
        }
    }

    return &m_xTextureFrames[0];
}




















// match: 0x0120EE00
void Asura_PFX_TextureInfo::GetTextureFramesForCrossfadeAtTime(float fTime, float fLifetime, const Asura_PFX_TextureFrame *&pxFrame0, const Asura_PFX_TextureFrame *&pxFrame1, float &fWeight, unsigned int uFrameOffset) const
{
    const unsigned int uNumFrames = m_xTextureFrames.GetSize();
    ASURA_ASSERT(uNumFrames >= 2, "can't crossfade with less than 2 frames");
    if (m_bUseFPS) {
        const float fFrame = fLifetime * fTime * m_fFPS;
        const int iFrame = Asura_Maths::FloatToInt_Chop(fFrame);
        fWeight = 1.0f - (fFrame - static_cast<float>(iFrame));
        if (m_bLoopAnimation) {
            pxFrame0 = &m_xTextureFrames[(uFrameOffset + iFrame) % uNumFrames];
            pxFrame1 = &m_xTextureFrames[(uFrameOffset + iFrame + 1) % uNumFrames];
        } else {
            const int iMaxFrame = uNumFrames - 1;
            const int iFrame0 = Asura_Maths::ClampToRange<int>(iFrame, 0, iMaxFrame);
            const int iFrame1 = Asura_Maths::ClampToRange<int>(iFrame + 1, 0, iMaxFrame);
            pxFrame0 = &m_xTextureFrames[iFrame0];
            pxFrame1 = &m_xTextureFrames[iFrame1];
        }
    } else {
        const int iLastFrame = uNumFrames - 1;
        const float fLastFrameTime = m_xTextureFrames[iLastFrame].m_fTime;
        if (fTime >= fLastFrameTime) {
            fWeight = 0.0f;
            pxFrame1 = &m_xTextureFrames[iLastFrame];
            pxFrame0 = pxFrame1;
        } else {
            int iFrame0 = 0;
            int iFrame1;
            fWeight = 1.0f;
            for (iFrame1 = iLastFrame; iFrame1 >= 1; iFrame1--) {
                iFrame0 = iFrame1 - 1;
                float fThisFrameTime = m_xTextureFrames[iFrame0].m_fTime;
                float fNextFrameTime = m_xTextureFrames[iFrame1].m_fTime;
                if (fTime > fThisFrameTime) {


















                    ASURA_ASSERT(fNextFrameTime > fThisFrameTime, "non-sequential frame times");
                    float fCrossfadeDuration = fNextFrameTime - fThisFrameTime;
                    float fCrossfadeTime = fTime - fThisFrameTime;
                    ASURA_ASSERT(fCrossfadeTime <= fCrossfadeDuration, "frame time mix-up");
                    fWeight = (fCrossfadeDuration - fCrossfadeTime) / fCrossfadeDuration;
                    break;
                }
            }
            pxFrame0 = &m_xTextureFrames[iFrame0];
            pxFrame1 = &m_xTextureFrames[iFrame1];
        }
    }
}














































// match: 0x0120F310
Asura_PFX_Source_Template::Asura_PFX_Source_Template()
    : m_uParticleTemplateHash(0)
    , m_fDuration(1.0f)
    , m_fAirResistance(0.0f)
    , m_fParticleBounce(0.5f)
    , m_fParticleFriction(1.0f)
    , m_fTimeScale(1.0f)
    , m_fVelocityInheritance(1.0f)
    , m_fTurbulenceFrequency(1.0f)
    , m_fRangeMin(0.0f)
    , m_fRangeMax(100.0f)
    , m_fRangeDelayTime(5.0f)
    , m_fAffectorScale(1.0f)
    , m_uMaxParticles(32)
    , m_iSpawnSourceIndex(-1)
    , m_uFlags(0)
{
}
































// match: 0x0120F530
Asura_PFX_Source_Template::Asura_PFX_Source_Template(const Asura_PFX_Source_Template &xOriginal)
    : m_xSpeed(xOriginal.m_xSpeed)
    , m_xAngle(xOriginal.m_xAngle)
    , m_xSpeedSpread(xOriginal.m_xSpeedSpread)
    , m_xAngleSpread(xOriginal.m_xAngleSpread)
    , m_xReleaseRate(xOriginal.m_xReleaseRate)
    , m_xReleaseRand(xOriginal.m_xReleaseRand)
    , m_xGravityStrength(xOriginal.m_xGravityStrength)
    , m_xTurbulenceStrength(xOriginal.m_xTurbulenceStrength)
    , m_xGravityVector(xOriginal.m_xGravityVector)
    , m_uParticleTemplateHash(xOriginal.m_uParticleTemplateHash)
    , m_fDuration(xOriginal.m_fDuration)
    , m_fAirResistance(xOriginal.m_fAirResistance)
    , m_fParticleBounce(xOriginal.m_fParticleBounce)
    , m_fParticleFriction(xOriginal.m_fParticleFriction)
    , m_fTimeScale(xOriginal.m_fTimeScale)
    , m_fVelocityInheritance(xOriginal.m_fVelocityInheritance)
    , m_fTurbulenceFrequency(xOriginal.m_fTurbulenceFrequency)
    , m_fRangeMin(xOriginal.m_fRangeMin)
    , m_fRangeMax(xOriginal.m_fRangeMax)
    , m_fRangeDelayTime(xOriginal.m_fRangeDelayTime)
    , m_fAffectorScale(xOriginal.m_fAffectorScale)
    , m_uMaxParticles(xOriginal.m_uMaxParticles)
    , m_iSpawnSourceIndex(xOriginal.m_iSpawnSourceIndex)
    , m_uFlags(xOriginal.m_uFlags)
{
    m_xName = xOriginal.m_xName;
    m_xName += "Copy";
}

// match: 0x0120F7F0
Asura_PFX_Source_Template &Asura_PFX_Source_Template::operator=(const Asura_PFX_Source_Template &xTemplate)
{
    if (this != &xTemplate) {
        m_xSpeed = xTemplate.m_xSpeed;
        m_xAngle = xTemplate.m_xAngle;
        m_xSpeedSpread = xTemplate.m_xSpeedSpread;
        m_xAngleSpread = xTemplate.m_xAngleSpread;
        m_xReleaseRate = xTemplate.m_xReleaseRate;
        m_xReleaseRand = xTemplate.m_xReleaseRand;
        m_xGravityStrength = xTemplate.m_xGravityStrength;
        m_xTurbulenceStrength = xTemplate.m_xTurbulenceStrength;
        m_xGravityVector = xTemplate.m_xGravityVector;
        m_uParticleTemplateHash = xTemplate.m_uParticleTemplateHash;
        m_fDuration = xTemplate.m_fDuration;
        m_fAirResistance = xTemplate.m_fAirResistance;
        m_fParticleBounce = xTemplate.m_fParticleBounce;
        m_fParticleFriction = xTemplate.m_fParticleFriction;
        m_fTimeScale = xTemplate.m_fTimeScale;
        m_fVelocityInheritance = xTemplate.m_fVelocityInheritance;
        m_fTurbulenceFrequency = xTemplate.m_fTurbulenceFrequency;
        m_fRangeMin = xTemplate.m_fRangeMin;
        m_fRangeMax = xTemplate.m_fRangeMax;
        m_fRangeDelayTime = xTemplate.m_fRangeDelayTime;
        m_fAffectorScale = xTemplate.m_fAffectorScale;
        m_uMaxParticles = xTemplate.m_uMaxParticles;
        m_iSpawnSourceIndex = xTemplate.m_iSpawnSourceIndex;
        m_uFlags = xTemplate.m_uFlags;
    }
    return *this;
}

// match: 0x0120FA70
Asura_PFX_Effect_Template::Asura_PFX_Effect_Template()
    : m_uNumSources(0)
    , m_pxSources(NULL)
    , m_iPhotonPerParticleSource(-1)
    , m_fPhotonFalloffPower(1.0f)
    , m_fPhotonFalloffInnerRatio(0.0f)
    , m_fPhotonFadeoutStart(100.0f)
    , m_fPhotonFadeoutDist(10.0f)
    , m_fLifeTime(10.0f)
    , m_uSoundEvent(0)
    , m_fDesaturateLighting(0.5f)
    , m_uFlags(0)
    , m_uNumInstances(0)
    , m_pxPFXGroup(NULL)
{
}
// match: 0x0120FBB0
Asura_PFX_Effect_Template::Asura_PFX_Effect_Template(const Asura_PFX_Effect_Template &xOriginal)
    : m_uNumSources(xOriginal.m_uNumSources)
    , m_xPhotonColour(xOriginal.m_xPhotonColour)
    , m_xPhotonRadius(xOriginal.m_xPhotonRadius)
    , m_iPhotonPerParticleSource(xOriginal.m_iPhotonPerParticleSource)
    , m_fPhotonFalloffPower(xOriginal.m_fPhotonFalloffPower)
    , m_fPhotonFalloffInnerRatio(xOriginal.m_fPhotonFalloffInnerRatio)
    , m_fPhotonFadeoutStart(xOriginal.m_fPhotonFadeoutStart)
    , m_fPhotonFadeoutDist(xOriginal.m_fPhotonFadeoutDist)
    , m_fLifeTime(xOriginal.m_fLifeTime)
    , m_uSoundEvent(xOriginal.m_uSoundEvent)
    , m_fDesaturateLighting(xOriginal.m_fDesaturateLighting)
    , m_uFlags(xOriginal.m_uFlags)
    , m_uNumInstances(0)
    , m_pxPFXGroup(xOriginal.m_pxPFXGroup)
{









    m_pxSources = new Asura_PFX_Effect_SourceProperties[m_uNumSources];
    for (unsigned int u = 0; u < m_uNumSources; u++) {
        CopySourceData(u, &xOriginal, u);
    }
    m_xName = xOriginal.m_xName;
    m_xName += "Copy";
}

// match: 0x0120FF50
Asura_PFX_Effect_Template::~Asura_PFX_Effect_Template()
{
    delete[] m_pxSources;
}









































































































































// match: 0x0120FFE0
const Asura_PFX_Particle_Template *Asura_PFX_Source_Template::GetParticleTemplate(bool bCheckForOverrides) const
{
    return Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::GetTemplateByHash(m_uParticleTemplateHash, bCheckForOverrides);
}
























// match: 0x01210050
Asura_PFX_Trail_Template::Asura_PFX_Trail_Template()
    : m_xGravityDirection(0.0f, 1.0f, 0.0f)
    , m_fTurbulenceFrequencyHorizontal(1.0f)
    , m_fTurbulenceFrequencyVertical(1.0f)
    , m_fTurbulenceTimeScale(0.0f)
    , m_fInitialOffsetFrequency(1.0f)
    , m_fTextureScrollSpeed(0.0f)
    , m_fWidthAnimSpeed(1.0f)
    , m_fWidthAnimFrequency(1.0f)
    , m_fTotalLength(10.0f)
    , m_fSegmentLength(1.0f)
    , m_fElementDuration(1.0f)
    , m_fTrailDuration(1.0f)
    , m_fReleaseRate(10.0f)
    , m_fNearZeroDistance(0.0f)
    , m_fNearFadeDistance(1.0f)
    , m_fFarFadeDistance(100.0f)
    , m_fFarZeroDistance(200.0f)
    , m_uFlags(0)
{
}











// match: 0x012102D0
Asura_PFX_Trail_Template::Asura_PFX_Trail_Template(const Asura_PFX_Trail_Template &xOriginal)
    : m_xGravityStrength(xOriginal.m_xGravityStrength)
    , m_xGravityDirection(xOriginal.m_xGravityDirection)
    , m_xTurbulenceStrength(xOriginal.m_xTurbulenceStrength)
    , m_fTurbulenceFrequencyHorizontal(xOriginal.m_fTurbulenceFrequencyHorizontal)
    , m_fTurbulenceFrequencyVertical(xOriginal.m_fTurbulenceFrequencyVertical)
    , m_fTurbulenceTimeScale(xOriginal.m_fTurbulenceTimeScale)
    , m_xInitialOffsetGraph(xOriginal.m_xInitialOffsetGraph)
    , m_fInitialOffsetFrequency(xOriginal.m_fInitialOffsetFrequency)
    , m_xTextureInfo(xOriginal.m_xTextureInfo)
    , m_fTextureScrollSpeed(xOriginal.m_fTextureScrollSpeed)
    , m_xColour(xOriginal.m_xColour)
    , m_xAlpha(xOriginal.m_xAlpha)
    , m_xWidth(xOriginal.m_xWidth)
    , m_xWidthAnim(xOriginal.m_xWidthAnim)
    , m_fWidthAnimSpeed(xOriginal.m_fWidthAnimSpeed)
    , m_fWidthAnimFrequency(xOriginal.m_fWidthAnimFrequency)
    , m_fTotalLength(xOriginal.m_fTotalLength)
    , m_fSegmentLength(xOriginal.m_fSegmentLength)
    , m_fElementDuration(xOriginal.m_fElementDuration)
    , m_fTrailDuration(xOriginal.m_fTrailDuration)
    , m_fReleaseRate(xOriginal.m_fReleaseRate)
    , m_fNearZeroDistance(xOriginal.m_fNearZeroDistance)
    , m_fNearFadeDistance(xOriginal.m_fNearFadeDistance)
    , m_fFarFadeDistance(xOriginal.m_fFarFadeDistance)
    , m_fFarZeroDistance(xOriginal.m_fFarZeroDistance)
    , m_uFlags(xOriginal.m_uFlags)
{
}



















// match: 0x01210570
Asura_PFX_Trail_Template::~Asura_PFX_Trail_Template()
{
}

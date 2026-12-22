#include "ChunkSystem/Asura_Chunk_PFX.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TextureManagement.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"

// data: 0x01A2C7C0
const char *szASURA_CHUNK_PFX_PFXTEMPS_ROOT = "PFXTemps\\";
// data: 0x01A2C7C4
float Asura_Chunk_PFX_EffectTemp::s_fDesaturateLighting = -1.0f;
































// match: 0x00C49B70
static Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Collection_Vector<Asura_PFX_TextureFrame> &xTextureFrames)
{
    Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xTextureFrames, xStream);
    return xStream;
}








// match: 0x00C45A10
static void LoadTextureIfNecessary(const Asura_String &, int &)
{
}










































































// match: 0x00C43050
bool Asura_Chunk_PFX_ParticleTemp::Process(Asura_Chunk_Stream &xStream) const
{
    Asura_String xName;
    xStream >> xName;

    Asura_PFX_Particle_Template *pxNewTemplate = new Asura_PFX_Particle_Template;
    if (!pxNewTemplate->ReadFromChunkStream(xStream, Version)) {
        delete pxNewTemplate;
        return false;
    }
    if (pxNewTemplate->m_bUseRandomRotation_Unused) {
        pxNewTemplate->m_xRotation = Asura_Graph<float>(16, 1000.0f, 1000.0f, 0.0f, 1.0f);
        pxNewTemplate->m_bUseRandomRotation_Unused = 0;
    }
    Asura_PFX_Particle_Template *pxOldTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::GetTemplateByHash(m_uNameHash, false);
    if (pxOldTemplate != NULL) {
        pxOldTemplate->m_xTextureInfo.m_iTextureHandle = pxNewTemplate->m_xTextureInfo.m_iTextureHandle;
        Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::AddExistingTemplateToCurrentBank(m_uNameHash);
        delete pxNewTemplate;
        return true;
    }
    if (!Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::AddTemplate(m_uNameHash, pxNewTemplate, xName)) {
        delete pxNewTemplate;
    }
    return true;
}





















// match: 0x00C43410
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Chunk_PFX_SourceTemp::Process(Asura_Chunk_Stream &xStream) const
{
    if (Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::AddExistingTemplateToCurrentBank(m_uNameHash)) {
        return false;
    }
    Asura_String xName;
    xStream >> xName;










    Asura_PFX_Source_Template *pxNewTemplate = new Asura_PFX_Source_Template;
    if (!pxNewTemplate->ReadFromChunkStream(xStream, Version)) {
        delete pxNewTemplate;
        return false;
    }
    if (!Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::AddTemplate(m_uNameHash, pxNewTemplate, xName)) {



        ASURA_ASSERTF(false, "Failed to add PFX source-template \"%s\".", xName.GetString());
        delete pxNewTemplate;
    }
    return true;
}

// match: 0x00C43820
bool Asura_Chunk_PFX_EffectTemp::Process(Asura_Chunk_Stream &xStream) const {
    if (Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template, 9>::AddExistingTemplateToCurrentBank(m_uNameHash)) {
        return false;
    }
    Asura_String xName;
    xStream >> xName;































    Asura_PFX_Effect_Template *pxNewTemplate = new Asura_PFX_Effect_Template;
    if (!pxNewTemplate->ReadFromChunkStream(xStream, Version)) {
        delete pxNewTemplate;
        return false;
    }
    if (!Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template, 9>::AddTemplate(m_uNameHash, pxNewTemplate, xName)) {



        ASURA_ASSERTF(false, "Failed to add PFX effect-template \"%s\".", xName.GetString());
        delete pxNewTemplate;
    }
    return true;
}








// match: 0x00C43B50
bool Asura_Chunk_PFX_TrailTemp::Process(Asura_Chunk_Stream &xStream) const
{
    ASURA_ASSERT(0 <= Version && Version <= CHUNK_VERSION, "Wrong version number");
    Asura_String xName;
    xStream >> xName;


    Asura_PFX_Trail_Template *pxNewTemplate = new Asura_PFX_Trail_Template;
    if (!pxNewTemplate->ReadFromChunkStream(xStream, Version)) {
        delete pxNewTemplate;
        return false;
    }
    Asura_PFX_Trail_Template *pxOldTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::GetTemplateByHash(m_uNameHash, false);
    if (pxOldTemplate != NULL) {
        pxOldTemplate->m_xTextureInfo.m_iTextureHandle = pxNewTemplate->m_xTextureInfo.m_iTextureHandle;
        Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::AddExistingTemplateToCurrentBank(m_uNameHash);
        delete pxNewTemplate;
        return true;
    }
    if (!Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::AddTemplate(m_uNameHash, pxNewTemplate, xName)) {








        ASURA_ASSERTF(false, "Failed to add PFX trail template \"%s\".", xName.GetString());
        delete pxNewTemplate;
    }
    return true;
}



































































































// match: 0x00C43F80
bool Asura_PFX_Particle_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    Asura_Chunk_Stream_ReadHelper<Asura_Chunk_PFX_ParticleTemp::CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(uVersion, Asura_Chunk_PFX_ParticleTemp::CHUNK_VERSION)) {
        return false;
    }
    xReadHelper.Read(0, m_xColour);
    xReadHelper.Read(0, m_xSize);
    xReadHelper.Read(0, m_xRotation);
    xReadHelper.Read(2, m_xSizeVariation);
    const bool bReadTextureInfo = xReadHelper.Read(16, m_xTextureInfo);
    if (!bReadTextureInfo) {
        m_xTextureInfo.ReadFromOldChunkStream(xStream, uVersion);
    }
    unsigned int uTranslucency;
    if (xReadHelper.ReadOld(0, 16, uTranslucency)) {
        m_xTextureInfo.m_eTranslucency = static_cast<ASURA_TRANSLUCENCY_MODE>(uTranslucency);
    }
    xReadHelper.Read(0, m_fMinLifetime);
    xReadHelper.Read(9, m_fMaxLifetimeDiff);
    xReadHelper.Read(4, m_fBlurLength);
    xReadHelper.Read(5, m_fFixedRotation);
    xReadHelper.Read(5, m_uNumFixedRotations);
    xReadHelper.SkipOld(6, 19, 4);
    xReadHelper.Read(7, m_fNearFadeDistance);
    xReadHelper.Read(7, m_fNearZeroDistance);
    xReadHelper.Read(0, m_uFlags);
    xReadHelper.Read(10, m_fFarFadeDistance);
    xReadHelper.Read(10, m_fFarZeroDistance);
    xReadHelper.ReadOld(11, 16, m_xTextureInfo.m_fFPS);
    Asura_String xTextureName;
    if (xReadHelper.ReadOld(0, 16, xTextureName)) {
        m_xTextureInfo.SetTextureName(xTextureName);
    }
    xReadHelper.Read(13, m_fVolumetricDepthScale);
    xReadHelper.Read(15, m_uSoundEvent);
    float fDesaturateLighting;
    if (xReadHelper.ReadOld(18, 19, fDesaturateLighting)) {
        if (m_bUseLighting) {
            Asura_Chunk_PFX_EffectTemp::SetDesaturateLighting(fDesaturateLighting);
        }
    }
    if (uVersion < 17) {
        m_bFlipU = m_bFlipV;
    }
    if (!bReadTextureInfo) {
        m_xTextureInfo.m_bLoopAnimation = m_bLoopAnimation_Unused;
        m_xTextureInfo.m_bUseFPS = m_bUseFPS_Unused;
        m_xTextureInfo.m_bCrossFade = m_bCrossfadeTextureFrames_Unused;
    }
    return true;
}
























































































































































// match: 0x00C443C0
bool Asura_PFX_Source_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    Asura_Chunk_Stream_ReadHelper<Asura_Chunk_PFX_SourceTemp::CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(uVersion, Asura_Chunk_PFX_SourceTemp::CHUNK_VERSION)) {
        return false;
    }
    xReadHelper.Read(3, m_xSpeed);
    xReadHelper.Read(3, m_xAngle);
    xReadHelper.Read(3, m_xSpeedSpread);
    xReadHelper.Read(3, m_xAngleSpread);
    xReadHelper.Read(3, m_xReleaseRate);
    xReadHelper.Read(3, m_xReleaseRand);
    xReadHelper.Read(3, m_xGravityStrength);
    xReadHelper.Read(3, m_xTurbulenceStrength);
    xReadHelper.Read(0, m_xGravityVector);
    xReadHelper.Read(0, m_uParticleTemplateHash);
    float fReleaseRate;
    if (xReadHelper.ReadOld(0, 1, fReleaseRate)) {
        m_xReleaseRate.Initialise(16, fReleaseRate, fReleaseRate, 0.0f, 1.0f);
        m_xReleaseRand.Initialise(16, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    xReadHelper.Read(0, m_fDuration);
    xReadHelper.Read(0, m_fAirResistance);
    xReadHelper.Read(1, m_fParticleBounce);
    xReadHelper.SkipOld(0, 7, 4);
    xReadHelper.Read(1, m_fParticleFriction);
    xReadHelper.Read(3, m_fTimeScale);
    xReadHelper.Read(3, m_fVelocityInheritance);
    xReadHelper.Read(3, m_fTurbulenceFrequency);
    xReadHelper.Read(4, m_fRangeMin);
    xReadHelper.Read(4, m_fRangeMax);
    xReadHelper.Read(4, m_fRangeDelayTime);
    xReadHelper.Read(0, m_uMaxParticles);
    xReadHelper.Read(5, m_iSpawnSourceIndex);
    xReadHelper.Read(8, m_fAffectorScale);
    xReadHelper.Read(0, m_uFlags);
    return true;
}









































































































































































































































// match: 0x00C44750
void Asura_Chunk_PFX_EffectTemp::SetDesaturateLighting(float fValue)
{
    if (s_fDesaturateLighting >= 0.0f) {
        if (fValue != s_fDesaturateLighting) {
            s_fDesaturateLighting = 0.5f;
        }
        return;
    }
    s_fDesaturateLighting = fValue;
}












// match: 0x00C447D0
float Asura_Chunk_PFX_EffectTemp::GetDesaturateLighting()
{
    const float fReturn = s_fDesaturateLighting;
    s_fDesaturateLighting = -1.0f;
    return Asura_Maths::Max<float>(fReturn, 0.0f);
}

// match: 0x00C448A0
bool Asura_PFX_Effect_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    Asura_Chunk_Stream_ReadHelper<Asura_Chunk_PFX_EffectTemp::CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(uVersion, Asura_Chunk_PFX_EffectTemp::CHUNK_VERSION)) {
        return false;
    }
    xReadHelper.Read(0, m_xPhotonColour);
    xReadHelper.Read(0, m_xPhotonRadius);
    xReadHelper.Read(13, m_iPhotonPerParticleSource);
    xReadHelper.Read(19, m_fPhotonFalloffPower);
    xReadHelper.Read(19, m_fPhotonFalloffInnerRatio);
    xReadHelper.Read(19, m_fPhotonFadeoutStart);
    xReadHelper.Read(19, m_fPhotonFadeoutDist);
    xReadHelper.Read(0, m_uNumSources);
    delete[] m_pxSources;



    m_pxSources = new Asura_PFX_Effect_SourceProperties[m_uNumSources];
    Asura_PFX_Effect_SourceProperties *pxSource = m_pxSources;
    for (unsigned int uSource = 0; uSource < m_uNumSources; uSource++, pxSource++) {
        xReadHelper.Read(0, pxSource->m_uTemplate);
        xReadHelper.Read(0, pxSource->m_xOffset);
        xReadHelper.Read(0, pxSource->m_xOrient);
        xReadHelper.SkipOld(0, 16, 12);
        xReadHelper.Read(1, pxSource->m_fTimeOffset, 0.0f);
        xReadHelper.Read(2, pxSource->m_xVolume);
        xReadHelper.Read(5, pxSource->m_iOrientationID, -1);
        xReadHelper.Read(18, pxSource->m_cTargetTrailSource, static_cast<char>(-1));
        xReadHelper.Read(17, pxSource->m_bTrail, false);
        bool bFoundTemplate = false;
        if (pxSource->m_bTrail) {
            bFoundTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::DoesHashExist(pxSource->m_uTemplate);
        } else {
            bFoundTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::DoesHashExist(pxSource->m_uTemplate);
        }





















        ASURA_ASSERTF(bFoundTemplate, "Failed to find source template with hash %x", pxSource->m_uTemplate);
    }
    xReadHelper.SkipOld(0, 1, 4);
    xReadHelper.Read(1, m_fLifeTime);
    xReadHelper.SkipOld(3, 10, 16);
    int iNumberOfSounds;
    if (xReadHelper.ReadOld(10, 15, iNumberOfSounds)) {
        xReadHelper.SkipOld(10, 15, 8);
        xReadHelper.SkipOld(11, 15, 12);
        xReadHelper.SkipOld(12, 15, 8);
        for (int i = 0; i < iNumberOfSounds; i++) {
            xStream.SkipString();
        }
    }
    xReadHelper.Read(0, m_uFlags);
    m_bHasSound = 0;
    unsigned int uNumPlatformOverrides = 0;
    if (xReadHelper.Read(7, uNumPlatformOverrides)) {
        if (uNumPlatformOverrides != 0) {
            xStream.Skip(uNumPlatformOverrides * 8);
        }
    }
    xReadHelper.Read(14, m_uSoundEvent);
    if (!xReadHelper.Read(20, m_fDesaturateLighting)) {
        m_fDesaturateLighting = Asura_Chunk_PFX_EffectTemp::GetDesaturateLighting();
    }
    return true;
}































































































































































































// match: 0x00C44F30
bool Asura_PFX_Trail_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    if (uVersion < 3)
    {
        ASURA_ASSERT(0, "Naughty naughty, you've been playing with trails before they were officially released");
        return false;
    }
    Asura_Chunk_Stream_ReadHelper<Asura_Chunk_PFX_TrailTemp::CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(uVersion, Asura_Chunk_PFX_TrailTemp::CHUNK_VERSION)) {
        return false;
    }
    xReadHelper.Read(0, m_xGravityStrength);
    xReadHelper.Read(0, m_xGravityDirection);
    xReadHelper.Read(0, m_xTurbulenceStrength);
    xReadHelper.Read(0, m_fTurbulenceFrequencyHorizontal);
    if (!xReadHelper.Read(4, m_fTurbulenceFrequencyVertical)) {
        m_fTurbulenceFrequencyVertical = m_fTurbulenceFrequencyHorizontal;
    }
    xReadHelper.Read(2, m_fTurbulenceTimeScale);
    xReadHelper.Read(0, m_xInitialOffsetGraph);
    xReadHelper.Read(0, m_fInitialOffsetFrequency);
    xReadHelper.Read(3, m_xTextureInfo);
    xReadHelper.Read(5, m_fTextureScrollSpeed);
    xReadHelper.Read(0, m_xColour);
    if (!xReadHelper.Read(7, m_xAlpha)) {
        m_xAlpha.Initialise(16, 1.0f, 1.0f, 0.0f, 1.0f);
    }
    xReadHelper.Read(0, m_xWidth);
    xReadHelper.Read(8, m_xWidthAnim);
    xReadHelper.Read(8, m_fWidthAnimSpeed);
    xReadHelper.Read(8, m_fWidthAnimFrequency);
    xReadHelper.Read(0, m_fTotalLength);
    xReadHelper.Read(0, m_fSegmentLength);
    xReadHelper.Read(0, m_fElementDuration);
    if (!xReadHelper.Read(6, m_fTrailDuration)) {
        m_fTrailDuration = m_fElementDuration;
    }
    xReadHelper.Read(1, m_fReleaseRate);
    xReadHelper.Read(0, m_fNearZeroDistance);
    xReadHelper.Read(0, m_fNearFadeDistance);
    xReadHelper.Read(0, m_fFarFadeDistance);
    xReadHelper.Read(0, m_fFarZeroDistance);
    xReadHelper.Read(0, m_uFlags);
    return true;
}






















// match: 0x00C45320
void Asura_PFX_TextureFrame::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ReadFromStream_Array_Wrapper<float> xUVArrayWrapper(4, m_afTextureUVs);
    xStream >> xUVArrayWrapper;
    xStream >> m_fTime;
}



















// match: 0x00C453E0
void Asura_PFX_TextureInfo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(CHUNK_VERSION)) {
        return;
    }
    Asura_String xTextureName;
    xReadHelper.Read(0, xTextureName);
    SetTextureName(xTextureName);
    unsigned int uTranslucency;
    xReadHelper.Read(0, uTranslucency);
    m_eTranslucency = static_cast<ASURA_TRANSLUCENCY_MODE>(uTranslucency);
    m_xTextureFrames.Clear();
    unsigned int uNumFrames;
    if (xReadHelper.ReadOld(0, 1, uNumFrames)) {
        m_xTextureFrames.Reserve(uNumFrames);
        for (unsigned int u = 0; u < uNumFrames; u++) {
            Asura_PFX_TextureFrame xFrame;
            xReadHelper.ReadOld(0, 1, xFrame);
            m_xTextureFrames.PushBack(xFrame);
        }
    }
    xReadHelper.Read(1, m_xTextureFrames);
    xReadHelper.Read(0, m_fFPS);
    xReadHelper.Read(0, m_bLoopAnimation);
    xReadHelper.Read(0, m_bUseFPS);
    xReadHelper.Read(0, m_bCrossFade);
    xReadHelper.Read(2, m_bRandomStartFrame);
}









// match: 0x00C45660
void Asura_PFX_TextureInfo::ReadFromOldChunkStream(Asura_Chunk_Stream &xStream, unsigned int uParticleChunkVersion)
{
    Asura_Chunk_Stream_ReadHelper<Asura_Chunk_PFX_ParticleTemp::CHUNK_VERSION_SUPPORTED_BY_RETAIL> xReadHelper(xStream);
    if (!xReadHelper.SetAndCheckVersion(uParticleChunkVersion, Asura_Chunk_PFX_ParticleTemp::CHUNK_VERSION)) {
        return;
    }
    m_xTextureFrames.Clear();
    unsigned int uNumTextureFrames;
    if (xReadHelper.Read(3, uNumTextureFrames)) {
        m_xTextureFrames.Reserve(uNumTextureFrames);
        for (unsigned int u = 0; u < uNumTextureFrames; u++) {
            Asura_PFX_TextureFrame xFrame;
            xStream >> xFrame;
            m_xTextureFrames.PushBack(xFrame);
        }
    } else {
        m_xTextureFrames.Reserve(1);
        Asura_PFX_TextureFrame xFrame;
        if (uParticleChunkVersion >= 1) {
            xStream.Read(sizeof(xFrame.m_afTextureUVs), xFrame.m_afTextureUVs);
        } else {
            xFrame.m_afTextureUVs[0] = xFrame.m_afTextureUVs[1] = 0.0f;
            xFrame.m_afTextureUVs[2] = xFrame.m_afTextureUVs[3] = 0.125f;
        }
        xFrame.m_fTime = 0.0f;
        m_xTextureFrames.PushBack(xFrame);
    }
}









// match: 0x00C458F0
void Asura_PFX_TextureInfo::SetTextureName(const Asura_String &xTextureName)
{
    m_iTextureHandle = Asura_Texture_Management::GetTextureIndex(xTextureName.GetString());
    LoadTextureIfNecessary(xTextureName, m_iTextureHandle);


    ASURA_ASSERTF(ASURA_TEXTURE_NONE != m_iTextureHandle, "Required PFX texture (%s) not loaded", xTextureName.GetString());
    m_xTextureName = xTextureName;
}

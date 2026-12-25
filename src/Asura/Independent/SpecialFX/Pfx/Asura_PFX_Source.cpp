
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
#include "Affectors/Asura_Affector_Global_Directional.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
#include "Light/Asura_Photon.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_RenderQueue.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Trail.h"

#include <math.h>

// data: 0x01BEE70C
unsigned int g_uParticlesAllocatedInSources = 0;
// data: 0x01BEE710
unsigned int g_uParticlesUsedInSources = 0;
static const int iASURA_ALPHATEST_REF_DEFAULT = 10; // guess: name, type and value are the PDB's constant record; the header it came from is unknown



























// match: 0x011FB230
Asura_PFX_Particle_Source::Asura_PFX_Particle_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume)
    : Asura_PFX_Source(pxEffect, xPosition, xDirection, uTemplateNameHash)
    , m_xVolume(xVolume)
    , m_pxParticles(NULL)
    , m_uMaxParticles(0)
    , m_uNumParticles(0)
    , m_pxTemplate(NULL)
    , m_pxParticleTemplate(NULL)
    , m_fParticleReleaseCounter(0.0f)
    , m_fAge(0.0f)
    , m_fRangeTimer(0.0f)
    , m_pxTrailSource(NULL)
    , m_uFlags(0)
    , m_pPlatformRenderData(NULL)


{
    ASURA_ASSERT(pxEffect, "No parent effect given for source");


    const Asura_PFX_Source_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::GetTemplateByHash(uTemplateNameHash, true);
    ASURA_ASSERTF(pxTemplate, "No template for source '0x%x'", uTemplateNameHash);
    if (!pxTemplate) {
        return;
    }

    m_fRangeTimer = pxTemplate->m_fRangeDelayTime;
    g_uParticlesAllocatedInSources += pxTemplate->m_uMaxParticles;






    Asura_PFX_Particle_Template *pxParticleTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::GetTemplateByHash(pxTemplate->m_uParticleTemplateHash, true);
    ASURA_ASSERTF(pxParticleTemplate, "No particle template for source %s", pxTemplate->m_xName.GetString());

    m_bInRange = true;
    m_bHasDoneBurst = false;
    m_fReleaseRate = 1.0f;

    m_pxTemplate = pxTemplate;
    m_pxParticleTemplate = pxParticleTemplate;
}




// match: 0x011FB7A0
Asura_PFX_Particle_Source::~Asura_PFX_Particle_Source()
{
    m_pxTrailSource = NULL;
    RemoveAllParticles();

    Asura_PFX_Source_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::GetTemplateByHash(m_uTemplateNameHash, true);
    if (pxTemplate) {
        g_uParticlesAllocatedInSources -= pxTemplate->m_uMaxParticles;
    }

    delete[] m_pxParticles;
    m_uMaxParticles = 0;
}


// match: 0x011FB880
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations; 92/92 lines exact, only temp layout left)
void Asura_PFX_Particle_Source::Update(bool bVisible, const Asura_Spline<Asura_Vector_3> *pxSpline)
{
    UpdateTemplates();
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    const Asura_PFX_Particle_Template *pxParticleTemplate = GetParticleTemplate();

    if (!pxTemplate || !pxParticleTemplate || pxTemplate->m_fDuration == 0.0f) { return; }


    float fTimeSlice = Asura_Timers::GetGameTimeSlice();
    if (pxTemplate->m_bUseTimeScale)
    {
        fTimeSlice *= pxTemplate->m_fTimeScale;
    }

    m_fAge += fTimeSlice / pxTemplate->m_fDuration;

    unsigned int uInitialNumParticles = m_uNumParticles;



    if (pxTemplate->m_bUseRange)
    {
        bool bInRange = false;
        for (int iCamera = 0; iCamera < Asura_Camera::GetNumberOfCameras(); iCamera++)
        {
            Asura_CameraData xCameraData(Asura_Camera::GetCameraData(iCamera));
            if (xCameraData.m_bIsActive)
            {
                const float fDistance = (xCameraData.m_xPosition - m_xPosition).Magnitude();
                if (fDistance > pxTemplate->m_fRangeMin && pxTemplate->m_fRangeMax > fDistance)
                {
                    bInRange = true;
                    break;
                }
            }
        }
        if (bInRange)
        {
            m_fRangeTimer += Asura_Timers::GetGameTimeSlice();
        }
        else
        {
            m_fRangeTimer -= Asura_Timers::GetGameTimeSlice();
        }
        if (m_bInRange)
        {
            if (0.0f >= m_fRangeTimer)
            {
                m_bInRange = false;
            }
        }
        else
        {
            if (m_fRangeTimer > pxTemplate->m_fRangeDelayTime)
            {
                m_bInRange = true;
            }
        }
        m_fRangeTimer = Asura_Maths::ClampToRange(m_fRangeTimer, 0.0f, pxTemplate->m_fRangeDelayTime);
    }









    if (m_uNumParticles != 0)
    {
        if (pxParticleTemplate->m_bRandomLifetime)
        {
            for (unsigned int uParticle = 0; uParticle < m_uNumParticles; )
            {

                float fLifeTime = pxParticleTemplate->GetLifetimeFromSeed(m_pxParticles[uParticle].m_fSeed);
                m_pxParticles[uParticle].m_fAge += (fLifeTime > 0.0f) ? (fTimeSlice / fLifeTime) : 0.0f;

                if (m_pxParticles[uParticle].m_fAge > 1.0f)
                {
                    if (pxParticleTemplate->m_bLooped)
                    {
                        m_pxParticles[uParticle].m_fAge = 0.0f;
                        uParticle++;
                    }
                    else
                    {
                        RemoveParticle(uParticle);
                    }
                }
                else
                {
                    uParticle++;
                }
            }
        }
        else
        {
            float fLifeTime = pxParticleTemplate->m_fMinLifetime;
            const float fAgeIncrement = (fLifeTime > 0.0f) ? (fTimeSlice / fLifeTime) : 0.0f;
            for (unsigned int uParticle = 0; uParticle < m_uNumParticles; )
            {

                m_pxParticles[uParticle].m_fAge += fAgeIncrement;

                if (m_pxParticles[uParticle].m_fAge > 1.0f)
                {
                    if (pxParticleTemplate->m_bLooped && m_pxEffect->GetState() != ASURA_PFX_EFFECT_STOPPING)
                    {
                        m_pxParticles[uParticle].m_fAge = 0.0f;
                        uParticle++;
                    }
                    else
                    {
                        RemoveParticle(uParticle);
                    }
                }
                else
                {
                    uParticle++;
                }
            }
        }
    }




    unsigned int uNumParticlesToUpdate = m_uNumParticles;
    if (1.0f > m_fAge && pxParticleTemplate != NULL && m_bInRange)
    {



        if (bVisible || pxParticleTemplate->m_uSoundEvent != 0)
        {
            if (pxTemplate->m_bBurst)
            {

                if (!m_bHasDoneBurst)
                {
                    m_bHasDoneBurst = true;
                    for (unsigned int uParticle = m_uNumParticles; uParticle < pxTemplate->m_uMaxParticles; uParticle++)
                    {
                        CreateParticle(fTimeSlice, true);
                    }
                }
            }
            else
            {
                const float fReleaseRateScale = pxTemplate->m_bScaleReleaseRateWithSurfaceArea
                    ? m_xVolume.GetVolumeApproxSurfaceArea()
                    : (pxTemplate->m_bScaleReleaseRateWithVolume ? m_xVolume.GetVolumeSize() : 1.0f);
                const float fReleaseRate = (pxTemplate->m_xReleaseRate.GetValueAtTime_Discrete(m_fAge) * fReleaseRateScale) * m_pxEffect->GetReleaseRateScale();
                if (fReleaseRate > 0.0f)
                {
                    m_fParticleReleaseCounter += fReleaseRate * fTimeSlice * m_fReleaseRate;

                    while (m_fParticleReleaseCounter >= 1.0f)
                    {
                        m_fParticleReleaseCounter -= 1.0f;
                        const float fTimeBetweenParticles = 1.0f / fReleaseRate;

                        const float fTimer = m_fParticleReleaseCounter * fTimeBetweenParticles;
                        CreateParticle(fTimer, true);
                    }
                }
            }
        }
    }



    if (bVisible && m_uNumParticles != 0)
    {
        const Asura_Vector_3 &xAffectorVelocity = Asura_PFX_System::GetAffectorVelocity();






























































































        m_pxEffect->UpdateParticles(m_pxParticles, uNumParticlesToUpdate, pxTemplate, pxParticleTemplate, xAffectorVelocity, pxSpline);
        if (m_pxTrailSource != NULL)
        {
            for (unsigned int uParticle = 0; uParticle < m_uNumParticles; uParticle++)
            {
                Asura_PFX_Particle &xParticle = m_pxParticles[uParticle];
                m_pxTrailSource->UpdateTrail(uParticle, Asura_AVector3(xParticle.m_xPosition));
            }
        }
        Platform_PrepareRenderData();
    }





    if (m_pxParticles != NULL && m_uNumParticles == 0 && uInitialNumParticles == 0)
    {


        delete[] m_pxParticles;
        m_pxParticles = NULL;
    }
}
// match: 0x011FCA50
void Asura_PFX_Particle_Source::Render()
{
    UpdateTemplates();
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    const Asura_PFX_Particle_Template *pxParticleTemplate = GetParticleTemplate();

    if (!pxTemplate || !pxParticleTemplate) { return; }
    if (m_uNumParticles == 0) { return; }

    const Asura_RGBA &xColour = m_pxEffect->GetLightingColour();
    m_pxEffect->RenderParticles(m_pxParticles, m_uNumParticles, pxParticleTemplate, xColour, m_pPlatformRenderData);
}
// match: 0x011FCB20
void Asura_PFX_Particle_Source::Stop(bool bImmediate)
{
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    if (pxTemplate && pxTemplate->m_bStopInstantly) {
        bImmediate = true;
    }

    if (bImmediate) {
        RemoveAllParticles();
    }
}




// match: 0x011FCBB0
void Asura_PFX_Particle_Source::Restart()
{
    m_fAge = 0.0f;
    m_bHasDoneBurst = false;
    m_pPlatformRenderData = NULL;
}




// match: 0x011FCC30
// stop: VC9 -ZI temp layout only (no intra-function gap): 1 parse temp ($T67508 mod 948) wraps below 19 lowering temps (mod 25..49), shifting frame 0x3d8->0x3e8 and tv spills; 878 one-phase and 481,653 two-phase offsets fit (verified 20/20 $T + frame 0x3e8 + tv spills exact with +100 symbols before function); reloc CRC exact; 74/74 lines exact
void Asura_PFX_Particle_Source::CreateParticle(float fReleaseTimer, bool bPlaySounds)
{
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    const Asura_PFX_Particle_Template *pxParticleTemplate = GetParticleTemplate();


    if (m_pxEffect->GetState() != ASURA_PFX_EFFECT_RUNNING) return;

    if (!pxParticleTemplate) return;

    const float fProbability = pxTemplate->m_xReleaseRand.GetValueAtTime_Discrete(m_fAge);
    if (GetRNG()->GetFloat() > fProbability) return;





    const float fReleaseRateScale = pxTemplate->m_bScaleReleaseRateWithSurfaceArea
        ? m_xVolume.GetVolumeApproxSurfaceArea()
        : (pxTemplate->m_bScaleReleaseRateWithVolume ? m_xVolume.GetVolumeSize() : 1.0f);
    const unsigned int uMaxParticles = Asura_Maths::FloatToInt_Near(static_cast<float>(pxTemplate->m_uMaxParticles) * fReleaseRateScale);
    if (m_uNumParticles >= uMaxParticles) return;


    float fTimeSlice = Asura_Timers::GetGameTimeSlice();
    if (pxTemplate->m_bUseTimeScale)
    {
        fTimeSlice *= pxTemplate->m_fTimeScale;
    }
    Asura_Vector_3 xEffectVelocity = (0.0f >= fTimeSlice) ? Asura_Vector_3(0.0f, 0.0f, 0.0f) : (m_pxEffect->GetDelta() / fTimeSlice);


    Asura_Vector_3 xSpawnPosition(m_xPosition);
    if (pxTemplate->m_iSpawnSourceIndex != -1)
    {

        const Asura_PFX_Source *pxSource = m_pxEffect->GetSource(pxTemplate->m_iSpawnSourceIndex);
        if (pxSource != NULL)
        {
            if (!pxSource->GetRandomSpawnPosition(xSpawnPosition, fReleaseTimer))
            {
                return;
            }
        }
    }
    const float fSourceAge = Asura_Maths::ClampToRange(m_fAge - fReleaseTimer / pxTemplate->m_fDuration, 0.0f, 1.0f);


    if (m_pxParticles == NULL)
    {

        m_pxParticles = new Asura_PFX_Particle[uMaxParticles];
        m_uMaxParticles = uMaxParticles;
    }
    if (m_uNumParticles >= m_uMaxParticles) return;



    Asura_PFX_Particle *pxParticle = &m_pxParticles[m_uNumParticles];
    m_uNumParticles++;

    g_uParticlesUsedInSources++;

    pxParticle->m_xPosition = xSpawnPosition;

    if (!pxTemplate->m_bMovePclesWithSource)
    {
        pxParticle->m_xPosition -= xEffectVelocity * fReleaseTimer;
    }



    if (m_xVolume.m_bUseOrientation)
    {
        pxParticle->m_xPosition += m_xVolume.GeneratePointInVolume(GetRNG()) * m_xDirection;
    }
    else
    {
        pxParticle->m_xPosition += m_xVolume.GeneratePointInVolume(GetRNG());
    }
    if (pxParticleTemplate->m_uSoundEvent != 0 && bPlaySounds)
    {



        bool bSuccess = Asura_PFX_System::QueueOneShotSoundEvent(pxParticleTemplate->m_uSoundEvent, pxParticle->m_xPosition);




        ASURA_ASSERT(bSuccess, "Failed to add one shot particle sound event for source; too many in a single frame.");
    }

    const float fSpeed = pxTemplate->m_xSpeed.GetValueAtTime_Discrete(fSourceAge);
    Asura_Vector_3 xTemplateAngle = pxTemplate->m_xAngle.GetValueAtTime_Discrete(fSourceAge);
    const float fSpeedSpread = pxTemplate->m_xSpeedSpread.GetValueAtTime_Discrete(fSourceAge);
    Asura_Vector_3 xAngleSpread = pxTemplate->m_xAngleSpread.GetValueAtTime_Discrete(fSourceAge);


    Asura_Vector_3 xVelocity(0.0f, 0.0f, (1.0f - (GetRNG()->GetFloat() * fSpeedSpread)) * fSpeed);

    const float fAirResistance = pxTemplate->m_fAirResistance;
    if (fAirResistance > 0.0f)
    {
        if (pxTemplate->m_bFixedAirResistance)
        {
            const float fScaleFactor = Asura_PFX_Effect::CalculateAirResistanceScale(fAirResistance, fReleaseTimer);
            xVelocity *= fScaleFactor;
        }
        else if (pxTemplate->m_bARPTS)
        {
            const float fSize = pxParticleTemplate->m_xSize.GetValueAtTime_Discrete(0.0f);
            const float fScaleFactor = Asura_PFX_Effect::CalculateAirResistanceScale(fSize * fAirResistance, fReleaseTimer);
            xVelocity *= fScaleFactor;
        }
    }


    if (pxTemplate->m_bUseSpeedScale)
    {
        xVelocity *= m_pxEffect->GetSpeedScale();
    }
    Asura_Euler_3 xEuler(
        xTemplateAngle.x * Pi + GetRNG()->GetFloat(-1.0f * Pi, Pi) * xAngleSpread.x,
        xTemplateAngle.y * Pi + GetRNG()->GetFloat(-1.0f * Pi, Pi) * xAngleSpread.y,
        0.0f);
    Asura_Quat xPitchYawQuat(xEuler);

    Asura_Euler_3 xRollEuler(0.0f, 0.0f, xTemplateAngle.z * Pi + GetRNG()->GetFloat(-1.0f * Pi, Pi) * xAngleSpread.z);
    Asura_Quat xRollQuat(xRollEuler);
    Asura_Quat xQuat = xRollQuat * xPitchYawQuat;
    xVelocity = xQuat.RotateVector(xVelocity);
    pxParticle->m_xVelocity = xVelocity * m_xDirection;
    if (pxTemplate->m_bInheritVelocity)
    {
        pxParticle->m_xVelocity += xEffectVelocity * pxTemplate->m_fVelocityInheritance;
    }


    pxParticle->m_fSeed = GetRNG()->GetFloat();


    const float fLifetime = pxParticleTemplate->GetLifetimeFromSeed(pxParticle->m_fSeed);


    pxParticle->m_fAge = (fLifetime > 0.0f) ? Asura_Maths::Min(1.0f, fReleaseTimer / fLifetime) : 0.0f;

    if (m_pxTrailSource != NULL)
    {
        m_pxTrailSource->AddTrail(Asura_AVector3(pxParticle->m_xPosition));
    }



    if (!pxParticleTemplate->m_bLooped)
    {
        pxParticle->m_xPosition += pxParticle->m_xVelocity * fReleaseTimer;
    }
    if (pxTemplate->m_bDirectionalGravity)
    {
        const float fGravityStrength = pxTemplate->m_xGravityStrength.GetValueAtTime_Discrete(fSourceAge);
        pxParticle->m_xPosition += pxTemplate->m_xGravityVector * (fGravityStrength * 0.5f * fReleaseTimer * fReleaseTimer);
    }
}
// match: 0x011FDC80
void Asura_PFX_Particle_Source::RemoveParticle(unsigned int uParticle)
{
    if (m_pxTrailSource != NULL) {
        m_pxTrailSource->RemoveTrail(uParticle);
    }

    m_uNumParticles--;
    g_uParticlesUsedInSources--;

    Asura_Mem::Move(&m_pxParticles[uParticle], &m_pxParticles[uParticle + 1], (m_uNumParticles - uParticle) * sizeof(Asura_PFX_Particle));
}








// match: 0x011FDD50
void Asura_PFX_Particle_Source::RemoveAllParticles()
{
    g_uParticlesUsedInSources -= m_uNumParticles;
    m_uNumParticles = 0;
    if (m_pxTrailSource != NULL) {
        m_pxTrailSource->RemoveAllTrails();
    }
}



// match: 0x011FDDE0
void Asura_PFX_Particle_Source::ExpandBoundingBox(Asura_Bounding_Box &xOutputBB, const float fEffectLifeTime) const
{
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    const Asura_PFX_Particle_Template *pxParticleTemplate = GetParticleTemplate();

    if (!pxTemplate || !pxParticleTemplate) { return; }

    if (0.0f >= pxTemplate->m_fDuration) { return; }

    const float fLifetimeProportion = Asura_Maths::Min(1.0f, fEffectLifeTime / pxTemplate->m_fDuration);



    Asura_Bounding_Box xSourceBB;
    Asura_Bounding_Box xTravelBB;
    switch (m_xVolume.m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        xSourceBB.Zero();
        break;
    case ASURA_PFX_VOLUME_CUBOID:
        xSourceBB = m_xVolume.m_xCuboidDesc.m_xBB;
        break;
    case ASURA_PFX_VOLUME_SPHERE:
        xSourceBB.MinX = -m_xVolume.m_xSphereDesc.m_fRadius;
        xSourceBB.MinY = -m_xVolume.m_xSphereDesc.m_fRadius;
        xSourceBB.MinZ = -m_xVolume.m_xSphereDesc.m_fRadius;
        xSourceBB.MaxX = m_xVolume.m_xSphereDesc.m_fRadius;
        xSourceBB.MaxY = m_xVolume.m_xSphereDesc.m_fRadius;
        xSourceBB.MaxZ = m_xVolume.m_xSphereDesc.m_fRadius;
        break;
    case ASURA_PFX_VOLUME_SPHEROID:
        xSourceBB.MinX = -m_xVolume.m_xSpheroidDesc.m_fExtentX;
        xSourceBB.MinY = -m_xVolume.m_xSpheroidDesc.m_fExtentY;
        xSourceBB.MinZ = -m_xVolume.m_xSpheroidDesc.m_fExtentZ;
        xSourceBB.MaxX = m_xVolume.m_xSpheroidDesc.m_fExtentX;
        xSourceBB.MaxY = m_xVolume.m_xSpheroidDesc.m_fExtentY;
        xSourceBB.MaxZ = m_xVolume.m_xSpheroidDesc.m_fExtentZ;
        break;
    case ASURA_PFX_VOLUME_TORUS:
        xSourceBB.MinX = -(m_xVolume.m_xTorusDesc.m_fRingRadius + m_xVolume.m_xTorusDesc.m_fTubeRadius);
        xSourceBB.MinY = -(m_xVolume.m_xTorusDesc.m_fRingRadius + m_xVolume.m_xTorusDesc.m_fTubeRadius);
        xSourceBB.MinZ = -m_xVolume.m_xTorusDesc.m_fTubeRadius;
        xSourceBB.MaxX = m_xVolume.m_xTorusDesc.m_fRingRadius + m_xVolume.m_xTorusDesc.m_fTubeRadius;
        xSourceBB.MaxY = m_xVolume.m_xTorusDesc.m_fRingRadius + m_xVolume.m_xTorusDesc.m_fTubeRadius;
        xSourceBB.MaxZ = m_xVolume.m_xTorusDesc.m_fTubeRadius;
        break;
    case ASURA_PFX_VOLUME_TORUSOID:
        xSourceBB.MinX = -(m_xVolume.m_xTorusoidDesc.m_fRingWidth + m_xVolume.m_xTorusoidDesc.m_fTubeRadius);
        xSourceBB.MinY = -(m_xVolume.m_xTorusoidDesc.m_fRingHeight + m_xVolume.m_xTorusoidDesc.m_fTubeRadius);
        xSourceBB.MinZ = -m_xVolume.m_xTorusoidDesc.m_fTubeRadius;
        xSourceBB.MaxX = m_xVolume.m_xTorusoidDesc.m_fRingWidth + m_xVolume.m_xTorusoidDesc.m_fTubeRadius;
        xSourceBB.MaxY = m_xVolume.m_xTorusoidDesc.m_fRingHeight + m_xVolume.m_xTorusoidDesc.m_fTubeRadius;
        xSourceBB.MaxZ = m_xVolume.m_xTorusoidDesc.m_fTubeRadius;
        break;
    default:





        ASURA_ASSERT(0, "Unknown volume type");
        xSourceBB.Zero();
        break;
    }

    if (m_xVolume.m_bUseOrientation) {
        if (m_xVolume.m_eType == ASURA_PFX_VOLUME_SPHEROID || m_xVolume.m_eType == ASURA_PFX_VOLUME_CUBOID) {
            xSourceBB.FromOBB(xSourceBB, m_xDirection, false);
        }
    }

    xSourceBB.Displace(m_xPosition);

    float fMaxSpeed = 0.0f;
    float fMaxSpreadX = 0.0f;
    float fMaxSpreadY = 0.0f;
    float fMaxAngleX = 0.0f;
    float fMaxAngleY = 0.0f;

    if (pxTemplate->m_bBurst) {
        fMaxSpeed = pxTemplate->m_xSpeed.GetDiscreteSample(0);
        const Asura_Vector_3 &xSpread = pxTemplate->m_xAngleSpread.GetDiscreteSample(0);
        const Asura_Vector_3 &xAngle = pxTemplate->m_xAngleSpread.GetDiscreteSample(0);
        fMaxSpreadX = xSpread.x;
        fMaxSpreadY = xSpread.y;
        fMaxAngleX = Asura_Maths::Abs(xAngle.x);
        fMaxAngleY = Asura_Maths::Abs(xAngle.y);
    } else {
        fMaxSpeed = pxTemplate->m_xSpeed.GetMaxDiscreteValue(fLifetimeProportion);
        GetGraphMax(pxTemplate->m_xAngleSpread, fMaxSpreadX, fMaxSpreadY, fLifetimeProportion);
        GetGraphMax(pxTemplate->m_xAngle, fMaxAngleX, fMaxAngleY, fLifetimeProportion);
    }

    fMaxSpreadX = Asura_Maths::Min(1.0f, fMaxAngleX + fMaxSpreadX);
    fMaxSpreadY = Asura_Maths::Min(1.0f, fMaxAngleY + fMaxSpreadY);

    const float fActualParticleLifetime = pxParticleTemplate->GetMaxLifetime();
    const float fEffectiveSizeLifetime = GetEffectiveGraphProportion(pxParticleTemplate->m_xSize);
    const float fEffectiveAlphaLifetime = GetEffectiveGraphProportion(pxParticleTemplate->m_xColour, static_cast<float>(iASURA_ALPHATEST_REF_DEFAULT) * (1.0f / 255.0f));
    const float fMinEffectiveLifetime = Asura_Maths::Min(fEffectiveSizeLifetime, fEffectiveAlphaLifetime);
    const float fMaxParticleLifetime = fActualParticleLifetime * fMinEffectiveLifetime;

    float fTrailLifetime = 0.0f;
    if (m_pxTrailSource != NULL) {
        const Asura_PFX_Trail_Template *pxTrailTemplate = m_pxTrailSource->GetTrailTemplate();
        if (pxTrailTemplate != NULL) {
            if (pxTrailTemplate->m_bUseLength) {
                fTrailLifetime = fActualParticleLifetime;
            } else {
                fTrailLifetime = Asura_Maths::Min(fActualParticleLifetime, pxTrailTemplate->m_fTrailDuration);
            }
        }
    }

    const float fMaxLifetime = Asura_Maths::Max(fTrailLifetime, fMaxParticleLifetime);

    float fDistance = fMaxSpeed * fMaxLifetime;
    if (pxTemplate->m_fAirResistance > 0.0f) {
        if (pxTemplate->m_bFixedAirResistance) {
            const float fIdealScaleFactor = Asura_Maths::Max(0.0f, 1.0f - pxTemplate->m_fAirResistance * fASURA_PFX_PHYSICS_TIMESLICE);
            fDistance = (Asura_Maths::Power(fIdealScaleFactor, fASURA_PFX_PHYSICS_FRAMERATE * fMaxLifetime) - 1.0f) * fMaxSpeed;
            fDistance /= logf(fIdealScaleFactor) * fASURA_PFX_PHYSICS_FRAMERATE;
        } else if (pxTemplate->m_bARPTS) {
            const float fMinSize = pxParticleTemplate->m_xSize.GetMinDiscreteValue(1.0f);
            if (fMinSize > 0.0f) {
                const float fIdealScaleFactor = Asura_Maths::Max(0.0f, 1.0f - fMinSize * pxTemplate->m_fAirResistance * fASURA_PFX_PHYSICS_TIMESLICE);
                fDistance = (Asura_Maths::Power(fIdealScaleFactor, fASURA_PFX_PHYSICS_FRAMERATE * fMaxLifetime) - 1.0f) * fMaxSpeed;
                fDistance /= logf(fIdealScaleFactor) * fASURA_PFX_PHYSICS_FRAMERATE;
            }
        }
    }

    xTravelBB.MaxZ = fDistance;

    const float fMaxSpread = Asura_Maths::Max(fMaxSpreadX, fMaxSpreadY);
    if (fMaxSpread > 0.5f) {
        xTravelBB.MinZ = Asura_Maths::Cosine(Pi * fMaxSpread) * fDistance;
        fMaxSpreadX = Asura_Maths::Min(fMaxSpreadX, 0.5f);
        fMaxSpreadY = Asura_Maths::Min(fMaxSpreadY, 0.5f);
    } else {
        xTravelBB.MinZ = 0.0f;
    }

    const float fSideDistanceX = Asura_Maths::Sine(Pi * fMaxSpreadY) * fDistance;
    xTravelBB.MinX = -fSideDistanceX;
    xTravelBB.MaxX = fSideDistanceX;

    const float fSideDistanceY = Asura_Maths::Sine(Pi * fMaxSpreadX) * fDistance;
    xTravelBB.MinY = -fSideDistanceY;
    xTravelBB.MaxY = fSideDistanceY;

    xTravelBB.FromOBB(xTravelBB, m_xDirection, false);

    if (!pxTemplate->m_bUseSourceBBForVisibility && !pxParticleTemplate->m_bLooped) {
        xSourceBB.MaxX += xTravelBB.MaxX;
        xSourceBB.MinX += xTravelBB.MinX;
        xSourceBB.MaxY += xTravelBB.MaxY;
        xSourceBB.MinY += xTravelBB.MinY;
        xSourceBB.MaxZ += xTravelBB.MaxZ;
        xSourceBB.MinZ += xTravelBB.MinZ;

        if (pxTemplate->m_bDirectionalGravity || pxTemplate->m_bPointGravity) {
            const float fMinGravity = pxTemplate->m_xGravityStrength.GetMinDiscreteValue(fLifetimeProportion);
            const float fMaxGravity = pxTemplate->m_xGravityStrength.GetMaxDiscreteValue(fLifetimeProportion);

            const float fLifetimeSq = fMaxLifetime * fMaxLifetime;
            float fNegativeTravel = 0.5f * fLifetimeSq * fMinGravity;
            float fPositiveTravel = 0.5f * fLifetimeSq * fMaxGravity;

            if (pxTemplate->m_fAirResistance > 0.0f) {
                float fAirResistanceScale = 0.0f;
                if (pxTemplate->m_bFixedAirResistance) {
                    fAirResistanceScale = 1.0f;
                } else if (pxTemplate->m_bARPTS) {
                    fAirResistanceScale = pxParticleTemplate->m_xSize.GetMinDiscreteValue(1.0f);
                }

                if (fAirResistanceScale > 0.0f) {
                    const float fIdealScaleFactor = Asura_Maths::Max(0.0f, 1.0f - fAirResistanceScale * pxTemplate->m_fAirResistance * fASURA_PFX_PHYSICS_TIMESLICE);
                    const float fTimeToReachTerminal = fIdealScaleFactor * fASURA_PFX_PHYSICS_TIMESLICE / (1.0f - fIdealScaleFactor);
                    if (fMaxLifetime > fTimeToReachTerminal) {
                        if (0.0f > fMinGravity) {
                            fNegativeTravel = CalculateTravel(fMinGravity, fTimeToReachTerminal, fMaxLifetime);
                        }
                        if (fMaxGravity > 0.0f) {
                            fPositiveTravel = CalculateTravel(fMaxGravity, fTimeToReachTerminal, fMaxLifetime);
                        }
                    }
                }
            }

            if (pxTemplate->m_bDirectionalGravity) {
                if (0.0f > fNegativeTravel) {
                    Asura_Vector_3 xTravel = pxTemplate->m_xGravityVector * fNegativeTravel;
                    ApplyGravity(xSourceBB, xTravel);
                }
                if (fPositiveTravel > 0.0f) {
                    Asura_Vector_3 xTravel = pxTemplate->m_xGravityVector * fPositiveTravel;
                    ApplyGravity(xSourceBB, xTravel);
                }
            } else {
                const float fTravel = Asura_Maths::Max(fPositiveTravel, -fNegativeTravel);
                xSourceBB.Grow(fTravel);
            }
        }
    }

    if (pxTemplate->m_bUseTurbulence) {
        const float fMaxTurbulence = pxTemplate->m_xTurbulenceStrength.GetMaxDiscreteValue(fLifetimeProportion);
        const float fTravel = fMaxTurbulence * 0.05f * fMaxLifetime * fMaxLifetime;
        xSourceBB.Grow(fTravel);
    }

    Asura_Bounding_Box xAffectorBB;
    xAffectorBB.Zero();
    if (pxTemplate->m_bUseGlobalDirectionalAffectors) {
        xAffectorBB = Asura_Affector_Global_Directional::GetGlobalDirectionalAffectorBoundingBoxConstraints();
        xAffectorBB.Scale(fMaxLifetime);
    }
    xSourceBB.MinX += xAffectorBB.MinX;
    xSourceBB.MinY += xAffectorBB.MinY;
    xSourceBB.MinZ += xAffectorBB.MinZ;
    xSourceBB.MaxX += xAffectorBB.MaxX;
    xSourceBB.MaxY += xAffectorBB.MaxY;
    xSourceBB.MaxZ += xAffectorBB.MaxZ;

    const float fMaxSize = pxParticleTemplate->m_xSize.GetMaxDiscreteValue(1.0f);
    xSourceBB.MinX -= fMaxSize;
    xSourceBB.MaxX += fMaxSize;
    xSourceBB.MinY -= fMaxSize;
    xSourceBB.MaxY += fMaxSize;
    xSourceBB.MinZ -= fMaxSize;
    xSourceBB.MaxZ += fMaxSize;

    xOutputBB.Set(xSourceBB);
}




























































// match: 0x011FF6A0
void Asura_PFX_Particle_Source::ApplyGravity(Asura_Bounding_Box &xBB, const Asura_Vector_3 &xTravel) const
{
    if (xTravel.x > 0.0f) xBB.MaxX += xTravel.x;
    else xBB.MinX += xTravel.x;
    if (xTravel.y > 0.0f) xBB.MaxY += xTravel.y;
    else xBB.MinY += xTravel.y;
    if (xTravel.z > 0.0f) xBB.MaxZ += xTravel.z;
    else xBB.MinZ += xTravel.z;
}
// match: 0x011FF7D0
float Asura_PFX_Particle_Source::CalculateTravel(const float fGravity, const float fTimeToReachTerminal, const float fLifetime) const
{
    ASURA_ASSERT(fTimeToReachTerminal < fLifetime, "Should not accelerate for longer than lifetime");
    const float fTerminalVelocity = fTimeToReachTerminal * fGravity;
    const float fTimeTerminal = fLifetime - fTimeToReachTerminal;
    float fTravel = 0.5f * fTimeToReachTerminal * fTimeToReachTerminal * fGravity;
    fTravel += fTimeTerminal * fTerminalVelocity;
    return fTravel;
}


// match: 0x011FF8E0
void Asura_PFX_Particle_Source::GetGraphMax(const Asura_Graph<Asura_Vector_3> &xGraph, float &fMaxX, float &fMaxY, const float fLifetimeProportion) const
{
    const unsigned int uNumSamples = Asura_Maths::FloatToInt_Chop(static_cast<float>(xGraph.GetNumDiscreteSamples() - 1) * fLifetimeProportion);
    for (unsigned int u = 0; u < uNumSamples; u++) {
        fMaxX = Asura_Maths::Max(Asura_Maths::Abs(xGraph.GetDiscreteSample(u).x), fMaxX);
        fMaxY = Asura_Maths::Max(Asura_Maths::Abs(xGraph.GetDiscreteSample(u).y), fMaxY);
    }

    if (1.0f > fLifetimeProportion) {
        Asura_Vector_3 xEndPoint = xGraph.GetValueAtTime_Discrete(fLifetimeProportion);
        fMaxX = Asura_Maths::Max(Asura_Maths::Abs(xEndPoint.x), fMaxX);
        fMaxY = Asura_Maths::Max(Asura_Maths::Abs(xEndPoint.y), fMaxY);
    }
}

// match: 0x011FFB10
float Asura_PFX_Particle_Source::GetEffectiveGraphProportion(const Asura_Graph<float> &xGraph) const
{
    const unsigned int uLastSample = xGraph.GetNumDiscreteSamples() - 1;
    if (xGraph.GetDiscreteSample(uLastSample) > 0.0f) {
        return 1.0f;
    }

    int iSample = uLastSample - 1;
    while (iSample >= 0) {
        const float fValue = xGraph.GetDiscreteSample(iSample);
        if (fValue > 0.0f) {
            break;
        }
        iSample--;
    }

    const unsigned int uStartOfZeroes = iSample + 1;
    const float fProportion = static_cast<float>(uStartOfZeroes) / static_cast<float>(uLastSample);
    return fProportion;
}

// match: 0x011FFC30
float Asura_PFX_Particle_Source::GetEffectiveGraphProportion(const Asura_Graph<Asura_RGBA> &xGraph, const float fReferenceValue) const
{
    const unsigned int uLastSample = xGraph.GetNumDiscreteSamples() - 1;
    if (xGraph.GetDiscreteSample(uLastSample).m_fA > 0.0f) {
        return 1.0f;
    }

    int iSample = uLastSample - 1;
    while (iSample >= 0) {
        const Asura_RGBA &xValue = xGraph.GetDiscreteSample(iSample);
        if (xValue.m_fA > fReferenceValue) {
            break;
        }
        iSample--;
    }

    const unsigned int uStartOfZeroes = iSample + 1;
    const float fProportion = static_cast<float>(uStartOfZeroes) / static_cast<float>(uLastSample);
    return fProportion;
}

// match: 0x011FFDA0
void Asura_PFX_Particle_Source::Pregenerate(const float fEffectLifetime)
{
    UpdateTemplates();
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    const Asura_PFX_Particle_Template *pxParticleTemplate = GetParticleTemplate();

    if (!pxTemplate || !pxParticleTemplate) { return; }
    if (!m_bInRange) { return; }

    const float fSourceLifeTime = pxTemplate->m_fDuration;
    const float fParticleLifeTime = pxParticleTemplate->GetMaxLifetime();

    if (fEffectLifetime > fSourceLifeTime)
    {

        float fTime = 0.0f;
        while (fParticleLifeTime > fTime)
        {
            Generate(fTime, fSourceLifeTime);
            fTime += fEffectLifetime;
        }
    }
    else
    {

        Generate(0.0f, fParticleLifeTime);
    }

}
// match: 0x011FFEE0
void Asura_PFX_Particle_Source::Generate(float fStart, float fDuration)
{

    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    const Asura_PFX_Particle_Template *pxParticleTemplate = GetParticleTemplate();

    const float fReleaseRate = pxTemplate->m_xReleaseRate.GetValueAtTime_Discrete(m_fAge) * m_pxEffect->GetReleaseRateScale();
    if (0.0f >= fReleaseRate) { return; }
    const float fTimeBetweenParticles = 1.0f / fReleaseRate;


    fDuration = Asura_Maths::Min(pxParticleTemplate->GetMaxLifetime(), fDuration);

    m_fParticleReleaseCounter = fReleaseRate * fDuration;


    while (m_fParticleReleaseCounter >= 1.0f)
    {
        m_fParticleReleaseCounter -= 1.0f;

        const float fTimer = m_fParticleReleaseCounter * fTimeBetweenParticles;
        CreateParticle(fTimer + fStart, false);
    }
}
// match: 0x01200060
bool Asura_PFX_Particle_Source::GetRandomSpawnPosition(Asura_Vector_3 &xPosition, float fTime) const
{
    if (m_uNumParticles != 0) {
        const Asura_PFX_Particle &xParticle = m_pxParticles[GetRNG()->GetInt(0, m_uNumParticles - 1)];
        xPosition = xParticle.m_xPosition - xParticle.m_xVelocity * fTime;
        return true;
    } else {
        return false;
    }
}




















// match: 0x01200130
void Asura_PFX_Particle_Source::SetPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 *pxOri, const bool bForceMoveParticles)
{
    UpdateTemplates();
    bool bMoveParticles = false;
    bool bRotateParticles = false;
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    if (pxTemplate != NULL)
    {
        bMoveParticles = pxTemplate->m_bMovePclesWithSource;
        bRotateParticles = pxTemplate->m_bRotatePclesWithSource;
    }
    bMoveParticles |= bForceMoveParticles;

    Asura_Matrix_3x3 xOldDirection(GetOrientation());
    Asura_Vector_3 xOldPosition(GetPosition());

    if (bMoveParticles)
    {
        if (pxOri != NULL && bRotateParticles)
        {
            for (unsigned int i = 0; i < m_uNumParticles; i++)
            {
                m_pxParticles[i].m_xPosition -= m_xPosition;
                m_pxParticles[i].m_xPosition = m_xDirection.ApplyTranspose(m_pxParticles[i].m_xPosition);
                m_pxParticles[i].m_xPosition = m_pxParticles[i].m_xPosition * (*pxOri);
                m_pxParticles[i].m_xPosition += xPos;

                m_pxParticles[i].m_xVelocity = xOldDirection.ApplyTranspose(m_pxParticles[i].m_xVelocity);
                m_pxParticles[i].m_xVelocity = m_pxParticles[i].m_xVelocity * (*pxOri);
            }
        }
        else
        {
            Asura_Vector_3 xDisplacement = xPos - m_xPosition;



            for (unsigned int i = 0; i < m_uNumParticles; i++)
            {
                m_pxParticles[i].m_xPosition += xDisplacement;
            }
        }
    }
    m_xPosition = xPos;
    if (pxOri != NULL)
    {
        m_xDirection = *pxOri;
    }
}
// match: 0x01200540
const Asura_PFX_Source_Template *Asura_PFX_Particle_Source::GetSourceTemplate() const
{
    return m_pxTemplate;
}




// match: 0x01200580
const Asura_PFX_Particle_Template *Asura_PFX_Particle_Source::GetParticleTemplate() const
{
    return m_pxParticleTemplate;
}





// match: 0x012005C0
void Asura_PFX_Particle_Source::UpdateTemplates()
{
    m_pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::GetTemplateByHash(m_uTemplateNameHash, true);
    m_pxParticleTemplate = (m_pxTemplate != NULL) ? Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template, 10>::GetTemplateByHash(m_pxTemplate->m_uParticleTemplateHash, true) : NULL;
}


// match: 0x01200670
void Asura_PFX_Particle_Source::SetAge(const float fAgeInSeconds)
{
    const Asura_PFX_Source_Template *pxTemplate = GetSourceTemplate();
    if (!pxTemplate) { return; }

    ASURA_ASSERT(pxTemplate->m_fDuration > 0.0f, "We need a duration in order to set the age of a source.");
    if (pxTemplate->m_fDuration > 0.0f) {
        m_fAge = fAgeInSeconds / pxTemplate->m_fDuration;
    } else {
        m_fAge = 1.0f;
    }
}



// match: 0x01200790
void Asura_PFX_Particle_Source::UpdatePhotons(Asura_Collection_Vector<Asura_Photon *> &xPhotons, unsigned int &uPhotonIndex) const
{
    const Asura_PFX_Effect_Template *pxEffectTemplate = m_pxEffect->GetTemplate();
    for (unsigned int uParticle = 0; uParticle < m_uNumParticles; uParticle++)
    {




        if (!xPhotons.IsIndexValid(uPhotonIndex))
        {
            xPhotons.Insert(Asura_Photon_System::CreatePhoton());
            ASURA_ASSERTF(xPhotons[uPhotonIndex], "Failed to create photon for particle.");
            if (!xPhotons[uPhotonIndex]) { continue; }
        }
        const float fAge = m_pxParticles[uParticle].m_fAge;
        Asura_RGBA xPhotonColour = pxEffectTemplate->m_xPhotonColour.GetValueAtTime_Discrete(fAge);
        xPhotons[uPhotonIndex]->SetColours(xPhotonColour.m_fR, xPhotonColour.m_fG, xPhotonColour.m_fB);
        xPhotons[uPhotonIndex]->SetRange(0.0f, pxEffectTemplate->m_xPhotonRadius.GetValueAtTime_Discrete(fAge));
        xPhotons[uPhotonIndex]->SetPosition(m_pxParticles[uParticle].m_xPosition);
        xPhotons[uPhotonIndex]->SetFalloffPower(pxEffectTemplate->m_fPhotonFalloffPower);
        xPhotons[uPhotonIndex]->SetFalloffScale(1.0f / (1.0f - pxEffectTemplate->m_fPhotonFalloffInnerRatio));


        xPhotons[uPhotonIndex]->SetDistanceFade(pxEffectTemplate->m_bUsePhotonDistanceFade, pxEffectTemplate->m_fPhotonFadeoutStart, pxEffectTemplate->m_fPhotonFadeoutDist);

        uPhotonIndex++;
    }
}
// match: 0x01200B10
void Asura_PFX_Particle_Source::SetTrailSource(Asura_PFX_Trail_Source *pxTrailSource)
{
    const Asura_PFX_Source_Template *pxSourceTemplate = GetSourceTemplate();
    if (pxSourceTemplate && pxTrailSource && pxTrailSource->GetTrailTemplate())
    {
        pxTrailSource->SetMaxTrails(pxSourceTemplate->m_uMaxParticles);
        pxTrailSource->SetSpawningFromParticles(true);
        m_pxTrailSource = pxTrailSource;
    }
}
// match: 0x01200C10
unsigned int Asura_PFX_Particle_Source::GetRenderSortKey(const unsigned int uSourceIndex) const
{
    const Asura_PFX_Particle_Template *pxTemplate = GetParticleTemplate();
    if (!pxTemplate) {
        return 0;
    }

    ASURA_TRANSLUCENCY_MODE eTranslucency = pxTemplate->m_xTextureInfo.m_eTranslucency;
    const int iTexID = pxTemplate->m_xTextureInfo.m_iTextureHandle;
    const bool bEarly = pxTemplate->m_bRenderEarly;
    return Asura_PFX_RenderQueue::CalculateSortKey(m_xPosition, eTranslucency, iTexID, bEarly, uSourceIndex);
}

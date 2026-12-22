#include "Sound/Asura_Audio_Voice.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_LOS_Penetration.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Memory/Asura_Mem.h"
#include "Sound/Asura_Audio_Graph.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_ReverbVolume.h"
#include "Sound/Asura_ReverbVolume_System.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Volume/Asura_Volume_Cuboid.h"
// data: 0x0199BC98
static const float fASURA_AUDIO_VOICE_MIN_SPACIALISATION_DISTANCE = 2.0f;
// data: 0x0199BC9C
static const float fASURA_INVALID_OCCLUSION_VALUE = -1.0f;
// data: 0x0199BCA0
static const float fASURA_AUDIO_LOS_TWEAK = 0.1f;
// data: 0x0199BCA4
static const float fASURA_INAVALID_WORKING_OCCLUSION_VALUE = 2.0f;
// data: 0x0199BCA8
static const float fASURA_AUDIO_VOICE_MAX_SPEED = 10.0f;
// data: 0x0199BCAC
static const float fASURA_AUDIO_VOICE_SPEED_OF_SOUND = 500.0f;
// data: 0x01BE6898
unsigned short Asura_Audio_Voice::s_uActiveOcclusionCounter = 0;
// data: 0x01BE689C
unsigned int Asura_Audio_Voice::s_uTicksSpentOnOcclusion = 0;
// data: 0x01BE68B8
Asura_Vector_3 Asura_Audio_Voice::s_xListenerPosition[2];
// vtable: 0x0199C378
class Asura_Sound_Penetration : public Asura_Penetration {
public:
    Asura_Sound_Penetration();
    virtual ~Asura_Sound_Penetration();
    virtual float GetStoppingPower(unsigned int uMaterial) const;
    virtual float GetStoppingPower(const Asura_LOS_OutputData &xLOSData, unsigned short uTriangle) const;
    virtual unsigned int GetMaxEnvironmentLoSHits() const;
    virtual unsigned int GetMaxEntityLoSHits() const;
    void SetMaxEnvironmentLoSHits(const int iMaxHits);
    void SetMaxEntityLoSHits(const int iMaxHits);
    void SetDefaults();
private:
    int m_iMaxEnvLoS;
    int m_iMaxEntityLoS;
};

// match: 0x0118B0C0
Asura_Sound_Penetration::Asura_Sound_Penetration()
{
    m_iMaxEnvLoS = 0;
    m_iMaxEntityLoS = 0;
}
// match: 0x0118B530
Asura_Sound_Penetration::~Asura_Sound_Penetration()
{
}
// match: 0x0118B3C0
float Asura_Sound_Penetration::GetStoppingPower(unsigned int /*uMaterialResponseHashID*/) const
{
    return 0.0f;
}
// match: 0x0118B400
float Asura_Sound_Penetration::GetStoppingPower(const Asura_LOS_OutputData & /*xOutput*/, unsigned short /*usClassification*/) const
{
    return 0.0f;
}
// match: 0x0118B440
unsigned int Asura_Sound_Penetration::GetMaxEnvironmentLoSHits() const
{
    return m_iMaxEnvLoS;
}
// match: 0x0118B480
unsigned int Asura_Sound_Penetration::GetMaxEntityLoSHits() const
{
    return m_iMaxEntityLoS;
}









// match: 0x01189D40
void Asura_Sound_Penetration::SetDefaults()
{
    m_iMaxEnvLoS = 4;
    m_iMaxEntityLoS = 4;
}
// data: 0x01BE68D0
static Asura_Sound_Penetration g_xPenetrationProps;








// match: 0x01185570
Asura_Audio_Voice::Asura_Audio_Voice()
{
    m_fVolume = 1.0f;
    m_fPitch = 1.0f;
    m_bPitchUsesTimescale = true;
    m_xPosition.Zero();
    m_xVelocity.Zero();
    m_xRandomPos.Zero();
    m_bPositionSetThisFrame = false;
    m_pxClipVolume = NULL;
    m_fClippedAmplitude = 1.0f;
    m_bInvertClipVolume = false;
    m_fClipFadeRange = 0.0f;
    m_eFalloffType = FALLOFF_TYPE_NOT_SET;
    m_bHasPosition = false;
    m_bInnerRadiusNotSpacial = false;
    m_eSpeakerMappingType = ASURA_ASM_DIRECT;
    m_eSpatialSource = ASURA_SS_POSITION;
    Asura_Mem::Set(m_fSpeakerAmplitudes, 0, sizeof(m_fSpeakerAmplitudes));
    Asura_Mem::Set(m_fSavedSpeakerAmplitudes, 0, sizeof(m_fSavedSpeakerAmplitudes));
    m_bUsingOcclusion = false;
    m_bHasInitialisedOcclusion = false;
    m_fOcclusionFactor = fASURA_INVALID_OCCLUSION_VALUE;
    m_fDesiredOcclusionFactor = fASURA_INVALID_OCCLUSION_VALUE;
    m_uOcclusionUpdateCounter = 0;
    m_bUsingDistanceFiltering = false;
    m_bUsingDoppler = false;
    m_bIsMusic = false;
    m_bIsSidechainSource = false;
    m_pxAxDGraph = NULL;
    m_fDopplerFactor = 1.0f;
    m_fHRTFFactor = 0.0f;
    m_fRearFillAmplitude = 0.0f;
    m_fMasterDSPWetDry = 0.0f;
    m_fReverbSendLevel = 0.0f;
    m_szFilename = NULL;
    s_xListenerPosition[LISTENER_POS_LAST_FRAME].Zero();
    s_xListenerPosition[LISTENER_POS_THIS_FRAME].Zero();
}














// match: 0x011859E0
void Asura_Audio_Voice::PreUpdate()
{
    s_uTicksSpentOnOcclusion = 0;
    Asura_Camera::SetCameraIndex(0);
    s_xListenerPosition[LISTENER_POS_LAST_FRAME] = s_xListenerPosition[LISTENER_POS_THIS_FRAME];
    Asura_Audio_System::GetListenerPosition(&s_xListenerPosition[LISTENER_POS_THIS_FRAME], NULL, 0);
    if ((s_xListenerPosition[LISTENER_POS_THIS_FRAME] - s_xListenerPosition[LISTENER_POS_LAST_FRAME]).Magnitude() > fASURA_AUDIO_VOICE_MAX_SPEED) {
        s_xListenerPosition[LISTENER_POS_LAST_FRAME] = s_xListenerPosition[LISTENER_POS_THIS_FRAME];
    }
}








// match: 0x01185B50
void Asura_Audio_Voice::Update(const bool /*bFirstUpdate*/)
{
    switch (m_eSpeakerMappingType) {
        case ASURA_ASM_DIRECT: {
            float fVolume = 1.0f;
            if (m_bHasPosition) {
                unsigned int uListener = 65535;
                if (IsUsingAxDGraph()) {
                    GetNearestListener(&uListener);
                    fVolume = m_pxAxDGraph->Evaluate(GetSoundDistanceFromPoint(uListener));
                } else {
                    const float fRelativeSoundDistance = GetRelativeSoundDistanceFromInner(&uListener);
                    fVolume = 1.0f - fRelativeSoundDistance;
                }
                UpdateClippedAmplitude(uListener);
                fVolume *= m_fClippedAmplitude;
            }
            if (GetNumChannels() > 2) {
                SetAllSpeakerAmplitudes(fVolume, true);
            } else {
                SetAllSpeakerAmplitudes(0.0f, false);
                m_fSpeakerAmplitudes[0] = fVolume;
                m_fSpeakerAmplitudes[1] = fVolume;
                m_fSpeakerAmplitudes[4] = fVolume * m_fRearFillAmplitude;
                m_fSpeakerAmplitudes[5] = fVolume * m_fRearFillAmplitude;
            }
            break;
        }
        case ASURA_ASM_SPATIAL: {
            float fVolume = 1.0f;

























            ASURA_ASSERT(m_bHasPosition, "Spatial sounds should have a position (if you are triggering this sound from code you should either set its position or change the event to use 'direct' speaker mapping)");
            if (m_bHasPosition) {
                unsigned int uListener = 65535;
                const float fRelativeSoundDistance = GetRelativeSoundDistanceFromInner(&uListener);
                float fMinVol = 0.0f;
                if (IsUsingAxDGraph()) {
                    fVolume = m_pxAxDGraph->Evaluate(GetSoundDistanceFromPoint(uListener));
                } else {
                    fVolume = 1.0f - fRelativeSoundDistance;
                }
                const float fBleed = 0.1f;
                if (m_eSpatialSource == ASURA_SS_POSITION && m_bInnerRadiusNotSpacial && fRelativeSoundDistance <= fBleed) {
                    fMinVol = (1.0f - (fRelativeSoundDistance / fBleed)) * fVolume;
                }
                UpdateClippedAmplitude(uListener);
                UpdateHRTFFactor(uListener, Asura_Maths::Min(fRelativeSoundDistance / fBleed, 1.0f));
                if (m_eSpatialSource == ASURA_SS_POSITION) {
                    Asura_Vector_3 xPosition(m_xPosition);
                    if (m_eFalloffType == FALLOFF_TYPE_CUBOID && m_bInnerRadiusNotSpacial) {
                        Asura_Vector_3 xListenerPos;
                        Asura_Audio_System::GetListenerPosition(&xListenerPos, NULL, uListener);
                        GetNearestPointOnCuboidVolume(xListenerPos, xPosition);
                    }
                    UpdateSpeakerAmplitudes(fVolume * m_fClippedAmplitude, xPosition, uListener, fMinVol * m_fClippedAmplitude);
                } else if (m_eSpatialSource == ASURA_SS_FIXED) {
                    for (int iSpeaker = 0; iSpeaker < 8; ++iSpeaker) {
                        m_fSpeakerAmplitudes[iSpeaker] = m_fSavedSpeakerAmplitudes[iSpeaker] * fVolume * m_fClippedAmplitude;
                    }
                } else if (m_eSpatialSource == ASURA_SS_RANDOM) {
                    Asura_Vector_3 xListenerPos;
                    Asura_Audio_System::GetListenerPosition(&xListenerPos, NULL, uListener);
                    UpdateSpeakerAmplitudes(fVolume * m_fClippedAmplitude, xListenerPos + m_xRandomPos, uListener, fMinVol * m_fClippedAmplitude);
                }
            }
            break;
        }
        default:




























        {
            ASURA_ASSERT(false, "Speaker mapping type not set");
            break;
        }
    }
    UpdateDopplerFactor();
    if (Asura_Audio_System::IsOcclusionUpdateEnabled()) {
        if (ShouldUpdateOcclusion()) {
            __int64 xUpdateTimer = Asura_Timers::GetCurTicks();
            UpdateOcclusionData();
            m_uOcclusionUpdateCounter = s_uActiveOcclusionCounter;
            s_uTicksSpentOnOcclusion += static_cast<unsigned int>(Asura_Timers::GetElapsedTicks(xUpdateTimer));
        }
        if (IsUsingOcclusion()) {
            if (!m_bHasInitialisedOcclusion) {
                m_fOcclusionFactor = m_fDesiredOcclusionFactor;
                m_bHasInitialisedOcclusion = true;
            } else {
                const float fChange = Asura_Timers::GetFrameTime();
                if (Asura_Maths::Abs(m_fOcclusionFactor - m_fDesiredOcclusionFactor) < fChange) {
                    m_fOcclusionFactor = m_fDesiredOcclusionFactor;
                } else if (m_fOcclusionFactor < m_fDesiredOcclusionFactor) {
                    m_fOcclusionFactor += fChange;
                } else {
                    m_fOcclusionFactor -= fChange;
                }
            }
        }
    }
    if (HasPosition() && !m_bPositionSetThisFrame) {
        m_xVelocity.Zero();
    }
    m_bPositionSetThisFrame = false;
}























// match: 0x01186510
void Asura_Audio_Voice::UpdateClippedAmplitude(const unsigned int uListener)
{
    if (m_pxClipVolume == NULL) {
        m_fClippedAmplitude = 1.0f;
        return;
    }
    if (!HasPosition()) {
        m_fClippedAmplitude = 1.0f;
        return;
    }
    if (!Asura_Audio_System::IsListenerActive(uListener)) {
        m_fClippedAmplitude = 1.0f;
        return;
    }
    Asura_Vector_3 xListenerPosition;
    Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListener);
    if (!m_pxClipVolume->Contains(xListenerPosition)) {
        m_fClippedAmplitude = m_bInvertClipVolume ? 1.0f : 0.0f;
        return;
    } else if (m_fClipFadeRange == 0.0f) {
        m_fClippedAmplitude = m_bInvertClipVolume ? 0.0f : 1.0f;
        return;
    }
    const Asura_Volume *pxVolume = NULL;
    for (unsigned int uVol = 0; uVol < m_pxClipVolume->GetNumberOfVolumes(); ++uVol) {
        pxVolume = m_pxClipVolume->GetVolume(uVol);
        if (pxVolume->Contains(xListenerPosition)) {
            break;
        }
    }
    if (pxVolume == NULL) {
        m_fClippedAmplitude = 1.0f;
        return;
    }
    const float fDistance = pxVolume->GetDistanceToPoint(xListenerPosition);
    if (fDistance > m_fClipFadeRange) {
        m_fClippedAmplitude = m_bInvertClipVolume ? 0.0f : 1.0f;
        return;
    }
    if (!m_bInvertClipVolume) {
        m_fClippedAmplitude = fDistance / m_fClipFadeRange;
    } else {
        m_fClippedAmplitude = 1.0f - (fDistance / m_fClipFadeRange);
    }
}





























// match: 0x01186940
void Asura_Audio_Voice::PostUpdate()
{
    if (s_uTicksSpentOnOcclusion == 0) {
        s_uActiveOcclusionCounter++;
    }
}



// match: 0x01186990
void Asura_Audio_Voice::GetNearestListener(unsigned int *puListener) const
{
    ASURA_ASSERT(HasPosition(), "Calling GetRelativeSoundDistance on a sound with no position");
    float fNearestDistSq = LargeFloat;
    Asura_Vector_3 xNearestListenerPos;
    xNearestListenerPos.Zero();
    unsigned int uListener = 65535;
    for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }
        Asura_Vector_3 xListenerPosition;
        Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
        const float fDistSq = (xListenerPosition - m_xPosition).MagnitudeSquared();
        if (fDistSq < fNearestDistSq) {
            uListener = uListenerIdx;
            xNearestListenerPos = xListenerPosition;
            fNearestDistSq = fDistSq;
        }
    }
    if (puListener != NULL) {
        *puListener = uListener;
    }
}









// match: 0x01186BF0
float Asura_Audio_Voice::GetRelativeSoundDistanceFromInner(unsigned int *puListener) const
{


    ASURA_ASSERT(HasPosition(), "Calling GetRelativeSoundDistance on a sound with no position");
    float fReturnVal = 0.0f;
    unsigned int uListener = 65535;
    GetNearestListener(&uListener);
    if (puListener != NULL) {
        *puListener = uListener;
    }
    Asura_Vector_3 xListenerPosition;
    xListenerPosition.Zero();
    Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListener);
    switch (m_eFalloffType) {
        case FALLOFF_TYPE_CUBOID: {
            Asura_Vector_3 xRelativePos(&m_xPosition.x);
            xRelativePos -= xListenerPosition;
            xRelativePos = m_xCuboidFalloff.m_xOrient.RotateVector(xRelativePos);
            fReturnVal = Asura_Audio_System::CalcVolFalloff(m_xCuboidFalloff.m_xCuboidInner, m_xCuboidFalloff.m_xCuboidOuter, xRelativePos);
            break;
        }
        case FALLOFF_TYPE_SPHERICAL: {
            Asura_Vector_3 xListenerToSound = Asura_Vector_3(xListenerPosition - m_xPosition);
            const float fDistance = xListenerToSound.Magnitude();
            if (fDistance > m_xSphericalFalloff.m_fOuterRadius) {
                fReturnVal = 0.0f;
            } else if (fDistance <= m_xSphericalFalloff.m_fInnerRadius) {
                fReturnVal = 1.0f;
            } else {
                fReturnVal = CalcVolFalloff(m_xSphericalFalloff.m_fInnerRadius, m_xSphericalFalloff.m_fOuterRadius, fDistance);
            }
            break;
        }
        case FALLOFF_TYPE_NOT_SET:
            fReturnVal = 1.0f;
            break;
        default:
            break;
    }
    return 1.0f - fReturnVal;
}


























// match: 0x01186FA0
float Asura_Audio_Voice::GetRelativeSoundDistanceFromPoint(unsigned int uListener) const
{
    if (!Asura_Audio_System::IsListenerActive(uListener)) {
        return 0.0f;
    }
    float fReturnVal = 0.0f;
    Asura_Vector_3 xListenerPosition;
    Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListener);
    switch (m_eFalloffType) {
        case FALLOFF_TYPE_CUBOID: {
            Asura_Vector_3 xRelativePos(&m_xPosition.x);
            xRelativePos -= xListenerPosition;
            xRelativePos = m_xCuboidFalloff.m_xOrient.RotateVector(xRelativePos);
            Asura_Vector_3 xZero;
            xZero.Zero();
            fReturnVal = Asura_Audio_System::CalcVolFalloff(xZero, m_xCuboidFalloff.m_xCuboidOuter, xRelativePos);
            break;
        }
        case FALLOFF_TYPE_SPHERICAL: {
            Asura_Vector_3 xListenerToSound = Asura_Vector_3(xListenerPosition - m_xPosition);
            const float fDistance = xListenerToSound.Magnitude();
            if (fDistance > m_xSphericalFalloff.m_fOuterRadius) {
                fReturnVal = 0.0f;
            } else {
                fReturnVal = CalcVolFalloff(m_xSphericalFalloff.m_fInnerRadius, m_xSphericalFalloff.m_fOuterRadius, fDistance);
            }
            break;
        }
        case FALLOFF_TYPE_NOT_SET:
            fReturnVal = 1.0f;
            break;
        default:
            break;
    }
    return 1.0f - fReturnVal;
}

























// match: 0x01187240
float Asura_Audio_Voice::GetSoundDistanceFromPoint(unsigned int uListener) const
{
    if (!Asura_Audio_System::IsListenerActive(uListener)) {
        return 0.0f;
    }
    Asura_Vector_3 xListenerPosition;
    Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListener);
    switch (m_eFalloffType) {
        case FALLOFF_TYPE_CUBOID: {
            Asura_Vector_3 xRelativePos(&m_xPosition.x);
            xRelativePos -= xListenerPosition;
            xRelativePos = m_xCuboidFalloff.m_xOrient.RotateVector(xRelativePos);
            return (xRelativePos - m_xCuboidFalloff.m_xCuboidOuter).Magnitude();
        }
        case FALLOFF_TYPE_SPHERICAL: {
            Asura_Vector_3 xListenerToSound = Asura_Vector_3(xListenerPosition - m_xPosition);
            return xListenerToSound.Magnitude();
        }
        case FALLOFF_TYPE_NOT_SET:
            return 0.0f;
    }
    return 0.0f;
}
















// match: 0x01187440
float Asura_Audio_Voice::GetRelativeSoundDistanceFromPoint(unsigned int *puListener) const
{


    ASURA_ASSERT(HasPosition(), "Calling GetRelativeSoundDistance on a sound with no position");
    unsigned int uListener = 65535;
    GetNearestListener(&uListener);
    if (puListener != NULL) {
        *puListener = uListener;
    }
    return GetRelativeSoundDistanceFromPoint(uListener);
}



// match: 0x01187570
float Asura_Audio_Voice::GetReverbSendLevelInternal() const
{
    float fSendLevel = 1.0f;
    if (HasPosition()) {
        fSendLevel = 1.0f - GetRelativeSoundDistanceFromInner(NULL);
    }
    return fSendLevel * m_fReverbSendLevel * m_fClippedAmplitude;
}



// match: 0x01187610
bool Asura_Audio_Voice::IsUsingAxDGraph() const
{
    return m_pxAxDGraph != NULL;
}
// match: 0x01187660
Asura_Vector_3 Asura_Audio_Voice::GetPosition() const
{
    if (HasPosition()) {
        return m_xPosition;
    }
    Asura_Vector_3 xRet;
    xRet.Zero();
    return xRet;
}



// match: 0x01187730
float Asura_Audio_Voice::CalcVolFalloff(const Asura_Vector_3 &xInnerRange, const Asura_Vector_3 &xOuterRange, const Asura_Vector_3 &xPos) const
{
    float afFalloff[3];
    for (unsigned int u = 0; u < 3; ++u) {
        const float fInner = xInnerRange.GetElement(u);
        const float fOuter = xOuterRange.GetElement(u);
        const float fAbsDist = Asura_Maths::Abs(xPos.GetElement(u));
        if (fAbsDist > fOuter) {
            return 0.0f;
        }
        afFalloff[u] = CalcVolFalloff(fInner, fOuter, fAbsDist);
    }
    return Asura_Maths::Min(Asura_Maths::Min(afFalloff[0], afFalloff[1]), afFalloff[2]);
}






// match: 0x01187890
float Asura_Audio_Voice::CalcVolFalloff(const float fInnerRadius, const float fOuterRadius, const float fDistance) const
{
    const float fRange = fOuterRadius - fInnerRadius;
    const float fProportion = (fOuterRadius - fDistance) / fRange;
    return Asura_Maths::ClampToRange(fProportion, 0.0f, 1.0f);
}

// match: 0x01187990
void Asura_Audio_Voice::SetAllSpeakerAmplitudes(const float fAmplitude, const bool bIncludeLFE)
{
    for (unsigned int uSpeaker = 0; uSpeaker < 8; ++uSpeaker) {
        if (Asura_Audio_System::IsSpeakerActive(static_cast<Asura_Audio_System::Speakers>(uSpeaker))) {
            if (uSpeaker != Asura_Audio_System::ASURA_SPEAKER_LOW_FREQ || bIncludeLFE) {
                m_fSpeakerAmplitudes[uSpeaker] = fAmplitude;
            }
        }
    }
}





// match: 0x01187A40
void Asura_Audio_Voice::SetAllSpeakerMinAmplitudes(const float fMinAmplitude)
{
    for (unsigned int uSpeaker = 0; uSpeaker < 8; ++uSpeaker) {
        if (Asura_Audio_System::IsSpeakerActive(static_cast<Asura_Audio_System::Speakers>(uSpeaker)) && uSpeaker != Asura_Audio_System::ASURA_SPEAKER_LOW_FREQ) {
            m_fSpeakerAmplitudes[uSpeaker] = Asura_Maths::Max(fMinAmplitude, m_fSpeakerAmplitudes[uSpeaker]);
        }
    }
}







// match: 0x01187AF0
void Asura_Audio_Voice::UpdateSpeakerAmplitudes(const float fBaseAmplitude, const Asura_Vector_3 &xSoundPosition, const unsigned int uActiveListener, const float fMinVol)
{
    Asura_Vector_3 xListenerPos;
    xListenerPos.Zero();
    Asura_Matrix_3x3 xListenerOri;
    xListenerOri.Identity();
    if (!Asura_Audio_System::IsListenerActive(uActiveListener)) {
        return;
    }
    Asura_Vector_3 xCurrentListenerPosition;
    Asura_Matrix_3x3 xCurrentListenerOri;
    Asura_Audio_System::GetListenerPosition(&xListenerPos, &xListenerOri, uActiveListener);
    Asura_Vector_3 xListenerToSound = Asura_Vector_3(xSoundPosition - xListenerPos);
    xListenerOri.Transpose();
    xListenerToSound = xListenerToSound * xListenerOri;
    float fAngle = 0.0f;
    if (xListenerToSound.x != 0.0f || xListenerToSound.z != 0.0f) {
        fAngle = Asura_Maths::ArcTangent(xListenerToSound.x, xListenerToSound.z);
    }
    Asura_Vector_2 xDirection2D(Asura_Maths::Sine(fAngle), Asura_Maths::Cosine(fAngle));
    xDirection2D.Normalise();
    for (unsigned int uSpeaker = 0; uSpeaker < 8; ++uSpeaker) {
        Asura_Audio_System::Speakers eSpeaker = static_cast<Asura_Audio_System::Speakers>(uSpeaker);
        if (Asura_Audio_System::IsSpeakerActive(eSpeaker) && eSpeaker != Asura_Audio_System::ASURA_SPEAKER_LOW_FREQ) {
            const float fDot = Asura_Audio_System::GetSpeakerPosition(eSpeaker) * xDirection2D;
            const float fAngleBetween = Asura_Maths::ArcCosine(fDot);
            const float fBleed = Asura_Audio_System::GetSpeakerBleed(eSpeaker);
            if (fAngleBetween > fBleed) {
                m_fSpeakerAmplitudes[uSpeaker] = 0.0f;
            } else if (fAngleBetween == 0.0f) {
                m_fSpeakerAmplitudes[uSpeaker] = 1.0f;
            } else {
                m_fSpeakerAmplitudes[uSpeaker] = 1.0f - (fAngleBetween / fBleed);
            }
            m_fSpeakerAmplitudes[uSpeaker] = Asura_Maths::Max(m_fSpeakerAmplitudes[uSpeaker], fMinVol);
            m_fSpeakerAmplitudes[uSpeaker] = Asura_Maths::Min(m_fSpeakerAmplitudes[uSpeaker], 1.0f);
        }
    }
    for (unsigned int uSpeaker = 0; uSpeaker < 8; ++uSpeaker) {
        Asura_Audio_System::Speakers eSpeaker = static_cast<Asura_Audio_System::Speakers>(uSpeaker);
        if (Asura_Audio_System::IsSpeakerActive(eSpeaker) && eSpeaker != Asura_Audio_System::ASURA_SPEAKER_LOW_FREQ) {
            m_fSpeakerAmplitudes[uSpeaker] *= fBaseAmplitude;
        }
    }
}


























// match: 0x011881E0
void Asura_Audio_Voice::SetSpatialisationSource(const ASURA_AUDIO_SPATIAL_SOURCE eSource)
{
    m_eSpatialSource = eSource;
    if (eSource == ASURA_SS_RANDOM) {
        if (m_xRandomPos == Asura_Maths::ZeroVector3) {
            m_xRandomPos.RandomDirection();
        }
    }
}


// match: 0x011884B0
void Asura_Audio_Voice::SetVolume(const float fVolume)
{
    m_fVolume = fVolume;
}

// match: 0x01188500
float Asura_Audio_Voice::GetVolume() const
{
    return m_fVolume;
}

// match: 0x01188540
void Asura_Audio_Voice::SetPitch(const float fPitch)
{
    m_fPitch = fPitch;
}

// match: 0x01188590
void Asura_Audio_Voice::SetPitchUsesTimescale(const bool bUseTimescale)
{
    m_bPitchUsesTimescale = bUseTimescale;
}

// match: 0x011885E0
float Asura_Audio_Voice::GetPitch() const
{
    if (Asura_Timers::GetSystemPause()) {
        return 0.0f;
    }
    float fFinalPitch = m_fPitch;
    if (m_bPitchUsesTimescale) {
        fFinalPitch *= Asura_Timers::GetGameTimeScale();
    }
    fFinalPitch *= GetDopplerFactor();
    return fFinalPitch;
}








// match: 0x011886D0
float Asura_Audio_Voice::GetDopplerFactor() const
{
    return m_fDopplerFactor;
}
// match: 0x01188710
void Asura_Audio_Voice::UpdateDopplerFactor()
{
    if (!IsUsingDoppler() || !HasPosition()) {
        return;
    }
    Asura_Vector_3 xSourceToListener = m_xPosition - s_xListenerPosition[LISTENER_POS_THIS_FRAME];
    xSourceToListener.Normalise();
    const float fListenerRelativeSpeed = xSourceToListener * (s_xListenerPosition[LISTENER_POS_THIS_FRAME] - s_xListenerPosition[LISTENER_POS_LAST_FRAME]);
    const float fVoiceRelativeSpeed = xSourceToListener * m_xVelocity;
    const float fSpeedOfSound = (fASURA_AUDIO_VOICE_SPEED_OF_SOUND / Asura_Timers::GetActualFrameRate()) * Asura_Timers::GetGameTimeScale();
    float fDoppler = (fSpeedOfSound + fListenerRelativeSpeed) / (fSpeedOfSound + fVoiceRelativeSpeed);
    if (fDoppler >= 0.99f && fDoppler <= 1.01f) {
        fDoppler = 1.0f;
    }
    m_fDopplerFactor = Asura_Maths::ClampToRange(Asura_Maths::Lerp(m_fDopplerFactor, fDoppler, Asura_Timers::GetActualFrameTime() * 4.0f), 0.01f, 4.0f);
}









// match: 0x01188BB0
void Asura_Audio_Voice::SetPos(const Asura_Vector_3 &xPos)
{
    ASURA_ASSERT(!xPos.AnyComponentIsNaN(), "Asura Audio voice got a garbage position - PLEASE BREAK HERE AND CHECK YOUR CALL STACK TO SEE WHY");
    if (!xPos.AnyComponentIsNaN()) {
        m_xVelocity = m_xPosition - xPos;
        if (m_xVelocity.Magnitude() > fASURA_AUDIO_VOICE_MAX_SPEED || m_xPosition == Asura_Maths::ZeroVector3) {
            m_xVelocity.Zero();
        }
        m_xPosition = xPos;
        m_bPositionSetThisFrame = true;
    }
}










// match: 0x01188D80
void Asura_Audio_Voice::SetRadii(const float fInner, const float fOuter)
{
    m_eFalloffType = FALLOFF_TYPE_SPHERICAL;
    m_xSphericalFalloff.m_fInnerRadius = fInner;
    m_xSphericalFalloff.m_fOuterRadius = fOuter;
}


// match: 0x01188DF0
void Asura_Audio_Voice::SetCuboid(const Asura_Vector_3 &xInner, const Asura_Vector_3 &xOuter, const Asura_Quat &xOrient)
{
    m_eFalloffType = FALLOFF_TYPE_CUBOID;
    m_xCuboidFalloff.m_xCuboidInner = xInner;
    m_xCuboidFalloff.m_xCuboidOuter = xOuter;
    m_xCuboidFalloff.m_xOrient = xOrient;
    m_xCuboidFalloff.m_xOrient.w = -xOrient.w;
}


// match: 0x01188EB0
void Asura_Audio_Voice::GetNearestPointOnCuboidVolume(const Asura_Vector_3 &xSourcePos, Asura_Vector_3 &xNearestPos)
{
    Asura_Bounding_Box xBox;
    xBox.MinX = -m_xCuboidFalloff.m_xCuboidInner.GetX();
    xBox.MaxX = m_xCuboidFalloff.m_xCuboidInner.GetX();
    xBox.MinY = -m_xCuboidFalloff.m_xCuboidInner.GetY();
    xBox.MaxY = m_xCuboidFalloff.m_xCuboidInner.GetY();
    xBox.MinZ = -m_xCuboidFalloff.m_xCuboidInner.GetZ();
    xBox.MaxZ = m_xCuboidFalloff.m_xCuboidInner.GetZ();
    Asura_Quat xOrient = m_xCuboidFalloff.m_xOrient;
    xOrient.Invert();
    Asura_Volume_Cuboid xVolume(xBox, xOrient);
    xVolume.SetPosition(m_xPosition);
    Asura_Vector_3 xNearestRelative;
    xVolume.CalcMinVectorIntoVolume(xSourcePos, xNearestRelative);
    xNearestPos = xSourcePos + xNearestRelative;
}




// match: 0x01189130
void Asura_Audio_Voice::SetInvertClipVolume(const bool bInvert)
{
    m_bInvertClipVolume = bInvert;
}

// match: 0x01189180
void Asura_Audio_Voice::SetClipVolume(const Asura_VolumeGroup *const pxVolume)
{
    m_pxClipVolume = pxVolume;
}

// match: 0x011891D0
void Asura_Audio_Voice::SetClipFadeRange(const float fDistance)
{
    m_fClipFadeRange = fDistance;
}

// match: 0x01189220
float Asura_Audio_Voice::GetSpeakerAmplitude(Asura_Audio_System::Speakers eSpeaker) const
{
    if (Asura_Audio_System::IsSpeakerActive(eSpeaker)) {
        return m_fSpeakerAmplitudes[eSpeaker];
    }
    return 0.0f;
}

// match: 0x01189290
void Asura_Audio_Voice::SetFixedSoundFieldPos(const Asura_Vector_2 &xPosition)
{
    Asura_Vector_3 xListenerPos;
    xListenerPos.Zero();
    Asura_Matrix_3x3 xListenerOri;
    xListenerOri.Identity();
    float fNearestDistSq = LargeFloat;
    unsigned int uListener = 65535;
    for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }
        Asura_Vector_3 xCurrentListenerPosition;
        Asura_Matrix_3x3 xCurrentListenerOri;
        Asura_Audio_System::GetListenerPosition(&xCurrentListenerPosition, &xCurrentListenerOri, uListenerIdx);
        const float fDistSq = (xCurrentListenerPosition - m_xPosition).MagnitudeSquared();
        if (fDistSq < fNearestDistSq) {
            uListener = uListenerIdx;
            xListenerPos = xCurrentListenerPosition;
            xListenerOri = xCurrentListenerOri;
            fNearestDistSq = fDistSq;
        }
    }
    Asura_Vector_3 xRelativePos;
    xRelativePos.Zero();
    xRelativePos.x = xPosition.x;
    xRelativePos.z = xPosition.y;
    xRelativePos.Normalise();
    xRelativePos = xRelativePos * xListenerOri;
    xRelativePos *= fASURA_AUDIO_VOICE_MIN_SPACIALISATION_DISTANCE;
    xRelativePos += xListenerPos;
    UpdateSpeakerAmplitudes(1.0f, xRelativePos, uListener, 0.0f);
    Asura_Mem::Copy(m_fSavedSpeakerAmplitudes, m_fSpeakerAmplitudes, sizeof(m_fSavedSpeakerAmplitudes));
    m_eSpatialSource = ASURA_SS_FIXED;
}













// match: 0x011895F0
void Asura_Audio_Voice::SetRandomPos(const Asura_Vector_3 &xPos)
{
    m_xRandomPos = xPos;
}
// match: 0x01189650
float Asura_Audio_Voice::GetDistanceFilterFactor() const
{
    if (!m_bHasPosition) {

        ASURA_ASSERTF(false, "Trying to apply distance filter to a voice with no position '%s'.", GetFilename());
        return 0.0f;
    }
    float fNearestDistSq = LargeFloat;
    for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }
        Asura_Vector_3 xCurrentListenerPosition;
        Asura_Matrix_3x3 xCurrentListenerOri;
        Asura_Audio_System::GetListenerPosition(&xCurrentListenerPosition, &xCurrentListenerOri, uListenerIdx);
        const float fDistSq = (xCurrentListenerPosition - m_xPosition).MagnitudeSquared();
        if (fDistSq < fNearestDistSq) {
            fNearestDistSq = fDistSq;
        }
    }
    const float fDistanceToListener = Asura_Maths::Sqrt(fNearestDistSq);
    const float fMinRange = Asura_Audio_System::GetDistanceFilterMinRange();
    const float fMaxRange = Asura_Audio_System::GetDistanceFilterMaxRange();
    if (fDistanceToListener <= fMinRange) {
        return 0.0f;
    } else if (fDistanceToListener > fMaxRange) {
        return 1.0f;
    }
    return (fDistanceToListener - fMinRange) / (fMaxRange - fMinRange);
}
















// match: 0x01189940
bool Asura_Audio_Voice::ShouldUpdateOcclusion()
{
    if (!IsUsingOcclusion()) {
        return false;
    }
    if (!m_bHasInitialisedOcclusion) {
        return true;
    }
    if (s_uActiveOcclusionCounter == m_uOcclusionUpdateCounter) {
        return false;
    }
    if (!m_bHasPosition) {









        ASURA_ASSERTF(false, "Sounds with no position should not be flagged to use occlusion '%s'.", GetFilename());
        return false;
    }
    if (s_uTicksSpentOnOcclusion >= Asura_Timers::SecondsToTicks(Asura_Audio_System::GetOcclusionCPUTimePerFrame())) {
        return false;
    }
    return true;
}


























// match: 0x01189B30
void Asura_Audio_Voice::UpdateOcclusionData()
{
    g_xPenetrationProps.SetDefaults();
    float fLeastOcclusion = fASURA_INAVALID_WORKING_OCCLUSION_VALUE;
    Asura_Vector_3 xListenerPosition(m_xPosition);
    GetOcclusionForLeastOccludedListener(fLeastOcclusion, xListenerPosition);
    if (fLeastOcclusion > 1.0f) {
        fLeastOcclusion = 0.0f;
    }
    const float fWetPathModification = 0.6f;
    if (fLeastOcclusion > 0.0f) {
        Asura_ReverbVolume_Handler xHandler = Asura_ReverbVolume_System::GetCurrentHandler();
        const Asura_ReverbVolume *pxCamVolume = xHandler.GetReverbVolumeFromPosition(xListenerPosition);
        if (pxCamVolume != NULL) {
            const Asura_ReverbVolume *pxSoundVolume = xHandler.GetReverbVolumeFromPosition(m_xPosition);
            if (pxCamVolume == pxSoundVolume) {
                fLeastOcclusion *= fWetPathModification;
            }
        }
    }
    m_fDesiredOcclusionFactor = fLeastOcclusion;
    if (m_fOcclusionFactor == fASURA_INVALID_OCCLUSION_VALUE) {
        m_fOcclusionFactor = m_fDesiredOcclusionFactor;
    }
}






















// match: 0x01189D90
void Asura_Audio_Voice::GetOcclusionForLeastOccludedListener(float &fLeastOcclusion, Asura_Vector_3 &xListenerPosition)
{
    for (unsigned int uListenerIdx = 0; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        float fCurrentListenerOcclusion = fASURA_INAVALID_WORKING_OCCLUSION_VALUE;
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }
        fCurrentListenerOcclusion = GetOcclusionForListener(uListenerIdx);
        if (fCurrentListenerOcclusion <= 1.0f && fCurrentListenerOcclusion < fLeastOcclusion) {
            fLeastOcclusion = fCurrentListenerOcclusion;
            Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
        }
    }
}










// match: 0x01189E90
float Asura_Audio_Voice::GetOcclusionForListener(const unsigned int uListenerIdx)
{
    float fLeastOcclusion = fASURA_INAVALID_WORKING_OCCLUSION_VALUE;
    float (__cdecl *pfnEnvFactorCallback)(const Asura_LOS_OutputData *) = Asura_Audio_System::GetEnvironmentOcclusionFactorCallback();
    float (__cdecl *pfnEntFactorCallback)(const Asura_LOS_OutputData *) = Asura_Audio_System::GetEntityOcclusionFactorCallback();
    Asura_Vector_3 xListenerPosition;
    Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
    Asura_Vector_3 xDirection = m_xPosition - xListenerPosition;
    const float fMagnitude = xDirection.Normalise() - fASURA_AUDIO_LOS_TWEAK;
    Asura_LOS_InputData xInput(xListenerPosition, xDirection, Asura_Audio_System::GetGUIDToIgnoreForOcclusion(uListenerIdx), fMagnitude, true);
    Asura_LOS_Penetration::TestAgainstEverything(&xInput, g_xPenetrationProps);
    for (int iHit = 0; iHit < Asura_LOS_Penetration::GetNumberOfHits(); ++iHit) {
        const Asura_LOS_OutputData *pxOutput = Asura_LOS_Penetration::GetHit(iHit);
        if (pxOutput != NULL && (pxOutput->m_bHitEnvironment || pxOutput->m_uHitEntity != 0)) {
            float fHitOcclusion = fASURA_INAVALID_WORKING_OCCLUSION_VALUE;
            if (pxOutput->m_bHitEnvironment) {
                if (pfnEnvFactorCallback != NULL) {
                    fHitOcclusion = pfnEnvFactorCallback(pxOutput);




















                    ASURA_ASSERT((fHitOcclusion >= 0.0f) && (fHitOcclusion <= 1.0f), "Invalid occlusiton factor returned from project 'get occlusion' function");
                }
            } else if (pfnEntFactorCallback != NULL) {
                    fHitOcclusion = pfnEntFactorCallback(pxOutput);


                    ASURA_ASSERT((fHitOcclusion >= 0.0f) && (fHitOcclusion <= 1.0f), "Invalid occlusiton factor returned from project 'get occlusion' function");
            }
            if (fHitOcclusion < fASURA_INAVALID_WORKING_OCCLUSION_VALUE) {
                if (fLeastOcclusion == fASURA_INAVALID_WORKING_OCCLUSION_VALUE) {
                    fLeastOcclusion = 1.0f - fHitOcclusion;
                } else {
                    fLeastOcclusion *= (1.0f - fHitOcclusion);
                }
            }
        }
    }
    if (fLeastOcclusion <= 1.0f) {
        fLeastOcclusion = 1.0f - fLeastOcclusion;
    }
    return fLeastOcclusion;
}









// match: 0x0118A350
void Asura_Audio_Voice::SetUsingOcclusion(bool bOcclude)
{
    if (IsPlaying()) {

        ASURA_ASSERT(false, "Cannot set a voice 'use occlusion' property after it has started playing");
        return;
    }
    m_bUsingOcclusion = bOcclude;
}

// match: 0x0118A430
void Asura_Audio_Voice::SetUsingDistanceFiltering(bool bFilter)
{
    if (IsPlaying()) {

        ASURA_ASSERT(false, "Cannot set a voice 'use occlusion' property after it has started playing");
        return;
    }
    m_bUsingDistanceFiltering = bFilter;
}

// match: 0x0118A510
void Asura_Audio_Voice::SetUsingReverb(bool bReverb)
{
    m_fReverbSendLevel = bReverb ? 1.0f : 0.0f;
}
// match: 0x0118A5A0
void Asura_Audio_Voice::SetReverbSendLevel(float fWetDryMix)
{
    ASURA_ASSERT(fWetDryMix >= 0.0f, "SetReverbWetDry called with a value out of range");
    m_fReverbSendLevel = fWetDryMix;
}

// match: 0x0118A670
void Asura_Audio_Voice::SetUsingMasterDSP(bool bDSP)
{
    m_fMasterDSPWetDry = bDSP ? 1.0f : 0.0f;
}
// match: 0x0118A700
void Asura_Audio_Voice::SetMasterDSPWetDry(float fWetDryMix)
{
    ASURA_ASSERT(fWetDryMix >= 0.0f, "SetMasterDSPWetDry called with a value out of range");
    m_fMasterDSPWetDry = fWetDryMix;
}
// match: 0x0118A7D0
void Asura_Audio_Voice::SetRearFill(const bool bRearFill)
{
    if (IsPlaying()) {

        ASURA_ASSERT(false, "Cannot set a voice 'use rear fill' property after it has started playing");
        return;
    }
    if (m_eSpeakerMappingType != ASURA_ASM_DIRECT) {


        ASURA_ASSERT(false, "Cannot set a voice 'use rear fill' property unless the speaker mapping type is 'direct'");
    }
    m_fRearFillAmplitude = bRearFill ? 1.0f : 0.0f;
}

// match: 0x0118A960
void Asura_Audio_Voice::SetRearFill(const float fRearFillAmplitude)
{
    if (IsPlaying()) {

        ASURA_ASSERT(false, "Cannot set a voice 'use rear fill' property after it has started playing");
        return;
    }
    if (m_eSpeakerMappingType != ASURA_ASM_DIRECT) {


        ASURA_ASSERT(false, "Cannot set a voice 'use rear fill' property unless the speaker mapping type is 'direct'");
    }

    ASURA_ASSERT(fRearFillAmplitude >= 0.0f && fRearFillAmplitude <= 1.0f, "Setting voice rear fill outside of the range 0.0 - 1.0");
    m_fRearFillAmplitude = fRearFillAmplitude;
}


// match: 0x0118AB30
void Asura_Audio_Voice::SetUsingDoppler(const bool bUsingDoppler)
{
    if (IsPlaying()) {

        ASURA_ASSERT(false, "Cannot set a voice 'use doppler' property after it has started playing");
        return;
    }
    m_bUsingDoppler = bUsingDoppler;
}


// match: 0x0118AC10
float Asura_Audio_Voice::GetOcclusionFactor() const
{
    if (m_bHasInitialisedOcclusion) {
        return m_fOcclusionFactor;
    }
    return 0.0f;
}

// match: 0x0118AC70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Audio_Voice::UpdateHRTFFactor(unsigned int uListener, float fMaxFactor)
{
    if (!m_bHasPosition) {

        ASURA_ASSERTF(false, "Trying to update HRTF on a voice with no position '%s'.", GetFilename());
        return;
    }
    Asura_Vector_3 xListenerPos;
    Asura_Matrix_3x3 xListenerOri;
    Asura_Audio_System::GetListenerPosition(&xListenerPos, &xListenerOri, uListener);
    Asura_Vector_3 xListenerToSound = Asura_Vector_3(GetPosition() - xListenerPos);
    xListenerOri.Transpose();
    xListenerToSound = xListenerToSound * xListenerOri;
    float fAngle = 0.0f;
    if (xListenerToSound.x != 0.0f || xListenerToSound.z != 0.0f) {
        fAngle = Asura_Maths::ArcTangent(xListenerToSound.x, xListenerToSound.z);
    }
    float fNorm = Asura_Maths::Abs(fAngle) / 3.14159f;
    const float fMax = 0.4f;
    const float fRange = 0.6f;
    m_fHRTFFactor = Asura_Maths::Min(Asura_Maths::Max(fNorm - (1.0f - fRange), 0.0f) * (1.0f / fRange) * fMax, fMaxFactor);
}










// match: 0x0118AFA0
float Asura_Audio_Voice::GetHRTFFactor() const
{
    return m_fHRTFFactor;
}

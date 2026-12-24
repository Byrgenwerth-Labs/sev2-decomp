#include "Knowledge/Sniper2_Knowledge_Settings.h"

#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Axon_Sound_Registry.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
// data: 0x019D4094
static const float fDEFAULT_VISION_TIMER = 20.0f;

// data: 0x01A33258
float Sniper2_Knowledge_Settings::s_fDEFAULT_KNOWLEDGE_PROPAGATION_TIME = 3.0f;

// data: 0x01A3325C
static float dbg_fDistanceForMagicCurrentTargetKnowledge = 2.0f;

// data: 0x019D40A0
static const unsigned int s_aauFOVConeColour[4][4] = {
    { 0xFF00FF00, 0xFF00FFFF, 0xFFFFFF00, 0xFFFFFFFF },
    { 0xFF00FF00, 0xFF00FFFF, 0xFFFFFF00, 0xFFFFFFFF },
    { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF },
    { 0xFF00FF00, 0xFF00FFFF, 0xFFFFFF00, 0xFFFFFFFF }
};















// match: 0x014B91D0
// Sniper2_Knowledge_Settings::Sniper2_Knowledge_Settings
Sniper2_Knowledge_Settings::Sniper2_Knowledge_Settings(Axon_Brain &xBrain)
    : m_xBrain(xBrain)
    , m_xFieldOfViewData()
    , m_pxVisionBlueprint(NULL)
    , m_pxHearingBlueprint(NULL)
    , m_pxTouchBlueprint(NULL)
    , m_eLastVisionState(SNIPER2_ALERT_STATE_NUM_ENTRIES)
    , m_eLastHearingState(SNIPER2_ALERT_STATE_NUM_ENTRIES)
    , m_eLastTouchState(SNIPER2_ALERT_STATE_NUM_ENTRIES)
{
}
// match: 0x014B9300
// Sniper2_Knowledge_Settings::~Sniper2_Knowledge_Settings
Sniper2_Knowledge_Settings::~Sniper2_Knowledge_Settings()
{
    m_xFieldOfViewData.Clear();
}
// match: 0x014B9370
// Sniper2_Knowledge_Settings::Update
void Sniper2_Knowledge_Settings::Update()
{
    SNIPER2_AI_ALERT_STATE eCurrentState = GetAlertState();

    if (eCurrentState != m_eLastVisionState) {
        m_pxVisionBlueprint = GetSettingsBlueprint(AXON_SENSE_TYPE_VISION, eCurrentState, GetActorBlueprint());
        UpdateVisionCones(m_xFieldOfViewData);
        m_eLastVisionState = eCurrentState;
    }

    if (eCurrentState != m_eLastHearingState) {
        m_pxHearingBlueprint = GetSettingsBlueprint(AXON_SENSE_TYPE_HEARING, eCurrentState, GetActorBlueprint());
        m_eLastHearingState = eCurrentState;
    }

    if (eCurrentState != m_eLastTouchState) {
        m_pxTouchBlueprint = GetSettingsBlueprint(AXON_SENSE_TYPE_TOUCH, eCurrentState, GetActorBlueprint());
        m_eLastTouchState = eCurrentState;
    }
}













// match: 0x014B9490
// Sniper2_Knowledge_Settings::GetVisionCone
const Sniper2_AI_FOV_Data &Sniper2_Knowledge_Settings::GetVisionCone(unsigned int uConeIndex) const
{
    ASURA_ASSERTF(uConeIndex < m_xFieldOfViewData.GetSize(), "Bad vision cone index requested (%d) - only %d cones set\n", uConeIndex, m_xFieldOfViewData.GetSize());
    return m_xFieldOfViewData[uConeIndex];
}
// match: 0x014B9580
// Sniper2_Knowledge_Settings::GetMaximumVisionRange
float Sniper2_Knowledge_Settings::GetMaximumVisionRange() const
{
    float fMaximumRange = 0.0f;
    for (unsigned int u = 0; u < m_xFieldOfViewData.GetSize(); ++u) {
        if (m_xFieldOfViewData[u].m_fRange > fMaximumRange) {
            fMaximumRange = m_xFieldOfViewData[u].m_fRange;
        }
    }
    return fMaximumRange;
}
// match: 0x014B9650
// Sniper2_Knowledge_Settings::GetVisionThreatCanSeeThreshold
float Sniper2_Knowledge_Settings::GetVisionThreatCanSeeThreshold() const
{
    float fThreshold = 100.0f;
    if (m_pxVisionBlueprint != NULL) {
        fThreshold = m_pxVisionBlueprint->GetParameterAsFloat(0xCA199AC0, 1.0f);
    }

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {
        const float fCanSeeThreatThresholdScale = pxAIDiff->GetParameterAsFloat(0xF266935C, 1.0f);
        fThreshold *= fCanSeeThreatThresholdScale;
    }

    return fThreshold;
}
// match: 0x014B9720
// Sniper2_Knowledge_Settings::GetVisionThreatCanSeeTimer
float Sniper2_Knowledge_Settings::GetVisionThreatCanSeeTimer() const
{
    float fTimer = fDEFAULT_VISION_TIMER;
    if (m_pxVisionBlueprint != NULL) {
        fTimer = m_pxVisionBlueprint->GetParameterAsFloat(0x2666301A, fDEFAULT_VISION_TIMER);
    }

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {
        const float fCanSeeThreatTimerScale = pxAIDiff->GetParameterAsFloat(0x430E7F42, 1.0f);
        fTimer *= fCanSeeThreatTimerScale;
    }

    return fTimer;
}

// match: 0x014B97F0
// Sniper2_Knowledge_Settings::GetVisionCurrentTargetRange
float Sniper2_Knowledge_Settings::GetVisionCurrentTargetRange() const
{
    float fDistance = dbg_fDistanceForMagicCurrentTargetKnowledge;
    if (m_pxVisionBlueprint != NULL) {
        fDistance = m_pxVisionBlueprint->GetParameterAsFloat(0x076246AE, dbg_fDistanceForMagicCurrentTargetKnowledge);
    }
    return fDistance;
}

// match: 0x014B9880
// Sniper2_Knowledge_Settings::GetLightLevelMinThreshold
float Sniper2_Knowledge_Settings::GetLightLevelMinThreshold() const
{
    float fLightLevelMinThreshold = 0.1f;
    if (m_pxVisionBlueprint != NULL) {
        fLightLevelMinThreshold = m_pxVisionBlueprint->GetParameterAsFloat(0x1C9EFC19, 0.1f);
    }
    return fLightLevelMinThreshold;
}

// match: 0x014B9910
// Sniper2_Knowledge_Settings::GetLightLevelMaxThreshold
float Sniper2_Knowledge_Settings::GetLightLevelMaxThreshold() const
{
    float fLightLevelMaxThreshold = 2.0f;
    if (m_pxVisionBlueprint != NULL) {
        fLightLevelMaxThreshold = m_pxVisionBlueprint->GetParameterAsFloat(0x0057D147, 2.0f);
    }
    return fLightLevelMaxThreshold;
}

// match: 0x014B99A0
// Sniper2_Knowledge_Settings::GetLightLevelExponent
float Sniper2_Knowledge_Settings::GetLightLevelExponent() const
{
    float fLightLevelExponent = 0.5f;
    if (m_pxVisionBlueprint != NULL) {
        fLightLevelExponent = m_pxVisionBlueprint->GetParameterAsFloat(0x20959C6F, 0.5f);
    }
    return fLightLevelExponent;
}

// match: 0x014B9A30
// Sniper2_Knowledge_Settings::GetLightLevelScoreDifference
float Sniper2_Knowledge_Settings::GetLightLevelScoreDifference() const
{
    float fLightLevelScoreDifference = 3.0f;
    if (m_pxVisionBlueprint != NULL) {
        fLightLevelScoreDifference = m_pxVisionBlueprint->GetParameterAsFloat(0xCDB64B8F, 3.0f);
    }
    return fLightLevelScoreDifference;
}

// match: 0x014B9AC0
// Sniper2_Knowledge_Settings::GetLightLeveTimerModifier
float Sniper2_Knowledge_Settings::GetLightLeveTimerModifier() const
{
    float fLightLeveTimerModifier = 0.2f;
    if (m_pxVisionBlueprint != NULL) {
        fLightLeveTimerModifier = m_pxVisionBlueprint->GetParameterAsFloat(0xCDB64B8F, 0.2f);
    }
    return fLightLeveTimerModifier;
}












// match: 0x014B9B50
// Sniper2_Knowledge_Settings::GetScoreForMovement
float Sniper2_Knowledge_Settings::GetScoreForMovement() const
{
    float fScore = 0.0f;
    if (m_pxVisionBlueprint != NULL) {
        fScore = m_pxVisionBlueprint->GetParameterAsFloat(0x5642F88B, 0.0f);
    }
    return fScore;
}

// match: 0x014B9BE0
// Sniper2_Knowledge_Settings::GetScoreForDistance
float Sniper2_Knowledge_Settings::GetScoreForDistance(unsigned int uVisionCone, float fDistance) const
{
    float fScore = 0.0f;
    if (m_pxVisionBlueprint != NULL) {
        if (uVisionCone < m_xFieldOfViewData.GetSize() && m_xFieldOfViewData[uVisionCone].m_fRange > fDistance) {
            const float fParametric = (m_xFieldOfViewData[uVisionCone].m_fRange - fDistance) / m_xFieldOfViewData[uVisionCone].m_fRange;
            fScore = m_xFieldOfViewData[uVisionCone].m_fDistanceScore * fParametric;
        }
    }
    return fScore;
}












// match: 0x014B9D00
// Sniper2_Knowledge_Settings::GetScoreForCover
float Sniper2_Knowledge_Settings::GetScoreForCover() const
{
    float fScore = 0.0f;
    if (m_pxVisionBlueprint != NULL) {
        fScore = m_pxVisionBlueprint->GetParameterAsFloat(0x1A10C95B, 0.0f);
    }
    return fScore;
}

// match: 0x014B9D90
// Sniper2_Knowledge_Settings::GetScoreForStanding
float Sniper2_Knowledge_Settings::GetScoreForStanding() const
{
    float fScore = 0.0f;
    if (m_pxVisionBlueprint != NULL) {
        fScore = m_pxVisionBlueprint->GetParameterAsFloat(0xAAAE3428, 0.0f);
    }
    return fScore;
}

// match: 0x014B9E20
// Sniper2_Knowledge_Settings::GetScoreForCrouched
float Sniper2_Knowledge_Settings::GetScoreForCrouched() const
{
    float fScore = 0.0f;
    if (m_pxVisionBlueprint != NULL) {
        fScore = m_pxVisionBlueprint->GetParameterAsFloat(0xDB14F3B5, 0.0f);
    }
    return fScore;
}

// match: 0x014B9EB0
// Sniper2_Knowledge_Settings::GetScoreForProne
float Sniper2_Knowledge_Settings::GetScoreForProne() const
{
    float fScore = 0.0f;
    if (m_pxVisionBlueprint != NULL) {
        fScore = m_pxVisionBlueprint->GetParameterAsFloat(0x1AC93EC8, 0.0f);
    }
    return fScore;
}

// match: 0x014B9F40
// Sniper2_Knowledge_Settings::GetRangeForSoundType
float Sniper2_Knowledge_Settings::GetRangeForSoundType(unsigned int uSoundType) const
{
    float fRange = 0.0f;
    if (m_pxHearingBlueprint != NULL) {
        switch (uSoundType) {
        case AXON_SOUND_TYPE_FOOTSTEP:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0x4795F9CB, 0.0f);
            break;
        case AXON_SOUND_TYPE_GUNFIRE:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0xA476A3C5, 0.0f);
            break;
        case AXON_SOUND_TYPE_RICOCHET:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0xD3F6A0C8, 0.0f);
            break;
        case AXON_SOUND_TYPE_EXPLOSION:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0xE4D617A4, 0.0f);
            break;
        case SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0x715D7E9F, 0.0f);
            break;
        case SNIPER2_SOUND_TYPE_THROWN_OBJECT:
        case SNIPER2_SOUND_TYPE_GRENADE:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0xF8B6A098, 0.0f);
            break;
        case SNIPER2_SOUND_TYPE_SNIPER_FIRE:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0x267EFF38, 0.0f);
            break;
        case SNIPER2_SOUND_TYPE_SNIPER_RICOCHET:
            fRange = m_pxHearingBlueprint->GetParameterAsFloat(0x1B1BE8D5, 0.0f);
            break;
        case SNIPER2_SOUND_TYPE_ENVIRONMENTAL:
            fRange = LargeFloat;
            break;
        default:
            break;
        }

        const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
        if (pxAIDiff != NULL) {
            switch (uSoundType) {
            case AXON_SOUND_TYPE_FOOTSTEP:
            case SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP:
                {
                    const float fHearingFootstepScale = pxAIDiff->GetParameterAsFloat(0x96246A9C, 1.0f);
                    fRange *= fHearingFootstepScale;
                    break;
                }
            case AXON_SOUND_TYPE_GUNFIRE:
            case SNIPER2_SOUND_TYPE_SNIPER_FIRE:
                {
                    const float fHearingGunfireScale = pxAIDiff->GetParameterAsFloat(0x09AB08C8, 1.0f);
                    fRange *= fHearingGunfireScale;
                    break;
                }
            default:
                break;
            }
        }
    }
    return fRange;
}








































// match: 0x014BA270
// Sniper2_Knowledge_Settings::GetMaxAgeForVision
float Sniper2_Knowledge_Settings::GetMaxAgeForVision() const
{
    float fMaxAge = LargeFloat;
    if (m_pxVisionBlueprint != NULL) {
        fMaxAge = m_pxVisionBlueprint->GetParameterAsFloat(0x1003D031, LargeFloat);
    }

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {
        fMaxAge *= pxAIDiff->GetParameterAsFloat(0xCE0EB98D, 1.0f);
    }

    return fMaxAge;
}


// match: 0x014BA330
// Sniper2_Knowledge_Settings::GetMaxAgeForHearing
float Sniper2_Knowledge_Settings::GetMaxAgeForHearing() const
{
    float fMaxAge = 30.0f;
    if (m_pxHearingBlueprint != NULL) {
        fMaxAge = m_pxHearingBlueprint->GetParameterAsFloat(0x1003D031, 30.0f);
    }

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {
        fMaxAge *= pxAIDiff->GetParameterAsFloat(0xCE0EB98D, 1.0f);
    }

    return fMaxAge;
}




// match: 0x014BA3F0
// Sniper2_Knowledge_Settings::GetMaxAgeForTouch
float Sniper2_Knowledge_Settings::GetMaxAgeForTouch() const
{
    float fMaxAge = 240.0f;
    if (m_pxTouchBlueprint != NULL) {
        fMaxAge = m_pxTouchBlueprint->GetParameterAsFloat(0x1003D031, 240.0f);
    }

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {
        fMaxAge *= pxAIDiff->GetParameterAsFloat(0xCE0EB98D, 1.0f);
    }

    return fMaxAge;
}




// match: 0x014BA4B0
// Sniper2_Knowledge_Settings::GetTimeToTestForRecentShots
float Sniper2_Knowledge_Settings::GetTimeToTestForRecentShots() const
{
    float fTimeToTest = 32.0f;
    if (m_pxHearingBlueprint != NULL) {
        fTimeToTest = m_pxHearingBlueprint->GetParameterAsFloat(0x40A73D9D, 32.0f);
    }
    return fTimeToTest;
}

// match: 0x014BA540
// Sniper2_Knowledge_Settings::GetInitiallyAlertedMaxNumShots
int Sniper2_Knowledge_Settings::GetInitiallyAlertedMaxNumShots() const
{
    int iNumShots = 0;
    const Asura_Blueprint *pxInitialAlertBP = GetInitialAlertBlueprint();
    if (pxInitialAlertBP != NULL) {
        iNumShots = pxInitialAlertBP->GetParameterAsInt(0x05C81E57, 0);
    }

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {
        iNumShots += pxAIDiff->GetParameterAsInt(0x31F1139D, 0);
    }

    return iNumShots;
}

// match: 0x014BA5F0
// Sniper2_Knowledge_Settings::GetDistanceForInitiallyAlertedCloseShotRange
float Sniper2_Knowledge_Settings::GetDistanceForInitiallyAlertedCloseShotRange() const
{
    float fDistanceForCloseRangeShot = 20.0f;
    const Asura_Blueprint *pxInitialAlertBP = GetInitialAlertBlueprint();
    if (pxInitialAlertBP != NULL) {
        fDistanceForCloseRangeShot = pxInitialAlertBP->GetParameterAsFloat(0xF6B09A10, 20.0f);
    }
    return fDistanceForCloseRangeShot;
}

// match: 0x014BA680
// Sniper2_Knowledge_Settings::GetProbabilityOfInitiallyAlertedExit
float Sniper2_Knowledge_Settings::GetProbabilityOfInitiallyAlertedExit(int iNumShots) const
{
    float fProbability = 1.0f;
    int iMaxNumShots = GetInitiallyAlertedMaxNumShots();
    if (iNumShots > iMaxNumShots || iMaxNumShots == 0) {
        return fProbability;
    }
    if (iNumShots == 0) {
        return 0.0f;
    }
    const Asura_Blueprint *pxInitialAlertBP = GetInitialAlertBlueprint();
    if (pxInitialAlertBP != NULL) {
        unsigned int uGraphHash = pxInitialAlertBP->GetParameterAsHash(0x42E2DFEA, 0u);
        Asura_Graph<float> *pxGraph = Asura_Blueprint_System::GetGraph<float>(3112u, uGraphHash);
        if (pxGraph != NULL) {
            float fParametric = (static_cast<float>(iNumShots) - 1.0f) / static_cast<float>(iMaxNumShots);
            fProbability = pxGraph->GetValueAtTime(fParametric);
        }
    }
    return fProbability;
}
// match: 0x014BA7A0
// Sniper2_Knowledge_Settings::ShouldIgnoreDeadBodies
bool Sniper2_Knowledge_Settings::ShouldIgnoreDeadBodies() const
{
    const Asura_Blueprint *pxActorBP = GetActorBlueprint();
    if (pxActorBP != NULL) {
        return pxActorBP->GetParameterAsBool(0x4E583FF6, false);
    }
    return false;
}
// match: 0x014BA820
// Sniper2_Knowledge_Settings::GetKnowledgePropagationTime
float Sniper2_Knowledge_Settings::GetKnowledgePropagationTime() const
{
    float fTime = s_fDEFAULT_KNOWLEDGE_PROPAGATION_TIME;
    const Asura_Blueprint *pxActorBP = GetActorBlueprint();
    if (pxActorBP != NULL) {
        fTime = pxActorBP->GetParameterAsFloat(0x1D7D63E7, s_fDEFAULT_KNOWLEDGE_PROPAGATION_TIME);
    }
    return fTime;
}

// match: 0x014BA8B0
// Sniper2_Knowledge_Settings::GetInitialAlertBlueprint
const Asura_Blueprint *Sniper2_Knowledge_Settings::GetInitialAlertBlueprint() const
{
    const Asura_Blueprint *pxActorBP = GetActorBlueprint();
    if (pxActorBP != NULL) {
        unsigned int uBlueprintHash = pxActorBP->GetParameterAsHash(0xF576FB10, 0u);
        return Asura_Blueprint_System::GetBlueprintByHashID(3112u, uBlueprintHash);
    }
    return NULL;
}



// match: 0x014BA940
// Sniper2_Knowledge_Settings::UpdateVisionCones
void Sniper2_Knowledge_Settings::UpdateVisionCones(Asura_Collection_Vector<Sniper2_AI_FOV_Data> &xCollection)
{
    if (m_pxVisionBlueprint != NULL) {
        unsigned int uNumberOfCones = 0;
        while (true) {
            Asura_StringBuffer<64> xRangeParam("Cone.%02d.Range", ASURA_FORMATSTRING, uNumberOfCones);
            Asura_Parameter *pxParam = m_pxVisionBlueprint->GetParameterByHashID(xRangeParam.GetHash(), true);
            if (pxParam != NULL) {
                ++uNumberOfCones;
            } else {
                break;
            }
        }

        xCollection.Clear();
        if (xCollection.GetCapacity() < uNumberOfCones) {
            xCollection.Reserve(uNumberOfCones);
        }
        xCollection.Assign(uNumberOfCones, Sniper2_AI_FOV_Data());

        float fVisionConeRangeScale = 1.0f;
        const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
        if (pxAIDiff != NULL) {
            fVisionConeRangeScale = pxAIDiff->GetParameterAsFloat(0x523CD378, 1.0f);
        }

        for (unsigned int u = 0; u < uNumberOfCones; ++u) {
            Asura_StringBuffer<64> xRangeParam("Cone.%02d.Range", ASURA_FORMATSTRING, u);
            Asura_StringBuffer<64> xFovXParam("Cone.%02d.Angle.Horizontal", ASURA_FORMATSTRING, u);
            Asura_StringBuffer<64> xFovYUpParam("Cone.%02d.Angle.Vertical.Up", ASURA_FORMATSTRING, u);
            Asura_StringBuffer<64> xFovYDownParam("Cone.%02d.Angle.Vertical.Down", ASURA_FORMATSTRING, u);
            Asura_StringBuffer<64> xScoreParam("Cone.%02d.Range.Score", ASURA_FORMATSTRING, u);

            xCollection[u].m_fRange = m_pxVisionBlueprint->GetParameterAsFloat(xRangeParam.GetHash(), 0.0f);
            xCollection[u].m_fRange *= fVisionConeRangeScale;

            float fHalfXRadians = Asura_Maths::DegToRad(m_pxVisionBlueprint->GetParameterAsFloat(xFovXParam.GetHash(), 0.0f)) / 2.0f;
            float fYUpRadians = Asura_Maths::DegToRad(m_pxVisionBlueprint->GetParameterAsFloat(xFovYUpParam.GetHash(), 0.0f));
            float fYDownRadians = Asura_Maths::DegToRad(m_pxVisionBlueprint->GetParameterAsFloat(xFovYDownParam.GetHash(), 0.0f));

            xCollection[u].m_fDistanceScore = m_pxVisionBlueprint->GetParameterAsFloat(xScoreParam.GetHash(), 0.0f);

            xCollection[u].m_fHalfFovX = fHalfXRadians;
            xCollection[u].m_fFovYUp = fYUpRadians;
            xCollection[u].m_fFovYDown = fYDownRadians;

            xCollection[u].m_fTanFovX = Asura_Maths::Tangent(fHalfXRadians);
            xCollection[u].m_fTanFovYUp = Asura_Maths::Tangent(fYUpRadians);
            xCollection[u].m_fTanFovYDown = Asura_Maths::Tangent(fYDownRadians);
        }
    }
}












// match: 0x014BB0A0
// Sniper2_Knowledge_Settings::GetActorBlueprint
const Asura_Blueprint *Sniper2_Knowledge_Settings::GetActorBlueprint() const
{
    const Asura_ServerEntity_PhysicalObject *pxPhysObject = Asura_ServerEntity_PhysicalObject::FindEntity(GetBrain().GetOwnerGuid());
    if (pxPhysObject != NULL) {
        return pxPhysObject->GetBlueprint();
    } else {
        return NULL;
    }
}



// match: 0x014BB170
// Sniper2_Knowledge_Settings::GetAlertState
SNIPER2_AI_ALERT_STATE Sniper2_Knowledge_Settings::GetAlertState() const
{
    const Axon_Project_Brain &xBrain = static_cast<const Axon_Project_Brain &>(GetBrain());
    SNIPER2_AI_ALERT_STATE eState = xBrain.GetAlertState();
    if (xBrain.GetInitiallyAlerted()) {
        eState = SNIPER2_ALERT_STATE_ALERT;
    }
    return eState;
}

// match: 0x014BB1F0
// Sniper2_Knowledge_Settings::GetSettingsBlueprint
const Asura_Blueprint *Sniper2_Knowledge_Settings::GetSettingsBlueprint(Axon_Sense_Type eSense, SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const
{
    switch (eSense) {
    case AXON_SENSE_TYPE_VISION:
        return GetVisionSettingsBlueprint(eState, pxActorBlueprint);
    case AXON_SENSE_TYPE_HEARING:
        return GetHearingSettingsBlueprint(eState, pxActorBlueprint);
    case AXON_SENSE_TYPE_TOUCH:
        return GetTouchSettingsBlueprint(eState, pxActorBlueprint);
    default:
        break;
    }
    return NULL;
}










// match: 0x014BB2B0
// Sniper2_Knowledge_Settings::GetVisionSettingsBlueprint
const Asura_Blueprint *Sniper2_Knowledge_Settings::GetVisionSettingsBlueprint(SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const
{
    if (pxActorBlueprint == NULL) {
        return NULL;
    }

    unsigned int uParameterID = 0;
    switch (eState) {
    case SNIPER2_ALERT_STATE_PASSIVE:
        uParameterID = 0xCDB1A9A7;
        break;
    case SNIPER2_ALERT_STATE_SUSPICIOUS:
        uParameterID = 0xA847B0DD;
        break;
    case SNIPER2_ALERT_STATE_ALERT:
        uParameterID = 0xCFFD63DC;
        break;
    case SNIPER2_ALERT_STATE_AGGRESSIVE:
        uParameterID = 0xE4B09184;
        break;
    default:
        break;
    }

    unsigned int uBlueprintHash = pxActorBlueprint->GetParameterAsHash(uParameterID, 0u);
    return Asura_Blueprint_System::GetBlueprintByHashID(3112u, uBlueprintHash);
}














// match: 0x014BB3A0
// Sniper2_Knowledge_Settings::GetHearingSettingsBlueprint
const Asura_Blueprint *Sniper2_Knowledge_Settings::GetHearingSettingsBlueprint(SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const
{
    if (pxActorBlueprint == NULL) {
        return NULL;
    }

    unsigned int uParameterID = 0;
    switch (eState) {
    case SNIPER2_ALERT_STATE_PASSIVE:
        uParameterID = 0xAFB280A7;
        break;
    case SNIPER2_ALERT_STATE_SUSPICIOUS:
        uParameterID = 0xE80379DD;
        break;
    case SNIPER2_ALERT_STATE_ALERT:
        uParameterID = 0x1A47FADC;
        break;
    case SNIPER2_ALERT_STATE_AGGRESSIVE:
        uParameterID = 0x246C5A84;
        break;
    default:
        break;
    }

    unsigned int uBlueprintHash = pxActorBlueprint->GetParameterAsHash(uParameterID, 0u);
    return Asura_Blueprint_System::GetBlueprintByHashID(3112u, uBlueprintHash);
}














// match: 0x014BB490
// Sniper2_Knowledge_Settings::GetTouchSettingsBlueprint
const Asura_Blueprint *Sniper2_Knowledge_Settings::GetTouchSettingsBlueprint(SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const
{
    if (pxActorBlueprint == NULL) {
        return NULL;
    }

    unsigned int uParameterID = 0;
    switch (eState) {
    case SNIPER2_ALERT_STATE_PASSIVE:
        uParameterID = 0x8E7D9032;
        break;
    case SNIPER2_ALERT_STATE_SUSPICIOUS:
        uParameterID = 0x98693A72;
        break;
    case SNIPER2_ALERT_STATE_ALERT:
        uParameterID = 0xEF177127;
        break;
    case SNIPER2_ALERT_STATE_AGGRESSIVE:
        uParameterID = 0xD4D21B19;
        break;
    default:
        break;
    }

    unsigned int uBlueprintHash = pxActorBlueprint->GetParameterAsHash(uParameterID, 0u);
    return Asura_Blueprint_System::GetBlueprintByHashID(3112u, uBlueprintHash);
}
























// match: 0x014BB580
void RenderFrustum(const Sniper2_AI_FOV_Data &xFOV, const Asura_Vector_3 &xPosition, const Asura_Quat &xQuat, const unsigned int uARGB)
{
    static const unsigned int uMAXVERTS = 6;
    Asura_Vector_3 xVerts[uMAXVERTS];
    xVerts[0] = Asura_Maths::ZeroVector3;

    float fSine, fCos;
    Asura_Maths::SinCos(xFOV.m_fHalfFovX, fSine, fCos);

    float fXOffset = fSine * xFOV.m_fRange;
    float fZOffset = fCos * xFOV.m_fRange;
    float fYUpOffset = Asura_Maths::Sine(xFOV.m_fFovYUp) * xFOV.m_fRange;
    float fYDownOffset = Asura_Maths::Sine(xFOV.m_fFovYDown) * xFOV.m_fRange;

    xVerts[1] = Asura_Vector_3(fXOffset, 0.0f, fZOffset);
    xVerts[2] = Asura_Vector_3(0.0f, -fYUpOffset, fZOffset);
    xVerts[3] = Asura_Vector_3(0.0f, fYDownOffset, fZOffset);
    xVerts[4] = Asura_Vector_3(-fXOffset, 0.0f, fZOffset);
    xVerts[5] = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xFOV.m_fRange;

    for (unsigned int u = 0; u < uMAXVERTS; ++u) {
        xVerts[u] = xQuat.RotateVector(xVerts[u]);
        xVerts[u] += xPosition;
    }

    Asura_Primitive_Render::DrawLineWorld(xVerts[0], xVerts[1], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[0], xVerts[2], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[0], xVerts[3], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[0], xVerts[4], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[1], xVerts[2], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[1], xVerts[3], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[2], xVerts[4], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[3], xVerts[4], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[1], xVerts[5], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[2], xVerts[5], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[3], xVerts[5], uARGB);
    Asura_Primitive_Render::DrawLineWorld(xVerts[4], xVerts[5], uARGB);
}





// match: 0x014BBAA0
// Sniper2_Knowledge_Settings::RenderFOV
void Sniper2_Knowledge_Settings::RenderFOV(Sniper2_ServerEntity_Actor *pxActorToRender, bool bAll, int iAlertStateToRender)
{
    if (pxActorToRender != NULL) {
        Asura_Primitive_Render::SetRenderParams(0.0f, 0u, true);

        Asura_Vector_3 xPosition = pxActorToRender->GetPosition();
        xPosition.y -= 2.0f;
        Asura_Matrix_3x3 xOrientation = pxActorToRender->GetOrientation();

        pxActorToRender->GetMarkerLocationFromHash(0x002FBC62, &xPosition, &xOrientation, true, -1, false);

        Asura_Vector_3 xForward(xOrientation.e13, xOrientation.e23, xOrientation.e33);
        xForward.Normalise();
        Asura_Maths::OrientationFromDirection(xOrientation, xForward);

        Asura_Quat xQuat;
        xQuat.FromMatrix(xOrientation);

        if (pxActorToRender->GetProjectBrain()) {
            if (pxActorToRender->GetProjectBrain()->GetKnowledgeSystem()) {
                Sniper2_Knowledge_Settings &xSettings = pxActorToRender->GetProjectBrain()->GetKnowledgeSystem()->m_xSettings;
                if (bAll) {
                    xSettings.m_pxVisionBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_VISION, SNIPER2_ALERT_STATE_PASSIVE, xSettings.GetActorBlueprint());
                    xSettings.UpdateVisionCones(xSettings.m_xFieldOfViewData);
                    xSettings.m_eLastVisionState = xSettings.GetAlertState();
                    for (unsigned int u = 0; u < xSettings.GetNumberOfVisionCones(); ++u) {
                        const Sniper2_AI_FOV_Data &xData = xSettings.GetVisionCone(u);
                        RenderFrustum(xData, xPosition, xQuat, s_aauFOVConeColour[SNIPER2_ALERT_STATE_PASSIVE][u]);
                    }

                    xSettings.m_pxVisionBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_VISION, SNIPER2_ALERT_STATE_SUSPICIOUS, xSettings.GetActorBlueprint());
                    xSettings.UpdateVisionCones(xSettings.m_xFieldOfViewData);
                    xSettings.m_eLastVisionState = xSettings.GetAlertState();
                    for (unsigned int v = 0; v < xSettings.GetNumberOfVisionCones(); ++v) {
                        const Sniper2_AI_FOV_Data &xData = xSettings.GetVisionCone(v);
                        RenderFrustum(xData, xPosition, xQuat, s_aauFOVConeColour[SNIPER2_ALERT_STATE_SUSPICIOUS][v]);
                    }

                    xSettings.m_pxVisionBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_VISION, SNIPER2_ALERT_STATE_AGGRESSIVE, xSettings.GetActorBlueprint());
                    xSettings.UpdateVisionCones(xSettings.m_xFieldOfViewData);
                    xSettings.m_eLastVisionState = xSettings.GetAlertState();
                    for (unsigned int w = 0; w < xSettings.GetNumberOfVisionCones(); ++w) {
                        const Sniper2_AI_FOV_Data &xData = xSettings.GetVisionCone(w);
                        RenderFrustum(xData, xPosition, xQuat, s_aauFOVConeColour[SNIPER2_ALERT_STATE_AGGRESSIVE][w]);
                    }
                } else {
                    xSettings.m_pxVisionBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_VISION, static_cast<SNIPER2_AI_ALERT_STATE>(iAlertStateToRender), xSettings.GetActorBlueprint());
                    xSettings.UpdateVisionCones(xSettings.m_xFieldOfViewData);
                    xSettings.m_eLastVisionState = static_cast<SNIPER2_AI_ALERT_STATE>(iAlertStateToRender);
                    for (unsigned int u = 0; u < xSettings.GetNumberOfVisionCones(); ++u) {
                        const Sniper2_AI_FOV_Data &xData = xSettings.GetVisionCone(u);
                        RenderFrustum(xData, xPosition, xQuat, s_aauFOVConeColour[iAlertStateToRender][u]);
                    }
                }
            }
        }
    }
}






































// match: 0x014BC130
// Sniper2_Knowledge_Settings::RenderSoundSpheres
void Sniper2_Knowledge_Settings::RenderSoundSpheres(Sniper2_ServerEntity_Actor *pxActorToRender, unsigned int uSoundType, int iAlertStateToRender)
{
    if (pxActorToRender != NULL) {
        Asura_Primitive_Render::SetRenderParams(0.0f, 0u, true);

        Asura_Vector_3 xPosition = pxActorToRender->GetPosition();
        xPosition.y -= 2.0f;

        pxActorToRender->GetMarkerLocationFromHash(0x002FBC62, &xPosition, NULL, true, -1, false);

        if (pxActorToRender->GetProjectBrain() && pxActorToRender->GetProjectBrain()->GetKnowledgeSystem()) {
            Sniper2_Knowledge_Settings &xSettings = pxActorToRender->GetProjectBrain()->GetKnowledgeSystem()->m_xSettings;
            if (iAlertStateToRender == SNIPER2_ALERT_STATE_NUM_ENTRIES) {
                xSettings.m_pxHearingBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_HEARING, SNIPER2_ALERT_STATE_PASSIVE, xSettings.GetActorBlueprint());
                xSettings.m_eLastHearingState = SNIPER2_ALERT_STATE_PASSIVE;
                float fRange = xSettings.GetRangeForSoundType(uSoundType);
                Asura_Primitive_Render::DrawSphereWorld(xPosition, fRange, 0xFF00FF00, 16u, 8u);

                xSettings.m_pxHearingBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_HEARING, SNIPER2_ALERT_STATE_SUSPICIOUS, xSettings.GetActorBlueprint());
                xSettings.m_eLastHearingState = SNIPER2_ALERT_STATE_SUSPICIOUS;
                fRange = xSettings.GetRangeForSoundType(uSoundType);
                Asura_Primitive_Render::DrawSphereWorld(xPosition, fRange, 0xFFFFFF00, 16u, 8u);

                xSettings.m_pxHearingBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_HEARING, SNIPER2_ALERT_STATE_AGGRESSIVE, xSettings.GetActorBlueprint());
                xSettings.m_eLastHearingState = SNIPER2_ALERT_STATE_AGGRESSIVE;
                fRange = xSettings.GetRangeForSoundType(uSoundType);
                Asura_Primitive_Render::DrawSphereWorld(xPosition, fRange, 0xFFFF0000, 16u, 8u);
            } else {
                xSettings.m_pxHearingBlueprint = xSettings.GetSettingsBlueprint(AXON_SENSE_TYPE_HEARING, static_cast<SNIPER2_AI_ALERT_STATE>(iAlertStateToRender), xSettings.GetActorBlueprint());
                xSettings.m_eLastHearingState = static_cast<SNIPER2_AI_ALERT_STATE>(iAlertStateToRender);
                float fRange = xSettings.GetRangeForSoundType(uSoundType);
                Asura_Primitive_Render::DrawSphereWorld(xPosition, fRange, 0xFF00FF00, 16u, 8u);
            }
        }
    }
}

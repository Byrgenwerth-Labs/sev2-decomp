#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Knowledge/SenseTypes/Axon_Sense_Types.h"
#include "Knowledge/Axon_Sense.h"
class Asura_Blueprint;
class Axon_Brain;
class Sniper2_ServerEntity_Actor;

// pdbx: 0xD82B, 32 bytes
class Sniper2_AI_FOV_Data {
public:




















    // match: 0x014BAFC0
    Sniper2_AI_FOV_Data()
        : m_fRange(0.0f)
        , m_fTanFovX(0.0f)
        , m_fTanFovYUp(0.0f)
        , m_fTanFovYDown(0.0f)
        , m_fDistanceScore(0.0f)
        , m_fHalfFovX(0.0f)
        , m_fFovYUp(0.0f)
        , m_fFovYDown(0.0f)
    {}
    /* 0x0000 */ float m_fRange;
    /* 0x0004 */ float m_fTanFovX;
    /* 0x0008 */ float m_fTanFovYUp;
    /* 0x000C */ float m_fTanFovYDown;
    /* 0x0010 */ float m_fDistanceScore;
    /* 0x0014 */ float m_fHalfFovX;
    /* 0x0018 */ float m_fFovYUp;
    /* 0x001C */ float m_fFovYDown;
};

// vtable: 0x019D4100
class Sniper2_Knowledge_Settings {
public:
    Sniper2_Knowledge_Settings(Axon_Brain &xBrain);
    virtual ~Sniper2_Knowledge_Settings(); // vtable +0x00
    void Update();







    // match: 0x014BC0D0
    unsigned int GetNumberOfVisionCones() const { return m_xFieldOfViewData.GetSize(); }
    const Sniper2_AI_FOV_Data &GetVisionCone(unsigned int uConeIndex) const;
    float GetMaximumVisionRange() const;
    float GetVisionThreatCanSeeThreshold() const;
    float GetVisionThreatCanSeeTimer() const;
    float GetVisionCurrentTargetRange() const;
    float GetLightLevelMinThreshold() const;
    float GetLightLevelMaxThreshold() const;
    float GetLightLevelExponent() const;
    float GetLightLevelScoreDifference() const;
    float GetLightLeveTimerModifier() const;
    float GetScoreForMovement() const;
    float GetScoreForDistance(unsigned int uVisionCone, float fDistance) const;
    float GetScoreForCover() const;
    float GetScoreForStanding() const;
    float GetScoreForCrouched() const;
    float GetScoreForProne() const;
    float GetRangeForSoundType(unsigned int uSoundType) const;
    float GetMaxAgeForVision() const;
    float GetMaxAgeForHearing() const;
    float GetMaxAgeForTouch() const;
    float GetTimeToTestForRecentShots() const;
    int GetInitiallyAlertedMaxNumShots() const;
    float GetDistanceForInitiallyAlertedCloseShotRange() const;
    float GetProbabilityOfInitiallyAlertedExit(int iNumShots) const;
    bool ShouldIgnoreDeadBodies() const;
    float GetKnowledgePropagationTime() const;
    static void RenderFOV(Sniper2_ServerEntity_Actor *pxActorToRender, bool bAll, int iAlertStateToRender);
    static void RenderSoundSpheres(Sniper2_ServerEntity_Actor *pxActorToRender, unsigned int uSoundType, int iAlertStateToRender);
protected:
    void UpdateVisionSettings();
    void UpdateHearingSettings();
    void UpdateTouchSettings();
    void UpdateVisionCones(Asura_Collection_Vector<Sniper2_AI_FOV_Data> &xCollection);














    // match: 0x014BB130
    const Axon_Brain &GetBrain() const { return m_xBrain; }
    const Asura_Blueprint *GetActorBlueprint() const;
    SNIPER2_AI_ALERT_STATE GetAlertState() const;
    const Asura_Blueprint *GetSettingsBlueprint(Axon_Sense_Type eSense, SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const;
    const Asura_Blueprint *GetVisionSettingsBlueprint(SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const;
    const Asura_Blueprint *GetHearingSettingsBlueprint(SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const;
    const Asura_Blueprint *GetTouchSettingsBlueprint(SNIPER2_AI_ALERT_STATE eState, const Asura_Blueprint *pxActorBlueprint) const;
    const Asura_Blueprint *GetInitialAlertBlueprint() const;
private:
    /* 0x0004 */ Axon_Brain &m_xBrain;
    /* 0x0008 */ Asura_Collection_Vector<Sniper2_AI_FOV_Data> m_xFieldOfViewData;
    /* 0x0018 */ const Asura_Blueprint *m_pxVisionBlueprint;
    /* 0x001C */ const Asura_Blueprint *m_pxHearingBlueprint;
    /* 0x0020 */ const Asura_Blueprint *m_pxTouchBlueprint;
    /* 0x0024 */ SNIPER2_AI_ALERT_STATE m_eLastVisionState;
    /* 0x0028 */ SNIPER2_AI_ALERT_STATE m_eLastHearingState;
    /* 0x002C */ SNIPER2_AI_ALERT_STATE m_eLastTouchState;
    static float s_fDEFAULT_KNOWLEDGE_PROPAGATION_TIME;
};

#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Sniper2_Enums.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Asura_HashedList.h"
class Asura_Blueprint;
class Asura_ClientEntity_Objective;
class Asura_Skin_Instance;
class Asura_Vector_2;
class Asura_Vector_3;
class Enemy_Description;
class Sniper2_ClientEntity_Actor;
class Sniper2_ClientEntity_ObjectiveMarker;
class Sniper2_ClientEntity_PhysicalObject;
class Sniper2_Message_Incoming_Wave_Description;

































// pdbx: 0x24759, 4 bytes
class Sniper2_Collection_RenderedObjectives {
public:
    class Sniper2_Rendered_Objective {
    public:

        // match: 0x01701060
        Sniper2_Rendered_Objective() : m_uAsuraObjective(999u), m_uObjectiveNumber(0u) { m_fDisplay_LifeSpan = 0.0f; m_bIsUpdatingTimer = false; }
        bool Render() const;
        bool operator==(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xOtherObjective) const;
        /* 0x0000 */ unsigned int m_uAsuraObjective;
        /* 0x0004 */ unsigned int m_uObjectiveNumber;
        /* 0x0008 */ unsigned int m_uState;
        /* 0x000C */ unsigned int m_uCurrentValue;
        /* 0x0010 */ float m_fDisplay_LifeSpan;
        /* 0x0014 */ bool m_bIsUpdatingTimer;
        /* 0x0015 */ bool m_bNewObjective;
        /* 0x0016 */ bool m_bObjectiveUpdated;
        /* 0x0017 */ bool m_bRemoved;
    };



    // match: 0x01708650
    Sniper2_Collection_RenderedObjectives() { m_fCurrentOffset = 0.0f; }
    // match: 0x017087B0
    ~Sniper2_Collection_RenderedObjectives() { s_xObjectivesRenderList.Release(); }
    void Reserve(unsigned int uCapacity);
    void Clear();
    void Release();
    // match: 0x016F8A80
    unsigned int GetNumberOfRenderedObjectives() const { return s_xObjectivesRenderList.GetSize(); }
    // match: 0x016F61E0
    unsigned int GetMaximumRenderedObjectives() const { return s_xObjectivesRenderList.GetCapacity(); }
    void UpdateRenderedObjective();
    void AddRenderedObjective(const Asura_ClientEntity_Objective *pxObjective, int (__cdecl *pfnComparison)(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &, const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &), bool bNewObjective, bool bUpdated);
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *FindRenderedObjective(int iIndex) const;
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *FindRenderedObjective(unsigned int uGuid) const;
    bool FindAndEraseRenderedObjective(const unsigned int uGuid);
    bool FindAndEraseRenderedObjective(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxObjective);
    void ResetTimerAtIndex(unsigned int uObjectiveIndex);
    bool CanRenderObjectives();



    // match: 0x016F4A50
    static unsigned int GetCurrentBreadcrumb() { return s_uCurrentBreadcrumb; }
    // match: 0x016F4A90
    static void SetCurrentBreadcrumb(unsigned int uBreadcrumb) { s_uCurrentBreadcrumb = uBreadcrumb; }
    // match: 0x016F4AD0
    static unsigned int GetCurrentObjective() { return s_uCurrentObjective; }
    // match: 0x016F4B10
    static void SetCurrentObjective(unsigned int uObjective) { s_uCurrentObjective = uObjective; }
    // match: 0x016F4B50
    float GetCurrentOffset() const { return m_fCurrentOffset; }
private:
    static Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> s_xObjectivesRenderList;
    static unsigned int s_uCurrentBreadcrumb;
    static unsigned int s_uCurrentObjective;
    /* 0x0000 */ float m_fCurrentOffset;
};





// pdbx: 0x23563, 1 bytes
class Sniper2_HUD_ShotScoreTracker {
    friend class Sniper2_Actor_HUDHandler; // guess: HUDHandler reads s_xQualifiedShotResult without the getter
public:
    enum ShotLocation {
        SL_INVALID = 0,
        SL_HEAD = 1,
        SL_VITAL_ORGAN = 2,
        SL_GRENADE = 3,
    };
    class Shot {
    public:

        // match: 0x01708720
        Shot() { m_fScore = 0.0f; m_fDistance = 0.0f; m_fMovementSpeed = 0.0f; m_eShotLocation = SL_INVALID; m_uVictomCount = 0u; }
        void Reset();
        /* 0x0000 */ float m_fScore;
        /* 0x0004 */ float m_fDistance;
        /* 0x0008 */ float m_fMovementSpeed;
        /* 0x000C */ Sniper2_HUD_ShotScoreTracker::ShotLocation m_eShotLocation;
        /* 0x0010 */ unsigned int m_uVictomCount;
    };
    static void Reset();
    static void Update();




    // match: 0x016F9FE0
    static const Sniper2_HUD_ShotScoreTracker::Shot *GetQualifiedShotResult() { return &s_xQualifiedShotResult; }
    // match: 0x016F39A0
    static void SetMovementSpeedThreshold(float fThreshold) { s_fMovementSpeedThreshold = fThreshold; }
    // match: 0x016F39E0
    static void SetShotThreshold(float fThreshold) { s_fDistanceThreshold = fThreshold; }
    // match: 0x016D45C0
    static void TrackDistanceShot(const float fDistance) { s_xPendingShotResult.m_fDistance = fDistance; }
    // match: 0x016D4600
    static void TrackMovingTargetShot(const float fSpeed) { s_xPendingShotResult.m_fMovementSpeed = fSpeed; }
    // match: 0x016D4640
    static void TrackShotLocationShot(Sniper2_HUD_ShotScoreTracker::ShotLocation eShotLocation) { s_xPendingShotResult.m_eShotLocation = eShotLocation; }
    // match: 0x016D4680
    static void TrackMultiKillShot(const unsigned int uVictimCount) { s_xPendingShotResult.m_uVictomCount = uVictimCount; }
    static void QualifyShot(const float fScore);
    static const wchar_t *GetMovingTargetString(const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot);
    static const wchar_t *GetStringFromShotLocation(const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot);
    static const wchar_t *GetMuliKillString();
    static void GetQualifiedShotString(wchar_t *szString, const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot);
private:
    static Sniper2_HUD_ShotScoreTracker::Shot s_xQualifiedShotResult;
    static Sniper2_HUD_ShotScoreTracker::Shot s_xPendingShotResult;
    static float s_fDisplayTimer;
    static float s_fDistanceThreshold;
    static float s_fMovementSpeedThreshold;
    static const unsigned int s_uSNIPER2_PAGE_HASH_SHOT_SCORE_TEXT_PAGE;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET_SPECIAL;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MULTI_KILL;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_KILL;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_HEAD;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_VITAL;
    static const unsigned int s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_DETONATION;
    static const unsigned int s_uShotLocationTextIDs[];
};









































// vtable: 0x01A0535C
class Sniper2_Actor_HUDHandler {
public:
    struct AimHelperEntity;
    struct Sniper2_Hit_Indicator;
    struct AimHelperEntity {
        /* 0x0000 */ Asura_Vector_2 m_xScreenPos;
        /* 0x0008 */ unsigned int m_uGuid;
        /* 0x000C */ float m_fActiveFactor;
        /* 0x0010 */ bool m_bPrimary;
    };
    struct Sniper2_Hit_Indicator {
        /* 0x0000 */ unsigned int m_xAttacker;
        /* 0x0004 */ float m_fDamageAngle;
        /* 0x0008 */ float m_fHitIndicatorLifeTimer;
    };
    Sniper2_Actor_HUDHandler(const Sniper2_ClientEntity_Actor &xClient);
private:
    Sniper2_Actor_HUDHandler(const Sniper2_Actor_HUDHandler &);
public:
    virtual ~Sniper2_Actor_HUDHandler(); // vtable +0x00
    void Update();
    void UpdateAIMReticule();
    void UpdateGrenadeIndicator();
    void UpdateHeartRate();
    void UpdateAimingAid();
    void UpdateIncapacitationAndResuscitation();
    void UpdateHitIndicator();
    void UpdateNearMissIndicator();
    void UpdateWind();
    unsigned int UpdateAwarenessMeterColour(const Sniper2_ClientEntity_PhysicalObject &xAttacker, float fMaxVisionTimer);
    void Render();
    void RenderAimingAid() const;
    void RenderAwarenessMeter();
    void RenderBuddyPosition();
    void SetCanNotChangeStance(unsigned int uStance);
    void SetStance(unsigned int uStance);
    void Reset();
    bool OpenRewardPopup(const wchar_t *wszName, float fProgress, float fTarget);
    bool OpenRewardPopup(const wchar_t *wszName, unsigned int uProgress, unsigned int uTarget);
    Asura_Vector_2 GetScreenCoordinatesFrom3DPosition(Asura_Vector_3 &xTargetPosition) const;
    static bool IsHUDEnabled();
    static void SetHUDEnabled(const bool bSet, GUIMENU_ID uHUDPageToOpen);
    static bool CanEnableHUD();
    static void SetInScope(bool bInScope);
    static void SetInBinoculars(bool bInBinoculars);
    static void UpdatePlayerKillsTicker(const unsigned int uCurrentKills);
    static void SetActionPromptIndex(unsigned int uIndex, unsigned int uCoverIndex);
    static const Asura_Blueprint *GetVisualSettingsBlueprint(const unsigned int uItemHash);
    static void AddConsoleCmds();
    static void AddConsoleVars();
    static bool ConsoleCmd_HeartRate(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ExplosiveTimer(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RemainingAmmo(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RemainingAmmoInClip(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RemainingItems(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ItemName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_ItemImage(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_WeaponName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderAwarenessMeter(bool bHelp);
    static bool ConsoleCmd_UpdateAwarenessMeter(bool bHelp);
    static bool ConsoleCmd_RenderObjectiveIndicator(bool bHelp);
    static bool ConsoleCmd_RenderBuddyPosition(bool bHelp);
    static bool ConsoleCmd_RenderTagIndicators(bool bHelp);
    static bool ConsoleCmd_PopulateRewardPopupName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_PopulateRewardPopupProgress(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderRewardPopup(bool bHelp);
    static bool ConsoleCmd_PopulateProgressBarImage(bool bHelp);
    static bool ConsoleCmd_PopulateProgressBarText(bool bHelp);
    static bool ConsoleCmd_RenderCoopAmmoIndicators(bool bHelp);
    static bool ConsoleCmd_RenderWaveDescriptionImage(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderWaveDescriptionCount(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_CanDisplayEnemyDescription(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_DisplayRemainingEnemies(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderBleedoutTimer(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderBleedoutText(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderWeaponInSlot(unsigned int uValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderShotScoreInfo(bool bHelp);
    static bool ConsoleCmd_RenderShotScore(bool bHelp);
    static bool ConsoleCmd_RenderGrenadeIndicator(bool bHelp);
    void RenderScopeHitIndicators();
    static bool ConsoleCmd_RenderObjectiveTimer(int iValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderObjectiveInfo(int iValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_CanRenderObjectiveInfoForHUD(int iValue, bool bInterrogate, bool bHelp);
    static bool Visibility_ObjectiveIsTimed(int iValue, bool bInterrogate, bool bHelp);
    static void HandleObjectiveChanged(const Asura_ClientEntity_Objective *pxObjective, bool bCreated, unsigned int uCurrentState, unsigned int uPreviousState, unsigned int uCurrentValue, unsigned int uPreviousValue);
    static void HandleObjectiveTimerChanges(const Asura_ClientEntity_Objective *pxObjective, bool bStarted);
    static void UpdateMarkerPositions(Sniper2_ClientEntity_ObjectiveMarker &xMarker);
    void RenderObjectiveIndicator();
    static int SortObjective(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xObjective1, const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xObjective2);
    static void SetDisplayConditionFor3DPointers(bool);
    static void RegisterObjectiveInfoForDisplay();
    static void SetObjectiveInfoDisplayConditions(bool bDisplayUntilListIsEmpty);
    static bool GetIsDeathFadeEnded();
    static bool GetIsInDeathFade();
    void RegisterHit(const unsigned int xAttacker);
    void RegisterNearMiss(const Asura_Vector_3 &xPos);
    float GetWindSpeed();
    static bool GetIsScopeHitIndicatorActive();
    static bool GetIsHitIndicatorActive();



    // match: 0x01682650
    static void SetIsHitIndicatorActive(const bool bHit) { s_bHitIndicatorActive = bHit; }
    static float GetPlayerFacingAngle();
    static unsigned int GetNumberOfObjectives();
    Asura_ClientEntity_Objective *FindObjectiveByIndex(unsigned int uIndex) const;
    static float GetMaxVisionTimerForAI(const Sniper2_ClientEntity_PhysicalObject &xAttacker);



    // match: 0x01521A00
    static void ShowSearchProgressBar(bool bPlacingPart) { s_bDisplaySearchProgressBar = true; s_bIsPlacingPart = bPlacingPart; }
    // match: 0x01521B90
    static void HideSearchProgressBar() { s_bDisplaySearchProgressBar = false; }
    // match: 0x01521A50
    static void SetSearchProgress(float fProgress) { s_fSearchProgress = fProgress; }
    // match: 0x01521BD0
    static void SetCarryingPart(bool bCarrying) { s_bCarryingPart = bCarrying; }
    // match: 0x01521A90
    static bool IsCarryingPart() { return s_bCarryingPart; }
    // match: 0x0154BFE0
    static void DisplayWeaponsAndAmmo() { if (s_pxHUDHandler != NULL) { s_bDisplayWeaponsAndAmmo = true; s_fWeaponsAndAmmoDisplayTimer = 0.0f; } }



    // match: 0x01709560
    static bool IsDisplayingWeaponsAndAmmo()
    {
        if (s_pxHUDHandler != NULL)
        {
            return s_bDisplayWeaponsAndAmmo;
        }

        return false;
    }
    // match: 0x01713A10
    static void DisplayNextItemModifier(bool bDisplay)
    {
        if (s_pxHUDHandler != NULL)
        {
            s_bDisplayNextItemModifier = bDisplay;
        }
    }
    // match: 0x01713A60
    static void DisplayPreviousItemModifier(bool bDisplay)
    {
        if (s_pxHUDHandler != NULL)
        {
            s_bDisplayPreviousItemModifier = bDisplay;
        }
    }
    // match: 0x016FE330
    static void DisplayRifleModifier(bool bDisplay)
    {
        if (s_pxHUDHandler != NULL)
        {
            s_bDisplayRifleModifier = bDisplay;
        }
    }
    // match: 0x016FE380
    static void DisplayWeaponModifier(bool bDisplay)
    {
        if (s_pxHUDHandler != NULL)
        {
            s_bDisplayWeaponModifier = bDisplay;
        }
    }
    static bool AllowNoiseLevelForTagsOnly();

    // match: 0x0143D050
    static void AllowPulseOfCurrentNoise()
    {
        if (s_pxHUDHandler != NULL)
        {
            s_bPulseCurrentNoise = true;
        }
    }
    static void EnableNoiseMeterSoundMasking(bool bMask);
    static void DisplayPetalGraph(const unsigned int uHighlightedWeaponHash);


    // match: 0x01700D00
    static float GetObjectivesDisplayTimer() { return s_fObjectivesDisplayTimer; }
    float CalculateHitAngle(unsigned int uAttackerGuid, unsigned int uAttackedGuid);
    float GetRewardPopupTimer() const;

    // match: 0x016F4B90
    static void SetObjectiveOffset(float fOffset)
    {
        if (s_pxHUDHandler != NULL)
        {
            s_fObjectiveOffset = fOffset;
        }
    }
    void ProcessAndDisplayWaveDescription(const Sniper2_Message_Incoming_Wave_Description &xMsgData);
    void DisplayRoundStats();
    static void SetRifleZoomToggled(bool bToggled);
    static bool GetRifleZoomToggled();


    // match: 0x016746F0
    static bool ShouldDisplayAwarenessMeter() { return s_bShowAwareness; }
    // match: 0x01701C50
    static void DisplayShotScore(bool bDisplay) { s_bDisplayShotScore = bDisplay; }
protected:
    STORED_WIDGETS GetIndicatorID(const unsigned int uMarker, const Asura_ClientEntity_Objective &xObjective, const Sniper2_ClientEntity_ObjectiveMarker &xMarker);
    const Asura_Blueprint *GetActorBlueprint() const;
    const Asura_Blueprint *GetPlayerBlueprint() const;
    void UpdateFSFX();
    bool SetFSFXValue(const unsigned int uFSFXParameterHash, const float fValue, const float fTime);
    bool SetFSFXValue(const unsigned int uFSFXParameterHash, const unsigned int uValueParameterHash, const unsigned int uTimeParameterHash);
    bool ResetFSFXValue(const unsigned int uParameterHash);
    void CalculateHUDDisplayConditions();
    bool ShouldHudBeDisplayed();
    void UpdateRewardPopup();
    static void RegisterObjectiveIndicatorsForDisplay(bool bResetInfoDisplay);
    static bool s_bHUDEnabled;
    static bool s_bMultiplayerHUDEnabled;
    /* 0x0004 */ float m_fLeft;
    /* 0x0008 */ float m_fTop;
    /* 0x000C */ float m_fRight;
    /* 0x0010 */ float m_fBottom;
    /* 0x0014 */ float m_fWidth;
    /* 0x0018 */ float m_fHeight;
    /* 0x001C */ float m_fWindSpeedForPlayer;
    /* 0x0020 */ float m_fNoStanceChangeIconTimer;
    /* 0x0024 */ const Sniper2_ClientEntity_Actor &m_xOwner;
    /* 0x0028 */ unsigned int m_uOwnerGuid;
    /* 0x002C */ int m_iOverlayTexture;
    /* 0x0030 */ unsigned int m_uCurrOverlay;
    /* 0x0034 */ bool m_bIsAiming;
    /* 0x0038 */ float m_fAimingAidTimer;
    static float s_fAimingAidAlpha;
    static Sniper2_Collection_RenderedObjectives s_xRenderedObjectivesCollection;
    /* 0x003C */ float m_fRewardPopupTimer;
    /* 0x0040 */ const wchar_t *m_wszRewardPopupName;
    static const unsigned int s_uRewardProgressStringLength;
    /* 0x0044 */ wchar_t m_wszRewardPopupProgress[32];
private:
    Sniper2_Actor_HUDHandler &operator=(const Sniper2_Actor_HUDHandler &);
public:
private:
    /* 0x0084 */ float m_fHealthParametric;
    /* 0x0088 */ float m_fNearDeathParametric;
    /* 0x008C */ float m_fHealth1FSFXMinStrength;
    /* 0x0090 */ float m_fHealth2FSFXMinStrength;
    /* 0x0094 */ float m_fHealth1FSFXMaxStrength;
    /* 0x0098 */ float m_fHealth2FSFXMaxStrength;
public:
    typedef Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> > AimHelperCollection;
private:
    static float s_fHelperIncludeRadius;
    static float s_fHelperExcludeRadius;
    static float s_fHelperFadeTime;
    /* 0x009C */ Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> > m_xAimHelpers;
    static Sniper2_Actor_HUDHandler *s_pxHUDHandler;
    /* 0x00B0 */ Asura_Skin_Instance *m_pxAwarenessMeterInstance;
    static void InitialiseNoiseMeterVars();
    static bool s_bShowAimingHUD;
    static bool s_bShowAimReticule;
    static bool s_bFadeReticuleOnWeaponUse;
    static bool s_bShowExplosiveTimer;
    static unsigned int s_uShowGrenadeIndicator;
    static float s_fGrenadeIndicatorAlpha;
    static float s_fReticuleScale;
    static bool s_bHeartBeat;
    static bool s_bEmptyLung;
    static float s_fEmptyLungSaturateAtDuration;
    static float s_fEmptyLungDurationParametric;
    static unsigned int s_uHeartRate;
    static bool s_bHeartBeatOn;
    static float s_fHeartRateAnimTimer;
    static float s_fResuscitationProgress;
    static unsigned int s_uActionPromptToShow;
    static bool s_bShowNoStanceChangeIcon;
    static bool s_bNoStanceChange[4];
    static bool s_bStance[4];
    static bool s_bHitScopeIndicatorActive;
    static bool s_bHitIndicatorActive;
    /* 0x00B4 */ float m_fHitScopeIndicatorLifeSpan;
    static unsigned int s_uRemainingItems;
    static const wchar_t *s_wszItemName;
    static unsigned int s_uItemImageHash;
    static unsigned int s_uRemainingAmmo;
    static unsigned int s_uRemainingAmmoInClip;
    static float s_fPlayerFacingAngle;
    static float s_fWindSpeed;
    static float s_fWindDirection;
    static float s_fRemainingHealth;
    static float s_fHealthRechargeStartValue;
    static float s_fFullHealthRechargeValue;
    static float s_fLowHealthRechargeValue;
    static bool s_bDisplayFSFXForHealth;
    static bool s_bHealthRecharge;
    static bool s_bCanEmptyLungModifier;
    static bool s_bCanTargetAssistModifier;
    static bool s_bCanFocusTimeModifier;
    /* 0x00B8 */ Asura_Vector_3 m_xHitDirection;
    static bool s_bNearMissIndicatorActive;
    /* 0x00C4 */ float m_fNearMissIndicatorLifeTimer;
    /* 0x00C8 */ float m_fNearMissIndicatorLifeSpan;
    static unsigned int s_uSoundType_ObjectiveNew;
    static unsigned int s_uSoundType_ObjectiveComplete;
    static unsigned int s_uSoundType_ObjectiveFailed;
    /* 0x00CC */ unsigned int m_uSearchingPartImageHash;
    /* 0x00D0 */ unsigned int m_uReviveBuddyImageHash;
public:
private:
    /* 0x00D4 */ const Enemy_Description *m_pxWaveDescription;
    /* 0x00D8 */ unsigned int m_uDescriptionsCount;
    /* 0x00DC */ Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> m_xHitIndicators;
    /* 0x00EC */ bool m_bPulseHealth;
    /* 0x00ED */ bool m_bMaskNoiseMeterSounds;
    static bool s_bDisplayRemainingEnemies;
    static bool s_bDisplayRoundStats;
    static bool s_bDisplayWaveDescription;
    static bool s_bClosedForCutscene;
    static bool s_bInScope;
    static bool s_bInBinoculars;
    static bool s_bShowAwareness;
    static bool s_bDisplay3DPointers;
    static bool s_bDisplayWeaponsAndAmmo;
    static bool s_bDisplayNextItemModifier;
    static bool s_bDisplayPreviousItemModifier;
    static bool s_bDisplayRifleModifier;
    static bool s_bDisplayWeaponModifier;
    static bool s_bDisplayPetalGraph;
    static bool s_bPulseCurrentNoise;
    static bool s_bAllowNoise;
    static bool s_bNoiseLevelForTagsOnly;
    static bool s_bNoiseLevelBreached;
    static bool s_bDisplayObjectiveInfo;
    static bool s_bDisplayObjectiveIndicators;
    static bool s_bRotateAwarenessMeterWithCamera;
    static bool s_bIconRenderOverride;
    static bool s_bBuddyIncapModifier;
    static bool s_bDisplaySearchProgressBar;
    static bool s_bIsPlacingPart;
    static bool s_bCarryingPart;
    static bool s_bDisplayBleedoutTimer;
    static bool s_bDisplayResuscitationProgress;
    static bool s_bRifleShotFired;
    static bool s_bRifleZoomToggled;
    static bool s_bDisplayWindMeter;
    static bool s_bDisplayShotScore;
    static float s_fBombingRunObjectiveDisplayRange;
    static float s_fIncapacitatedTime;
    static float s_fRoundStatsDisplayTime;
    static float s_fRoundStatsDisplayTimer;
    static float s_fWaveDescriptionDisplayTime;
    static float s_fWaveDescriptionDisplayTimer;
    static float s_fSearchProgress;
    static float s_fCoopAmmoIndicatorFar;
    static float s_fCoopAmmoIndicatorNear;
    static float s_fObjectiveInfoVisibilityTimer;
    static float s_fMaxObjectiveInfoVisibilityTime;
    static float s_fMinCameraAngleBeforeInterp;
    static float s_fMaxCameraAngleBeforeInterp;
    static float s_fMaxAwarenessMeterAngle;
    static float s_fAwarenessMeterInterTime;
    static float s_fAwarenessMeterInterTimer;
    static float s_fAwarenessMeterAngle;
    static float s_fObjectivesDisplayTimer;
    static float s_fCurrentObjectiveIndicatorDisplayTime;
    static float s_fNoiseMaskingAnimatorLink;
    static float s_fWeaponsAndAmmoTime;
    static float s_fWeaponsAndAmmoDisplayTimer;
    static float s_fPetalGraphDisplayTime;
    static float s_fPetalGraphDisplayTimer;
    static float s_fAllowedNoiseLevel;
    static float s_fNoiseLevel;
    static float s_fNoiseMeterMaxRange;
    static float s_fNoiseMeter_DecayRate;
    static float s_fNoiseMeter_PulseRate;
    static float s_fNoiseBreachIndicationTimer;
    static float s_fNoiseMeter_DisplayPercentage;
    static float s_fAwarenessMeterOffset_Standing;
    static float s_fAwarenessMeterOffset_Crouched;
    static float s_fAwarenessMeterOffset_Prone;
    static const Asura_Blueprint *s_pxNoiseMeterBP;
    static bool s_bShowBulletDropMarker;
    static float s_fObjectiveOffset;
    static float s_fDeathFadeMenuTimer;
    static float s_fMaxCrosshairSpread;
    static unsigned int s_uRemainingAIDisplayCounter;
    static int s_iWaveNumber;
    static float s_fWaveCountdownTimer;
    static bool s_bWaveComplete;
    static unsigned int s_uCached_LocalPlayerSessionKills;
    static bool s_bLocalPlayerSessionKillsChanged;
    static unsigned int s_uSoundType_BuddyDown;
    static unsigned int s_uSoundType_BuddyDownLoop;
    static unsigned int s_uSoundType_BuddyRevived;
    static bool s_bPlayedDownSound;
    static bool s_bPlayedRevivedSound;
    static int s_iBuddyDownLoopSoundHandle;
};

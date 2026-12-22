#pragma once

class Sniper2_ClientEntity_Actor;
// pdbx: 0x24A5C, 176 bytes
class Sniper2_Actor_HeartRateHandler {
public:
    Sniper2_Actor_HeartRateHandler(Sniper2_ClientEntity_Actor &xOwnerClient);
    ~Sniper2_Actor_HeartRateHandler();
    void CalculateTimeToNextHeartBeat();
    void UpdateHeartRate();
    void Update();
    // match: 0x016F52B0
    float GetHeartRate() const { return m_fHeartRate; }
    // match: 0x016D46C0
    void BoostHeartRate(float fBoost) { m_fHeartRate += fBoost; }
    // match: 0x01715A00
    // Sniper2_Actor_HeartRateHandler::GetRestingHeartRate
    float GetRestingHeartRate() const { return m_fRestingHeartRate; }
    // match: 0x01564090
    bool GetIsEmptyLung() const { return m_bIsEmptyLung; }
    void SetIsEmptyLung(bool bSet);
    // match: 0x016F8600
    bool GetTargetAssist() const { return m_bTargetAssist; }
    bool CanEmptyLung() const;
    bool CanTargetAssist() const;
    bool CanFocusTime() const;
    // match: 0x016F52F0
    float GetEmptyLungDuration() const { return m_fEmptyLungDuration; }
    float GetEmptyLungTimer() const;
    float GetMaxEmptyLungTime() const;
    void SetMaxEmptyLungTime(float);
    // match: 0x016F5330
    bool ShouldHeartBeat() const { return m_bHeartBeat; }
    // match: 0x016F5370
    bool IsHit() const { return m_bHit; }
    bool PlayHeartBeat();
    static void AddConsoleVars();
    static float GetEmptyLungTimeScale();
    // match: 0x0176AB40
    static float GetEmptyLungZoomBoost() { return s_fEmptyLungCurrentZoomBoost; }
private:
    /* 0x0000 */ Sniper2_ClientEntity_Actor &m_xOwner;
    /* 0x0004 */ bool m_bHeartBeat;
    /* 0x0005 */ bool m_bIsEmptyLung;
    /* 0x0006 */ bool m_bTargetAssist;
    /* 0x0007 */ bool m_bFocusTime;
    /* 0x0008 */ bool m_bHit;
    /* 0x0009 */ bool m_bMoveIncreaseDone;
    /* 0x000C */ float m_fHeartRate;
    /* 0x0010 */ float m_fRestingHeartRate;
    /* 0x0014 */ float m_fBonusHeartRate;
    /* 0x0018 */ float m_fFocusStartHeartRate;
    /* 0x001C */ float m_fFocusEndHeartRate;
    /* 0x0020 */ float m_fTargetHeartRate;
    /* 0x0024 */ float m_fTimeToNextHeartBeat;
    /* 0x0028 */ float m_fHeartRateModifierUp;
    /* 0x002C */ float m_fHeartRateModifierDown;
    /* 0x0030 */ float m_fHeartRateModifierDownNotStanding;
    /* 0x0034 */ float m_fHeartRateModifierDownProne;
    /* 0x0038 */ float m_fTargetHeartRateForRun;
    /* 0x003C */ float m_fTargetHeartRateForSprint;
    /* 0x0040 */ float m_fHeartRateModifierRun;
    /* 0x0044 */ float m_fHeartRateModifierSprint;
    /* 0x0048 */ float m_fHeartBeatTime;
    /* 0x004C */ float m_fEmptyLungTimer;
    /* 0x0050 */ float m_fMaxEmptyLungTime;
    /* 0x0054 */ float m_fEmptyLungCooldownTimer;
    /* 0x0058 */ float m_fMaxEmptyLungCooldownTime;
    /* 0x005C */ float m_fEmptyLungHRBoostRate;
    /* 0x0060 */ float m_fBonusHRDropRate;
    /* 0x0064 */ float m_fEmptyLungDuration;
    /* 0x0068 */ float m_fEmptyLungTimeHRStep;
    /* 0x006C */ float m_fEmptyLungTimeFactor;
    /* 0x0070 */ float m_fEmptyLungCooldownTimeHRStep;
    /* 0x0074 */ float m_fEmptyLungCooldownTimeFactor;
    /* 0x0078 */ float m_fHeartRateIncreaseFromMove;
    /* 0x007C */ float m_fHeartRateIncreaseFromClimb;
    /* 0x0080 */ float m_fHeartRateIncreaseFromMantle;
    /* 0x0084 */ float m_fHeartRateIncreaseFromVault;
    /* 0x0088 */ float m_fHRBoostOnDamagePercent;
    /* 0x008C */ float m_fMaxHRBoostOnDamage;
    /* 0x0090 */ float m_fLastHealth;
    /* 0x0094 */ float m_fMaxHeartRate;
    /* 0x0098 */ float m_fEmptyLungTimeScale;
    /* 0x009C */ float m_fEmptyLungTimeSlowDownRate;
    /* 0x00A0 */ float m_fEmptyLungTimeSpeedUpRate;
    /* 0x00A4 */ float m_fEmptyLungZoomBoost;
    /* 0x00A8 */ float m_fEmptyLungZoomBoostRate;
    /* 0x00AC */ int m_iShakeHandle;
    static float s_fEmptyLungCurrentTimeScale;
    static float s_fEmptyLungCurrentZoomBoost;
};

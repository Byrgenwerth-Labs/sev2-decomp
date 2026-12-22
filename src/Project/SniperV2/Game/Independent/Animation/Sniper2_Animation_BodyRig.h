#pragma once
#include "Core/Asura_Timers.h" // guess: the body of IsTurretAboutToSettle needs Asura_Timers
#include "Animation/Asura_Animation_BoneDataModifier.h"

class Asura_AVector3;
class Asura_Animation;
class Sniper2_ClientEntity_Actor;
class Sniper2_Direction_Interpolator;
// vtable: 0x019D59C0
class Sniper2_Animation_BodyRig : public Asura_Animation_BoneDataModifier {
public:
    enum BONEID {
        BONEID_BIP01 = 0,
        BONEID_BIP01_PELVIS = 1,
        BONEID_BIP01_SPINE = 2,
        BONEID_BIP01_SPINE1 = 3,
        BONEID_BIP01_SPINE2 = 4,
        BONEID_BIP01_L_CLAVICLE = 5,
        BONEID_BIP01_L_UPPERARM = 6,
        BONEID_BIP01_L_FOREARM = 7,
        BONEID_BIP01_L_HAND = 8,
        BONEID_BIP01_NECK = 9,
        BONEID_BIP01_HEAD = 10,
        BONEID_BIP01_R_CLAVICLE = 11,
        BONEID_BIP01_R_UPPERARM = 12,
        BONEID_BIP01_R_FOREARM = 13,
        BONEID_BIP01_R_HAND = 14,
        BONEID_BIP01_L_THIGH = 15,
        BONEID_BIP01_L_CALF = 16,
        BONEID_BIP01_L_FOOT = 17,
        BONEID_BIP01_R_THIGH = 18,
        BONEID_BIP01_R_CALF = 19,
        BONEID_BIP01_R_FOOT = 20,
        BONEID_BONE_WEAPON_L = 21,
        BONEID_BONE_WEAPON_R = 22,
        BONEID_BONE_WRIST_L = 23,
        BONEID_BONE_WRIST_L02 = 24,
        BONEID_BONE_SHOULDER_L = 25,
        BONEID_JAW = 26,
        BONEID_BONE_WRIST_R = 27,
        BONEID_BONE_WRIST_R02 = 28,
        BONEID_BONE_SHOULDER_R = 29,
        BONEID_BONE_MG_STOWED = 30,
        BONEID_BONE_RIFLE_STOWED = 31,
        BONEID_BONE_PISTOL_STOWED = 32,
        BONEID_BONE_LEG_L_DEFORMER = 33,
        BONEID_BONE_LEG_R_DEFORMER = 34,
        BONEID_BONE_GASMASK_CASE = 35,
        BONEID_BONE_POUCH_LEFT = 36,
        BONEID_BONE_POUCH_RIGHT = 37,
        BONEID_BONE_SATCHEL = 38,
        BONEID_BONE_SHOVEL = 39,
        BONEID_BIP01_L_FINGER0 = 40,
        BONEID_BIP01_L_FINGER01 = 41,
        BONEID_BIP01_L_FINGER1 = 42,
        BONEID_BIP01_L_FINGER11 = 43,
        BONEID_BIP01_L_FINGER2 = 44,
        BONEID_BIP01_L_FINGER21 = 45,
        BONEID_BIP01_L_FINGER3 = 46,
        BONEID_BIP01_L_FINGER31 = 47,
        BONEID_BIP01_L_FINGER4 = 48,
        BONEID_BIP01_L_FINGER41 = 49,
        BONEID_BONE_WRIST_LTOP = 50,
        BONEID_BIP01_R_FINGER0 = 51,
        BONEID_BIP01_R_FINGER01 = 52,
        BONEID_BIP01_R_FINGER1 = 53,
        BONEID_BIP01_R_FINGER11 = 54,
        BONEID_BIP01_R_FINGER2 = 55,
        BONEID_BIP01_R_FINGER21 = 56,
        BONEID_BIP01_R_FINGER3 = 57,
        BONEID_BIP01_R_FINGER31 = 58,
        BONEID_BIP01_R_FINGER4 = 59,
        BONEID_BIP01_R_FINGER41 = 60,
        BONEID_BONE_WRIST_RTOP = 61,
        BONEID_BIP01_L_TOE0 = 62,
        BONEID_BIP01_R_TOE0 = 63,
        BONEID_EYE_LEFT = 64,
        BONEID_EYE_RIGHT = 65,
        BONEID_UPPEREYELID_LEFT = 66,
        BONEID_UPPEREYELID_RIGHT = 67,
        BONEID_BROWIN_L = 68,
        BONEID_BROWIN_R = 69,
        BONEID_CHEEK_LEFT = 70,
        BONEID_CHEEK_RIGHT = 71,
        BONEID_MOUTH_B = 72,
        BONEID_MOUTH_L = 73,
        BONEID_MOUTH_R = 74,
        BONEID_MOUTH_T = 75,
        BONEID_NOSE_L = 76,
        BONEID_NOSE_R = 77,
        MAX_BONES_IDS = 78,
    };
    enum BlinkState {
        BLINK_OPEN = 0,
        BLINK_CLOSING = 1,
        BLINK_OPENING = 2,
        NUM_BLINK = 3,
    };
    Sniper2_Animation_BodyRig(Sniper2_ClientEntity_Actor &xOwnerActor);
private:
    Sniper2_Animation_BodyRig();
    Sniper2_Animation_BodyRig(const Sniper2_Animation_BodyRig &);
public:
    virtual ~Sniper2_Animation_BodyRig();
    void Update();
    virtual void UpdateTimers(const float fTime);
    virtual void UpdateBoneData(const int iFirstBone, const int iLastBone);
    void SetAimAnimations(const unsigned int uAimDownUpHash, const unsigned int uAimRightLeftHash, const unsigned int uLookDownUpHash, const float fTweenTime);

















    // match: 0x017518E0
    void SetTurnAnimations(const unsigned int uTurn45LeftAnimHash, const unsigned int uTurn45RightAnimHash, const unsigned int uTurn90LeftAnimHash, const unsigned int uTurn90RightAnimHash, const unsigned int uTurn180LeftAnimHash, const unsigned int uTurn180RightAnimHash) { m_uTurn45LeftAnimHash = uTurn45LeftAnimHash; m_uTurn45RightAnimHash = uTurn45RightAnimHash; m_uTurn90LeftAnimHash = uTurn90LeftAnimHash; m_uTurn90RightAnimHash = uTurn90RightAnimHash; m_uTurn180LeftAnimHash = uTurn180LeftAnimHash; m_uTurn180RightAnimHash = uTurn180RightAnimHash; }
    unsigned int GetTurnRight90AnimHash() const { return m_uTurn90RightAnimHash; } // match: 0x015A15D0
    // match: 0x015A1610
    unsigned int GetTurnLeft90AnimHash() const { return m_uTurn90LeftAnimHash; }
    void GetAimDirection(Asura_AVector3 &xOutDirection) const;
    void SetAimDirection(const Asura_AVector3 &xDirection, const float fTime);
    void ResetAimDirection(const Asura_AVector3 &xDirection);
    bool IsTurnRequiredForEmerged() const;
    void GetCurrentAimDirection(Asura_AVector3 &xOutDirection) const;
    // match: 0x01566120
    float GetCurrentDownToUpParam() const { return m_fLookDownToUpParametric; }






    // match: 0x01751960
    void SetMaxAimDownUp(float fMaxDownUp) { m_fMaxAimDownUp = fMaxDownUp; }
    // match: 0x017519B0
    void SetMaxAimRightLeft(float fMaxAimRight) { m_fMaxAimRightLeft = fMaxAimRight; }
    // match: 0x014DB780
    float GetMaxAimDownUp() const { return m_fMaxAimDownUp; }
    // match: 0x014D9B40
    float GetMaxAimRightLeft() const { return m_fMaxAimRightLeft; }
    float GetEyeSquint() const;
    void SetEyeSquint(const float);
    float GetEyeRestClose() const;
    void SetEyeRestClose(const float);
    void SetBlinkDuration(const float);
    void SetBlinkRate(const float, const float);
    void Blink();
    bool HasTurnLeft45Anim() const { return m_uTurn45LeftAnimHash != 0; } // match: 0x01728940
    // match: 0x01728990
    bool HasTurnRight45Anim() const { return m_uTurn45RightAnimHash != 0; }
    void RequestTurn(const float fTurnAngle);
    bool IsTurning() const;
    void UpdateCanTurn();
    // match: 0x017289E0
    bool IsTurretAboutToSettle() const { return m_fIdleTimer + Asura_Timers::GetGameTimeSlice() > s_fTurnIdleTurretTime; }
    // match: 0x01728A70
    void ResetTurnIdleTimer() { m_fIdleTimer = 0.0f; }
    float GetTurnAnimAngVel() const;
    static void AddConsoleCmdsAndVars();
    // match: 0x01728AC0
    static float GetStartTurn90Percentage() { return s_fStartTurn90Percentage; }
    // match: 0x01728B00
    static float GetStartTurn45Percentage() { return s_fStartTurn45Percentage; }
    // match: 0x01728B40
    static float GetStartTurretBigTurnPercentage() { return s_fStartTurnMountedPercentage; }
    // match: 0x01728B80
    static float GetStartTurretSmallTurnPercentage() { return s_fStartTurnSmallMountedPercentage; }
    // match: 0x01728BC0
    static float GetStartTurretSettlePercentage() { return s_fTurretSettleMinPercentage; }
    typedef Asura_Animation_BoneDataModifier PARENT;
private:
    Sniper2_Animation_BodyRig &operator=(const Sniper2_Animation_BodyRig &);
    void UpdateEyeBones();
    void UpdateTurning(float fTime);
    void UpdateAimAnims(float fTime);
    void UpdateBlinking();
    void PlayTurnAnim(const unsigned int uTurnAnimHash, const float fAngVelScale);
    void StopTurnAnim();
    void CalculateEyeDirectionData(float &, float &, float &);
    void RenderDebugOutput();
    static void SetAimAnimations_SetupGroupHelper(const unsigned int uGroupHash, const unsigned int uNewAnimHash, const float fBaseTweenDuration, Asura_Animation *pxAnimation, unsigned int &uStoredAnimHash, unsigned int &uStoredAACAHash, const char *szAACAName);
    static void UpdateAimAnims_UpdateGroupHelper(const unsigned int uGroupHash, const unsigned int uControllerHash, const unsigned int uAnimationHash, const float fTargetTimer, const float fTimeSlice, Asura_Animation *pxAnimation);
    /* 0x0010 */ Sniper2_ClientEntity_Actor &m_xOwnerActor;
    /* 0x0014 */ Sniper2_Direction_Interpolator *m_pxAimDirInterpolator;
    /* 0x0018 */ unsigned int m_uTurn45LeftAnimHash;
    /* 0x001C */ unsigned int m_uTurn45RightAnimHash;
    /* 0x0020 */ unsigned int m_uTurn90LeftAnimHash;
    /* 0x0024 */ unsigned int m_uTurn90RightAnimHash;
    /* 0x0028 */ unsigned int m_uTurn180LeftAnimHash;
    /* 0x002C */ unsigned int m_uTurn180RightAnimHash;
    /* 0x0030 */ unsigned int m_uTurnAACAHash;
    /* 0x0034 */ float m_fCurrentTurnAngle;
    /* 0x0038 */ float m_fCurrentTurnAngVel;
    /* 0x003C */ float m_fLookRLTurnRecenterProportion;
    /* 0x0040 */ unsigned int m_uRLAimGroupHash;
    /* 0x0044 */ unsigned int m_uRLAim_WDGroupHash;
    /* 0x0048 */ unsigned int m_uDUAimGroupHash;
    /* 0x004C */ unsigned int m_uDULookGroupHash;
    /* 0x0050 */ unsigned int m_uAimDownUpAACAHash;
    /* 0x0054 */ unsigned int m_uAimRightLeftAACAHash;
    /* 0x0058 */ unsigned int m_uLookDownUpAACAHash;
    /* 0x005C */ unsigned int m_uAimDownUpAnimHash;
    /* 0x0060 */ unsigned int m_uAimRightLeftAnimHash;
    /* 0x0064 */ unsigned int m_uLookDownUpAnimHash;
    /* 0x0070 */ Asura_AVector3 m_xAimDirection;
    /* 0x0080 */ Asura_Quat m_xNeckParentRestPoseQuatOS;
    /* 0x0090 */ Asura_Quat m_xEyeParentRestPoseQuatOS;
    /* 0x00A0 */ Asura_Euler_3 m_xCurrentNeckEuler;
    /* 0x00AC */ float m_fIdleTimer;
    /* 0x00B0 */ float m_fFakeTweenTimer;
    /* 0x00B4 */ float m_fLookDownToUpParametric;
    /* 0x00B8 */ float m_fLookRightToLeftParametric;
    /* 0x00BC */ float m_fMaxAimDownUp;
    /* 0x00C0 */ float m_fMaxAimRightLeft;
    /* 0x00C4 */ float m_fNeckBlend;
    /* 0x00C8 */ float m_fMaxNeckDownUp;
    /* 0x00CC */ float m_fMaxNeckRightLeft;
    /* 0x00D0 */ float m_fMaxNeckTilt;
    /* 0x00D4 */ float m_fNeckTilt;
    /* 0x00D8 */ float m_fHeadRightLeftAngSpeed;
    /* 0x00DC */ float m_fHeadDownUpAngSpeed;
    /* 0x00E0 */ float m_fHeadTiltAngSpeed;
    /* 0x00E4 */ float m_fHeadRandomVelocityX;
    /* 0x00E8 */ float m_fHeadRandomVelocityY;
    /* 0x00EC */ float m_fHeadRandomDisplacementX;
    /* 0x00F0 */ float m_fHeadRandomDisplacementY;
    /* 0x00F4 */ float m_fEyeNaturalFocusAngle;
    /* 0x00F8 */ float m_fEyeCurrentClose;
    /* 0x00FC */ float m_fEyeRestClose;
    /* 0x0100 */ float m_fEyeSquint;
    /* 0x0104 */ float m_fEyeBalance;
    /* 0x0108 */ float m_fHalfBlinkDuration;
    /* 0x010C */ float m_fMinBlinkTime;
    /* 0x0110 */ float m_fMaxBlinkTime;
    /* 0x0114 */ float m_fBlinkTimer;
    /* 0x0118 */ Sniper2_Animation_BodyRig::BlinkState m_eBlinkState;
    /* 0x011C */ int m_iNeckBoneIndex;
    /* 0x0120 */ int m_iLeftEyeBoneIndex;
    /* 0x0124 */ int m_iRightEyeBoneIndex;
    /* 0x0128 */ bool m_bCanPlayTurnAnim;
    static float s_fStartTurn90Percentage;
    static float s_fStartTurn45Percentage;
    static float s_fTurnIdleTime;
    static float s_fTurnIdleTurretTime;
    static float s_fStartTurnMountedPercentage;
    static float s_fStartTurnSmallMountedPercentage;
    static float s_fTurretSettleMinPercentage;
};

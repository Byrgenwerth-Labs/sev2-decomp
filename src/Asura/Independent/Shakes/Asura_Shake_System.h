#pragma once

#include "Core/Asura_Maths.h"
#include "Core/Asura_Callback.h"

class Asura_Blueprint;
class Asura_Message;
template<typename T> class Asura_Graph;
template<typename T> struct Asura_Default_Hash;
template<typename TKey, typename TVal, typename THash> class Asura_Collection_HashTable;
template<typename T> class Asura_Collection_Vector;

class Asura_Shake {
public:
    Asura_Shake();
    void Start(unsigned int uSourceGuid, int iHandle);
    void Start(const Asura_Vector_3 &xPos, int iHandle);
    void Start(int iHandle);
    void Update(bool bUseScaledTime);
    void Apply(int iCameraIndex, Asura_Matrix_3x3 &xMatrix, float fScale, float &fMotor1, float &fMotor2) const;
    bool CalculateDistanceCurve(Asura_Vector_3 &xPos, float &fDist) const;

    // match: 0x013C14E0
    // Asura_Shake::SetScale
    void SetScale(float fScale) { m_fScale = fScale; }

    // match: 0x013C17A0
    // Asura_Shake::SetPaused
    void SetPaused(bool bPaused) { m_bPaused = bPaused; }

    const Asura_Vector_3 &GetPosition();

    // match: 0x013C12A0
    // Asura_Shake::GetSourceGuid
    unsigned int GetSourceGuid() const { return m_uSourceGuid; }

    // match: 0x013C0B20
    // Asura_Shake::GetMaxDuration
    float GetMaxDuration() const { return m_fMaxDuration; }

    unsigned int GetFlags() const;

    // match: 0x013C0B60
    // Asura_Shake::GetMaxDistance
    float GetMaxDistance() const { return m_fMaxDistance; }

    int GetHandle() const;

    // match: 0x013C0BA0
    // Asura_Shake::GetOnlyPlayForSourcePlayer
    bool GetOnlyPlayForSourcePlayer() const { return m_bOnlyPlayForSourcePlayer != 0; }

    // match: 0x013C0BE0
    // Asura_Shake::GetSourceIgnoresDistance
    bool GetSourceIgnoresDistance() const { return m_bSourceIgnoresDistance != 0; }

    bool GetLooping() const;
    bool HasNoRandomYOffset() const;
    bool HasNoRandomZOffset() const;
    bool HasShakeFinished() const;
    bool IsActiveForCamera(int iCameraIndex) const;
    bool IsIgnoringDistanceForCamera(int iCameraIndex) const;
    bool IsPaused() const;

    // match: 0x013C0C30
    // Asura_Shake::IsLooping
    bool IsLooping() const { return m_bLooping != 0; }

    void SetParametersFromBlueprint(Asura_Blueprint *pxBlueprint);
    void Platform_SetParametersFromBlueprint(Asura_Blueprint *pxBlueprint);

protected:
    void SetRandomStart();

    unsigned int m_uBlueprint;
    float m_fMaxDistance;
    const Asura_Graph<float> *m_pxDistanceFalloff;
    const Asura_Graph<Asura_Vector_3> *m_pxAmplitudeForCamera;
    const Asura_Graph<float> *m_pxAmplitudeForMotor1;
    const Asura_Graph<Asura_Vector_2> *m_pxAmplitudeForMotor2;
    float m_fDurationForCamera;
    float m_fDurationForMotor1;
    float m_fDurationForMotor2;
    float m_fPlatform_AmplitudeScaleForMotor1;
    const Asura_Graph<Asura_Vector_3> *m_pxFrequencyForCamera;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bOnlyPlayForSourcePlayer : 1;
            unsigned int m_bSourceIgnoresDistance : 1;
            unsigned int m_bLooping : 1;
            unsigned int m_bApplyNoRandomYOffset : 1;
            unsigned int m_bApplyNoRandomZOffset : 1;
            unsigned int m_bUseScaledTime : 1;
            unsigned int m_uUnusedFlags : 26;
        };
    };
    float m_fMaxDuration;
    float m_fTimer;
    float m_fScale;
    Asura_Vector_3 m_xRandom;
    unsigned int m_uSourceGuid;
    int m_iSourceCamera;
    Asura_Vector_3 m_xPosition;
    bool m_bPositionless;
    bool m_bPaused;
    int m_iHandle;
};

class Asura_Shake_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static bool HandleMessage(const Asura_Message *pxMessage);
    static void Update();
    static void ApplyShakes();
    static int StartShake(unsigned int uBlueprint, unsigned int uSourceGuid);
    static int StartShake(unsigned int uBlueprint, const Asura_Vector_3 &xPos);
    static int StartShake(Asura_Shake &xShake, unsigned int uSourceGuid);
    static int StartShake(Asura_Shake &xShake, const Asura_Vector_3 &xPos);
    static int StartShake(Asura_Shake &xShake);
    static void ScaleShake(unsigned int uSourceGuid, float fScale);
    static void ScaleShakeByID(int iHandle, float fScale);
    static void StopShake(unsigned int uSourceGuid);
    static void StopShakeByID(int iHandle);
    static void StopAllShakes();
    static void PauseShake(unsigned int uSourceGuid, bool bPaused);
    static void PauseShakeByID(int iHandle, bool bPaused);
    static void PauseAllShakes(bool bPaused);
    static bool IsSourceLocalPlayer(unsigned int uSourceGuid);
    static bool IsShakeLooping(int iHandle);

    // match: 0x0150BAA0
    // Asura_Shake_System::IsRumbleActive
    static bool IsRumbleActive() { return s_bIsRumbleActive; }

    static bool IsCameraShakeActive();

    // match: 0x0150BAE0
    // Asura_Shake_System::SetRumbleActive
    static void SetRumbleActive(bool bIsRumbleActive) { s_bIsRumbleActive = bIsRumbleActive; }

    static void SetCameraShakeActive(bool bActive);

    // match: 0x014E6170
    // Asura_Shake_System::SetCameraIndexCallback
    static void SetCameraIndexCallback(int (__cdecl *pfnCameraIndexCallback)(unsigned int)) { s_pfnGetCameraIndexCallback = pfnCameraIndexCallback; }

    // match: 0x014E61B0
    // Asura_Shake_System::SetCullShakeCallback
    static void SetCullShakeCallback(bool (__cdecl *pfnCullShakeCallback)(const Asura_Shake &, int)) { s_pfnCullShakeCallback = pfnCullShakeCallback; }

    static void SetPositionOfNonRenderableEntityCallback(bool (__cdecl *pfnCallback)(unsigned int, Asura_Vector_3 &));
    static void SetPlatformControllerIndexCallback(int (__cdecl *pfnCallback)(int));

    // match: 0x014E61F0
    // Asura_Shake_System::SetIsLocalPlayerCallback
    static void SetIsLocalPlayerCallback(bool (__cdecl *pfnIsLocalPlayerCallback)(unsigned int)) { s_pfnIsLocalPlayerCallback = pfnIsLocalPlayerCallback; }

    static int GetCameraIndex(unsigned int uSourceGuid);
    static void SetShouldCreateShakeCallback(const Asura_Callback_Base<bool> &xCallback);
    static void SetShouldCreateShakeCallback(bool (__cdecl *pfnCallback)());

    // match: 0x013C01B0
    // Asura_Shake_System::InvalidateShouldCreateShakeCallback
    static void InvalidateShouldCreateShakeCallback() { s_xShouldCreateShakeCallback.MakeNull(); }

protected:
    static void InitialiseCmdsAndVars();
    static bool ShouldCreateShake(Asura_Shake &xShake, unsigned int uSourceGuid, const Asura_Vector_3 *const pxPos);
    static void Platform_SetRumble(int iCameraIndex, float fRumbleMotor1, float fRumbleMotor2);
    static bool Platform_BinarySecondMotor(int iCameraIndex);
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_SetControllerIndex(int iCameraIndex);

    typedef Asura_Collection_HashTable<int, Asura_Shake, Asura_Default_Hash<int> > AsuraShakeStore;
    static AsuraShakeStore s_xActiveShakes;
    static int s_iLastShakeIndex;
    static int (__cdecl *s_pfnGetCameraIndexCallback)(unsigned int);
    static bool (__cdecl *s_pfnCullShakeCallback)(const Asura_Shake &, int);
    static bool (__cdecl *s_pfnNonRenderablePositionCallback)(unsigned int, Asura_Vector_3 &);
    static int (__cdecl *s_pfnPlatformControllerIndexCallback)(int);
    static bool (__cdecl *s_pfnIsLocalPlayerCallback)(unsigned int);
    static bool s_bIsRumbleActive;
    static bool s_bIsCameraShakeActive;
    static Asura_Collection_Vector<unsigned int> s_xCurrentIndices;
    static Asura_Callback_Wrapper<bool> s_xShouldCreateShakeCallback;
};

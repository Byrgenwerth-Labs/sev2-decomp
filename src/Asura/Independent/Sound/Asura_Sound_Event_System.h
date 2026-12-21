#pragma once

class Asura_Mempool;
class Asura_Phonon;
struct Asura_SoundEvent_InstanceCount;
class Asura_Sound_Event;
class Asura_Sound_Event_Instance;
class Asura_Tracking_Handle_List;
class Asura_Vector_2;
class Asura_Vector_3;

// pdbx: 0x234D3, 1 bytes
class Asura_Sound_Event_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void PlayEvent(const Asura_Sound_Event *pxEvent, int *piHandleOut, const Asura_Vector_3 *pxPos, float fVolumeScale, unsigned int uSourceGuid, float fPitchScale);
    static int CreatePhononInstance(const Asura_Phonon *pxPhonon);
    static void UpdatePhononInstanceParameters(int iHandle, const Asura_Phonon *pxPhonon);
    static void TriggerPhononInstanceEventPlay(int iHandle, const Asura_Phonon *pxPhonon);
    static void Stop(int &iHandleRef, float fFadeOut, bool bAllowOutro);
    static void FinishedWithHandle(int &iHandleRef);
    static bool IsPlaying(int iHandle);
    static unsigned int GetSoundEventHashID(const int iHandle);
    static bool IsLooping(int iHandle);
    static void UpdatePosition(int iHandle, const Asura_Vector_3 &xPos);
    static void SetVolumeScale(int iHandle, float fVolumeScale);
    static float GetVolumeScale(int iHandle);
    static void SetPitchScale(int iHandle, float fPitchScale);
    static float GetPitchScale(int iHandle);
    static float GetOuterRadius(int iHandle);
    // match: 0x011B6260
    static unsigned int GetDefaultMaxInstances() { return s_uDefaultMaxInstances; }
    // match: 0x00C5B4C0
    static void SetDefaultMaxInstances(unsigned int uMax) { s_uDefaultMaxInstances = uMax; }
    static void AddToActiveInstanceCount(unsigned int uGroupID);
    static void RemoveFromActiveInstanceCount(unsigned int uGroupID);
    static unsigned int GetNumActiveInstances(unsigned int uGroupID);
    static void StopOldestInstance(const unsigned int uGroupID);
    static void StopFarthestInstance(const unsigned int uGroupID);
    static void Debug_RenderEventList(const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xBottomRight);
    static void Debug_GetActiveEvents(unsigned int &uActiveEvents, unsigned int &uMaxEvents);
    static void Debug_RenderEventDraw();
    static void Debug_RenderEventDrawSingle(int iHandle);
    // match: 0x011B82B0
    static float GetPosDelaySpeedOfSound() { return s_fPosDelaySpeedOfSound; }
    static void SetPosDelaySpeedOfSound(float);
    static bool IsRangeCulled(int iHandle);
    static void SetSoundRegistryFunction(void (__cdecl *pfnFunction)(const unsigned int, const Asura_Vector_3 *, const unsigned int, const float), bool bIgnoresCulling);
    static bool GetSoundRegistryFunctionDefined();
    static bool IsSphereInRange(const Asura_Vector_3 &xPosition, float fRadius);
private:
    static float AmplitudeToDecibels(float fAmplitude);
    static void UpdateEventInstance(int iHandle);
    static void StopAllWithNoExternalHandleCallback(int iHandle);
    static void StopAllCallback(int iHandle);
    static void CountActiveInstancesCallback(int);
    static void TraverseActiveEventHandleList(void (__cdecl *pfnCallback)(int));
    static void ReleaseActiveEventHandle(int iHandle);
    static void ReleaseHandlesCallback(int iHandle);
    static void DumpInstancesToLogFile();
    static Asura_Sound_Event_Instance *s_pxActiveEventList;
    static Asura_Tracking_Handle_List *s_pxActiveEventHandleList;
    static bool s_bIsTraversingActiveEventHandleList;
    static bool s_bHandlesQueuedForRelease;
    static Asura_Mempool *s_pxInstanceCountMempool;
    static Asura_SoundEvent_InstanceCount **s_ppxInstanceCountTable;
    static unsigned int s_uDefaultMaxInstances;
    static float s_fPosDelaySpeedOfSound;
    static void (__cdecl *s_pfnSoundRegistryFn)(const unsigned int, const Asura_Vector_3 *, const unsigned int, const float);
    static bool s_bSoundRegistryIgnoresCulling;
};

// guess: Asura_Sound_Event_Lookup: out-of-line functions in Asura_Sound_Event_System.cpp (1)
// pdbx: 0x1C770, 1 bytes
class Asura_Sound_Event_Lookup {
public:
    static const Asura_Sound_Event *FindEvent_CalledByMacro(unsigned int uNameHash, bool bMissingEventHandledExternally);
};

// match: 0x0143AB80
inline void Asura_Sound_Event_System::SetSoundRegistryFunction(void (__cdecl *pfnFunction)(const unsigned int, const Asura_Vector_3 *, const unsigned int, const float), bool bIgnoresCulling)
{
    Asura_Sound_Event_System::s_pfnSoundRegistryFn = pfnFunction;
    Asura_Sound_Event_System::s_bSoundRegistryIgnoresCulling = bIgnoresCulling;
}

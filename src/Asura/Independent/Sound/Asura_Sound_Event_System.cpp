


































#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Playback.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Sound/Asura_Phonon.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_SortAndSearch.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Camera/Asura_Camera.h"

struct Asura_SoundEvent_InstanceCount {
    unsigned int m_uGroupID;
    unsigned int m_uCount;
    Asura_SoundEvent_InstanceCount *m_pxNext;
};

// data: 0x01A3038C
float Asura_Sound_Event_System::s_fPosDelaySpeedOfSound = 340.0f;
// data: 0x01BEBF90
Asura_SoundEvent_InstanceCount **Asura_Sound_Event_System::s_ppxInstanceCountTable = NULL;
// data: 0x01BEBF94
Asura_Mempool *Asura_Sound_Event_System::s_pxInstanceCountMempool = NULL;
// data: 0x01BEBF98
static bool g_bMixerChanged = false;
// data: 0x01BEBF99
bool Asura_Sound_Event_System::s_bSoundRegistryIgnoresCulling = false;
// data: 0x01BEBF9A
bool Asura_Sound_Event_System::s_bIsTraversingActiveEventHandleList = false;
// data: 0x01BEBF9B
bool Asura_Sound_Event_System::s_bHandlesQueuedForRelease = false;
// data: 0x01BEBF9C
void (__cdecl *Asura_Sound_Event_System::s_pfnSoundRegistryFn)(const unsigned int, const Asura_Vector_3 *, const unsigned int, const float) = NULL;
// data: 0x01BEBFA0
Asura_Sound_Event_Instance *Asura_Sound_Event_System::s_pxActiveEventList = NULL;
// data: 0x01BEBFA4
Asura_Tracking_Handle_List *Asura_Sound_Event_System::s_pxActiveEventHandleList = NULL;
// data: 0x01BEBFA8
unsigned int Asura_Sound_Event_System::s_uDefaultMaxInstances = 0;

// match: 0x011BF380
static int CompareEventInstances(const void *pEventInstance1, const void *pEventInstance2)
{
    const Asura_Sound_Event_Instance *const *ppxInstance1 = static_cast<const Asura_Sound_Event_Instance *const *>(pEventInstance1);
    const Asura_Sound_Event_Instance *const *ppxInstance2 = static_cast<const Asura_Sound_Event_Instance *const *>(pEventInstance2);
    const Asura_Sound_Event *pxEvent1 = (*ppxInstance1)->GetEvent();
    const Asura_Sound_Event *pxEvent2 = (*ppxInstance2)->GetEvent();
    const unsigned int uHash1 = (pxEvent1 != NULL) ? pxEvent1->GetHashID() : 0u;
    const unsigned int uHash2 = (pxEvent2 != NULL) ? pxEvent2->GetHashID() : 0u;
    if (uHash1 > uHash2) {
        return 1;
    } else if (uHash1 < uHash2) {
        return -1;
    }
    return 0;
}



// pdbx: overlap: the first line entry of Asura_Sound_Event_System::AmplitudeToDecibels is line 105, but line 114 is the first free one
// match: 0x011BD760
float Asura_Sound_Event_System::AmplitudeToDecibels(float fAmplitude)
{
    if (fAmplitude <= 0.0f) {
        return -96.0f;
    } else {
        return 20.0f * log10f(fAmplitude);
    }
}










































// match: 0x011BD7E0
const Asura_Sound_Event *Asura_Sound_Event_Lookup::FindEvent_CalledByMacro(unsigned int uNameHash, bool bMissingEventHandledExternally)
{
    const Asura_Sound_Event *const pxEvent = Asura_Sound_Event_Storage::FindEvent(uNameHash);
    if (!bMissingEventHandledExternally) {


        ASURA_ASSERTF(pxEvent, "Failed to find sound event with hash ID 0x%08X", uNameHash);
    }
    return pxEvent;
}





// match: 0x011BD8C0
void Asura_Sound_Event_System::Initialise()
{


    ASURA_ASSERT(!s_pxActiveEventList, "already initialised");
    ASURA_ASSERT(!s_pxActiveEventHandleList, "already initialised");
    s_pxActiveEventList = new Asura_Sound_Event_Instance[300];
    s_pxActiveEventHandleList = new Asura_Tracking_Handle_List(300);

    s_pxInstanceCountMempool = new Asura_Mempool(sizeof(Asura_SoundEvent_InstanceCount), 64, NULL);
    s_ppxInstanceCountTable = new Asura_SoundEvent_InstanceCount *[32];
    Asura_Mem::Set(s_ppxInstanceCountTable, 0, sizeof(Asura_SoundEvent_InstanceCount *) * 32);
}




// pdbx: overlap: the first line entry of Asura_Sound_Event_System::Reset is line 192, but line 191 is the first free one
// match: 0x011BDC50
// Asura_Sound_Event_System::Reset
void Asura_Sound_Event_System::Reset()
{
    if (Asura_Sound_Event_System::s_pxActiveEventHandleList != NULL) {
        Asura_Sound_Event_System::TraverseActiveEventHandleList(Asura_Sound_Event_System::StopAllWithNoExternalHandleCallback);
        if (Asura_Sound_Event_System::s_pxActiveEventHandleList->GetNumberOfActiveHandles() > 0) {



            ASURA_ASSERT(false, "external sound event handles remain at Reset()");
            Asura_Sound_Event_System::TraverseActiveEventHandleList(Asura_Sound_Event_System::StopAllCallback);
        }
    }
    Asura_Sound_Event_Storage::Reset();
}
// match: 0x011BDD40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Sound_Event_System::Shutdown()
{

    if (Asura_Sound_Event_System::s_pxActiveEventHandleList != NULL) {

        Asura_Sound_Event_System::TraverseActiveEventHandleList(Asura_Sound_Event_System::StopAllWithNoExternalHandleCallback);
        if (Asura_Sound_Event_System::s_pxActiveEventHandleList->GetNumberOfActiveHandles() > 0) {



            ASURA_ASSERT(false, "external sound event handles remain at Shutdown()");
            Asura_Sound_Event_System::TraverseActiveEventHandleList(Asura_Sound_Event_System::StopAllCallback);
        }
    }

    delete[] s_pxActiveEventList;
    s_pxActiveEventList = NULL;
    delete s_pxActiveEventHandleList;
    s_pxActiveEventHandleList = NULL;

    ASURA_ASSERT(!s_pxInstanceCountMempool->GetNumAllocated(), "Sound event instance counts should have all been zeroed by now.");
    delete s_pxInstanceCountMempool;
    s_pxInstanceCountMempool = NULL;
    delete[] s_ppxInstanceCountTable;
    s_ppxInstanceCountTable = NULL;

    Asura_Sound_Event_Storage::Shutdown();
}





// match: 0x011BDFE0
// Asura_Sound_Event_System::Update
void Asura_Sound_Event_System::Update()
{
    g_bMixerChanged = Asura_Sound_Mixer_System::MixerChangedThisFrame();


    if (Asura_Sound_Event_System::s_pxActiveEventHandleList != NULL) {

        Asura_Sound_Event_System::TraverseActiveEventHandleList(Asura_Sound_Event_System::UpdateEventInstance);
    }

    g_bMixerChanged = false;
}

// match: 0x011BE090
// stop: incomplete: 3.5KB debug text renderer
void Asura_Sound_Event_System::Debug_RenderEventList(const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xBottomRight)
{
}




































































































































































































































































































// pdbx: overlap: the first line entry of Asura_Sound_Event_System::Debug_GetActiveEvents is line 555, but line 565 is the first free one
// match: 0x011BF480
void Asura_Sound_Event_System::Debug_GetActiveEvents(unsigned int &uActiveEvents, unsigned int &uMaxEvents)
{
    uActiveEvents = (s_pxActiveEventHandleList != NULL) ? s_pxActiveEventHandleList->GetNumberOfActiveHandles() : 0u;
    uMaxEvents = 300u;
}
// pdbx: overlap: the first line entry of Asura_Sound_Event_System::Debug_RenderEventDraw is line 562, but line 576 is the first free one
// match: 0x011BF510
// Asura_Sound_Event_System::Debug_RenderEventDraw
void Asura_Sound_Event_System::Debug_RenderEventDraw()
{
    if (Asura_Sound_Event_System::s_pxActiveEventHandleList != NULL) {
        Asura_Sound_Event_System::TraverseActiveEventHandleList(Asura_Sound_Event_System::Debug_RenderEventDrawSingle);
    }
} // pdbx: the closing brace's line entry is line 567
// pdbx: overlap: the first line entry of Asura_Sound_Event_System::Debug_RenderEventDrawSingle is line 571, but line 585 is the first free one
// match: 0x011BF570
void Asura_Sound_Event_System::Debug_RenderEventDrawSingle(int iHandle)
{

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle( iHandle ), "unexpected handle");
    const Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[iHandle];
    if (xEventInstance.GetUsePosition() && !xEventInstance.IsRangeCulled()) {
        Asura_Vector_3 xPositionWorld(xEventInstance.GetPosition());
        if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xPositionWorld, true) && xPositionWorld.z > 0.0f) {
            Asura_Vector_2 xPositionScreen(xPositionWorld.x, xPositionWorld.y);
            xPositionScreen.x = Asura_DebugText::GetNearestBlockPosX(xPositionScreen.x);
            xPositionScreen.y = Asura_DebugText::GetNearestBlockPosY(xPositionScreen.y);
            const Asura_Sound_Event *pxEvent = xEventInstance.GetEvent();
            const float fVolume = xEventInstance.GetVolumeScaleIncludingFade();
            if (pxEvent != NULL) {
                const char *pcName = pxEvent->GetName();
                if (pcName != NULL) {
                    Asura_Primitive_Render::DrawTextScreenAbs(xPositionScreen, Asura_Audio_Debug::GetColour1(1.0f), "%s", pcName);
                } else {
                    Asura_Primitive_Render::DrawTextScreenAbs(xPositionScreen, Asura_Audio_Debug::GetColour1(1.0f), "[Unknown]");
                }
            } else {
                Asura_Primitive_Render::DrawTextScreenAbs(xPositionScreen, Asura_Audio_Debug::GetColour1(1.0f), "[Unknown]");
            }
            xPositionScreen.y += Asura_Primitive_Render::GetDebugFontHeight();
            const float fVolMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * 10.0f;
            const float fVolWidth = fVolMaxWidth * fVolume;
            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPositionScreen.x, xPositionScreen.y + 1.0f), Asura_Vector_2(xPositionScreen.x + fVolMaxWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPositionScreen.y), Asura_Audio_Debug::GetColour2(1.0f));
            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPositionScreen.x, xPositionScreen.y + 1.0f), Asura_Vector_2(xPositionScreen.x + fVolWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPositionScreen.y), Asura_Audio_Debug::GetColour1(1.0f));
            Asura_Primitive_Render::DrawSphereWorld(xEventInstance.GetPosition(), xEventInstance.GetOuterRadius(), 0xFF00FF00, 24, 8);
            Asura_Primitive_Render::DrawSphereWorld(xEventInstance.GetPosition(), xEventInstance.GetInnerRadius(), 0xFFFF0000, 24, 6);
        }
    }
}



































// match: 0x011BF9C0
// stop: relocation CRC only (1380/1380 bytes and all referents identical; ucIgnore scope numbering)
void Asura_Sound_Event_System::PlayEvent(const Asura_Sound_Event *pxEvent, int *piHandleOut, const Asura_Vector_3 *pxPos, float fVolumeScale, unsigned int uSourceGuid, float fPitchScale)
{
    if (piHandleOut != NULL) {


        ASURA_ASSERT(*piHandleOut == ASURA_INVALID_HANDLE, "handle is already set, possible leak");
    }

    ASURA_ASSERTF(pxEvent, "no event specified for sound event played for source guid %d", uSourceGuid);
    if (pxEvent == NULL) {
        if (piHandleOut != NULL) {
            *piHandleOut = ASURA_INVALID_HANDLE;
        }
        return;
    }
    const bool bEndlessPlayback = pxEvent->IsEndlessPlayback();
    if (bEndlessPlayback && piHandleOut == NULL) {









        ASURA_ASSERT(false, "can't play looping events without keeping the handle");
        return;
    }
    ASURA_CPU_PROFILE_START(71, "Play Sound");
    bool bCull = false;
    if (!pxEvent->CheckPlayProbability()) {
        bCull = true;
    }
    if (!bCull && !bEndlessPlayback && pxPos != NULL) {
        const float fOuterRadius = pxEvent->GetMaxOuterRadius();








        ASURA_ASSERTF(fOuterRadius > 0.f || !pxEvent->GetNumPlayables(), "Sound event %s has 0 or negative outer radius", pxEvent->GetName());
        if (fOuterRadius < LargeFloat) {
            if (!IsSphereInRange(*pxPos, fOuterRadius)) {
                bCull = true;
            }
        }
    }
    if (pxEvent->GetReplayDelay() > 0.0f) {
        if (pxEvent->GetReplayDelay() + pxEvent->GetLastPlayTime() > Asura_Timers::GetMSecsSinceStart() * 0.001f) {
            bCull = true;
        }
    }
    if (!bCull && (!bEndlessPlayback || pxPos == NULL)) {
        unsigned int uMaxAllowedInstances = pxEvent->GetMaxInstances();
        if (uMaxAllowedInstances == 0u) {
            uMaxAllowedInstances = GetDefaultMaxInstances();
        }
        if (uMaxAllowedInstances != 0u) {
            const unsigned int uGroupID = pxEvent->GetInstanceGroupID();
            if (GetNumActiveInstances(uGroupID) >= uMaxAllowedInstances) {
                if (uMaxAllowedInstances == 0u) {
                    bCull = true;
                } else {
                    switch (pxEvent->GetCappingBehaviour()) {
                    case ASURA_SOUND_CAPPING_OLDEST:
                        StopOldestInstance(uGroupID);
                        break;
                    case ASURA_SOUND_CAPPING_NEWEST:
                        bCull = true;
                        break;
                    case ASURA_SOUND_CAPPING_FARTHEST:
                        StopFarthestInstance(uGroupID);
                        break;
                    }
                }
            }
        }
    }
    if ((!bCull || s_bSoundRegistryIgnoresCulling) && s_pfnSoundRegistryFn != NULL && uSourceGuid != 999u) {
        s_pfnSoundRegistryFn(uSourceGuid, pxPos, pxEvent->GetSoundType(), pxEvent->GetOuterRadius());
    }


    if (bCull) {
        if (piHandleOut != NULL) {
            *piHandleOut = ASURA_INVALID_HANDLE;
        }
        Asura_CPUProfile_Renderer::StopProfile(71);
        return;
    }

    int iHandle = ASURA_INVALID_HANDLE;
    bool bOK = (s_pxActiveEventHandleList != NULL) ? s_pxActiveEventHandleList->GetNewHandle(iHandle) : false;
    if (piHandleOut != NULL) {
        *piHandleOut = iHandle;
    }
    if (!bOK) {
        DumpInstancesToLogFile();







































        ASURA_ASSERT(false, "ran out of event instances to allocate");
        Asura_CPUProfile_Renderer::StopProfile(71);
        return;
    }

    if (s_pxActiveEventList != NULL) {
        s_pxActiveEventList[iHandle].ResetNumSoundRegistryupdates();
        s_pxActiveEventList[iHandle].Play(pxEvent, pxPos, fVolumeScale, fPitchScale);
        s_pxActiveEventList[iHandle].SetHasExternalHandle(piHandleOut != NULL);
        s_pxActiveEventList[iHandle].SetSourceGuid(uSourceGuid);
    }

    Asura_CPUProfile_Renderer::StopProfile(71);
}



// match: 0x011C0270
int Asura_Sound_Event_System::CreatePhononInstance(const Asura_Phonon *pxPhonon)
{

    ASURA_ASSERT(pxPhonon, "no phonon");
    if (pxPhonon == NULL) {
        return ASURA_INVALID_HANDLE;
    }


    ASURA_ASSERTF(pxPhonon->GetEvent(), "no event specified for phonon %d", pxPhonon->GetGuid());
    if (!pxPhonon->GetEvent()) {
        return ASURA_INVALID_HANDLE;
    }
    int iHandle = ASURA_INVALID_HANDLE;
    if (s_pxActiveEventHandleList != NULL && s_pxActiveEventList != NULL) {
        const bool bOK = s_pxActiveEventHandleList->GetNewHandle(iHandle);
        if (bOK) {
            s_pxActiveEventList[iHandle].SetHasExternalHandle(true);
            s_pxActiveEventList[iHandle].SetInitialPosition(pxPhonon->GetPosition());
        } else {
            DumpInstancesToLogFile();







            ASURA_ASSERT(false, "ran out of event instances to allocate");
        }
    }
    return iHandle;
}
// match: 0x011C0500
// stop: relocation CRC only (239/239 bytes and all referents identical; ucIgnore scope numbering)
void Asura_Sound_Event_System::UpdatePhononInstanceParameters(int iHandle, const Asura_Phonon *pxPhonon)
{
    if (s_pxActiveEventHandleList == NULL) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return;
    ASURA_ASSERT(false, "UpdatePhononInstanceParameters() not implemented yet"); }
// match: 0x011C0630
// stop: relocation CRC only (705/705 bytes and all referents identical; ucIgnore scope numbering)
void Asura_Sound_Event_System::TriggerPhononInstanceEventPlay(int iHandle, const Asura_Phonon *pxPhonon)
{
    if (s_pxActiveEventHandleList == NULL) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return;
    ASURA_ASSERT(!s_pxActiveEventList[iHandle].IsPlaying(), "Phonon already playing?");
    const Asura_Sound_Event *pxEvent = pxPhonon->GetEvent();

    ASURA_ASSERT(pxEvent, "");
    if (!pxEvent->CheckPlayProbability()) {
        return;
    }
    if (s_pfnSoundRegistryFn != NULL && pxPhonon->GetGuid() != 999u) {
        Asura_Vector_3 xPos = pxPhonon->GetPosition();
        s_pfnSoundRegistryFn(pxPhonon->GetGuid(), &xPos, pxEvent->GetSoundType(), pxEvent->GetOuterRadius());
    }
    unsigned int uMaxAllowedInstances = pxEvent->GetMaxInstances();
    if (uMaxAllowedInstances == 0u) {
        uMaxAllowedInstances = GetDefaultMaxInstances();
    }
    if (uMaxAllowedInstances != 0u) {
        const unsigned int uGroupID = pxEvent->GetInstanceGroupID();
        if (GetNumActiveInstances(uGroupID) >= uMaxAllowedInstances) {
            return;
        }
    }
    if (pxEvent->GetReplayDelay() > 0.0f) {
        if (pxEvent->GetReplayDelay() + pxEvent->GetLastPlayTime() > Asura_Timers::GetMSecsSinceStart() * 0.001f) {
            return;
        }
    }
    s_pxActiveEventList[iHandle].Stop();
    s_pxActiveEventList[iHandle].Play(pxPhonon);
}





















// pdbx: overlap: the first line entry of Asura_Sound_Event_System::Stop is line 903, but line 920 is the first free one
// match: 0x011C09B0
// Asura_Sound_Event_System::Stop
void Asura_Sound_Event_System::Stop(int &iHandleRef, float fFadeOut, bool bAllowOutro)
{
    static unsigned char ucIgnore;
    if (iHandleRef == -1) {
        return;
    }
    if (Asura_Sound_Event_System::s_pxActiveEventHandleList != NULL && Asura_Sound_Event_System::s_pxActiveEventList != NULL) {



        ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandleRef), "unexpected handle");
        s_pxActiveEventList[iHandleRef].SetHasExternalHandle(false);
        s_pxActiveEventList[iHandleRef].FadeOut(fFadeOut, bAllowOutro);
        if (!s_pxActiveEventList[iHandleRef].IsPlaying()) {
            Asura_Sound_Event_System::ReleaseActiveEventHandle(iHandleRef);
        }
    }
    iHandleRef = -1;
} // pdbx: the closing brace's line entry is line 924







// pdbx: overlap: the first line entry of Asura_Sound_Event_System::FinishedWithHandle is line 931, but line 939 is the first free one
// match: 0x011C0B20
void Asura_Sound_Event_System::FinishedWithHandle(int &iHandleRef)
{
    if (s_pxActiveEventHandleList != NULL && s_pxActiveEventList != NULL) {



        ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandleRef), "unexpected handle");
        if (iHandleRef == ASURA_INVALID_HANDLE) {
            return;
        }
        Asura_Sound_Event_Instance &xInstance = s_pxActiveEventList[iHandleRef];

        ASURA_ASSERTF(!xInstance.IsLooping(), "shouldn't finish with handle of looping event (%s)", xInstance.GetEvent() ? xInstance.GetEvent()->GetName() : "unknown");
        if (xInstance.IsLooping()) {
            xInstance.Stop();
        }
        xInstance.SetHasExternalHandle(false);
    }
    iHandleRef = ASURA_INVALID_HANDLE;
}








// match: 0x011C0D60
bool Asura_Sound_Event_System::IsPlaying(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return false;
    if (iHandle == ASURA_INVALID_HANDLE) return false;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    return s_pxActiveEventList[iHandle].IsPlaying();
}
// match: 0x011C0E50
bool Asura_Sound_Event_System::IsRangeCulled(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return false;
    if (iHandle == ASURA_INVALID_HANDLE) return false;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    return s_pxActiveEventList[iHandle].IsRangeCulled();
}
// match: 0x011C0F40
unsigned int Asura_Sound_Event_System::GetSoundEventHashID(const int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return 0u;
    if (iHandle == ASURA_INVALID_HANDLE) return 0u;
    const Asura_Sound_Event *pxEvent = s_pxActiveEventList[iHandle].GetEvent();
    return pxEvent ? pxEvent->GetHashID() : 0u;
}


// match: 0x011C1000
bool Asura_Sound_Event_System::IsLooping(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return false;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return false;
    return s_pxActiveEventList[iHandle].IsLooping();
}


// match: 0x011C10F0
void Asura_Sound_Event_System::UpdatePosition(int iHandle, const Asura_Vector_3 &xPos)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return;
    if (s_pfnSoundRegistryFn != NULL && s_pxActiveEventList[iHandle].GetSourceGuid() != 999u && s_pxActiveEventList[iHandle].GetEvent() != NULL) {
        if (Asura_Timers::GetLocalScaledTime() - s_pxActiveEventList[iHandle].GetStartTime() >= 2.0f * s_pxActiveEventList[iHandle].GetNumSoundRegistryUpdates()) {
            const Asura_Sound_Event &xEvent = *s_pxActiveEventList[iHandle].GetEvent();
            s_pxActiveEventList[iHandle].IncrementNumSoundRegistryUpdates();
            s_pfnSoundRegistryFn(s_pxActiveEventList[iHandle].GetSourceGuid(), &xPos, xEvent.GetSoundType(), xEvent.GetOuterRadius());
        }
    }
    s_pxActiveEventList[iHandle].SetPosition(xPos);
}







// match: 0x011C1460
void Asura_Sound_Event_System::SetVolumeScale(int iHandle, float fVolumeScale)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return;
    s_pxActiveEventList[iHandle].SetVolumeScale(fVolumeScale);
}
// match: 0x011C1560
float Asura_Sound_Event_System::GetVolumeScale(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return 1.0f;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return 1.0f;
    return s_pxActiveEventList[iHandle].GetVolumeScale();
}

// match: 0x011C1690
void Asura_Sound_Event_System::SetPitchScale(int iHandle, float fPitchScale)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return;
    s_pxActiveEventList[iHandle].SetPitchScale(fPitchScale);
}
// match: 0x011C1790
float Asura_Sound_Event_System::GetPitchScale(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return 1.0f;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return 1.0f;
    return s_pxActiveEventList[iHandle].GetPitchScale();
}

// match: 0x011C1880
float Asura_Sound_Event_System::GetOuterRadius(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return 0.0f;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    if (iHandle == ASURA_INVALID_HANDLE) return 0.0f;
    return s_pxActiveEventList[iHandle].GetOuterRadius();
}
// match: 0x011C1970
void Asura_Sound_Event_System::UpdateEventInstance(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[iHandle];
    if (xEventInstance.GetWaitingToBeReleased()) return;
    xEventInstance.Update(g_bMixerChanged);
    if (!xEventInstance.IsPlaying() && xEventInstance.NoExternalHandle()) {
        xEventInstance.Stop();
        ReleaseActiveEventHandle(iHandle);
    }
}



// match: 0x011C1B00
// stop: relocation CRC only (373/373 bytes and all referents identical; ucIgnore scope numbering)
void Asura_Sound_Event_System::StopAllWithNoExternalHandleCallback(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[iHandle];
    if (xEventInstance.NoExternalHandle()) {
        Stop(iHandle, 0.0f, true);
        return;
    }
    const Asura_Sound_Event *pxEvent = xEventInstance.GetEvent();
    const char *szEvent = pxEvent ? pxEvent->GetName() : "unknown";




    ASURA_ASSERTF(false, "event %s still has outstanding handle\n", szEvent);
}



// match: 0x011C1CE0
void Asura_Sound_Event_System::StopAllCallback(int iHandle)
{
    if (s_pxActiveEventHandleList == NULL) return;

    ASURA_ASSERT(s_pxActiveEventHandleList->IsActiveHandle(iHandle), "unexpected handle");
    Stop(iHandle, 0.0f, true);
}




















// match: 0x011C1DC0
unsigned int Asura_Sound_Event_System::GetNumActiveInstances(unsigned int uGroupID)
{
    ASURA_ASSERT(s_pxInstanceCountMempool && s_ppxInstanceCountTable, "");
    if (!s_pxInstanceCountMempool || !s_ppxInstanceCountTable) return 0u;
    unsigned int uIndex = uGroupID & 31;
    Asura_SoundEvent_InstanceCount *pxEntry = s_ppxInstanceCountTable[uIndex];
    while (pxEntry != NULL) {
        if (pxEntry->m_uGroupID == uGroupID) {
            return pxEntry->m_uCount;
        } else {
            pxEntry = pxEntry->m_pxNext;
        }
    }
    return 0u;
}








// match: 0x011C1EE0
void Asura_Sound_Event_System::AddToActiveInstanceCount(unsigned int uGroupID)
{
    ASURA_ASSERT(s_pxInstanceCountMempool && s_ppxInstanceCountTable, "");
    if (!s_pxInstanceCountMempool || !s_ppxInstanceCountTable) return;
    unsigned int uIndex = uGroupID & 31;
    Asura_SoundEvent_InstanceCount *pxEntry = s_ppxInstanceCountTable[uIndex];
    while (pxEntry != NULL) {
        if (pxEntry->m_uGroupID == uGroupID) {
            ++pxEntry->m_uCount;
            return;
        } else {
            pxEntry = pxEntry->m_pxNext;
        }
    }
    pxEntry = static_cast<Asura_SoundEvent_InstanceCount *>(s_pxInstanceCountMempool->Allocate());









    ASURA_ASSERT(pxEntry, "Ran out of space in sound event instance count pool");
    if (pxEntry != NULL) {
        pxEntry->m_uGroupID = uGroupID;
        pxEntry->m_uCount = 1u;
        pxEntry->m_pxNext = s_ppxInstanceCountTable[uIndex];
        s_ppxInstanceCountTable[uIndex] = pxEntry;
    }
}

// match: 0x011C20C0
void Asura_Sound_Event_System::RemoveFromActiveInstanceCount(unsigned int uGroupID)
{
    ASURA_ASSERT(s_pxInstanceCountMempool && s_ppxInstanceCountTable, "");
    if (!s_pxInstanceCountMempool || !s_ppxInstanceCountTable) return;
    unsigned int uIndex = uGroupID & 31;
    Asura_SoundEvent_InstanceCount **ppxEntry = &s_ppxInstanceCountTable[uIndex];
    while (*ppxEntry != NULL) {
        Asura_SoundEvent_InstanceCount *pxEntry = *ppxEntry;
        if (pxEntry->m_uGroupID == uGroupID) {
            --pxEntry->m_uCount;
            if (pxEntry->m_uCount == 0u) {
                *ppxEntry = pxEntry->m_pxNext;
                s_pxInstanceCountMempool->Deallocate(pxEntry);
            }
            return;
        } else {
            ppxEntry = &((*ppxEntry)->m_pxNext);
        }
    }











    ASURA_ASSERT(0, "Failed to find an entry for this ID");
}

// match: 0x011C2280
void Asura_Sound_Event_System::StopOldestInstance(const unsigned int uGroupID)
{
    int iOldest = -1;
    float fOldest = Asura_Timers::GetLocalUnscaledTime();
    for (int iCurEvent = 0; iCurEvent < 300; ++iCurEvent) {
        const Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[iCurEvent];
        if (xEventInstance.GetInstanceGroupID() == uGroupID) {
            if (fOldest > xEventInstance.GetStartTime()) {
                iOldest = iCurEvent;
                fOldest = xEventInstance.GetStartTime();
            }
        }
    }
    if (iOldest == -1) {
        return;
    }
    s_pxActiveEventList[iOldest].Stop();
    if (s_pxActiveEventList[iOldest].NoExternalHandle()) {
        ReleaseActiveEventHandle(iOldest);
    }
}









// match: 0x011C23E0
void Asura_Sound_Event_System::StopFarthestInstance(const unsigned int uGroupID)
{
    int iFarthest = -1;
    float fFarthest = 0.0f;
    for (int iCurEvent = 0; iCurEvent < 300; ++iCurEvent) {
        const Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[iCurEvent];
        if (xEventInstance.GetInstanceGroupID() == uGroupID) {
            float fDistance = 999999.0f;
            for (unsigned int uListenerIdx = 0u; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
                if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
                    continue;
                }
                Asura_Vector_3 xListenerPosition;
                Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
                fDistance = Asura_Maths::Min<float>(fDistance, (xEventInstance.GetPosition() - xListenerPosition).MagnitudeSquared());
            }
            if (fDistance > fFarthest) {
                iFarthest = iCurEvent;
                fFarthest = fDistance;
            }
        }
    }
    if (iFarthest == -1) {
        return;
    }
    s_pxActiveEventList[iFarthest].Stop();
    if (s_pxActiveEventList[iFarthest].NoExternalHandle()) {
        Asura_Sound_Event_System::ReleaseActiveEventHandle(iFarthest);
    }
} // pdbx: the closing brace's line entry is line 1306


















// pdbx: overlap: the first line entry of Asura_Sound_Event_System::IsSphereInRange is line 1310, but line 1399 is the first free one
// match: 0x011C2630
bool Asura_Sound_Event_System::IsSphereInRange(const Asura_Vector_3 &xPosition, float fRadius)
{
    const float fRSqd = fRadius * fRadius;
    for (unsigned int uListenerIdx = 0u; uListenerIdx < Asura_Audio_System::GetNumberOfListeners(); ++uListenerIdx) {
        if (!Asura_Audio_System::IsListenerActive(uListenerIdx)) {
            continue;
        }
        Asura_Vector_3 xListenerPosition;
        Asura_Audio_System::GetListenerPosition(&xListenerPosition, NULL, uListenerIdx);
        if ((xPosition - xListenerPosition).MagnitudeSquared() < fRSqd) {
            return true;
        }
    }
    return false;
}





// pdbx: overlap: the first line entry of Asura_Sound_Event_System::TraverseActiveEventHandleList is line 1333, but line 1420 is the first free one
// match: 0x011C2760
// Asura_Sound_Event_System::TraverseActiveEventHandleList
void Asura_Sound_Event_System::TraverseActiveEventHandleList(void (__cdecl *pfnCallback)(int))
{
    ASURA_ASSERT(!s_bIsTraversingActiveEventHandleList, "Already traversing sound event handle list");
    Asura_Sound_Event_System::s_bIsTraversingActiveEventHandleList = true;
    Asura_Sound_Event_System::s_pxActiveEventHandleList->Traverse(pfnCallback);
    Asura_Sound_Event_System::s_bIsTraversingActiveEventHandleList = false;
    if (Asura_Sound_Event_System::s_bHandlesQueuedForRelease) {
        Asura_Sound_Event_System::s_pxActiveEventHandleList->Traverse(Asura_Sound_Event_System::ReleaseHandlesCallback);
        Asura_Sound_Event_System::s_bHandlesQueuedForRelease = false;
    }
} // pdbx: the closing brace's line entry is line 1349





// pdbx: overlap: the first line entry of Asura_Sound_Event_System::ReleaseActiveEventHandle is line 1352, but line 1434 is the first free one
// match: 0x011C2940
// Asura_Sound_Event_System::ReleaseActiveEventHandle
void Asura_Sound_Event_System::ReleaseActiveEventHandle(int iHandle)
{
    if (iHandle >= 0 && iHandle < 300) {
        if (Asura_Sound_Event_System::s_bIsTraversingActiveEventHandleList) {
            s_pxActiveEventList[iHandle].SetWaitingToBeReleased(true);
            Asura_Sound_Event_System::s_bHandlesQueuedForRelease = true;
            return;
        }
        s_pxActiveEventList[iHandle].SetWaitingToBeReleased(false);
        Asura_Sound_Event_System::s_pxActiveEventHandleList->ReleaseHandle(iHandle);
    }
} // pdbx: the closing brace's line entry is line 1367




// pdbx: overlap: the first line entry of Asura_Sound_Event_System::ReleaseHandlesCallback is line 1370, but line 1449 is the first free one
// match: 0x011C2A60
void Asura_Sound_Event_System::ReleaseHandlesCallback(int iHandle)
{
    if (!s_pxActiveEventHandleList || !s_pxActiveEventList) return;
    Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[iHandle];
    if (xEventInstance.GetWaitingToBeReleased()) {
        xEventInstance.SetWaitingToBeReleased(false);
        s_pxActiveEventHandleList->ReleaseHandle(iHandle);
    }
}

// pdbx: overlap: the first line entry of Asura_Sound_Event_System::DumpInstancesToLogFile is line 1382, but line 1466 is the first free one
// match: 0x011C2B20
void Asura_Sound_Event_System::DumpInstancesToLogFile()
{
    static bool bHasDumpedInstances = false;
    if (bHasDumpedInstances) {
        return;
    }
    bHasDumpedInstances = true;

    const char *szLogfile = "logfiles\\SoundEvents.txt";
    __Asura_LogfileOutput(szLogfile, " >> Start dump of sound event instances \n\n ");

    const Asura_Sound_Event_Instance *apxSortedEvents[300];
    unsigned int uNumEvents = 0u;
    unsigned int uNumRangeCulledEvents = 0u;
    unsigned int uNumUnreleasedHandles = 0u;

    for (unsigned int uCurEvent = 0u; uCurEvent < 300u; ++uCurEvent) {
        const Asura_Sound_Event_Instance &xEventInstance = s_pxActiveEventList[uCurEvent];
        if (xEventInstance.IsPlaying() || !xEventInstance.NoExternalHandle()) {
            if (xEventInstance.GetEvent()) {
                apxSortedEvents[uNumEvents++] = &xEventInstance;
            } else {
                ++uNumUnreleasedHandles;
            }
            if (xEventInstance.IsRangeCulled()) {
                ++uNumRangeCulledEvents;
            }
        }
    }

    Asura_SortAndSearch::Quicksort<const Asura_Sound_Event_Instance *>(apxSortedEvents, uNumEvents, CompareEventInstances);
    __Asura_LogfileOutput(szLogfile, "Handles used by range culled events {R}:  %u\n", uNumRangeCulledEvents);
    __Asura_LogfileOutput(szLogfile, "Handles waiting for release :  %u\n", uNumUnreleasedHandles);

    unsigned int uTotalControllers = 0u;
    unsigned int uPrevEventHash = 0u;

    for (unsigned int uCurEvent = 0u; uCurEvent < uNumEvents; ++uCurEvent) {
        const Asura_Sound_Event_Instance &xEventInstance = *apxSortedEvents[uCurEvent];
        const Asura_Sound_Event *pxEvent = xEventInstance.GetEvent();
        const bool bRangeCulled = xEventInstance.IsRangeCulled();
        if (pxEvent != NULL) {
            unsigned int uNumControllers = xEventInstance.GetNumControllers();
            uTotalControllers += uNumControllers;
            unsigned int uHashID = pxEvent->GetHashID();
            if (uPrevEventHash == uHashID) {
                continue;
            }
            uPrevEventHash = uHashID;
            unsigned int uNumInstances = 1u;
            for (unsigned int uTemp = uCurEvent + 1; uTemp < uNumEvents; ++uTemp) {
                const Asura_Sound_Event *pxNextEvent = apxSortedEvents[uTemp]->GetEvent();
                if (pxNextEvent == NULL || pxNextEvent->GetHashID() != uHashID) {
                    break;
                }
                ++uNumInstances;
                uNumControllers += apxSortedEvents[uTemp]->GetNumControllers();
            }
            const char *szName = "";
            szName = pxEvent->GetName();
            if (uNumInstances > 1u) {
                __Asura_LogfileOutput(szLogfile, "[%u] %s %s\n", uNumInstances, szName, bRangeCulled ? "{R}" : "");
            } else {
                __Asura_LogfileOutput(szLogfile, "%s %s\n", szName, bRangeCulled ? "{R}" : "");
            }
            unsigned int uNumPlayables = pxEvent->GetNumPlayables();
            for (unsigned int n = 0u; n < uNumPlayables; ++n) {
                const Asura_Sound_Playable *pxPlayable = pxEvent->GetPlayableSound(n);
                if (pxPlayable->IsEvent()) {
                    const Asura_Sound_Event *pxChildEvent = static_cast<const Asura_Sound_Event *>(pxPlayable);
                    if (pxChildEvent != NULL) {
                        __Asura_LogfileOutput(szLogfile, ">> %s\n", pxChildEvent->GetName());
                    }
                }
            }
        }
    }
    __Asura_LogfileOutput(szLogfile, "%u/%u Event Controllers used\n", uTotalControllers, 128);
    __Asura_LogfileOutput(szLogfile, " >> End dump of sound event instances \n\n ");
}
























#include "SpecialFX/Asura_CFX_Effect.h"
#include "SpecialFX/Asura_CollisionFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Handle.h"
#include "Decals/Asura_Decal_Manager.h"

// data: 0x019A0858
static const float fASURA_CFX_MIN_REPEAT_DELAY = 0.3f;
// data: 0x019A085C
static const float fASURA_CFX_MAX_REPEAT_DELAY = 0.5f;
// data: 0x019A0864
static const float fMAX_DECAL_NORMAL_VELOCITY_COSINE = 0.9962f;

// match: 0x011D0C10
Asura_CFX_Effect::Asura_CFX_Effect(unsigned int uFlags)
    : m_pxEntry(NULL)
    , m_fDestroyDelay(fASURA_CFX_DESTROY_DELAY)
    , m_uFlags(0u)
    , m_fMinRepeatDelay(fASURA_CFX_MIN_REPEAT_DELAY)
    , m_fMaxRepeatDelay(fASURA_CFX_MAX_REPEAT_DELAY)
    , m_fNextRepeatTime(0.0f)
    , m_uLastFaceID(0u)
    , m_xLastPosition(0.0f, 0.0f, 0.0f)
{
    SetFlags(uFlags);
}



// pdbx: overlap: the first line entry of Asura_CFX_Effect::SetFlags is line 63, but line 61 is the first free one
// match: 0x011D0F80
// Asura_CFX_Effect::SetFlags
void Asura_CFX_Effect::SetFlags(unsigned int uFlags)
{
    const unsigned int uStateFlags = m_uFlags & 0xFF000000;
    m_uFlags = uFlags & 0xFFFFFF;
    m_uFlags = m_uFlags | uStateFlags;
} // pdbx: the closing brace's line entry is line 67

// pdbx: overlap: the first line entry of Asura_CFX_Effect::SetStartedState is line 73, but line 71 is the first free one
// match: 0x011D0FF0
// Asura_CFX_Effect::SetStartedState
void Asura_CFX_Effect::SetStartedState(bool bStarted)
{
    if (bStarted) {
        m_uFlags = m_uFlags | 0x1000000;
        return;
    }
    m_uFlags = m_uFlags & 0xFEFFFFFF;

}





// match: 0x011D1060
// Asura_CFX_Effect::SetLastFaceID
void Asura_CFX_Effect::SetLastFaceID(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    if (xCollInfo.IsEnvironmentCollision()) {

        m_uLastFaceID = xCollInfo.GetEnvironmentFaceID();
    }
}



// match: 0x011D1160
// Asura_CFX_Effect::SetNextRepeatTime
void Asura_CFX_Effect::SetNextRepeatTime()
{
    if (m_uFlags & 8) {
        m_fNextRepeatTime = Asura_Timers::GetLocalScaledTime();
        if (m_fMinRepeatDelay == m_fMaxRepeatDelay) {
            m_fNextRepeatTime += m_fMinRepeatDelay;
        } else {
            m_fNextRepeatTime += Asura_Random::GetFloat(m_fMinRepeatDelay, m_fMaxRepeatDelay);
        }
    } else {
        m_fNextRepeatTime = 0.0f;
    }
}












// match: 0x011D1250
bool Asura_CFX_Effect::HasRepeatDelayExpired() const
{
    if (GetShouldRestartAfterDelay()) {
        return (Asura_Timers::GetLocalScaledTime() >= m_fNextRepeatTime);
    }
    return true;
}






// match: 0x011D1340
// Asura_CFX_Effect::ShouldRestart
bool Asura_CFX_Effect::ShouldRestart(bool bPlaying) const
{
    if (GetShouldRestartIfFinished()) {


        if (!bPlaying) {

            return HasRepeatDelayExpired();
        }
    } else {
        if (GetShouldRestartAfterDelay()) {


            return HasRepeatDelayExpired();
        }
    }
    return false;
}


// match: 0x011D1430
// Asura_CFX_Effect::Start
void Asura_CFX_Effect::Start(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    SetStartedState(true);
    SetLastFaceID(xCollInfo);
    SetNextRepeatTime();
    m_xLastPosition = xCollInfo.GetPosition();

    if (IsOneShot()) {

        ReleaseHandles();
    }
}



// match: 0x011D1540
// Asura_CFX_Effect::Stop
void Asura_CFX_Effect::Stop(bool bImmediate)
{
    SetStartedState(false);
}




// match: 0x011D15A0
// Asura_CFX_Effect::SetLastPosition
void Asura_CFX_Effect::SetLastPosition(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    m_xLastPosition = xCollInfo.GetPosition();
}




// match: 0x011D1600
// Asura_CFX_Effect::CheckForRestart
bool Asura_CFX_Effect::CheckForRestart(const Asura_Physics_CollisionFX_Report &xCollInfo, bool bPlaying)
{
    if (ShouldRestart(bPlaying)) {
        UpdateParameters(xCollInfo);
        Restart(xCollInfo);
        return true;
    }

    if (m_uFlags & 0x10) {
        if (GetSlidingState() && HasRepeatDelayExpired()) {
            const bool bRestart = UpdateParameters(xCollInfo);
            if (bRestart) {
                Restart(xCollInfo);
                return true;
            }
        }
    }

    return false;
}



















// match: 0x011D17F0
// Asura_CFX_PFX_Handle::Asura_CFX_PFX_Handle
Asura_CFX_PFX_Handle::Asura_CFX_PFX_Handle(unsigned int uPFXHash, unsigned int uFlags)
    : m_uPFXHash(uPFXHash), m_uPFXFlags(uFlags), m_uPFXEffectID(0u), m_xLastNormal(0.0f, 0.0f, 0.0f)
{
}
// match: 0x011D1890
// Asura_CFX_PFX_Handle::Start
void Asura_CFX_PFX_Handle::Start(Asura_CFX_Effect &xParent, const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    if (m_uPFXHash != 0u) {

        Asura_Vector_3 xPosition(xCollInfo.GetPosition());
        Asura_Vector_3 xNormal(xCollInfo.GetNormal());
        Start(xParent, xPosition, xNormal, xCollInfo.GetObject1EntityGuid());
    }
}

// match: 0x011D1A10
void Asura_CFX_PFX_Handle::Start(Asura_CFX_Effect &xParent, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal, unsigned int uSource)
{
    if (m_uPFXHash != 0u) {

        ASURA_ASSERT(m_uPFXEffectID == ASURA_PFX_INVALID_EFFECT_ID, "PFX effect ID should be invalid.");
        m_xLastNormal = xNormal;
        m_uPFXEffectID = Asura_PFX_Effect::Create(xPosition, m_xLastNormal, m_uPFXHash, NULL, static_cast<unsigned short>(m_uPFXFlags), uSource, NULL);

        ASURA_ASSERTF(m_uPFXEffectID != ASURA_PFX_INVALID_EFFECT_ID, "Failed to start PFX (0x%08x)", m_uPFXHash);
        if (m_uPFXEffectID != 0u) {
            xParent.SetCreatedPFXState();
            xParent.SetUpdatedPositionState();
            xParent.SetUpdatedNormalState();
        }
    }
}
// pdbx: overlap: the first line entry of Asura_CFX_PFX_Handle::Update is line 278, but line 282 is the first free one
// match: 0x011D1CB0
// Asura_CFX_PFX_Handle::Update
void Asura_CFX_PFX_Handle::Update(Asura_CFX_Effect &xParent, const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    if (xParent.GetUpdatePosition() && m_uPFXEffectID != 0u) {
        Asura_Vector_3 xPosition(xCollInfo.GetPosition());
        if (xParent.GetUpdateDirection()) {
            m_xLastNormal = xCollInfo.GetNormal();
            Asura_PFX_System::SetEffectPosition(m_uPFXEffectID, xPosition, m_xLastNormal, false);
            xParent.SetUpdatedNormalState();
        } else {
            Asura_PFX_System::SetEffectPosition(m_uPFXEffectID, xPosition, false);
        }
        xParent.SetUpdatedPositionState();
    }
} // pdbx: the closing brace's line entry is line 295



// pdbx: overlap: the first line entry of Asura_CFX_PFX_Handle::Update is line 298, but line 299 is the first free one
// match: 0x011D1E90
// Asura_CFX_PFX_Handle::Update
void Asura_CFX_PFX_Handle::Update(Asura_CFX_Effect &xParent)
{
    if (xParent.GetUpdatePosition() && m_uPFXEffectID != 0u) {
        if (xParent.GetUpdateDirection()) {
            Asura_PFX_System::SetEffectPosition(m_uPFXEffectID, xParent.GetLastPosition(), m_xLastNormal, false);
            xParent.SetUpdatedNormalState();
        } else {
            Asura_PFX_System::SetEffectPosition(m_uPFXEffectID, xParent.GetLastPosition(), false);
        }
        xParent.SetUpdatedPositionState();
    }
} // pdbx: the closing brace's line entry is line 312



// pdbx: overlap: the first line entry of Asura_CFX_PFX_Handle::Stop is line 316, but line 314 is the first free one
// match: 0x011D1FB0
// Asura_CFX_PFX_Handle::Stop
void Asura_CFX_PFX_Handle::Stop(bool bImmediate)
{
    if (m_uPFXEffectID != 0u) {
        Asura_PFX_System::StopEffect(m_uPFXEffectID, bImmediate);
        m_uPFXEffectID = 0u;
    }
} // pdbx: the closing brace's line entry is line 322
// pdbx: overlap: the first line entry of Asura_CFX_PFX_Handle::IsPlaying is line 326, but line 324 is the first free one
// match: 0x011D2030
// Asura_CFX_PFX_Handle::IsPlaying
bool Asura_CFX_PFX_Handle::IsPlaying() const
{
    return Asura_PFX_System::DoesEffectExist(m_uPFXEffectID);
} // pdbx: the closing brace's line entry is line 328
// pdbx: overlap: the first line entry of Asura_CFX_PFX_Handle::GetBoundingBox is line 332, but line 331 is the first free one
// match: 0x011D2090
// Asura_CFX_PFX_Handle::GetBoundingBox
const Asura_Bounding_Box *Asura_CFX_PFX_Handle::GetBoundingBox() const
{
    return Asura_PFX_System::GetEffectBB(m_uPFXEffectID);
} // pdbx: the closing brace's line entry is line 334




// match: 0x011D20F0
// Asura_CFX_SE_Handle::Asura_CFX_SE_Handle
Asura_CFX_SE_Handle::Asura_CFX_SE_Handle(unsigned int uSEHash, float fVolumeScale)
    : m_uSEHash(uSEHash), m_iSoundHandle(-1)
{
    m_fVolumeScale = fVolumeScale;
}
// match: 0x011D2160
void Asura_CFX_SE_Handle::Start(Asura_CFX_Effect &xParent, const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    if (m_uSEHash != 0u) {
        Asura_Vector_3 xPosition(xCollInfo.GetPosition());
        Start(xParent, xPosition);
    }
}

// match: 0x011D2220
void Asura_CFX_SE_Handle::Start(Asura_CFX_Effect &xParent, const Asura_Vector_3 &xPosition)
{
    if (m_uSEHash != 0u) {

        ASURA_ASSERT(m_iSoundHandle == ASURA_INVALID_HANDLE, "Sound event handle should be invalid.");
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uSEHash);

        ASURA_ASSERTF(pxEvent, "Failed to find sound event (0x%08x)", m_uSEHash);
        if (pxEvent != NULL) {
            unsigned int uSource = 999u;
            if (xParent.GetEntry()) {
                if (xParent.GetEntry()->GetGuid1()) {
                    uSource = xParent.GetEntry()->GetGuid1();
                }
            }
            Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iSoundHandle, &xPosition, m_fVolumeScale, uSource, 1.0f);
            xParent.SetCreatedSEState();
            xParent.SetUpdatedPositionState();
        }
    }
}
// pdbx: overlap: the first line entry of Asura_CFX_SE_Handle::Update is line 382, but line 391 is the first free one
// match: 0x011D24D0
// Asura_CFX_SE_Handle::Update
void Asura_CFX_SE_Handle::Update(Asura_CFX_Effect &xParent, const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    Asura_Vector_3 xPosition(xCollInfo.GetPosition());
    Update(xParent, xPosition);
} // pdbx: the closing brace's line entry is line 385
// pdbx: overlap: the first line entry of Asura_CFX_SE_Handle::Update is line 388, but line 399 is the first free one
// match: 0x011D2580
// Asura_CFX_SE_Handle::Update
void Asura_CFX_SE_Handle::Update(Asura_CFX_Effect &xParent, const Asura_Vector_3 &xPosition)
{
    if (xParent.GetUpdatePosition()) {
        if (IsPlaying()) {
            Asura_Sound_Event_System::UpdatePosition(m_iSoundHandle, xPosition);
            xParent.SetUpdatedPositionState();
        }
    }
} // pdbx: the closing brace's line entry is line 394
// match: 0x011D2610
void Asura_CFX_SE_Handle::Stop(bool bImmediate)
{
    if (m_iSoundHandle != ASURA_INVALID_HANDLE) {
        float fFadeOut = 0.0f;
        if (!bImmediate && Asura_Sound_Event_System::IsPlaying(m_iSoundHandle)) {
            fFadeOut = Asura_CollisionFX_System::GetParameters().m_fSoundEventFadeOutTime;
        }
        Asura_Sound_Event_System::Stop(m_iSoundHandle, fFadeOut, true);
    }
}


// match: 0x011D2710
bool Asura_CFX_SE_Handle::IsPlaying() const
{
    return (m_iSoundHandle != ASURA_INVALID_HANDLE && Asura_Sound_Event_System::IsPlaying(m_iSoundHandle));
}

// match: 0x011D27A0
void Asura_CFX_SE_Handle::ReleaseHandle()
{
    if (m_iSoundHandle != ASURA_INVALID_HANDLE) {
        Asura_Sound_Event_System::FinishedWithHandle(m_iSoundHandle);
    }
}
// pdbx: overlap: the first line entry of Asura_CFX_SE_Handle::SetVolumeScale is line 428, but line 446 is the first free one
// match: 0x011D2810
// Asura_CFX_SE_Handle::SetVolumeScale
void Asura_CFX_SE_Handle::SetVolumeScale(Asura_CFX_Effect &xParent, float fScale, bool bUpdateSE)
{
    const float fOldVolume = m_fVolumeScale;
    ASURA_ASSERT(fScale>=0.0f, "Invalid volume scale");
    if (fScale >= 0.0f) {
        m_fVolumeScale = fScale;
    }
    if (bUpdateSE) {
        if (IsPlaying()) {
            Asura_Sound_Event_System::SetVolumeScale(m_iSoundHandle, m_fVolumeScale);
            if (fOldVolume != m_fVolumeScale) {
                xParent.SetUpdatedVolumeState();
            }
        }
    }
} // pdbx: the closing brace's line entry is line 444







// pdbx: overlap: the first line entry of Asura_CFX_Decal_Handle::Asura_CFX_Decal_Handle is line 455, but line 467 is the first free one
// match: 0x011D29A0
// Asura_CFX_Decal_Handle::Asura_CFX_Decal_Handle
Asura_CFX_Decal_Handle::Asura_CFX_Decal_Handle(const Asura_DecalSet_Properties *pxProperties)
    : m_bCreatedDecalSuccessfully(false)
{
    if (pxProperties != NULL) {
        m_xProperties = *pxProperties;
    }
}

// match: 0x011D2B00
void Asura_CFX_Decal_Handle::Reset()
{
    m_xProperties = Asura_DecalSet_Properties(0u, 0, 1.0f, 0.0f, 0u);
}


// match: 0x011D2B80
void Asura_CFX_Decal_Handle::Start(Asura_CFX_Effect_PFX_SE_Decal &xParent, const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    const unsigned int uDecalSetHash = m_xProperties.GetDecalSetHash();
    m_bCreatedDecalSuccessfully = false;
    if (uDecalSetHash != 0u) {
        if (xCollInfo.IsEnvironmentCollision()) {
            Asura_Vector_3 xPosition(xCollInfo.GetPosition());
            Asura_Vector_3 xNormal(xCollInfo.GetNormal());




            ASURA_ASSERT((xNormal.MagnitudeSquared() <= 1.001f), "Non-normalised normal used for decal creation.");
            if (xParent.GetAlignDecalTopWithVelocity()) {
                Asura_Vector_3 xVel(xCollInfo.GetRelVelocity());
                xVel.Normalise();
                if (Asura_Maths::Abs(xVel * xNormal) < fMAX_DECAL_NORMAL_VELOCITY_COSINE) {
                    xParent.SetTopDirection(xVel);
                    Start(xParent, xPosition, xNormal, &xVel);
                }
            } else {
                xParent.SetTopDirection(Asura_Maths::ZeroVector3);
                Start(xParent, xPosition, xNormal, NULL);
            }
        }
    }
}



























// match: 0x011D2FC0
// Asura_CFX_Decal_Handle::Start
void Asura_CFX_Decal_Handle::Start(const Asura_CFX_Effect_PFX_SE_Decal &xParent, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal, const Asura_Vector_3 *pxTopDirection)
{
    m_bCreatedDecalSuccessfully = true;

    if (pxTopDirection != NULL) {

        Asura_Decal_CreationParams xParams(xPosition, xNormal, *pxTopDirection, m_xProperties);
        Asura_Decal_Manager::AddDecal(xParams);

    } else {

        Asura_Decal_CreationParams xParams(xPosition, xNormal, m_xProperties);
        Asura_Decal_Manager::AddDecal(xParams);
    }

    if (!xParent.GetLocalEffect()) {

        Asura_CollisionFX_System::SendClientCreateDecalMessage(*this, xPosition, xNormal, pxTopDirection);
    }
}








// match: 0x011D3150
// Asura_CFX_Effect_PFX::Asura_CFX_Effect_PFX
Asura_CFX_Effect_PFX::Asura_CFX_Effect_PFX(unsigned int uPFXHash, unsigned int uFlags)
    : Asura_CFX_Effect(uFlags), m_xPFXHandle(uPFXHash, 15u)
{
}



// match: 0x011D32D0
// Asura_CFX_Effect_PFX::Start
void Asura_CFX_Effect_PFX::Start(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    m_xPFXHandle.Start(*this, xCollInfo);
    Asura_CFX_Effect::Start(xCollInfo);
}



// match: 0x011D3340
// Asura_CFX_Effect_PFX::Update
void Asura_CFX_Effect_PFX::Update(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    const bool bPlaying = m_xPFXHandle.IsPlaying();
    if (CheckForRestart(xCollInfo, bPlaying)) {

        return;
    }

    if (bPlaying) {

        SetLastPosition(xCollInfo);
        m_xPFXHandle.Update(*this, xCollInfo);
    }
}




// match: 0x011D33F0
// Asura_CFX_Effect_PFX::Stop
void Asura_CFX_Effect_PFX::Stop(bool bImmediate)
{
    m_xPFXHandle.Stop(bImmediate);
    Asura_CFX_Effect::Stop(bImmediate);
}







// match: 0x011D3460
// Asura_CFX_Effect_Sound_Event::Asura_CFX_Effect_Sound_Event
Asura_CFX_Effect_Sound_Event::Asura_CFX_Effect_Sound_Event(unsigned int uSEHash, unsigned int uFlags, float fVolumeScale)
    : Asura_CFX_Effect(uFlags), m_xSEHandle(uSEHash, fVolumeScale)
{
}



// match: 0x011D35E0
// Asura_CFX_Effect_Sound_Event::Start
void Asura_CFX_Effect_Sound_Event::Start(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    m_xSEHandle.Start(*this, xCollInfo);
    Asura_CFX_Effect::Start(xCollInfo);
}



// match: 0x011D3650
// Asura_CFX_Effect_Sound_Event::Update
void Asura_CFX_Effect_Sound_Event::Update(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    const bool bPlaying = m_xSEHandle.IsPlaying();
    if (CheckForRestart(xCollInfo, bPlaying)) {

        return;
    }

    if (bPlaying) {

        SetLastPosition(xCollInfo);
        m_xSEHandle.Update(*this, xCollInfo);
    }
}




// match: 0x011D3700
// Asura_CFX_Effect_Sound_Event::Stop
void Asura_CFX_Effect_Sound_Event::Stop(bool bImmediate)
{
    m_xSEHandle.Stop(bImmediate);
    Asura_CFX_Effect::Stop(bImmediate);
}
// pdbx: overlap: the first line entry of Asura_CFX_Effect_Sound_Event::ReleaseHandles is line 654, but line 651 is the first free one
// match: 0x011D3770
// Asura_CFX_Effect_Sound_Event::ReleaseHandles
void Asura_CFX_Effect_Sound_Event::ReleaseHandles()
{
    m_xSEHandle.ReleaseHandle();
} // pdbx: the closing brace's line entry is line 656






// match: 0x011D37D0
// Asura_CFX_Effect_PFX_Sound_Event::Asura_CFX_Effect_PFX_Sound_Event
Asura_CFX_Effect_PFX_Sound_Event::Asura_CFX_Effect_PFX_Sound_Event(unsigned int uPFXHash, unsigned int uSEHash, unsigned int uFlags, float fVolumeScale)
    : Asura_CFX_Effect(uFlags), m_xPFXHandle(uPFXHash, 15u), m_xSEHandle(uSEHash, fVolumeScale)
{
}



// match: 0x011D39B0
// Asura_CFX_Effect_PFX_Sound_Event::Start
void Asura_CFX_Effect_PFX_Sound_Event::Start(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    m_xPFXHandle.Start(*this, xCollInfo);
    m_xSEHandle.Start(*this, xCollInfo);
    Asura_CFX_Effect::Start(xCollInfo);
}



// match: 0x011D3A40
// Asura_CFX_Effect_PFX_Sound_Event::Update
void Asura_CFX_Effect_PFX_Sound_Event::Update(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    const bool bPlayingPFX = m_xPFXHandle.IsPlaying();
    const bool bPlayingSE = m_xSEHandle.IsPlaying();
    const bool bPlaying = bPlayingPFX || bPlayingSE;
    if (CheckForRestart(xCollInfo, bPlaying)) {
        return;
    }
    if (bPlayingPFX) {
        m_xPFXHandle.Update(*this, xCollInfo);
    }
    if (bPlayingSE) {
        m_xSEHandle.Update(*this, xCollInfo);
    }
    if (bPlaying) {

        SetLastPosition(xCollInfo);
    }
}









// match: 0x011D3B60
// Asura_CFX_Effect_PFX_Sound_Event::Stop
void Asura_CFX_Effect_PFX_Sound_Event::Stop(bool bImmediate)
{
    m_xPFXHandle.Stop(bImmediate);
    m_xSEHandle.Stop(bImmediate);
    Asura_CFX_Effect::Stop(bImmediate);
}
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_Sound_Event::ReleaseHandles is line 725, but line 722 is the first free one
// match: 0x011D3BE0
// Asura_CFX_Effect_PFX_Sound_Event::ReleaseHandles
void Asura_CFX_Effect_PFX_Sound_Event::ReleaseHandles()
{
    m_xSEHandle.ReleaseHandle();
} // pdbx: the closing brace's line entry is line 727
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_Sound_Event::StartClient is line 730, but line 729 is the first free one
// match: 0x011D3C40
// Asura_CFX_Effect_PFX_Sound_Event::StartClient
void Asura_CFX_Effect_PFX_Sound_Event::StartClient(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal)
{
    m_xPFXHandle.Start(*this, xPosition, xNormal, 999u);
    m_xSEHandle.Start(*this, xPosition);
    SetStartedState(true);
    SetNextRepeatTime();
    m_xLastPosition = xPosition;
} // pdbx: the closing brace's line entry is line 737
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_Sound_Event::UpdateClient is line 743, but line 740 is the first free one
// match: 0x011D3CF0
// Asura_CFX_Effect_PFX_Sound_Event::UpdateClient
void Asura_CFX_Effect_PFX_Sound_Event::UpdateClient(const Asura_Vector_3 *pxPosition, const Asura_Vector_3 *pxNormal, const float *pfVolumeScale)
{
    if (pxPosition != NULL) {
        m_xLastPosition = *pxPosition;
        m_xSEHandle.Update(*this, *pxPosition);
    }
    if (pfVolumeScale != NULL) {
        if (*pfVolumeScale != m_xSEHandle.GetVolumeScale()) {
            m_xSEHandle.SetVolumeScale(*this, *pfVolumeScale, true);
        }
    }
    if (pxNormal != NULL) {
        m_xPFXHandle.m_xLastNormal = *pxNormal;
    }

    if (pxPosition != NULL || (pxNormal != NULL && GetUpdateDirection())) {
        m_xPFXHandle.Update(*this);
    }
} // pdbx: the closing brace's line entry is line 763
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_Sound_Event::StopClient is line 767, but line 766 is the first free one
// match: 0x011D3E40
// Asura_CFX_Effect_PFX_Sound_Event::StopClient
void Asura_CFX_Effect_PFX_Sound_Event::StopClient()
{
    Stop(false);
} // pdbx: the closing brace's line entry is line 769









// match: 0x011D3EB0
// Asura_CFX_Effect_PFX_SE_Decal::Asura_CFX_Effect_PFX_SE_Decal
Asura_CFX_Effect_PFX_SE_Decal::Asura_CFX_Effect_PFX_SE_Decal(unsigned int uPFXHash, unsigned int uSEHash, const Asura_DecalSet_Properties *pxDecalSetProperties, unsigned int uFlags, float fVolumeScale)
    : Asura_CFX_Effect_PFX_Sound_Event(uPFXHash, uSEHash, uFlags, fVolumeScale), m_xDecalHandle(pxDecalSetProperties), m_xTopDirection(Asura_Maths::ZeroVector3)
{
}
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_SE_Decal::Start is line 787, but line 784 is the first free one
// match: 0x011D4010
// Asura_CFX_Effect_PFX_SE_Decal::Start
void Asura_CFX_Effect_PFX_SE_Decal::Start(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    if (xCollInfo.IsEnvironmentCollision()) {

        m_xDecalHandle.Start(*this, xCollInfo);
    }
    Asura_CFX_Effect_PFX_Sound_Event::Start(xCollInfo);
}
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_SE_Decal::StartClient is line 798, but line 795 is the first free one
// match: 0x011D4090
// Asura_CFX_Effect_PFX_SE_Decal::StartClient
void Asura_CFX_Effect_PFX_SE_Decal::StartClient(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal)
{
    Asura_Vector_3 *pxTopDir;
    if (GetDecalSetHash()) {
        if (m_xDecalHandle.GetCreatedDecalSuccessfully()) {
            pxTopDir = NULL;
            if (!m_xTopDirection.ApproximatelyEquals(Asura_Maths::ZeroVector3, 9.99999997e-07f)) {
                pxTopDir = &m_xTopDirection;
            }
            m_xDecalHandle.Start(*this, xPosition, xNormal, pxTopDir);
        }
    }
    Asura_CFX_Effect_PFX_Sound_Event::StartClient(xPosition, xNormal);
} // pdbx: the closing brace's line entry is line 810
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_SE_Decal::Update is line 813, but line 812 is the first free one
// match: 0x011D4250
// Asura_CFX_Effect_PFX_SE_Decal::Update
void Asura_CFX_Effect_PFX_SE_Decal::Update(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    Asura_CFX_Effect_PFX_Sound_Event::Update(xCollInfo);
} // pdbx: the closing brace's line entry is line 815
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_SE_Decal::Stop is line 818, but line 819 is the first free one
// match: 0x011D42B0
// Asura_CFX_Effect_PFX_SE_Decal::Stop
void Asura_CFX_Effect_PFX_SE_Decal::Stop(bool bImmediate)
{
    Asura_CFX_Effect_PFX_Sound_Event::Stop(bImmediate);
} // pdbx: the closing brace's line entry is line 820
// pdbx: overlap: the first line entry of Asura_CFX_Effect_PFX_SE_Decal::ReleaseHandles is line 823, but line 826 is the first free one
// match: 0x011D4310
// Asura_CFX_Effect_PFX_SE_Decal::ReleaseHandles
void Asura_CFX_Effect_PFX_SE_Decal::ReleaseHandles()
{
    Asura_CFX_Effect_PFX_Sound_Event::ReleaseHandles();
} // pdbx: the closing brace's line entry is line 825

// pdbx: globals the PDB places in Asura_CFX_Effect.obj (their lines are not recorded):
//   0x019A0854  const float fASURA_CFX_DESTROY_DELAY;
//   0x019A0858  const float fASURA_CFX_MIN_REPEAT_DELAY;
//   0x019A085C  const float fASURA_CFX_MAX_REPEAT_DELAY;
//   0x019A0860  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x019A0864  const float fMAX_DECAL_NORMAL_VELOCITY_COSINE;
//   0x01A30490  const char *szPFX_EFFECT_STATS_LOGFILE;
//   0x01A30494  const char *szPFX_SOURCE_STATS_LOGFILE;
//   0x01BEC1D8  const float fASURA_PFX_PHYSICS_TIMESLICE;

// pdbx: functions the PDB places in Asura_CFX_Effect.obj whose lines are in other files (or that have none):
//   0x011D2A90  Asura_Decal_Properties_Base::Asura_Decal_Properties_Base  c:\sourcecode\asura_root\asura\independent\decals\asura_decal_system.h:115
//   0x011D2A20  Asura_DecalSet_Properties::Asura_DecalSet_Properties  c:\sourcecode\asura_root\asura\independent\decals\asura_decal_system.h:150
//   0x011D2DD0  Asura_DecalSet_Properties::GetDecalSetHash  c:\sourcecode\asura_root\asura\independent\decals\asura_decal_system.h:171
//   0x011D10D0  Asura_Physics_CollisionFX_Report::IsEnvironmentCollision  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionfx_report.h:71
//   0x011D1990  Asura_Physics_CollisionFX_Report::GetObject1EntityGuid  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionfx_report.h:74
//   0x011D19D0  Asura_Physics_CollisionFX_Report::GetNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionfx_report.h:91
//   0x011D1120  Asura_Physics_CollisionFX_Report::GetEnvironmentFaceID  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionfx_report.h:95
//   0x011D0F40  Asura_CFX_Effect::~Asura_CFX_Effect  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:144
//   0x011D1710  Asura_CFX_Effect::Restart  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:157
//   0x011D0D10  Asura_CFX_Effect::UpdateParameters  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:167
//   0x011D1DF0  Asura_CFX_Effect::GetUpdatePosition  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:178
//   0x011D1E40  Asura_CFX_Effect::GetUpdateDirection  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:179
//   0x011D2E10  Asura_CFX_Effect::GetAlignDecalTopWithVelocity  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:182
//   0x011D13E0  Asura_CFX_Effect::GetShouldRestartIfFinished  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:185
//   0x011D12F0  Asura_CFX_Effect::GetShouldRestartAfterDelay  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:188
//   0x011D3100  Asura_CFX_Effect::GetLocalEffect  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:191
//   0x011D14F0  Asura_CFX_Effect::IsOneShot  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:193
//   0x011D17A0  Asura_CFX_Effect::GetSlidingState  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:204
//   0x011D2400  Asura_CFX_Effect::SetCreatedSEState  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:210
//   0x011D1BC0  Asura_CFX_Effect::SetCreatedPFXState  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:211
//   0x011D1C10  Asura_CFX_Effect::SetUpdatedPositionState  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:212
//   0x011D1C60  Asura_CFX_Effect::SetUpdatedNormalState  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:213
//   0x011D2950  Asura_CFX_Effect::SetUpdatedVolumeState  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:214
//   0x011D0D50  Asura_CFX_Effect::GetPFXHandle  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:236
//   0x011D0D90  Asura_CFX_Effect::GetSEHandle  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:237
//   0x011D1F70  Asura_CFX_Effect::GetLastPosition  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:239
//   0x011D0DD0  Asura_CFX_Effect::StartClient  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:244
//   0x011D0E10  Asura_CFX_Effect::UpdateClient  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:247
//   0x011D0E50  Asura_CFX_Effect::StopClient  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:250
//   0x011D0E90  Asura_CFX_Effect::ReleaseHandles  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:253
//   0x011D2450  Asura_CFX_Effect::GetEntry  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:255
//   0x011D3E00  Asura_CFX_SE_Handle::GetVolumeScale  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:351
//   0x011D4210  Asura_CFX_Decal_Handle::GetProperties  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:388
//   0x011D4170  Asura_CFX_Decal_Handle::GetCreatedDecalSuccessfully  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:389
//   0x011D31D0  Asura_CFX_Effect_PFX::GetPFXHandle  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:414
//   0x011D34E0  Asura_CFX_Effect_Sound_Event::GetSEHandle  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:442
//   0x011D3870  Asura_CFX_Effect_PFX_Sound_Event::GetPFXHandle  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:480
//   0x011D38B0  Asura_CFX_Effect_PFX_Sound_Event::GetSEHandle  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:481
//   0x011D41B0  Asura_CFX_Effect_PFX_SE_Decal::GetDecalSetHash  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:517
//   0x011D2E60  Asura_CFX_Effect_PFX_SE_Decal::SetTopDirection  c:\sourcecode\asura_root\asura\independent\specialfx\asura_cfx_effect.h:526
//   0x011D2490  Asura_CollisionFX_Entry::GetGuid1  c:\sourcecode\asura_root\asura\independent\specialfx\asura_collisionfx_system.h:116
//   0x011D26D0  Asura_CollisionFX_System::GetParameters  c:\sourcecode\asura_root\asura\independent\specialfx\asura_collisionfx_system.h:262
//   0x018C9D60  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x011D2EC0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x011D2F20  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x011D0ED0  Asura_CFX_Effect::`scalar deleting destructor'  (no line entries)
//   0x011D3210  Asura_CFX_Effect_PFX::`scalar deleting destructor'  (no line entries)
//   0x011D3280  Asura_CFX_Effect_PFX::~Asura_CFX_Effect_PFX  (no line entries)
//   0x011D3520  Asura_CFX_Effect_Sound_Event::`scalar deleting destructor'  (no line entries)
//   0x011D3590  Asura_CFX_Effect_Sound_Event::~Asura_CFX_Effect_Sound_Event  (no line entries)
//   0x011D38F0  Asura_CFX_Effect_PFX_Sound_Event::`scalar deleting destructor'  (no line entries)
//   0x011D3960  Asura_CFX_Effect_PFX_Sound_Event::~Asura_CFX_Effect_PFX_Sound_Event  (no line entries)
//   0x011D3F50  Asura_CFX_Effect_PFX_SE_Decal::`scalar deleting destructor'  (no line entries)
//   0x011D3FC0  Asura_CFX_Effect_PFX_SE_Decal::~Asura_CFX_Effect_PFX_SE_Decal  (no line entries)

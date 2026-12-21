#include "Sound/Asura_Dynamic_Music_System.h"
#include "Sound/Asura_Dynamic_Music_System_Triggers.h"
#include "Sound/Asura_Dynamic_Music_System_Automation.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Entity/Triggers/Asura_ServerEntity_DynamicMusicTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Primitive_Render.h"

// data: 0x0199D304
static const float fASURA_DMS_SEEK_PREPARE_TIME = 3.0f;

class Asura_Dynamic_Music_ActiveTrigger {
public:
    bool IsActivated();
    void Activate(const float fStartTime);
    void Clear();
    void WriteStateToChunkStream(Asura_Chunk_Stream &xStream);
    void ReadStateFromChunkStream(Asura_Chunk_Stream &xStream);

    /* 0x0000 */ bool m_bTriggerActive;
    /* 0x0004 */ unsigned int m_uTriggerHash;
    /* 0x0008 */ float m_fTriggerTime;
};


















// match: 0x011A3B10
bool Asura_Dynamic_Music_ActiveTrigger::IsActivated()
{
    return m_bTriggerActive;
}
// match: 0x011A3B50
void Asura_Dynamic_Music_ActiveTrigger::Activate(const float fStartTime)
{
    m_bTriggerActive = true;
    m_fTriggerTime = fStartTime;
    Asura_Dynamic_Music_Trigger_Data *pxData = Asura_Dynamic_Music_System::GetTriggerDataByHash(m_uTriggerHash);
    if (pxData && pxData->m_uMixerPresetToUnqueue) {

        Asura_Sound_Mixer_System::UnqueuePreset(pxData->m_uMixerPresetToUnqueue, -1.0f);
    }
}
// match: 0x011A50E0
void Asura_Dynamic_Music_ActiveTrigger::Clear()
{
    m_bTriggerActive = false;
    m_uTriggerHash = 0u;
    m_fTriggerTime = -1.0f;
}
// match: 0x011A4D00
void Asura_Dynamic_Music_ActiveTrigger::WriteStateToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << m_bTriggerActive;
    xStream << m_uTriggerHash;
    xStream << m_fTriggerTime;
}
// match: 0x011A5140
void Asura_Dynamic_Music_ActiveTrigger::ReadStateFromChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream >> m_bTriggerActive;
    xStream >> m_uTriggerHash;
    xStream >> m_fTriggerTime;
}


class Asura_Dynamic_Music_ActiveTrack {
public:
    enum {
        ACTIVE_TRACK_LOADSAVE_STATE_VERSION = 1,
    };
    enum StartOffset {
        START_OFFSET_BODY = 0,
        START_OFFSET_OUTRO = 1,
        START_OFFSET_NONE = 2,
    };
    enum SeekState {
        SEEK_STATE_NONE = 0,
        SEEK_STATE_PREPARING = 1,
        SEEK_STATE_READY = 2,
    };
    Asura_Dynamic_Music_ActiveTrack();
    ~Asura_Dynamic_Music_ActiveTrack();
    void SetTrackData(Asura_Dynamic_Music_TrackData *pxTrackData);
    void BeginPlayback();
    void Update();
    void Clear();
    bool IsPreparing() const;
    void SetShouldLoop(const bool bLoop);
    void SetLayerVolume(const int iLayer, const float fVolume);
    void SetLayerMaxVolume(const int iLayer, const float fVolume);
    void SetLayerMinVolume(const int iLayer, const float fVolume);
    void SetAllLayerVolumes(const float fVolume);
    void SetAllLayerMaxVolume(const float fVolume);
    void SetStartOffset(const StartOffset eStartOffset);
    void PrepareToSeekToPosition(const float fSeekPosition);
    void ActivateSeek();
    bool IsSeekState_None();
    bool IsSeekState_Preparing();
    bool IsSeekState_Ready();
    bool IsSeekingToLoop();
    float GetPlayTime() const;
    float GetBodyTime() const;
    float GetOutroTime() const;
    float GetIntroDuration() const;
    float GetOutroDuration() const;
    float GetBodyDuration() const;
    float GetBarDuration() const;
    float GetNextBarBoundry() const;















    // match: 0x011A3C00
    bool HitBarBoundary() const { return m_bHitBarBoundaryThisFrame; }
    // match: 0x011A0050
    bool IsPlaying() const { return m_bPlaying; }
    bool ShouldPlayAfterStateLoad() const { return m_bPlayingSavedState; } // match: 0x011A2FB0
    bool IsCompleted() const;
    void Pause();
    void Unpause();
    unsigned int GetNameHash() const;
    const char *GetName() const;
    void WriteStateToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadStateFromChunkStream(Asura_Chunk_Stream &xStream);
    void CreateVoicesPostStateLoad();
    void Debug_RenderInfo(const Asura_Vector_2 xTopLeft, const Asura_Vector_2 xBottomRight, const bool bReducedInfo);

private:
    Asura_Audio_Voice *GetLayerVoice(const int iLayer) const;
    Asura_Audio_Voice *GetLayerSeekVoice(const int iLayer) const;
    float CalculateFinalVolume(int iLayer) const;
    float GetMixerLevel() const;
    float GetMasterDSPWetDry() const;

    /* 0x0000 */ Asura_Dynamic_Music_TrackData *m_pxTrackData;
    /* 0x0004 */ int m_iLayerHandles[ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS];
    /* 0x0010 */ int m_iLayerSeekHandles[ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS];
    /* 0x001C */ bool m_bShouldLoop;
    /* 0x001D */ bool m_bPlaying;
    /* 0x001E */ bool m_bPlayingSavedState;
    /* 0x0020 */ float m_fLastBarBoundary;
    /* 0x0024 */ bool m_bHitBarBoundaryThisFrame;
    /* 0x0028 */ SeekState m_eSeekState;
    /* 0x002C */ bool m_bPendingSeekIsLoop;
    /* 0x0030 */ float m_fSeekPos;
    /* 0x0034 */ float m_fLayerVolumes[ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS];
    /* 0x0040 */ StartOffset m_eStartOffset;
    /* 0x0044 */ bool m_bCompleted;
};










































// match: 0x0119F130
Asura_Dynamic_Music_ActiveTrack::Asura_Dynamic_Music_ActiveTrack()
{
    m_pxTrackData = NULL;
    for (int iLayer = 0; iLayer < 3; iLayer++) {
        m_iLayerHandles[iLayer] = -1;
        m_iLayerSeekHandles[iLayer] = -1;
        m_fLayerVolumes[iLayer] = 1.0f;
    }
    m_bShouldLoop = true;
    m_bPlaying = false;
    m_eSeekState = SEEK_STATE_NONE;
    m_fSeekPos = 0.0f;
    m_bPendingSeekIsLoop = false;
    m_eStartOffset = START_OFFSET_NONE;
    m_bHitBarBoundaryThisFrame = false;
    m_bPlayingSavedState = false;
    m_fLastBarBoundary = -1.0f;
    m_bCompleted = false;








}

// match: 0x0119F250
Asura_Dynamic_Music_ActiveTrack::~Asura_Dynamic_Music_ActiveTrack()
{
    Clear();
}

// match: 0x0119F2A0
Asura_Audio_Voice *Asura_Dynamic_Music_ActiveTrack::GetLayerVoice(const int iLayer) const
{
    if (m_iLayerHandles[iLayer] != -1) {
        return Asura_Audio_System::GetVoice(m_iLayerHandles[iLayer]);
    }
    return NULL;

}
// match: 0x0119F320
Asura_Audio_Voice *Asura_Dynamic_Music_ActiveTrack::GetLayerSeekVoice(const int iLayer) const
{
    if (m_iLayerSeekHandles[iLayer] != -1) {
        return Asura_Audio_System::GetVoice(m_iLayerSeekHandles[iLayer]);
    }
    return NULL;

}

// match: 0x0119F3A0
void Asura_Dynamic_Music_ActiveTrack::SetTrackData(Asura_Dynamic_Music_TrackData *pxTrackData)
{
    m_pxTrackData = pxTrackData;

    ASURA_ASSERT(m_pxTrackData, "Trying to set track data with null pointer");
    if (m_pxTrackData) {

        if (m_pxTrackData->GetBarDuration() == 0.0f) {

            ASURA_ASSERTF(false, "Track '%s' does not have a valid bar length", pxTrackData->m_xName.GetString());
            m_pxTrackData = NULL;
            return;
        }

        float fStartOffset = 0.0f;









        switch (m_eStartOffset) {

        case START_OFFSET_NONE: fStartOffset = m_pxTrackData->m_fTrackStart; break;
        case START_OFFSET_BODY: fStartOffset = m_pxTrackData->m_fBodyOffset; break;
        case START_OFFSET_OUTRO: fStartOffset = m_pxTrackData->m_fOutroOffset; break;
        }



        for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

            if (!m_pxTrackData->m_axLayerFiles[iLayer].IsBlank()) {






                m_iLayerHandles[iLayer] = Asura_Audio_System::CreateStreamingVoice(Asura_GetHashID(m_pxTrackData->m_axLayerFiles[iLayer].GetString()), false, true, fStartOffset, 0);
                ASURA_ASSERTF(m_iLayerHandles[ iLayer ] != ASURA_INVALID_HANDLE, "Failed to create streaming sound from file %s", m_pxTrackData->m_axLayerFiles[iLayer].GetString());
            }











        }
    }
}
// match: 0x0119F740
void Asura_Dynamic_Music_ActiveTrack::BeginPlayback()
{
    if (m_bPlaying) {

        return;
    }

    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);

        if (pxVoice) {

            pxVoice->SetVolume(CalculateFinalVolume(iLayer));
            pxVoice->SetPitchUsesTimescale(false);
            pxVoice->SetMasterDSPWetDry(GetMasterDSPWetDry());

            pxVoice->DisableMusicCrossfade();
            pxVoice->Start();
        }
    }
    m_fLastBarBoundary = GetPlayTime();

    ASURA_ASSERT(m_pxTrackData, "TrackData pointer is NULL - Cannot call RoundTimeToBars()");
    if (m_pxTrackData) {

        m_fLastBarBoundary = m_pxTrackData->RoundTimeToBars(m_fLastBarBoundary);
    }

    m_bPlaying = true;
}
// match: 0x0119FA00
float Asura_Dynamic_Music_ActiveTrack::CalculateFinalVolume(int iLayer) const
{






    return m_fLayerVolumes[iLayer] * m_pxTrackData->m_fVolume * GetMixerLevel() * m_pxTrackData->m_afLayerVolumes[iLayer];
}
// match: 0x0119FA90
float Asura_Dynamic_Music_ActiveTrack::GetMixerLevel() const
{
    Asura_Sound_Mixer_Channel *pxChannel;
    if (m_pxTrackData == NULL) {
        return 0.0f;
    }
    pxChannel = Asura_Sound_Mixer_System::FindChannel(m_pxTrackData->m_uMixerChannel);
    if (pxChannel == NULL) {
        pxChannel = Asura_Sound_Mixer_System::FindChannel(Asura_Sound_Mixer_System::GetMusicChannel());
    }
    return Asura_Sound_Mixer_System::GetMixerVolume(pxChannel);



}
// match: 0x0119FB30
float Asura_Dynamic_Music_ActiveTrack::GetMasterDSPWetDry() const
{
    Asura_Sound_Mixer_Channel *pxChannel;
    if (m_pxTrackData == NULL) {
        return 0.0f;
    }
    pxChannel = Asura_Sound_Mixer_System::FindChannel(m_pxTrackData->m_uMixerChannel);
    if (pxChannel == NULL) {
        pxChannel = Asura_Sound_Mixer_System::FindChannel(Asura_Sound_Mixer_System::GetMusicChannel());
    }
    return pxChannel->GetMasterDSPWetDryMix();



}
// match: 0x0119FC40
void Asura_Dynamic_Music_ActiveTrack::Update()
{
    if (m_pxTrackData == NULL || IsPreparing()) {

        return;
    }

























    if (IsSeekState_Preparing()) {

        bool bFinishedSeek = true;
        for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

            if (m_iLayerSeekHandles[iLayer] != ASURA_INVALID_HANDLE) {

                Asura_Audio_Voice *pxVoice = GetLayerSeekVoice(iLayer);
                if (pxVoice && pxVoice->IsPreparing()) {

                    bFinishedSeek = false;
                    break;
                }
            }
        }

        if (bFinishedSeek) {

            m_eSeekState = SEEK_STATE_READY;
        }
    }

    if (!m_bPlaying) {


        return;
    }


    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        if (m_iLayerHandles[iLayer] != ASURA_INVALID_HANDLE && m_pxTrackData) {

            Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iLayerHandles[iLayer]);
            if (pxVoice) {

                pxVoice->SetVolume(CalculateFinalVolume(iLayer));
                pxVoice->SetMasterDSPWetDry(GetMasterDSPWetDry());
            }
        }
    }



    const float fBarDuration = m_pxTrackData->GetBarDuration();
    const float fPlayTime = GetPlayTime();

    m_bHitBarBoundaryThisFrame = false;
    if (fPlayTime > m_fLastBarBoundary + fBarDuration) {

        m_bHitBarBoundaryThisFrame = true;
        m_fLastBarBoundary += fBarDuration;
    }


    if (m_eSeekState == SEEK_STATE_NONE && m_bShouldLoop && fPlayTime + fASURA_DMS_SEEK_PREPARE_TIME >= m_pxTrackData->m_fOutroOffset) {

        PrepareToSeekToPosition(m_pxTrackData->m_fBodyOffset);

        m_bPendingSeekIsLoop = true;
    }


    if (m_pxTrackData->m_fTrackEnd > 0.0f && fPlayTime >= m_pxTrackData->m_fTrackEnd) {

        for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

            Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
            if (pxVoice) {

                pxVoice->SetVolume(0.0f);
            }
        }
        m_bPlaying = false;

        if (!m_bShouldLoop) {


            m_bCompleted = true;
        }
    }


    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
        if (pxVoice && !pxVoice->IsPlaying()) {

            m_bPlaying = false;

            if (!m_bShouldLoop) {


                m_bCompleted = true;
            }
        }
    }



    if (IsSeekState_Ready() && IsSeekingToLoop() && (!IsPlaying() || fPlayTime >= m_pxTrackData->m_fOutroOffset)) {

        ActivateSeek();
        m_bPendingSeekIsLoop = false;
        m_bPlaying = true;
    }
}
// match: 0x011A0090
void Asura_Dynamic_Music_ActiveTrack::Clear()
{
    m_pxTrackData = NULL;
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        if (m_iLayerHandles[iLayer] != ASURA_INVALID_HANDLE) {

            Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
            if (pxVoice) {

                pxVoice->DisableMusicCrossfade();
            }
            Asura_Audio_System::DestroyVoice(m_iLayerHandles[iLayer]);
            m_iLayerHandles[iLayer] = ASURA_INVALID_HANDLE;
        }
        if (m_iLayerSeekHandles[iLayer] != ASURA_INVALID_HANDLE) {

            Asura_Audio_Voice *pxVoice = GetLayerSeekVoice(iLayer);
            if (pxVoice) {

                pxVoice->DisableMusicCrossfade();
            }
            Asura_Audio_System::DestroyVoice(m_iLayerSeekHandles[iLayer]);
            m_iLayerSeekHandles[iLayer] = ASURA_INVALID_HANDLE;
        }








    }
    m_bShouldLoop = true;
    m_bPlaying = false;
    m_eStartOffset = START_OFFSET_NONE;
    m_bHitBarBoundaryThisFrame = false;
    m_eSeekState = SEEK_STATE_NONE;
    m_fSeekPos = 0.0f;
    m_bPendingSeekIsLoop = false;
    m_fLastBarBoundary = -1.0f;
    m_bPlayingSavedState = false;
}
// match: 0x011A0260
bool Asura_Dynamic_Music_ActiveTrack::IsPreparing() const
{
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        if (m_iLayerHandles[iLayer] != ASURA_INVALID_HANDLE) {

            Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iLayerHandles[iLayer]);

            if (pxVoice && pxVoice->IsPreparing()) {

                return true;
            }
        }
    }
    return false;
}
// match: 0x011A0330
void Asura_Dynamic_Music_ActiveTrack::SetShouldLoop(const bool bLoop)
{
    m_bShouldLoop = bLoop;
}
// match: 0x011A0380
void Asura_Dynamic_Music_ActiveTrack::SetLayerVolume(const int iLayer, const float fVolume)
{
    ASURA_ASSERT(( iLayer >= 0 ) && ( iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS), "Invalid layer");
    m_fLayerVolumes[iLayer] = fVolume;
}
// match: 0x011A0440
void Asura_Dynamic_Music_ActiveTrack::SetLayerMaxVolume(const int iLayer, const float fVolume)
{
    ASURA_ASSERT(( iLayer >= 0 ) && ( iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS), "Invalid layer");
    m_fLayerVolumes[iLayer] = Asura_Maths::Min(fVolume, m_fLayerVolumes[iLayer]);
}
// match: 0x011A0520
void Asura_Dynamic_Music_ActiveTrack::SetLayerMinVolume(const int iLayer, const float fVolume)
{
    ASURA_ASSERT(( iLayer >= 0 ) && ( iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS), "Invalid layer");
    m_fLayerVolumes[iLayer] = Asura_Maths::Max(fVolume, m_fLayerVolumes[iLayer]);
}
// match: 0x011A0600
void Asura_Dynamic_Music_ActiveTrack::SetAllLayerVolumes(const float fVolume)
{
    for (int iLayer = 0; iLayer < 3; iLayer++) {
        m_fLayerVolumes[iLayer] = fVolume;
    }

}
// match: 0x011A0670
void Asura_Dynamic_Music_ActiveTrack::SetAllLayerMaxVolume(const float fVolume)
{
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        m_fLayerVolumes[iLayer] = Asura_Maths::Min(fVolume, m_fLayerVolumes[iLayer]);
    }
}
// match: 0x011A0710
void Asura_Dynamic_Music_ActiveTrack::SetStartOffset(Asura_Dynamic_Music_ActiveTrack::StartOffset eStartOffset)
{
    if (IsPlaying()) {

        ASURA_ASSERT(false, "Cannot set start offset, voice is already playing");
        return;
    }

    m_eStartOffset = eStartOffset;


    if (eStartOffset == START_OFFSET_OUTRO) {

        SetShouldLoop(false);
    }
}



















// match: 0x011A07F0
float Asura_Dynamic_Music_ActiveTrack::GetPlayTime() const
{
    if (IsPreparing()) {


        if (m_pxTrackData == NULL) {

            return 0.0f;
        }

        switch (m_eStartOffset) {

        case START_OFFSET_NONE: return 0.0f;
        case START_OFFSET_BODY: return m_pxTrackData->m_fBodyOffset;
        case START_OFFSET_OUTRO: return m_pxTrackData->m_fOutroOffset;
        }
    }
    float fCurrentTrackTime = 0.0f;
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
        if (pxVoice != NULL) {

            fCurrentTrackTime = pxVoice->GetPlayPosition();
            break;
        }
    }
    return fCurrentTrackTime;
}

// match: 0x011A0920
float Asura_Dynamic_Music_ActiveTrack::GetBodyTime() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_fBodyOffset;
    }
    return 0.0f;

}

// match: 0x011A0970
float Asura_Dynamic_Music_ActiveTrack::GetOutroTime() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_fOutroOffset;
    }
    return 0.0f;

}

// match: 0x011A09C0
float Asura_Dynamic_Music_ActiveTrack::GetIntroDuration() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_fBodyOffset - m_pxTrackData->m_fTrackStart;
    }
    return 0.0f;

}

// match: 0x011A0A20
float Asura_Dynamic_Music_ActiveTrack::GetOutroDuration() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_fTrackEnd - m_pxTrackData->m_fOutroOffset;
    }
    return 0.0f;

}

// match: 0x011A0A80
float Asura_Dynamic_Music_ActiveTrack::GetBodyDuration() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_fOutroOffset - m_pxTrackData->m_fBodyOffset;
    }
    return 0.0f;

}

// match: 0x011A0AE0
float Asura_Dynamic_Music_ActiveTrack::GetBarDuration() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->GetBarDuration();
    }
    return 0.0f;

}
// match: 0x011A0B40
float Asura_Dynamic_Music_ActiveTrack::GetNextBarBoundry() const
{
    if (!m_bPlaying) {


        return 0.0f;
    }
    if (m_pxTrackData) {

        return m_pxTrackData->RoundTimeUpToBars(GetPlayTime());
    }
    return 0.0f;
}

// match: 0x011A0C40
const char *Asura_Dynamic_Music_ActiveTrack::GetName() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_xName.GetString();
    }
    return NULL;

}

// match: 0x011A0CA0
unsigned int Asura_Dynamic_Music_ActiveTrack::GetNameHash() const
{
    if (m_pxTrackData != NULL) {
        return m_pxTrackData->m_xName.GetHash();
    }
    return 0u;

}

// match: 0x011A0D00
void Asura_Dynamic_Music_ActiveTrack::PrepareToSeekToPosition(const float fSeekPosition)
{
    if (m_eSeekState != SEEK_STATE_NONE) {

        ASURA_ASSERT(false, "Already seeking dynamic music track, cannot seek again");
        return;
    }

    m_eSeekState = SEEK_STATE_PREPARING;
    m_fSeekPos = fSeekPosition;


    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        if (!m_pxTrackData->m_axLayerFiles[iLayer].IsBlank()) {

            m_iLayerSeekHandles[iLayer] = Asura_Audio_System::CreateStreamingVoice(Asura_GetHashID(m_pxTrackData->m_axLayerFiles[iLayer].GetString()), false, true, fSeekPosition, 0);
            ASURA_ASSERTF(m_iLayerSeekHandles[ iLayer ] != ASURA_INVALID_HANDLE, "Failed to create streaming sound from file %s", m_pxTrackData->m_axLayerFiles[iLayer].GetString());
        }
    }
}
// match: 0x011A0F10
bool Asura_Dynamic_Music_ActiveTrack::IsSeekState_None()
{
    return m_eSeekState == SEEK_STATE_NONE;
}
// match: 0x011A0F60
bool Asura_Dynamic_Music_ActiveTrack::IsSeekState_Preparing()
{
    return m_eSeekState == SEEK_STATE_PREPARING;
}

// match: 0x011A0FB0
bool Asura_Dynamic_Music_ActiveTrack::IsSeekState_Ready()
{
    return m_eSeekState == SEEK_STATE_READY;
}

// match: 0x011A1000
bool Asura_Dynamic_Music_ActiveTrack::IsSeekingToLoop()
{
    return m_eSeekState != SEEK_STATE_NONE && m_bPendingSeekIsLoop;
}

// match: 0x011A1070
void Asura_Dynamic_Music_ActiveTrack::ActivateSeek()
{
    if (m_eSeekState != SEEK_STATE_READY) {

        ASURA_ASSERT(false, "Cannot activate dynamic music seek, still pending");
        return;
    }


    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        if (m_iLayerHandles[iLayer] != ASURA_INVALID_HANDLE) {

            Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
            if (pxVoice) {

                if (m_pxTrackData->m_bMicroCrossFade) {

                    pxVoice->EnableMusicCrossfade();
                }
                Asura_Audio_System::DestroyVoice(m_iLayerHandles[iLayer]);
            }
        }

        if (m_iLayerSeekHandles[iLayer] != ASURA_INVALID_HANDLE) {

            Asura_Audio_Voice *pxVoice = GetLayerSeekVoice(iLayer);
            if (pxVoice) {

                pxVoice->SetVolume(CalculateFinalVolume(iLayer));
                pxVoice->SetPitchUsesTimescale(false);
                if (m_pxTrackData->m_bMicroCrossFade) {

                    pxVoice->EnableMusicCrossfade();
                }
                pxVoice->Start();
            }
        }


        m_iLayerHandles[iLayer] = m_iLayerSeekHandles[iLayer];
        m_iLayerSeekHandles[iLayer] = ASURA_INVALID_HANDLE;
    }

    m_eSeekState = SEEK_STATE_NONE;
    m_fSeekPos = 0.0f;

    m_fLastBarBoundary = GetPlayTime();

    m_fLastBarBoundary = m_pxTrackData->RoundTimeToBars(m_fLastBarBoundary);

    if (m_fLastBarBoundary >= GetOutroTime() - 0.5f) {


        SetShouldLoop(false);
    }
}

// match: 0x011A1310
void Asura_Dynamic_Music_ActiveTrack::WriteStateToChunkStream(Asura_Chunk_Stream &xStream) const
{
    unsigned char ucVersion = ACTIVE_TRACK_LOADSAVE_STATE_VERSION;

    xStream << ucVersion;

    float fPlayPos = GetPlayTime();
    xStream << fPlayPos;

    bool bHasTrackData = m_pxTrackData != NULL;
    xStream << bHasTrackData;

    if (bHasTrackData) {

        xStream << m_pxTrackData->m_xName.GetHash();
    }

    xStream << m_bShouldLoop;
    bool bPlaying = (m_bPlaying || IsPreparing()) ? true : false;
    xStream << bPlaying;

    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        xStream << m_fLayerVolumes[iLayer];
    }


    const bool bSeeking = (m_eSeekState != SEEK_STATE_NONE);
    xStream << bSeeking;

    if (bSeeking) {


        xStream << m_fSeekPos;
        xStream << m_bPendingSeekIsLoop;
    }
}

// match: 0x011A14D0
void Asura_Dynamic_Music_ActiveTrack::ReadStateFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Clear();

    unsigned char ucVersion;

    xStream >> ucVersion;

    if (ucVersion != ACTIVE_TRACK_LOADSAVE_STATE_VERSION) {

        ASURA_ASSERT(false, "Wrong in-game state version for DM active track, ignoring");
        return;
    }


    xStream >> m_fLastBarBoundary;


    unsigned int xTrackHash = 0;

    bool bHasTrackData;
    xStream >> bHasTrackData;

    if (bHasTrackData) {

        xStream >> xTrackHash;
        m_pxTrackData = Asura_Dynamic_Music_System::GetTrackByHash(xTrackHash);
        ASURA_ASSERT(m_pxTrackData, "Failed to find track data");
    }

    xStream >> m_bShouldLoop;
    xStream >> m_bPlayingSavedState;

    ASURA_ASSERT(m_pxTrackData || !m_bPlaying, "Loaded music with no track data, but is playing?");

    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

        xStream >> m_fLayerVolumes[iLayer];
    }

    bool bSeeking;

    xStream >> bSeeking;

    if (bSeeking) {

        m_eSeekState = SEEK_STATE_PREPARING;

        xStream >> m_fSeekPos;
        xStream >> m_bPendingSeekIsLoop;
    }

    ASURA_ASSERT(m_pxTrackData || !bSeeking, "Loaded music with no track data, but is seeking?");
}

// match: 0x011A1870
void Asura_Dynamic_Music_ActiveTrack::Pause()
{

    for (int iLayer = 0; iLayer < 3; iLayer++) {
        if (m_iLayerHandles[iLayer] != -1) {
            Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
            if (pxVoice != NULL) {
                pxVoice->SetPitch(0.0f);
            }
        }
    }


}

// match: 0x011A1920
void Asura_Dynamic_Music_ActiveTrack::Unpause()
{

    for (int iLayer = 0; iLayer < 3; iLayer++) {
        if (m_iLayerHandles[iLayer] != -1) {
            Asura_Audio_Voice *pxVoice = GetLayerVoice(iLayer);
            if (pxVoice != NULL) {
                pxVoice->SetPitch(1.0f);
            }
        }
    }


}
// match: 0x011A19D0
bool Asura_Dynamic_Music_ActiveTrack::IsCompleted() const
{
    return m_bCompleted;
}

// match: 0x011A1A10
void Asura_Dynamic_Music_ActiveTrack::CreateVoicesPostStateLoad()
{
    ASURA_ASSERT(m_pxTrackData, "Failed to find track data");
    if (m_pxTrackData) {


        for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {

            if (!m_pxTrackData->m_axLayerFiles[iLayer].IsBlank()) {

                m_iLayerHandles[iLayer] = Asura_Audio_System::CreateStreamingVoice(Asura_GetHashID(m_pxTrackData->m_axLayerFiles[iLayer].GetString()), false, true, m_fLastBarBoundary, 0);
                ASURA_ASSERTF(m_iLayerHandles[ iLayer ] != ASURA_INVALID_HANDLE, "Failed to create streaming sound from file %s", m_pxTrackData->m_axLayerFiles[iLayer].GetString());

                if (m_eSeekState == SEEK_STATE_PREPARING) {

                    m_iLayerSeekHandles[iLayer] = Asura_Audio_System::CreateStreamingVoice(Asura_GetHashID(m_pxTrackData->m_axLayerFiles[iLayer].GetString()), false, true, m_fSeekPos, 0);
                    ASURA_ASSERTF(m_iLayerSeekHandles[ iLayer ] != ASURA_INVALID_HANDLE, "Failed to create streaming sound from file %s", m_pxTrackData->m_axLayerFiles[iLayer].GetString());
                }
            }
        }
        m_fLastBarBoundary = 0.0f;
    }
}


// match: 0x011A1D10
void Asura_Dynamic_Music_ActiveTrack::Debug_RenderInfo(Asura_Vector_2 xTopLeft, Asura_Vector_2 xBottomRight, const bool bReducedInfo)
{
    float fProgMaxWidth;
    int iPlaySeconds;
    float fProgress;
    unsigned int uProgressChars;
    float fPlayTime;
    float fProgWidth;
    unsigned int uMinorCol;
    unsigned int uMajorCol;
    int iPlayMinutes;
    int iOutroMinutes;
    int iBodyMinutes;
    int iBodySeconds;
    int iOutroSeconds;
    uProgressChars = 8u;
    uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);
    uMinorCol = Asura_Audio_Debug::GetColour2(1.0f);
    Asura_Vector_2 xPos(xTopLeft);
    if (m_pxTrackData == NULL) {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Track has not been prepared");
        return;
    }
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, m_pxTrackData->m_xName.GetString());
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    if (!IsPlaying()) {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Not Playing");
        return;
    }
    if (!bReducedInfo) {
        iBodyMinutes = (int)(GetBodyTime() / 60.0f);
        iBodySeconds = (int)GetBodyTime() % 60;
        iOutroMinutes = (int)(GetOutroTime() / 60.0f);
        iOutroSeconds = (int)GetOutroTime() % 60;
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Loop start/end : %02d:%02d / %02d:%02d ", iBodyMinutes, iBodySeconds, iOutroMinutes, iOutroSeconds);
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }
    fPlayTime = GetPlayTime();
    iPlayMinutes = (int)(fPlayTime / 60.0f);
    iPlaySeconds = (int)fPlayTime % 60;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Play Pos       : %02d:%02d", iPlayMinutes, iPlaySeconds);
    if (bReducedInfo) {
        return;
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.x = xBottomRight.x - Asura_Primitive_Render::GetDebugFontWidth() * 10.0f;
    fProgMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * 8.0f;
    fProgress = (GetNextBarBoundry() - fPlayTime) / GetBarDuration();
    fProgWidth = fProgMaxWidth * fProgress;
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fProgMaxWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMinorCol);
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fProgWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMajorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.x = xTopLeft.x;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Base volume");
    xPos.x = xBottomRight.x - Asura_Primitive_Render::GetDebugFontWidth() * 10.0f;
    fProgress = m_pxTrackData->m_fVolume;
    fProgWidth = fProgMaxWidth * fProgress;
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fProgMaxWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMinorCol);
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fProgWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMajorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    for (unsigned int uLayer = 0; uLayer < 3u; uLayer++) {
        xPos.x = xTopLeft.x;
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%s volume", Asura_Dynamic_Music_System::GetLayerName(uLayer));
        xPos.x = xBottomRight.x - Asura_Primitive_Render::GetDebugFontWidth() * 10.0f;
        fProgress = m_fLayerVolumes[uLayer];
        fProgWidth = fProgMaxWidth * fProgress;
        Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fProgMaxWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMinorCol);
        Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fProgWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMajorCol);
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }































}



// data: 0x01BE9758
Asura_List<Asura_Dynamic_Music_TrackData> Asura_Dynamic_Music_System::s_xTracks;
// data: 0x01BE9764
Asura_String Asura_Dynamic_Music_System::s_axLayerNames[ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS];
// data: 0x01BE9788
Asura_List<Asura_Dynamic_Music_ActiveTrigger> Asura_Dynamic_Music_System::s_xActiveTriggerList;
// data: 0x01BE9738
Asura_Dynamic_Music_ActiveTrigger *Asura_Dynamic_Music_System::s_pxCurrentTrigger = NULL;
// data: 0x01BE971C
Asura_Dynamic_Music_ActiveTrack *Asura_Dynamic_Music_System::s_pxActiveTracks[NUM_ACTIVE_TRACKS];
// data: 0x01BE9794
Asura_List<Asura_Dynamic_Music_Trigger_Data> Asura_Dynamic_Music_System::s_xTriggerDataList;
// data: 0x01BE973C
volatile Asura_Dynamic_Music_System::ResumeState Asura_Dynamic_Music_System::s_eResumeState = RESUME_STATE_NONE;
// data: 0x01BE9740
int Asura_Dynamic_Music_System::s_iPaused = 0;
// data: 0x01BE9736
bool Asura_Dynamic_Music_System::s_bInitialised = false;

// match: 0x011A2530
void Asura_Dynamic_Music_System::Initialise()
{
    for (int i = 0; i < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; i++) {
        char szBuff[16];
        Asura_PrintfToBfr(szBuff, "Layer %d", 16u, true, i + 1);
        s_axLayerNames[i] = szBuff;
    }
    for (int i = 0; i < 2; i++) {
        s_pxActiveTracks[i] = NULL;
    }
    Asura_DMS_Automation::Initialise();
    s_bInitialised = true;






}

// match: 0x011A2660
void Asura_Dynamic_Music_System::Update()
{
    Asura_Dynamic_Music_Trigger_Data *pxData;
    float fOldTriggerTime;
    if (s_bInitialised) {
        if (s_iPaused != 0) {
            return;
        }
        if (s_eResumeState != RESUME_STATE_NONE) {
            Asura_Dynamic_Music_System::Update_Resuming();
            return;
        }
        Asura_DMS_Automation::Update();
        if (s_pxCurrentTrigger == NULL) {
            if (!s_xActiveTriggerList.IsEmpty()) {
                s_pxCurrentTrigger = s_xActiveTriggerList.PopHeadObject();
            }
        }
        for (int iActiveTrack = 0; iActiveTrack < 2; iActiveTrack++) {
            if (s_pxActiveTracks[iActiveTrack] != NULL) {
                s_pxActiveTracks[iActiveTrack]->Update();
                if (s_pxActiveTracks[iActiveTrack]->IsCompleted()) {
                    if (s_pxActiveTracks[iActiveTrack] != NULL) {
                    } else {
                    }
                    s_pxActiveTracks[iActiveTrack] = NULL;
                }
            }
        }
        if (s_pxCurrentTrigger != NULL) {
            pxData = Asura_Dynamic_Music_System::GetTriggerDataByHash(s_pxCurrentTrigger->m_uTriggerHash);
            if (pxData != NULL) {
                fOldTriggerTime = s_pxCurrentTrigger->m_fTriggerTime;
                switch (pxData->m_eType) {
                case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
                    Update_LayerTransTrigger(pxData->TriggerData.m_pxLayerTransition);
                    break;
                case DYNAMIC_MUSIC_TRIGGER_PLAY:
                    Update_PlayTrigger(pxData->TriggerData.m_pxPlay);
                    break;
                case DYNAMIC_MUSIC_TRIGGER_STOP:
                    Update_StopTrigger(pxData->TriggerData.m_pxStop);
                    break;
                case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
                    Update_JoinReleaseTrigger(pxData->TriggerData.m_pxJoinRelease);
                    break;
                default:
                    ASURA_ASSERT(false, "Unrecognised trigger type");
                }
                Asura_Dynamic_Music_System::CheckQueueMixerPreset(pxData, fOldTriggerTime, pxData->m_eType == DYNAMIC_MUSIC_TRIGGER_PLAY);
            } else {
                ASURA_ASSERTF(false, "Failed to find Dynamic Music trigger data for trigger HASH %u (you may need to update your snd file)", s_pxCurrentTrigger->m_uTriggerHash);
                Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
            }
        }
        if (s_pxActiveTracks[0] != NULL) {
            if (!s_pxActiveTracks[0]->IsPlaying()) {
                if (!s_pxActiveTracks[0]->IsPreparing()) {
                    ASURA_ASSERT(false, "TODO");
                    if (s_pxActiveTracks[0] != NULL) {
                    } else {
                    }
                    s_pxActiveTracks[0] = NULL;
                    Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
                }
            }
        }
    }





















}
// match: 0x011A2D60
void Asura_Dynamic_Music_System::Update_Resuming()
{
    switch (s_eResumeState) {

    case RESUME_STATE_NONE:
    case RESUME_STATE_LOADING: return;


    case RESUME_STATE_CREATING:
        for (int iActiveTrack = 0; iActiveTrack < NUM_ACTIVE_TRACKS; iActiveTrack++) {

            if (s_pxActiveTracks[iActiveTrack] != NULL) {

                s_pxActiveTracks[iActiveTrack]->CreateVoicesPostStateLoad();
            }
        }
        s_eResumeState = RESUME_STATE_PREPARING;

        return;




    case RESUME_STATE_PREPARING: {
        bool bStillResuming = false;

        for (int iActiveTrack = 0; iActiveTrack < NUM_ACTIVE_TRACKS; iActiveTrack++) {

            if (s_pxActiveTracks[iActiveTrack] != NULL) {

                s_pxActiveTracks[iActiveTrack]->Update();
                if (s_pxActiveTracks[iActiveTrack]->IsPreparing() || s_pxActiveTracks[iActiveTrack]->IsSeekState_Preparing()) {

                    bStillResuming = true;
                }
            }
        }

        if (!bStillResuming) {

            s_eResumeState = RESUME_STATE_NONE;

            for (int iActiveTrack = 0; iActiveTrack < NUM_ACTIVE_TRACKS; iActiveTrack++) {

                if (s_pxActiveTracks[iActiveTrack] != NULL && s_pxActiveTracks[iActiveTrack]->ShouldPlayAfterStateLoad()) {

                    s_pxActiveTracks[iActiveTrack]->BeginPlayback();
                }
            }
        }
        return;
    }
    default:


        ASURA_ASSERT(false, "Unhandled case in dynamic music resume state");



    }



}








// match: 0x011A2FF0
void Asura_Dynamic_Music_System::Update_LayerTransTrigger(const Asura_Dynamic_Music_Layer_Transition_Trigger_Data *pxData)
{
    bool bPrimaryTrackIsPlaying;
    bool bNextTrackHasIntro;
    float fOldTriggerTime;
    Asura_Dynamic_Music_TrackData *pxTrackData;
    float fNextStart;
    bool bOkayToStart;
    float fPlayTimeWhenWeSeek;
    bool bWaitToReleaseFileHandles;
    float fVolume;
    float fTimeToFind;
    if (pxData != NULL) {
        if (s_pxCurrentTrigger == NULL) {
            return;
        }
        if (s_pxActiveTracks[0] != NULL) {
            if (s_pxActiveTracks[0]->GetNameHash() == pxData->m_uTrack) {
                Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
                return;
            }
        }
        if (pxData->m_uTrack != 0u && s_pxActiveTracks[1] == NULL) {
            s_pxActiveTracks[1] = new Asura_Dynamic_Music_ActiveTrack;
            if (s_pxActiveTracks[1] != NULL) {
                s_pxActiveTracks[1]->Clear();
                pxTrackData = Asura_Dynamic_Music_System::GetTrackByHash(pxData->m_uTrack);
                ASURA_ASSERTF(pxTrackData, "Failed to find track with hash 0x%08x referenced by layer transition trigger", pxData->m_uTrack);
                if (pxTrackData == NULL) {
                    if (s_pxActiveTracks[1] != NULL) {
                    } else {
                    }
                    s_pxActiveTracks[1] = NULL;
                    return;
                }
                if (!pxData->m_bUseIntro) {
                    s_pxActiveTracks[1]->SetStartOffset(Asura_Dynamic_Music_ActiveTrack::START_OFFSET_BODY);
                }
                s_pxActiveTracks[1]->SetTrackData(pxTrackData);
                for (int i = 0; i < 3; i++) {
                    s_pxActiveTracks[1]->SetLayerVolume(i, 0.0f);
                }
            }
        }
        fOldTriggerTime = s_pxCurrentTrigger->m_fTriggerTime;
        if (!s_pxCurrentTrigger->IsActivated()) {
            if (s_pxActiveTracks[1] != NULL) {
                if (pxData->m_bUseIntro) {
                } else {
                }
                fNextStart = pxData->m_fNextIntroEndOffset;
                if (fASURA_DMS_SEEK_PREPARE_TIME > fNextStart) {
                    if (s_pxActiveTracks[1]->IsPreparing()) {
                        return;
                    }
                }
                if (s_pxActiveTracks[1]->IsPreparing() && s_pxActiveTracks[0] == NULL) {
                    return;
                }
            }
            if (s_pxActiveTracks[0] == NULL) {
                if (pxData->m_bUseIntro) {
                } else {
                    s_pxCurrentTrigger->Activate(pxData->m_fNextIntroEndOffset);
                }
            } else {
                if (!s_pxActiveTracks[0]->IsSeekingToLoop()) {
                    if (s_pxActiveTracks[0]->HitBarBoundary()) {
                        if (pxData->NeedToPlayOutro()) {
                            fPlayTimeWhenWeSeek = s_pxActiveTracks[0]->GetPlayTime() + pxData->m_fPrevOutroStartOffset - fASURA_DMS_SEEK_PREPARE_TIME;
                            bOkayToStart = false;
                            bWaitToReleaseFileHandles = false;
                            if (bOkayToStart && !bWaitToReleaseFileHandles) {
                                s_pxCurrentTrigger->Activate(0.0f);
                            }
                        } else {
                            if (s_pxActiveTracks[0]->HitBarBoundary()) {
                                s_pxCurrentTrigger->Activate(0.0f);
                            }
                        }
                    }
                }
            }
        } else {
            s_pxCurrentTrigger->m_fTriggerTime = Asura_Timers::GetFrameTime() + s_pxCurrentTrigger->m_fTriggerTime;
        }
        if (!s_pxCurrentTrigger->IsActivated()) {
            return;
        }
        if (s_pxActiveTracks[0] != NULL) {
            fVolume = pxData->GetVolumeAtTime(s_pxCurrentTrigger->m_fTriggerTime, Asura_Dynamic_Music_Layer_Transition_Trigger_Data::TRACK_PREVIOUS);
            s_pxActiveTracks[0]->SetAllLayerMaxVolume(fVolume);
            if (pxData->NeedToPlayOutro()) {
                fTimeToFind = Asura_Maths::Max<float>(pxData->m_fPrevOutroStartOffset - fASURA_DMS_SEEK_PREPARE_TIME, 0.0f);
                if (s_pxCurrentTrigger->m_fTriggerTime >= fTimeToFind && fTimeToFind > fOldTriggerTime) {
                }
            }
            if (s_pxCurrentTrigger->m_fTriggerTime >= pxData->m_fPrevOutroStartOffset) {
                if (s_pxActiveTracks[0]->IsSeekState_Ready()) {
                    if (!s_pxActiveTracks[0]->IsSeekingToLoop()) {
                        s_pxActiveTracks[0]->ActivateSeek();
                    }
                }
            }
        }
        if (s_pxActiveTracks[1] != NULL) {
            if (!s_pxActiveTracks[1]->IsPlaying()) {
                fTimeToFind = 0.0f;
                if (pxData->m_bUseIntro) {
                    fTimeToFind = pxData->m_fNextIntroEndOffset - s_pxActiveTracks[1]->GetIntroDuration();
                    ASURA_ASSERT(fTimeToFind >= 0.0f, "Next track intro is too long, trigger cannot start");
                } else {
                    fTimeToFind = pxData->m_fNextIntroEndOffset;
                }
                ASURA_ASSERT(( fTimeToFind >= 0.0f ), "Not enough warning given to start track");
                if (s_pxCurrentTrigger->m_fTriggerTime >= fTimeToFind && fTimeToFind > fOldTriggerTime) {
                    ASURA_ASSERT(!s_pxActiveTracks[ ACTIVE_TRACK_SECONDARY ]->IsPreparing(), "Track should be prepared by now");
                    fVolume = pxData->GetVolumeAtTime(s_pxCurrentTrigger->m_fTriggerTime, Asura_Dynamic_Music_Layer_Transition_Trigger_Data::TRACK_NEXT);
                    for (int i = 0; i < 3; i++) {
                        s_pxActiveTracks[1]->SetLayerVolume(i, fVolume);
                    }
                    if (!pxData->m_bLoop) {
                        s_pxActiveTracks[1]->SetShouldLoop(false);
                    }
                    s_pxActiveTracks[1]->BeginPlayback();
                }
            }
            if (s_pxActiveTracks[1]->IsPlaying()) {
                fVolume = pxData->GetVolumeAtTime(s_pxCurrentTrigger->m_fTriggerTime, Asura_Dynamic_Music_Layer_Transition_Trigger_Data::TRACK_NEXT);
                for (int i = 0; i < 3; i++) {
                    s_pxActiveTracks[1]->SetLayerVolume(i, fVolume);
                }
            }
        }
        bNextTrackHasIntro = false;
        if (s_pxActiveTracks[1] != NULL) {
            bNextTrackHasIntro = true;
        }
        if (s_pxActiveTracks[0] != NULL) {
            bPrimaryTrackIsPlaying = s_pxActiveTracks[0]->IsPlaying();
            if (s_pxCurrentTrigger->m_fTriggerTime > pxData->GetFinishTime(bNextTrackHasIntro, bPrimaryTrackIsPlaying)) {
                if (s_pxActiveTracks[0] != NULL) {
                    if (s_pxActiveTracks[0] != NULL) {
                    } else {
                    }
                    s_pxActiveTracks[0] = NULL;
                }
                s_pxActiveTracks[0] = s_pxActiveTracks[1];
                s_pxActiveTracks[1] = NULL;
                Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
            }
        }
    }






































































}

// match: 0x011A3C40
void Asura_Dynamic_Music_System::Update_PlayTrigger(const Asura_Dynamic_Music_Play_Trigger_Data *pxData)
{

    Asura_Dynamic_Music_TrackData *pxTrackData;
    if (pxData->m_uTrack == 0u) {
        Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
        return;
    }
    if (s_pxActiveTracks[0] != NULL) {
        if (s_pxActiveTracks[0]->GetNameHash() == pxData->m_uTrack) {
            if (s_pxActiveTracks[0]->IsPreparing()) {
                return;
            }
            if (!s_pxActiveTracks[0]->IsPlaying()) {
                if (!pxData->m_bLoop) {
                    s_pxActiveTracks[0]->SetShouldLoop(false);
                }
                s_pxActiveTracks[0]->BeginPlayback();
            }
            Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
            return;
        }
    }
    for (int iTrack = 0; iTrack < 2; iTrack++) {
        if (s_pxActiveTracks[iTrack] != NULL) {
            s_pxActiveTracks[iTrack]->Clear();
            if (s_pxActiveTracks[iTrack] != NULL) {
            } else {
            }
            s_pxActiveTracks[iTrack] = NULL;
        }
    }
    if (pxData->m_uTrack != 0u) {
        s_pxActiveTracks[0] = new Asura_Dynamic_Music_ActiveTrack;
        if (s_pxActiveTracks[0] != NULL) {
            pxTrackData = Asura_Dynamic_Music_System::GetTrackByHash(pxData->m_uTrack);
            ASURA_ASSERT(pxTrackData, "Failed to find track");
            if (pxTrackData == NULL) {
                if (s_pxActiveTracks[0] != NULL) {
                } else {
                }
                s_pxActiveTracks[0] = NULL;
                return;
            }
            if (!pxData->m_bUseIntro) {
                s_pxActiveTracks[0]->SetStartOffset(Asura_Dynamic_Music_ActiveTrack::START_OFFSET_BODY);
            }
            s_pxActiveTracks[0]->SetTrackData(pxTrackData);
            for (int i = 0; i < 3; i++) {
                s_pxActiveTracks[0]->SetLayerVolume(i, 0.0f);
            }
        }
    }
    if (s_pxActiveTracks[0]->IsPreparing()) {
        return;
    }
    if (!pxData->m_bLoop) {
        s_pxActiveTracks[0]->SetShouldLoop(false);
    }
    s_pxActiveTracks[0]->BeginPlayback();
    Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();




























}

// match: 0x011A4000
void Asura_Dynamic_Music_System::Update_StopTrigger(const Asura_Dynamic_Music_Stop_Trigger_Data *pxData)
{
    float fVolume;
    float fOldTriggerTime;
    float fPlayTimeWhenWeSeek;
    if (pxData != NULL) {
        if (s_pxCurrentTrigger == NULL) {
            return;
        }
        Asura_Dynamic_Music_ActiveTrack *&pxPrimaryTrack = s_pxActiveTracks[ACTIVE_TRACK_PRIMARY];
        fOldTriggerTime = s_pxCurrentTrigger->m_fTriggerTime;
        if (pxPrimaryTrack == NULL) {
            Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
            return;
        }
        if (!s_pxCurrentTrigger->IsActivated()) {
            if (!pxPrimaryTrack->IsSeekingToLoop()) {
                if (pxPrimaryTrack->IsSeekState_None()) {
                    if (pxData->NeedToPlayOutro()) {
                    } else {
                        if (!pxPrimaryTrack->IsSeekState_Ready()) {
                            if (!pxData->NeedToPlayOutro()) {
                                if (!pxPrimaryTrack->HitBarBoundary()) {
                                    if (!pxData->m_bActivateOnBarBoundry) {
                                        if (!pxData->m_bJustOutro) {
                                            if (pxData->NeedToPlayOutro()) {
                                                fPlayTimeWhenWeSeek = pxPrimaryTrack->GetPlayTime() + pxData->m_fBodyEndTime;
                                                s_pxCurrentTrigger->Activate(0.0f);
                                            } else {
                                                s_pxCurrentTrigger->Activate(0.0f);
                                                if (pxData->m_bJustOutro) {
                                                    pxPrimaryTrack->ActivateSeek();
                                                }
                                            }

                                            s_pxCurrentTrigger->m_fTriggerTime = Asura_Timers::GetFrameTime() + s_pxCurrentTrigger->m_fTriggerTime;
                                            fVolume = pxData->GetVolumeAtTime(s_pxCurrentTrigger->m_fTriggerTime);
                                            pxPrimaryTrack->SetAllLayerMaxVolume(fVolume);
                                            if (!pxData->m_bJustOutro) {
                                                if (pxData->NeedToPlayOutro() && s_pxCurrentTrigger->m_fTriggerTime > pxData->m_fBodyEndTime && pxData->m_fBodyEndTime > fOldTriggerTime) {
                                                    pxPrimaryTrack->ActivateSeek();
                                                }
                                            }
                                            if (s_pxCurrentTrigger->m_fTriggerTime >= pxData->GetFinishTime()) {
                                                Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
                                                if (pxPrimaryTrack != NULL) {
                                                } else {
                                                }
                                                pxPrimaryTrack = NULL;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

























}

// match: 0x011A4370
void Asura_Dynamic_Music_System::Update_JoinReleaseTrigger(const Asura_Dynamic_Music_JoinRelease_Trigger_Data *pxData)
{
    float fVolume;
    if (pxData != NULL) {
        if (s_pxCurrentTrigger == NULL) {
            return;
        }
        if (pxData == NULL) {
            return;
        }
        if (!s_pxCurrentTrigger->IsActivated()) {
            if (s_pxActiveTracks[0] == NULL) {
                Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
                return;
            } else {
                if (s_pxActiveTracks[0] != NULL) {
                    if (!s_pxActiveTracks[0]->HitBarBoundary()) {
                        if (!pxData->m_bActivateOnBarBoundry) {
                            s_pxCurrentTrigger->Activate(0.0f);
                        } else {
                            return;
                        }
                        s_pxCurrentTrigger->m_fTriggerTime = Asura_Timers::GetFrameTime() + s_pxCurrentTrigger->m_fTriggerTime;
                        if (s_pxActiveTracks[0] != NULL) {
                            for (int iLayer = 0; iLayer < 3; iLayer++) {
                                fVolume = pxData->GetVolumeAtTime(iLayer, s_pxCurrentTrigger->m_fTriggerTime);
                                s_pxActiveTracks[0]->SetLayerMinVolume(iLayer, fVolume);
                                fVolume = pxData->GetVolumeAtTime(iLayer, s_pxCurrentTrigger->m_fTriggerTime);
                                s_pxActiveTracks[0]->SetLayerMaxVolume(iLayer, fVolume);
                            }
                        }
                        if (s_pxCurrentTrigger->m_fTriggerTime >= pxData->GetFinishTime()) {
                            Asura_Dynamic_Music_System::FinishedWithCurrentTrigger();
                        }
                    }
                }
            }
        }
    }



























}

// match: 0x011A4570
void Asura_Dynamic_Music_System::CheckQueueMixerPreset(const Asura_Dynamic_Music_Trigger_Data *pxData, const float fOldTriggerTime, const bool bIsPlayTrigger)
{
    if (pxData == NULL) {
        return;
    }
    if (pxData->m_uMixerPresetToQueue == 0u) {
        return;
    }
    if (s_pxCurrentTrigger == NULL) {
        if (bIsPlayTrigger) {
            Asura_Sound_Mixer_System::QueuePreset(pxData->m_uMixerPresetToQueue, -1.0f);
        }
        return;
    }
    if (!s_pxCurrentTrigger->IsActivated()) {
        return;
    }
    if (pxData->m_fMixerQueueTime > fOldTriggerTime && s_pxCurrentTrigger->m_fTriggerTime >= pxData->m_fMixerQueueTime) {
        Asura_Sound_Mixer_System::QueuePreset(pxData->m_uMixerPresetToQueue, -1.0f);
    }





















}

// match: 0x011A4670
void Asura_Dynamic_Music_System::FinishedWithCurrentTrigger()
{
    delete (s_pxCurrentTrigger);
    s_pxCurrentTrigger = NULL;
}

// match: 0x011A46E0
void Asura_Dynamic_Music_System::CheckForImmediateStopTrigger()
{
    Asura_Dynamic_Music_Trigger_Data *pxData;
    const Asura_Dynamic_Music_ActiveTrigger *pxActiveTrigger;
    if (s_xActiveTriggerList.GetNumEntries() != 1) {
        return;
    }
    pxActiveTrigger = s_xActiveTriggerList.GetHeadObject();
    pxData = Asura_Dynamic_Music_System::GetTriggerDataByHash(pxActiveTrigger->m_uTriggerHash);
    if (pxData != NULL && pxData->m_eType == DYNAMIC_MUSIC_TRIGGER_STOP && !pxData->m_bQueue) {
        if (0.0500000007f > pxData->TriggerData.m_pxStop->GetVolumeAtTime(0.0500000007f)) {
            if (pxData->m_uMixerPresetToQueue != 0u && pxData->m_fMixerQueueTime == 0.0f) {
                Asura_Sound_Mixer_System::QueuePreset(pxData->m_uMixerPresetToQueue, -1.0f);
            }
            if (pxData->m_uMixerPresetToUnqueue != 0u) {
                Asura_Sound_Mixer_System::UnqueuePreset(pxData->m_uMixerPresetToUnqueue, -1.0f);
            }
            Asura_Dynamic_Music_System::Stop();
        }
    }









}

// match: 0x011A4830
void Asura_Dynamic_Music_System::Shutdown()
{
    Asura_Dynamic_Music_Trigger_Data *pxData;
    if (!s_bInitialised) {
        ASURA_ASSERT(false, "Dynamic music system not initialised");
        return;
    }
    s_eResumeState = RESUME_STATE_NONE;
    Asura_DMS_Automation::Shutdown();
    Asura_Dynamic_Music_System::Stop();
    while (s_xTracks.GetNumEntries()) {
        if (s_xTracks.PopHeadObject() != NULL) {
        } else {
        }
    }
    while (!s_xTriggerDataList.IsEmpty()) {
        pxData = s_xTriggerDataList.PopHeadObject();
        if (pxData != NULL) {
        } else {
        }
    }






}

// match: 0x011A4B30
void Asura_Dynamic_Music_System::Reset()
{
    Asura_Dynamic_Music_System::Stop();
}

// match: 0x011A4B80
void Asura_Dynamic_Music_System::WriteStateToChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bActiveTriggerExists;
    unsigned char ucVersion;
    unsigned int uNumQueuedTrigs;

    bool bTrackExists;

    Asura_Dynamic_Music_ActiveTrigger *pxTrig;
    ucVersion = 4;
    xStream << ucVersion;
    for (int iTrack = 0; iTrack < 2; iTrack++) {
        bTrackExists = s_pxActiveTracks[iTrack] != NULL;
        xStream << bTrackExists;
        if (bTrackExists) {
            s_pxActiveTracks[iTrack]->WriteStateToChunkStream(xStream);
        }
    }
    bActiveTriggerExists = s_pxCurrentTrigger != NULL;
    xStream << bActiveTriggerExists;
    if (bActiveTriggerExists) {
        s_pxCurrentTrigger->WriteStateToChunkStream(xStream);
    }
    uNumQueuedTrigs = s_xActiveTriggerList.GetNumEntries();
    xStream << uNumQueuedTrigs;
    for (unsigned int uTrig = 0; uTrig < uNumQueuedTrigs; uTrig++) {
        pxTrig = s_xActiveTriggerList.GetEntryByIndex(uTrig);
        xStream << pxTrig->m_uTriggerHash;
    }
    Asura_DMS_Automation::WriteStateToChunkStream(xStream);














}

// match: 0x011A4D90
void Asura_Dynamic_Music_System::ReadStateFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bActiveTriggerExists;
    unsigned char ucVersion;
    unsigned int uNumQueuedTrigs;

    bool bTrackExists;
    Asura_Dynamic_Music_ActiveTrigger *pxTrig;
    s_eResumeState = RESUME_STATE_LOADING;
    Asura_Dynamic_Music_System::Stop();
    ucVersion = 0;
    xStream >> ucVersion;
    if (ucVersion > 4) {
        ASURA_ASSERT(false, "Dynamic music in game state being loaded is the wrong version, ignoring");
        return;
    }
    for (int iTrack = 0; iTrack < 2; iTrack++) {
        xStream >> bTrackExists;
        if (bTrackExists) {
            s_pxActiveTracks[iTrack] = new Asura_Dynamic_Music_ActiveTrack;
            s_pxActiveTracks[iTrack]->ReadStateFromChunkStream(xStream);
        }
    }
    xStream >> bActiveTriggerExists;
    if (bActiveTriggerExists) {
        s_pxCurrentTrigger = new Asura_Dynamic_Music_ActiveTrigger;
        s_pxCurrentTrigger->ReadStateFromChunkStream(xStream);
    }
    xStream >> uNumQueuedTrigs;
    while (uNumQueuedTrigs != 0u) {
        pxTrig = new Asura_Dynamic_Music_ActiveTrigger;
        pxTrig->Clear();
        xStream >> pxTrig->m_uTriggerHash;
        s_xActiveTriggerList.AddToList(pxTrig, true);
        uNumQueuedTrigs = uNumQueuedTrigs - 1;
    }
    Asura_DMS_Automation::ReadStateFromChunkStream(xStream);
    s_eResumeState = RESUME_STATE_CREATING;


























}

// match: 0x011A51C0
bool Asura_Dynamic_Music_System::IsRestoringState()
{
    return s_eResumeState != 0;
}

// match: 0x011A5200
void Asura_Dynamic_Music_System::Pause()
{
    s_iPaused = s_iPaused + 1;
    if (s_iPaused > 1) {
        return;
    }
    for (int iActiveTrack = 0; iActiveTrack < 2; iActiveTrack++) {
        if (s_pxActiveTracks[iActiveTrack] != NULL) {
            s_pxActiveTracks[iActiveTrack]->Pause();
        }
    }






}

// match: 0x011A52A0
void Asura_Dynamic_Music_System::Unpause()
{
    if (s_iPaused == 0) {
        return;
    }
    s_iPaused = s_iPaused - 1;
    for (int iActiveTrack = 0; iActiveTrack < 2; iActiveTrack++) {
        if (s_pxActiveTracks[iActiveTrack] != NULL) {
            s_pxActiveTracks[iActiveTrack]->Unpause();
        }
    }








}

// match: 0x011A5350
bool Asura_Dynamic_Music_System::IsPaused()
{
    return s_iPaused != 0;
}

// match: 0x011A5390
void Asura_Dynamic_Music_System::Stop()
{

    Asura_Dynamic_Music_ActiveTrigger *pxTrigger;
    if (!s_bInitialised) {
        ASURA_ASSERT(false, "Dynamic music system not initialised");
        return;
    }
    Asura_DMS_Automation::StopAutomation();
    for (int iTrack = 0; iTrack < 2; iTrack++) {
        if (s_pxActiveTracks[iTrack] != NULL) {
            s_pxActiveTracks[iTrack]->Clear();
            if (s_pxActiveTracks[iTrack] != NULL) {
            } else {
            }
            s_pxActiveTracks[iTrack] = NULL;
        }
    }
    while (!s_xActiveTriggerList.IsEmpty()) {
        pxTrigger = s_xActiveTriggerList.PopHeadObject();
        delete (pxTrigger);
    }
    delete (s_pxCurrentTrigger);
    s_pxCurrentTrigger = NULL;
    s_iPaused = 0;







}









































































































// match: 0x011A5580
void Asura_Dynamic_Music_System::Debug_GetCompactInfo(char *const szTrackName, char *const szTriggerSummmary, unsigned int uSizeOfBuffers)
{
    Asura_Dynamic_Music_Trigger_Data *pxData;
    if (s_pxActiveTracks[0] == NULL) {
        Asura_StringUtil::Copy(szTrackName, "No active track", uSizeOfBuffers);
    } else {
        s_pxActiveTracks[0]->GetNameHash();
        Asura_PrintfToBfr(szTrackName, "Track: %s", uSizeOfBuffers, true, s_pxActiveTracks[0]->GetName());
    }
    if (s_pxCurrentTrigger == NULL) {
        Asura_StringUtil::Copy(szTriggerSummmary, "No trigger active", uSizeOfBuffers);
        return;
    }
    pxData = Asura_Dynamic_Music_System::GetTriggerDataByHash(s_pxCurrentTrigger->m_uTriggerHash);
    if (pxData != NULL) {
        if (s_pxCurrentTrigger->m_fTriggerTime > 0.0f) {
            switch (pxData->m_eType) {
            case DYNAMIC_MUSIC_TRIGGER_TRANSITION: Asura_PrintfToBfr(szTriggerSummmary, "Transition trigger active (%.2f)", uSizeOfBuffers, true, s_pxCurrentTrigger->m_fTriggerTime); break;
            default: ASURA_ASSERT(false, "Unknown trigger type"); }
            return;
        }
        switch (pxData->m_eType) {
        case DYNAMIC_MUSIC_TRIGGER_TRANSITION: Asura_StringUtil::Copy(szTriggerSummmary, "Transition trigger active (waiting)", uSizeOfBuffers); return;

        case DYNAMIC_MUSIC_TRIGGER_PLAY: Asura_StringUtil::Copy(szTriggerSummmary, "Play trigger active (waiting)", uSizeOfBuffers); return;

        case DYNAMIC_MUSIC_TRIGGER_STOP: Asura_StringUtil::Copy(szTriggerSummmary, "Stop trigger active (waiting)", uSizeOfBuffers); return;

        case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE: Asura_StringUtil::Copy(szTriggerSummmary, "Join/Release trigger active (waiting)", uSizeOfBuffers); return;

        default: ASURA_ASSERT(false, "Unknown trigger type");
        }
    }
















}
// match: 0x011A5940
void Asura_Dynamic_Music_System::Debug_RenderInfo(Asura_Vector_2 xTopLeft, Asura_Vector_2 xBottomRight)
{
    float fDivY;
    float fDivStartX;
    unsigned int uMinorCol;
    char szAutomationText[64];
    unsigned int uMajorCol;
    float fDivEndX;
    Asura_Dynamic_Music_Trigger_Data *pxData;
    const Asura_Dynamic_Music_Trigger_Data *pxTrigData;
    char szTrigName[32];
    Asura_Vector_2 xPos(xTopLeft);
    fDivStartX = xTopLeft.x; fDivEndX = xBottomRight.x;
    uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);
    uMinorCol = Asura_Audio_Debug::GetColour2(1.0f);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Primary Track");
    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    if (s_pxActiveTracks[0] != NULL) {
    } else {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "[None]");
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() * 16.0f + xTopLeft.y;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Secondary Track");
    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    if (s_pxActiveTracks[1] != NULL) {
    } else {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "[None]");
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() * 23.0f + xTopLeft.y;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Active Trigger");
    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    if (s_pxCurrentTrigger == NULL) {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "[None]");
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    } else {
        pxData = Asura_Dynamic_Music_System::GetTriggerDataByHash(s_pxCurrentTrigger->m_uTriggerHash);
        if (pxData != NULL && pxData->m_eType <= DYNAMIC_MUSIC_NUM_TRIGGER_TYPES) {
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Type: Transition");
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Type: Play");
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Type: Stop");
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Type: Join / Release");
            ASURA_ASSERT(false, "Unexpected trigger type");
        }
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        pxTrigData = Asura_Dynamic_Music_System::GetTriggerDataByHash(s_pxCurrentTrigger->m_uTriggerHash);
        if (pxTrigData != NULL) {
            Asura_PrintfToBfr(szTrigName, "%s", 32u, true, pxTrigData->m_xTriggerName.GetString());
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Name: %s", szTrigName);
        }
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        if (!s_pxCurrentTrigger->IsActivated()) {
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Waiting to start");
        } else {
        }
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    if (s_xActiveTriggerList.GetNumEntries()) {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Trigger queue size: %d", s_xActiveTriggerList.GetNumEntries());
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Automation");
    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.20000005f + xPos.y;
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    Asura_DMS_Automation::Debug_GetActiveAutomation(szAutomationText, 64u);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, szAutomationText);








































}


// match: 0x011A60F0
void Asura_Dynamic_Music_System::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_DYNAMIC_MUSIC_TRIGGER: {
        const Asura_MsgData_DynamicMusic_Trigger *pxData = static_cast<const Asura_MsgData_DynamicMusic_Trigger *>(pxMessage->GetData());
        if (pxData->m_bHaltAutomation) {
            Asura_DMS_Automation::StopAutomation();
        }
        ActivateTrigger(pxData->m_uTriggerHash, NULL);
        break;
    }
    case ASURA_MSG_DYNAMIC_MUSIC_AUTOMATION: {
        ASURA_ASSERT(Asura_Network::IsServer(), "DMS Automation should only run on the server");
        const Asura_MsgData_DynamicMusic_Automation *pxData = static_cast<const Asura_MsgData_DynamicMusic_Automation *>(pxMessage->GetData());
        Asura_DMS_Automation::BeginAutomation(pxData->m_uAutomationPreset);
        break;
    }
    }
}

// match: 0x011A6220
int Asura_Dynamic_Music_System::GetNumberOfTracks()
{
    return s_xTracks.GetNumEntries();
}

// match: 0x011A6270
Asura_Dynamic_Music_TrackData *Asura_Dynamic_Music_System::GetTrackByIndex(const int iIndex)
{
    if (iIndex >= 0) {
        if (iIndex >= s_xTracks.GetNumEntries()) {
            ASURA_ASSERT(false, "Trying to retrieve an invalid track from the dynamic music system");
            return NULL;
        }
        s_xTracks.GetEntryByIndex(iIndex);
    }
    return s_xTracks.GetEntryByIndex(iIndex);
}
// match: 0x011A6340
Asura_Dynamic_Music_TrackData *Asura_Dynamic_Music_System::GetTrackByHash(unsigned int uNameHash)
{
    int iSeq;
    Asura_Dynamic_Music_TrackData *pxTrack;
    if (uNameHash == 0u) {
        return NULL;
    }
    iSeq = 0;
    for (; iSeq < s_xTracks.GetNumEntries(); iSeq = iSeq + 1) {
        pxTrack = s_xTracks.GetEntryByIndex(iSeq);
        if (pxTrack != NULL) {
            if (pxTrack->m_xName.GetHash() == uNameHash) {
                return pxTrack;
            }
        }
    }
    return NULL;
}
// match: 0x011A63F0
bool Asura_Dynamic_Music_System::TrackExists(unsigned int uNameHash)
{
    int iSeq;
    const Asura_Dynamic_Music_TrackData *pxTrack;
    iSeq = 0;
    for (; iSeq < s_xTracks.GetNumEntries(); iSeq = iSeq + 1) {
        pxTrack = s_xTracks.GetEntryByIndex(iSeq);
        if (pxTrack != NULL) {
            if (pxTrack->m_xName.GetHash() == uNameHash) {
                return true;
            }
        }
    }
    return false;
}
// match: 0x011A6490
Asura_Dynamic_Music_TrackData *Asura_Dynamic_Music_System::CreateNewTrack()
{
    Asura_Dynamic_Music_TrackData *pxTrack;
    pxTrack = new Asura_Dynamic_Music_TrackData;
    s_xTracks.AddToList(pxTrack, true);
    return pxTrack;
}
// match: 0x011A6750
void Asura_Dynamic_Music_System::DeleteTrack(unsigned int uNameHash)
{
    Asura_Dynamic_Music_TrackData *pxTrack;
    Asura_Dynamic_Music_System::Stop();
    pxTrack = Asura_Dynamic_Music_System::GetTrackByHash(uNameHash);
    if (pxTrack != NULL) {
        s_xTracks.RemoveFromList(pxTrack);
        if (pxTrack != NULL) {
            return;
        }
    }
}
// match: 0x011A6810
bool Asura_Dynamic_Music_System::TrackIsPlaying(unsigned int uNameHash)
{

    for (int iTrack = 0; iTrack < 2; iTrack++) {
        if (s_pxActiveTracks[iTrack] != NULL) {
            if (s_pxActiveTracks[iTrack]->GetNameHash() == uNameHash) {
                return s_pxActiveTracks[iTrack]->IsPlaying();
            }
        }
    }
    return false;
}

// match: 0x011A68B0
float Asura_Dynamic_Music_System::GetTrackPlayTime(unsigned int uNameHash)
{

    for (int iTrack = 0; iTrack < 2; iTrack++) {
        if (s_pxActiveTracks[iTrack] != NULL) {
            if (s_pxActiveTracks[iTrack]->GetNameHash() == uNameHash) {
                if (s_pxActiveTracks[iTrack]->IsPlaying()) {
                    return s_pxActiveTracks[iTrack]->GetPlayTime();
                }
            }
        }
    }
    return 0.0f;
}

// match: 0x011A6970
char *Asura_Dynamic_Music_System::GetLayerName(const int iIndex)
{
    if (iIndex >= 0 && iIndex < 3) {
        return s_axLayerNames[iIndex].GetString();
    }
    return NULL;

}

// match: 0x011A69E0
void Asura_Dynamic_Music_System::SetLayerName(const int iIndex, Asura_String xString)
{
    if (iIndex >= 0 && iIndex < 3) {
        s_axLayerNames[iIndex] = xString;
    }

}

// match: 0x011A6A60
bool Asura_Dynamic_Music_System::ActivateTrigger(unsigned int uTriggerHash, const Asura_ServerEntity_DynamicMusicTrigger *pxTriggeringEntity)
{
    Asura_Dynamic_Music_Trigger_Data *pxTriggerData;
    Asura_Dynamic_Music_ActiveTrigger *pxTrigger;
    Asura_Dynamic_Music_ActiveTrigger *pxActiveTrigger;
    if (!s_bInitialised) {
        ASURA_ASSERT(false, "Dynamic music system not initialised");
        return false;
    }
    pxTriggerData = Asura_Dynamic_Music_System::GetTriggerDataByHash(uTriggerHash);
    if (pxTriggerData == NULL) {
        ASURA_ASSERTF(false, "Tried to activate a dynamic music trigger, but the data for it was not found (need new data?). Trigger hash 0x%08x", uTriggerHash);
        return false;
    }
    if (!pxTriggerData->m_bQueue) {
        while (!s_xActiveTriggerList.IsEmpty()) {
            pxTrigger = s_xActiveTriggerList.PopHeadObject();
            delete (pxTrigger);
        }
    }
    if (s_xActiveTriggerList.GetNumEntries() < 10) {
        pxActiveTrigger = new Asura_Dynamic_Music_ActiveTrigger;
        if (pxActiveTrigger != NULL) {
            pxActiveTrigger->Clear();
            pxActiveTrigger->m_uTriggerHash = uTriggerHash;
            s_xActiveTriggerList.PushTail(pxActiveTrigger);
            Asura_Dynamic_Music_System::CheckForImmediateStopTrigger();
            return true;
        }
    }
    return false;



































}

// match: 0x011A6C90
bool Asura_Dynamic_Music_System::IsTriggerActive(unsigned int uTriggerHash)
{
    Asura_Dynamic_Music_ActiveTrigger *pxTrigger;
    if (s_pxCurrentTrigger != NULL && s_pxCurrentTrigger->m_uTriggerHash == uTriggerHash) {
        return true;
    }
    Asura_List_It<Asura_Dynamic_Music_ActiveTrigger> xIter(s_xActiveTriggerList);
    while (!xIter.Done()) {
        pxTrigger = xIter.GetCurrent();
        if (pxTrigger != NULL && pxTrigger->m_uTriggerHash == uTriggerHash) {
            return true;
        }
        xIter.Next();
    }
    return false;




}

// match: 0x011A6D90
Asura_Dynamic_Music_Trigger_Data *Asura_Dynamic_Music_System::CreateNewTriggerData()
{
    Asura_Dynamic_Music_Trigger_Data *pxNewData;
    pxNewData = new Asura_Dynamic_Music_Trigger_Data;
    s_xTriggerDataList.AddToList(pxNewData, true);
    return pxNewData;
}
// match: 0x011A6E50
Asura_Dynamic_Music_Trigger_Data *Asura_Dynamic_Music_System::GetTriggerDataByHash(const unsigned int uTriggerHash)
{
    Asura_Dynamic_Music_Trigger_Data *pxData;
    Asura_List_It<Asura_Dynamic_Music_Trigger_Data> xIter(s_xTriggerDataList);
    while (!xIter.Done()) {
        pxData = xIter.GetCurrent();
        if (pxData != NULL && pxData->m_uHash == uTriggerHash) {
            return pxData;
        }
        xIter.Next();
    }
    return NULL;



}

// match: 0x011A6F20
int Asura_Dynamic_Music_System::GetNumberOfTriggerData()
{
    return s_xTriggerDataList.GetNumEntries();
}

// match: 0x011A6F70
Asura_Dynamic_Music_Trigger_Data *Asura_Dynamic_Music_System::GetTriggerDatabyIndex(const int iIndex)
{
    return s_xTriggerDataList.GetEntryByIndex(iIndex);
}

// match: 0x011A6FC0
void Asura_Dynamic_Music_System::DeleteTriggerData(unsigned int uTriggerHash)
{
    Asura_Dynamic_Music_Trigger_Data *pxData;
    pxData = Asura_Dynamic_Music_System::GetTriggerDataByHash(uTriggerHash);
    if (pxData != NULL) {
        s_xTriggerDataList.RemoveFromList(pxData);
        if (pxData != NULL) {
            return;
        }
    }
}
// match: 0x011A7080
bool Asura_Dynamic_Music_System::IsPlaying()
{

    for (int iTrack = 0; iTrack < 2; iTrack++) {
        if (s_pxActiveTracks[iTrack] != NULL) {
            return true;
        }
    }
    return false;
}

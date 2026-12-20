#include "Sound/Asura_Dynamic_Music_System_Triggers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Memory/Asura_Mem.h"

// data: 0x0199E1CC
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
const float fASURA_DMS_TRIGGER_MIN_STOP_FINISH_TIME = 0.25f;

// match: 0x011AADE0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Layer_Transition_Trigger_Data::Asura_Dynamic_Music_Layer_Transition_Trigger_Data()
{
    m_uTrack = 0u;
    m_fPrevOutroStartOffset = 10.0f;
    m_fPrevOutroEndOffset = 20.0f;
    m_fNextIntroStartOffset = 20.0f;
    m_fNextIntroEndOffset = 30.0f;
    m_bUseIntro = true;
    for (int i = 0; i < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; i++) {
        m_bMuteLayers[i] = false;
    }
    m_bLoop = true;
}

// match: 0x011AAEE0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Layer_Transition_Trigger_Data::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= CURRENT_DATA_VERSION, "Unknown dynamic music layer transition trigger chunk version");

    xStream >> m_uTrack;
    xStream >> m_fPrevOutroStartOffset;
    xStream >> m_fPrevOutroEndOffset;
    xStream >> m_fNextIntroStartOffset;
    xStream >> m_fNextIntroEndOffset;

    m_xPrevTrackAmplitude.ClearControlPoints();
    m_xNewTrackAmplitude.ClearControlPoints();

    if (iVersion < 4) {
        for (int i = 0; i < 3; i++) {
            const float fNudge = static_cast<float>(i) * 0.0001f;
            float fCPX, fCPY;
            xStream >> fCPX;
            xStream >> fCPY;
            m_xPrevTrackAmplitude.AddControlPoint(fCPX + fNudge, fCPY);
            xStream >> fCPX;
            xStream >> fCPY;
            m_xNewTrackAmplitude.AddControlPoint(fCPX + fNudge, fCPY);
        }

        Asura_Audio_Graph_Point *pxPoint = NULL;
        pxPoint = m_xPrevTrackAmplitude.GetControlPoint(0u);
        if (pxPoint != NULL && pxPoint->x > 0.01f) {
            m_xPrevTrackAmplitude.AddControlPoint(0.0f, 1.0f);
        }
        pxPoint = m_xPrevTrackAmplitude.GetControlPoint(m_xNewTrackAmplitude.GetNumControlPoints() - 1);
        if (pxPoint != NULL && pxPoint->x < 59.99f) {
            m_xPrevTrackAmplitude.AddControlPoint(60.0f, 0.0f);
        }
        pxPoint = m_xNewTrackAmplitude.GetControlPoint(0u);
        if (pxPoint != NULL && pxPoint->x > 0.01f) {
            m_xNewTrackAmplitude.AddControlPoint(0.0f, 0.0f);
        }
        pxPoint = m_xNewTrackAmplitude.GetControlPoint(m_xNewTrackAmplitude.GetNumControlPoints() - 1);
        if (pxPoint != NULL && pxPoint->x < 59.99f) {
            m_xNewTrackAmplitude.AddControlPoint(60.0f, 1.0f);
        }
    } else {
        m_xPrevTrackAmplitude.ReadFromChunkStream(xStream);
        m_xNewTrackAmplitude.ReadFromChunkStream(xStream);

        const float fCheck1 = m_xPrevTrackAmplitude.Evaluate(0.0f);
        const float fCheck2 = m_xNewTrackAmplitude.Evaluate(0.0f);
        if (fCheck1 < -1.0f || fCheck1 > 10.0f || fCheck2 < -1.0f || fCheck2 > 10.0f) {
            m_xPrevTrackAmplitude.ClearControlPoints();
            m_xPrevTrackAmplitude.AddControlPoint(0.0f, 1.0f);
            m_xPrevTrackAmplitude.AddControlPoint(5.0f, 0.0f);
            m_xPrevTrackAmplitude.AddControlPoint(60.0f, 0.0f);

            m_xNewTrackAmplitude.ClearControlPoints();
            m_xNewTrackAmplitude.AddControlPoint(0.0f, 0.0f);
            m_xNewTrackAmplitude.AddControlPoint(1.0f, 0.0f);
            m_xNewTrackAmplitude.AddControlPoint(5.0f, 1.0f);
            m_xNewTrackAmplitude.AddControlPoint(60.0f, 1.0f);
        }
    }

    if (iVersion >= 2) {
        xStream >> m_bUseIntro;
        for (int i = 0; i < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; i++) {
            xStream >> m_bMuteLayers[i];
        }
    }
    if (iVersion >= 3) {
        xStream >> m_bLoop;
    }
}

// match: 0x011AB4C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Layer_Transition_Trigger_Data::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int iVersion = CURRENT_DATA_VERSION;
    xStream << iVersion;
    xStream << m_uTrack;
    xStream << m_fPrevOutroStartOffset;
    xStream << m_fPrevOutroEndOffset;
    xStream << m_fNextIntroStartOffset;
    xStream << m_fNextIntroEndOffset;
    m_xPrevTrackAmplitude.WriteToChunkStream(xStream, false);
    m_xNewTrackAmplitude.WriteToChunkStream(xStream, false);
    xStream << m_bUseIntro;
    for (int i = 0; i < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; i++) {
        xStream << m_bMuteLayers[i];
    }
    xStream << m_bLoop;
}

// match: 0x011AB620
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
float Asura_Dynamic_Music_Layer_Transition_Trigger_Data::GetVolumeAtTime(const float fTime, Asura_Dynamic_Music_Layer_Transition_Trigger_Data::Track eTrack) const
{
    if (eTrack == TRACK_PREVIOUS) {
        return m_xPrevTrackAmplitude.Evaluate(fTime);
    } else {
        return m_xNewTrackAmplitude.Evaluate(fTime);
    }
}

// match: 0x011AB6A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
float Asura_Dynamic_Music_Layer_Transition_Trigger_Data::GetFinishTime(const bool bNextTrackHasIntro, const bool bPrimaryTrackIsPlaying) const
{
    float fFinishTime = LargeFloat;
    const float fPrevTrackEnd = m_xPrevTrackAmplitude.GetLastChangeInY();
    if (m_uTrack == 0u) {
        return Asura_Maths::Max<float>(fPrevTrackEnd, m_fPrevOutroStartOffset + 0.1f);
    }

    float fNextTrackEnd = m_xNewTrackAmplitude.GetLastChangeInY();
    if (!bNextTrackHasIntro) {
        fNextTrackEnd = Asura_Maths::Max<float>(fNextTrackEnd, m_fNextIntroEndOffset + 0.1f);
    } else {
        fNextTrackEnd = Asura_Maths::Max<float>(fNextTrackEnd, m_fNextIntroEndOffset + 0.1f);
    }

    if (bPrimaryTrackIsPlaying) {
        fFinishTime = Asura_Maths::Max<float>(fPrevTrackEnd, fNextTrackEnd);
    } else {
        fFinishTime = fNextTrackEnd;
    }

    return fFinishTime;
}

// match: 0x011AB880
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
bool Asura_Dynamic_Music_Layer_Transition_Trigger_Data::NeedToPlayOutro() const
{
    const float fFinishTime = m_xPrevTrackAmplitude.GetLastChangeInY();
    return fFinishTime > m_fPrevOutroStartOffset;
}

// match: 0x011AB910
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Layer_Transition_Trigger_Data &Asura_Dynamic_Music_Layer_Transition_Trigger_Data::operator=(const Asura_Dynamic_Music_Layer_Transition_Trigger_Data &xRhs)
{
    m_uTrack = xRhs.m_uTrack;
    m_fPrevOutroStartOffset = xRhs.m_fPrevOutroStartOffset;
    m_fPrevOutroEndOffset = xRhs.m_fPrevOutroEndOffset;
    m_fNextIntroStartOffset = xRhs.m_fNextIntroStartOffset;
    m_fNextIntroEndOffset = xRhs.m_fNextIntroEndOffset;
    m_bUseIntro = xRhs.m_bUseIntro;
    m_bLoop = xRhs.m_bLoop;

    for (unsigned int uLayer = 0u; uLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; uLayer++) {
        m_bMuteLayers[uLayer] = xRhs.m_bMuteLayers[uLayer];
    }

    m_xPrevTrackAmplitude = xRhs.m_xPrevTrackAmplitude;
    m_xNewTrackAmplitude = xRhs.m_xNewTrackAmplitude;

    return *this;
}

// match: 0x011ABA90
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Stop_Trigger_Data::Asura_Dynamic_Music_Stop_Trigger_Data()
{
    m_bJustOutro = false;
    m_bActivateOnBarBoundry = false;
    m_fBodyEndTime = 5.0f;
}

// match: 0x011ABB10
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Stop_Trigger_Data::~Asura_Dynamic_Music_Stop_Trigger_Data()
{
}

// match: 0x011ABB70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Stop_Trigger_Data::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= CURRENT_DATA_VERSION, "Unknown dynamic music trigger chunk version");

    m_xTrackAmplitude.ClearControlPoints();
    if (iVersion <= 1) {
        return;
    }

    if (iVersion < 3) {
        bool m_bIgnore;
        xStream >> m_bIgnore;
    }

    xStream >> m_bJustOutro;
    xStream >> m_bActivateOnBarBoundry;
    xStream >> m_fBodyEndTime;

    if (iVersion == 3) {
        for (int i = 0; i < 4; i++) {
            float fTime, fAmplitude;
            xStream >> fTime;
            xStream >> fAmplitude;
            m_xTrackAmplitude.AddControlPoint(fTime, fAmplitude);
        }
        return;
    }

    m_xTrackAmplitude.ReadFromChunkStream(xStream);
}

// match: 0x011ABD90
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Stop_Trigger_Data::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int iVersion = CURRENT_DATA_VERSION;
    xStream << iVersion;
    xStream << m_bJustOutro;
    xStream << m_bActivateOnBarBoundry;
    xStream << m_fBodyEndTime;
    m_xTrackAmplitude.WriteToChunkStream(xStream, false);
}

// match: 0x011ABE50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
float Asura_Dynamic_Music_Stop_Trigger_Data::GetVolumeAtTime(const float fTime) const
{
    return m_xTrackAmplitude.Evaluate(fTime);
}

// match: 0x011ABEB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
float Asura_Dynamic_Music_Stop_Trigger_Data::GetFinishTime() const
{
    return Asura_Maths::Max<float>(fASURA_DMS_TRIGGER_MIN_STOP_FINISH_TIME, m_xTrackAmplitude.GetLastChangeInY());
}

// match: 0x011ABF30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
bool Asura_Dynamic_Music_Stop_Trigger_Data::NeedToPlayOutro() const
{
    return GetFinishTime() > m_fBodyEndTime;
}

// match: 0x011ABFC0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Stop_Trigger_Data &Asura_Dynamic_Music_Stop_Trigger_Data::operator=(const Asura_Dynamic_Music_Stop_Trigger_Data &xRhs)
{
    m_bActivateOnBarBoundry = xRhs.m_bActivateOnBarBoundry;
    m_bJustOutro = xRhs.m_bJustOutro;
    m_fBodyEndTime = xRhs.m_fBodyEndTime;
    m_xTrackAmplitude = xRhs.m_xTrackAmplitude;
    return *this;
}

// match: 0x011AC050
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Play_Trigger_Data::Asura_Dynamic_Music_Play_Trigger_Data()
{
    m_uTrack = 0u;
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {
        m_bMuteLayers[iLayer] = false;
    }
    m_bUseIntro = true;
    m_bLoop = true;
}

// match: 0x011AC0E0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Play_Trigger_Data::~Asura_Dynamic_Music_Play_Trigger_Data()
{
}

// match: 0x011AC120
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Play_Trigger_Data::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= CURRENT_DATA_VERSION, "Unknown dynamic music trigger chunk version, get new code");

    xStream >> m_uTrack;

    int iLayers = ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS;
    xStream >> iLayers;
    for (int i = 0; i < iLayers; i++) {
        xStream >> m_bMuteLayers[i];
    }

    if (iVersion >= 2) {
        xStream >> m_bUseIntro;
    }
    if (iVersion >= 3) {
        xStream >> m_bLoop;
    }
}

// match: 0x011AC2C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Play_Trigger_Data::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int iVersion = CURRENT_DATA_VERSION;
    xStream << iVersion;
    xStream << m_uTrack;

    int iLayers = ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS;
    xStream << iLayers;
    for (int i = 0; i < iLayers; i++) {
        xStream << m_bMuteLayers[i];
    }

    xStream << m_bUseIntro;
    xStream << m_bLoop;
}

// match: 0x011AC3B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Play_Trigger_Data &Asura_Dynamic_Music_Play_Trigger_Data::operator=(const Asura_Dynamic_Music_Play_Trigger_Data &xRhs)
{
    Asura_Mem::Copy(this, &xRhs, sizeof(Asura_Dynamic_Music_Play_Trigger_Data));
    return *this;
}

// match: 0x011AC420
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_JoinRelease_Trigger_Data::Asura_Dynamic_Music_JoinRelease_Trigger_Data()
{
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {
        m_xLayerChanges[iLayer].m_eAction = ACTION_NONE;
    }
    m_bActivateOnBarBoundry = true;
}

// match: 0x011AC520
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_JoinRelease_Trigger_Data::~Asura_Dynamic_Music_JoinRelease_Trigger_Data()
{
}

// match: 0x011AC5E0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_JoinRelease_Trigger_Data::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= CURRENT_DATA_VERSION, "Unknown dynamic music trigger chunk version");

    xStream >> m_bActivateOnBarBoundry;

    int iNumLayers = 0;
    xStream >> iNumLayers;
    ASURA_ASSERT(iNumLayers == ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS, "Unexpected number of layers");

    for (int iLayer = 0; iLayer < iNumLayers; iLayer++) {
        int iAction = 0;
        xStream >> iAction;
        m_xLayerChanges[iLayer].m_eAction = static_cast<Actions>(iAction);
        if (m_xLayerChanges[iLayer].m_eAction != ACTION_NONE) {
            if (iVersion < 2) {
                m_xLayerChanges[iLayer].m_xAmplitude.ClearControlPoints();
                int iRes = 0;
                xStream >> iRes;
                ASURA_ASSERT(iRes == 4, "Unexpected fade resolution");
                for (int iPoint = 0; iPoint < iRes; iPoint++) {
                    float fTime = 0.0f;
                    float fAmplitude = 0.0f;
                    xStream >> fTime;
                    xStream >> fAmplitude;
                    m_xLayerChanges[iLayer].m_xAmplitude.AddControlPoint(fTime, fAmplitude);
                }
            } else {
                m_xLayerChanges[iLayer].m_xAmplitude.ReadFromChunkStream(xStream);
            }
        }
    }
}

// match: 0x011AC980
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_JoinRelease_Trigger_Data::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int iVersion = CURRENT_DATA_VERSION;
    xStream << iVersion;
    xStream << m_bActivateOnBarBoundry;

    int iLayers = ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS;
    xStream << iLayers;

    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {
        const int iAction = m_xLayerChanges[iLayer].m_eAction;
        xStream << iAction;
        if (m_xLayerChanges[iLayer].m_eAction != ACTION_NONE) {
            m_xLayerChanges[iLayer].m_xAmplitude.WriteToChunkStream(xStream, false);
        }
    }
}

// match: 0x011ACA80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
float Asura_Dynamic_Music_JoinRelease_Trigger_Data::GetVolumeAtTime(const int iLayer, const float fTime) const
{
    return m_xLayerChanges[iLayer].m_xAmplitude.Evaluate(fTime);
}

// match: 0x011ACAF0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
float Asura_Dynamic_Music_JoinRelease_Trigger_Data::GetFinishTime() const
{
    float fFinishTime = 0.0f;
    for (int iLayer = 0; iLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; iLayer++) {
        if (m_xLayerChanges[iLayer].m_eAction != ACTION_NONE) {
            fFinishTime = Asura_Maths::Max<float>(fFinishTime, m_xLayerChanges[iLayer].m_xAmplitude.GetLastChangeInY());
        }
    }
    return fFinishTime;
}

// match: 0x011ACC00
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_JoinRelease_Trigger_Data &Asura_Dynamic_Music_JoinRelease_Trigger_Data::operator=(const Asura_Dynamic_Music_JoinRelease_Trigger_Data &xRhs)
{
    m_bActivateOnBarBoundry = xRhs.m_bActivateOnBarBoundry;
    for (unsigned int uLayer = 0u; uLayer < ASURA_DYNAMIC_MUSIC_SYSTEM_NUM_LAYERS; uLayer++) {
        m_xLayerChanges[uLayer].m_eAction = xRhs.m_xLayerChanges[uLayer].m_eAction;
        m_xLayerChanges[uLayer].m_xAmplitude = xRhs.m_xLayerChanges[uLayer].m_xAmplitude;
    }
    return *this;
}

// match: 0x011ACCC0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Trigger_Data::Asura_Dynamic_Music_Trigger_Data()
{
    m_uHash = 0u;
    m_eType = DYNAMIC_MUSIC_TRIGGER_TRANSITION;
    TriggerData.m_pxLayerTransition = NULL;
    m_xTriggerName.MakeBlank();
    m_bQueue = true;
    m_uMixerPresetToQueue = 0u;
    m_fMixerQueueTime = 0.0f;
    m_uMixerPresetToUnqueue = 0u;
}

// match: 0x011ACD80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Trigger_Data::~Asura_Dynamic_Music_Trigger_Data()
{
    switch (m_eType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        delete TriggerData.m_pxLayerTransition;
        TriggerData.m_pxLayerTransition = NULL;
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        delete TriggerData.m_pxPlay;
        TriggerData.m_pxPlay = NULL;
        break;
    case DYNAMIC_MUSIC_TRIGGER_STOP:
        delete TriggerData.m_pxStop;
        TriggerData.m_pxStop = NULL;
        break;
    case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
        delete TriggerData.m_pxJoinRelease;
        TriggerData.m_pxJoinRelease = NULL;
        break;
    default:
        ASURA_ASSERT(false, "Unrecognised trigger type");
        break;
    }
}

// match: 0x011AD220
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Trigger_Data::SetTriggerType(Asura_Dynamic_Music_TriggerTypes eNewType)
{
    switch (m_eType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        delete TriggerData.m_pxLayerTransition;
        TriggerData.m_pxLayerTransition = NULL;
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        delete TriggerData.m_pxPlay;
        TriggerData.m_pxPlay = NULL;
        break;
    case DYNAMIC_MUSIC_TRIGGER_STOP:
        delete TriggerData.m_pxStop;
        TriggerData.m_pxStop = NULL;
        break;
    case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
        delete TriggerData.m_pxJoinRelease;
        TriggerData.m_pxJoinRelease = NULL;
        break;
    default:
        ASURA_ASSERT(false, "Unrecognised trigger type");
        break;
    }

    switch (eNewType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        TriggerData.m_pxLayerTransition = new Asura_Dynamic_Music_Layer_Transition_Trigger_Data;
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        TriggerData.m_pxPlay = new Asura_Dynamic_Music_Play_Trigger_Data;
        break;
    case DYNAMIC_MUSIC_TRIGGER_STOP:
        TriggerData.m_pxStop = new Asura_Dynamic_Music_Stop_Trigger_Data;
        break;
    case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
        TriggerData.m_pxJoinRelease = new Asura_Dynamic_Music_JoinRelease_Trigger_Data;
        break;
    default:
        ASURA_ASSERT(false, "Unrecognised trigger type");
        break;
    }

    m_eType = eNewType;
}

// match: 0x011AD6F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Trigger_Data::ReplaceTrackReferences(const unsigned int uOldHash, const unsigned int uNewHash)
{
    switch (m_eType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        if (TriggerData.m_pxLayerTransition->m_uTrack == uOldHash) {
            TriggerData.m_pxLayerTransition->m_uTrack = uNewHash;
        }
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        if (TriggerData.m_pxPlay->m_uTrack == uOldHash) {
            TriggerData.m_pxPlay->m_uTrack = uNewHash;
        }
        break;
    }
}

// match: 0x011AD790
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Trigger_Data::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    ASURA_ASSERT(iVersion <= CURRENT_DATA_VERSION, "Unknown dynamic music layer transition trigger chunk version, get new code");

    if (iVersion == 1) {
        Asura_String xIgnore;
        xStream >> xIgnore;
    }

    int iType = 0;
    xStream >> iType;
    xStream >> m_uHash;

    if (iVersion >= 4) {
        if (iVersion < 8) {
            bool bJunk;
            xStream >> bJunk;
        }
        xStream >> m_xTriggerName;
    }
    if (iVersion >= 5 && iVersion < 9) {
        bool bGlobal;
        xStream >> bGlobal;
    }
    if (iVersion >= 6) {
        xStream >> m_bQueue;
    }
    if (iVersion >= 7) {
        xStream >> m_uMixerPresetToQueue;
        xStream >> m_fMixerQueueTime;
    }
    if (iVersion >= 9) {
        xStream >> m_uMixerPresetToUnqueue;
    }

    SetTriggerType(static_cast<Asura_Dynamic_Music_TriggerTypes>(iType));

    switch (m_eType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        TriggerData.m_pxLayerTransition->ReadFromChunkStream(xStream);
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        TriggerData.m_pxPlay->ReadFromChunkStream(xStream);
        break;
    case DYNAMIC_MUSIC_TRIGGER_STOP:
        TriggerData.m_pxStop->ReadFromChunkStream(xStream);
        break;
    case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
        TriggerData.m_pxJoinRelease->ReadFromChunkStream(xStream);
        break;
    default:
        ASURA_ASSERT(false, "Unrecognised trigger type");
        break;
    }
}

// match: 0x011ADAF0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_Dynamic_Music_Trigger_Data::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int iVersion = CURRENT_DATA_VERSION;
    xStream << iVersion;
    xStream << static_cast<int>(m_eType);
    xStream << m_uHash;
    xStream << m_xTriggerName;
    xStream << m_bQueue;
    xStream << m_uMixerPresetToQueue;
    xStream << m_fMixerQueueTime;
    xStream << m_uMixerPresetToUnqueue;

    switch (m_eType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        TriggerData.m_pxLayerTransition->WriteToChunkStream(xStream);
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        TriggerData.m_pxPlay->WriteToChunkStream(xStream);
        break;
    case DYNAMIC_MUSIC_TRIGGER_STOP:
        TriggerData.m_pxStop->WriteToChunkStream(xStream);
        break;
    case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
        TriggerData.m_pxJoinRelease->WriteToChunkStream(xStream);
        break;
    default:
        ASURA_ASSERT(false, "Unrecognised trigger type");
        break;
    }
}

// match: 0x011ADCD0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Dynamic_Music_Trigger_Data &Asura_Dynamic_Music_Trigger_Data::operator=(const Asura_Dynamic_Music_Trigger_Data &xRhs)
{
    if (&xRhs == this) {
        return *this;
    }

    m_bQueue = xRhs.m_bQueue;
    m_uMixerPresetToQueue = xRhs.m_uMixerPresetToQueue;
    m_fMixerQueueTime = xRhs.m_fMixerQueueTime;
    m_uMixerPresetToUnqueue = xRhs.m_uMixerPresetToUnqueue;

    SetTriggerType(xRhs.m_eType);

    switch (m_eType) {
    case DYNAMIC_MUSIC_TRIGGER_TRANSITION:
        *TriggerData.m_pxLayerTransition = *xRhs.TriggerData.m_pxLayerTransition;
        break;
    case DYNAMIC_MUSIC_TRIGGER_PLAY:
        *TriggerData.m_pxPlay = *xRhs.TriggerData.m_pxPlay;
        break;
    case DYNAMIC_MUSIC_TRIGGER_STOP:
        *TriggerData.m_pxStop = *xRhs.TriggerData.m_pxStop;
        break;
    case DYNAMIC_MUSIC_TRIGGER_JOINRELEASE:
        *TriggerData.m_pxJoinRelease = *xRhs.TriggerData.m_pxJoinRelease;
        break;
    default:
        ASURA_ASSERT(false, "Unrecognised trigger type");
        break;
    }

    return *this;
}

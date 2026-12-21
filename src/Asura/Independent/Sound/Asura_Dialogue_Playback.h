#pragma once

class Asura_Chunk_Stream;
class Asura_Cutscene_Actor;
class Asura_Dialogue_ActiveLine;
class Asura_Dialogue_CharacterMappingList;
class Asura_Dialogue_Line;
class Asura_Entity_Client;
class Asura_Entity_Player;
class Asura_Vector_3;

// guess: ASURA_DIALOGUE_COMPLETION_REASON: read by 23 modules; narrowest common header (23 readers)
// pdbx: 0x89F7, 4 bytes
enum ASURA_DIALOGUE_COMPLETION_REASON {
    ASURA_DIALOGUE_COMPLETION_FINISHED = 0,
    ASURA_DIALOGUE_COMPLETION_INTERRUPTED = 1,
    ASURA_DIALOGUE_COMPLETION_CANNOT_START = 2,
    ASURA_DIALOGUE_COMPLETION_ERROR = 3,
};

// guess: Asura_Dialogue_ActiveEvent: out-of-line functions in Asura_Dialogue_Playback.cpp (22)
// pdbx: 0x8966, 52 bytes
class Asura_Dialogue_ActiveEvent {
public:
    enum STATE {
        STATE_PLAYLINE = 0,
        STATE_DELAYED = 1,
        STATE_COMPLETED = 2,
    };
    Asura_Dialogue_ActiveEvent(int iHandle);
    ~Asura_Dialogue_ActiveEvent();
    bool Play(const unsigned int uEventHash, const Asura_Dialogue_CharacterMappingList *pxCharacterMap, const unsigned int *puSpeakerGuid, const Asura_Vector_3 *pxPositionOverride);
    void Pause();
    void Unpause();
    void Update();
    void Release();
    bool IsReleased() const;
    bool IsCompleted() const;
    bool IsGuidSpeaking(unsigned int uGuid) const;
    unsigned int GetSpeaker() const;
    const Asura_Dialogue_CharacterMappingList *GetCharacterMappings() const;
    unsigned int GetEventHash() const;
    void SetPosition(const Asura_Vector_3 &xPosition);
    int GetHandle() const;
    const Asura_Dialogue_ActiveLine *GetActiveLine() const;
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    static const unsigned int uIN_GAME_CHUNK_VERSION = 0;
public:
private:
    void PlayNextLine();
    bool IsSequentialPlayback() const;
    unsigned int GetSpeakerForLine(unsigned int uLineHash);
    bool IsVoiceOver() const;
    /* 0x0000 */ unsigned int m_uEventHash;
    /* 0x0004 */ int m_iLastLinePlayed;
    /* 0x0008 */ Asura_Dialogue_ActiveLine *m_pxActiveLine;
    /* 0x000C */ float m_fDelayCounter;
    /* 0x0010 */ unsigned int m_uSpeakerGuid;
    /* 0x0014 */ Asura_Dialogue_CharacterMappingList *m_pxCharacterMap;
    /* 0x0018 */ Asura_Vector_3 m_xPositionOverride;
    /* 0x0024 */ bool m_bUsePositionOverride;
    /* 0x0025 */ bool m_bIsReleased;
    /* 0x0028 */ Asura_Dialogue_ActiveEvent::STATE m_eState;
    /* 0x002C */ int m_iHandle;
    /* 0x0030 */ bool m_bPaused;
};

// guess: Asura_Dialogue_ActiveLine: out-of-line functions in Asura_Dialogue_Playback.cpp (32)
// pdbx: 0x8946, 68 bytes
class Asura_Dialogue_ActiveLine {
public:
    enum STATE {
        STATE_IDLE = 0,
        STATE_INTRO = 1,
        STATE_PLAY_LINE = 2,
        STATE_OUTRO = 3,
        STATE_RESTORING = 4,
    };
    Asura_Dialogue_ActiveLine(int iHandle);
    ~Asura_Dialogue_ActiveLine();
    void Play(const unsigned int uLineHash, const unsigned int uSpeaker, const unsigned int uEventTemplate);
    void Update();
    void Pause();
    void Unpause();
    void SetPosition(const Asura_Vector_3 &xPosition);
    void Release();
    bool IsReleased() const;
    bool IsPlaying() const;
    bool IsGuidSpeaking(unsigned int uGuid) const;
    void SetGuidForNotifiction(unsigned int uGuid, int iData);
    bool GetGuidForNotification(unsigned int &uGuid, int &iData) const;
    unsigned int GetSpeaker() const;
    unsigned int GetLineHash() const;
    void SetPriority(unsigned char ucPriority);
    unsigned char GetPriority() const;
    int GetHandle() const;
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    static const unsigned int uIN_GAME_CHUNK_VERSION = 0;
    bool GetSoundPosition(Asura_Vector_3 &xPos) const;
    bool IsVoiceOver() const;
    void PerformPostPlayActions();
    float CalculateSubtitleDuration(const wchar_t *wszText);
    const Asura_Entity_Client *FindEntity() const;
    const Asura_Cutscene_Actor *FindActor() const;
    const Asura_Entity_Player *FindPlayer() const;
    void ChangeState(Asura_Dialogue_ActiveLine::STATE eNewState);
    bool PlayLine();
    void PlaySoundEvent(unsigned int uEvent);
    bool StartVoice(const Asura_Dialogue_Line &xLine);
    void StopPlayback();
    /* 0x0000 */ unsigned int m_uLineHash;
    /* 0x0004 */ unsigned int m_uSpeaker;
    /* 0x0008 */ unsigned int m_uEventTemplate;
    /* 0x000C */ int m_iDialogueVoice;
    /* 0x0010 */ int m_iSoundEventHandle;
    /* 0x0014 */ bool m_bNeedToPerformPostPlayActions;
    /* 0x0018 */ Asura_Vector_3 m_xPosition;
    /* 0x0024 */ bool m_bUsePositionOverride;
    /* 0x0025 */ bool m_bHasAppliedMixerPreset;
    /* 0x0026 */ bool m_bIsReleased;
    /* 0x0028 */ unsigned int m_uGuidForNotification;
    /* 0x002C */ int m_iNotificationData;
    /* 0x0030 */ unsigned char m_ucPriority;
    /* 0x0034 */ float m_fSubtitleTimer;
    /* 0x0038 */ int m_iHandle;
    /* 0x003C */ Asura_Dialogue_ActiveLine::STATE m_eState;
    /* 0x0040 */ bool m_bPaused;
};

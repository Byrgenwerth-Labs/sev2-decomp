#pragma once
#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Sound/Asura_Dialogue_Playback.h"
class Asura_Chunk_Stream;
class Asura_Dialogue_CharacterMapping;
class Asura_Dialogue_EventLine;
class Asura_Dialogue_Text;
class Asura_PrimeSearch;
template <typename T1, typename T2, int N1> class Asura_ResourceSet;
class Asura_Sound_Mixer_Channel;
// guess: ASURA_DIALOGUE_PLAYBACK_TYPE: read by 21 modules; narrowest common header (21 readers)
// pdbx: 0x8875, 4 bytes
enum ASURA_DIALOGUE_PLAYBACK_TYPE {
    ASURA_DPT_ALLSEQUENTIAL = 0,
    ASURA_DPT_ONEBYONE = 1,
    ASURA_DPT_RANDOM = 2,
    ASURA_DPT_CDPLAYERRANDOM = 3,
};
// pdbx: 0x24702, 76 bytes
class Asura_Dialogue_Event {
    friend class Asura_Dialogue_Storage;
    friend class Asura_Chunk_Dialogue_Event;
    Asura_Dialogue_Event(const char *szName);
public:
    ~Asura_Dialogue_Event();
    unsigned int GetNumberOfReferencedLines() const;
    int UpdateNextLineIndexToPlay() const;
    unsigned int GetNumEventLines() const;
    void ResetInGameState();
    bool CheckPlayProbability() const;
    // match: 0x00E61870
    ASURA_DIALOGUE_PLAYBACK_TYPE GetPlaybackType() const { return m_ePlaybackType; }
    // match: 0x00E61C70
    float GetReplayDelayTime() const { return m_fReplayDelayTime; }
    // match: 0x00E61CB0
    unsigned char GetPlayProbability() const { return m_ucPlayProbability; }
    // match: 0x00E62A60
    unsigned char GetPriority() const { return m_ucPriority; }
    bool GetIsGlobal() const;
    // match: 0x0119A7C0
    unsigned int GetHashID() const { return m_uHashID; }
    // match: 0x00E62AA0
    unsigned int GetEventTemplateHash() const { return m_uEventTemplate; }
    unsigned int GetLastPlayedItemIndex() const;
    // match: 0x01197DA0
    float GetPlaybackDelayMin() const { return m_fPlaybackDelayMin; }
    // match: 0x01197DE0
    float GetPlaybackDelayMax() const { return m_fPlaybackDelayMax; }
    void UpdateLastPlayedTime() const;
    bool CheckReplayDelayTime() const;
    const char *GetFilename() const;
    const char *GetName() const;
    const Asura_Dialogue_EventLine &GetEventLineByIndex(unsigned int uIndex) const;
    const Asura_Dialogue_EventLine *GetEventLinePointerByIndex(unsigned int uIndex) const;
    void IncrementBufferReferenceCount(int iEventLine) const;
    void DecrementBufferReferenceCount(int iEventLine) const;
private:
    int GetNextLineIndexToPlay_Internal() const;
    bool IsLineLoadedOrStreamed(int iEventLine) const;
    bool IsLineFlaggedForDynamicLoad(int) const;
    int GetFirstTimeLine() const;
    /* 0x0000 */ Asura_String m_xFilename;
    /* 0x000C */ Asura_String m_xName;
    /* 0x0018 */ Asura_HeapArray<Asura_Dialogue_EventLine> m_xLines;
    /* 0x0020 */ unsigned int m_uHashID;
    /* 0x0024 */ unsigned int m_uEventTemplate;
    /* 0x0028 */ ASURA_DIALOGUE_PLAYBACK_TYPE m_ePlaybackType;
    /* 0x002C */ float m_fReplayDelayTime;
    /* 0x0030 */ float m_fPlaybackDelayMin;
    /* 0x0034 */ float m_fPlaybackDelayMax;
    /* 0x0038 */ mutable float m_fLastPlayTime;
    /* 0x003C */ mutable int m_iPreviousItem;
    /* 0x0040 */ mutable int m_iNextItem;
    /* 0x0044 */ Asura_PrimeSearch *m_pxPrimeSearch;
    /* 0x0048 */ unsigned char m_ucPlayProbability;
    /* 0x0049 */ unsigned char m_ucPriority;
    /* 0x004A */ bool m_bGlobalEvent;
};
class Asura_Dialogue_Line {
    friend class Asura_Dialogue_Storage;
    friend class Asura_Chunk_Dialogue_Event;
    friend class Asura_Chunk_Dialogue_Line;
    Asura_Dialogue_Line(const char *szName);
public:
    ~Asura_Dialogue_Line();
    // match: 0x00E62AE0
    unsigned int GetCharacter() const { return m_xCharacterID; }
    // match: 0x011969C0
    bool GetAlwaysShowSubtitle() const { return m_bAlwaysShowSubtitle; }
    // match: 0x01196A00
    const wchar_t *GetText() const { return m_wszText; }
    // match: 0x0118C830
    unsigned int GetSoundHash() const { return m_uSoundHash; }
    // match: 0x00E635F0
    unsigned int GetHashID() const { return m_uHashID; }
    // match: 0x01196A40
    unsigned int GetAnimation() const { return m_uAnimation; }
    // match: 0x01196A80
    float GetSoundLength() const { return m_fSoundLength; }
    // match: 0x0118C870
    unsigned int GetLineTemplateHash() const { return m_uLineTemplate; }
    // match: 0x0119E2E0
    const char *GetCharacterName() const { return m_xCharacterName.GetString(); }
    // match: 0x0119E340
    const char *GetTemplateName() const { return m_xTemplateName.GetString(); }
    // match: 0x0119DE30
    const char *GetName() const { return m_xName.GetString(); }
    bool HasFaceType() const;
    const char *GetFaceTypeName() const;
    bool HasBaseFacePose() const;
    const char *GetBaseFacePoseName() const;
    // match: 0x013D6590
    unsigned int GetFaceAnimationHash() const { return m_uFaceAnimationHash; }
private:
    /* 0x0000 */ unsigned int m_xCharacterID;
    /* 0x0004 */ const wchar_t *m_wszText;
    /* 0x0008 */ unsigned int m_uSoundHash;
    /* 0x000C */ unsigned int m_uFaceAnimationHash;
    /* 0x0010 */ unsigned int m_uAnimation;
    /* 0x0014 */ float m_fSoundLength;
    /* 0x0018 */ bool m_bAlwaysShowSubtitle;
    /* 0x001C */ Asura_String m_xCharacterName;
    /* 0x0028 */ Asura_String m_xFaceTypeName;
    /* 0x0034 */ Asura_String m_xBaseFacePoseName;
    /* 0x0040 */ const wchar_t *m_wszLipSyncText;
    /* 0x0044 */ Asura_String m_xTemplateName;
    /* 0x0050 */ Asura_HeapArray<Asura_Dialogue_Text> m_xLocalisedText;
    /* 0x0058 */ Asura_String m_xName;
    /* 0x0064 */ unsigned int m_uLineTemplate;
    /* 0x0068 */ unsigned int m_uHashID;
};
// pdbx: 0x88FD, 8 bytes
class Asura_Dialogue_CharacterMappingList {
public:
    static const unsigned int uCHUNK_VERSION;
    // match: 0x01194240
    Asura_Dialogue_CharacterMappingList() {}
    Asura_Dialogue_CharacterMappingList(const Asura_Dialogue_CharacterMappingList *pxCopy);
    Asura_Dialogue_CharacterMappingList &operator=(const Asura_Dialogue_CharacterMappingList &xRHS);
    bool SharesGUID(const Asura_Dialogue_CharacterMappingList *pxOtherMapping) const;
    bool UsesGUID(const unsigned int xGUID) const;
    unsigned int GetGuidForCharacter(unsigned int uCharacter) const;
    bool MappingExists(unsigned int uCharacter) const;
    /* 0x0000 */ Asura_HeapArray<Asura_Dialogue_CharacterMapping> m_xMappings;
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
};

// guess: Asura_Dialogue_CharacterMapping: read by 21 modules; narrowest common header (21 readers)
// pdbx: 0x8918, 8 bytes
class Asura_Dialogue_CharacterMapping {
public:
    /* 0x0000 */ unsigned int m_uCharacterHashID;
    /* 0x0004 */ unsigned int m_uCharacterGuid;
};

// guess: Asura_Dialogue_EventLine: out-of-line functions in Asura_Dialogue.cpp (14)
// pdbx: 0x889E, 24 bytes
class Asura_Dialogue_EventLine {
    friend class Asura_Chunk_Dialogue_Event;
public:
    Asura_Dialogue_EventLine();
    ~Asura_Dialogue_EventLine();
    void operator=(const Asura_Dialogue_EventLine &xRhs);
    bool operator==(const Asura_Dialogue_EventLine &xRhs) const;
    bool operator!=(const Asura_Dialogue_EventLine &xRhs) const;
    unsigned int GetLineHash() const;
    void SetLineHash(unsigned int uHash);
    float GetDelay() const;
    void SetDelay(float fDelay);
    unsigned char GetWeight() const;
    void SetWeight(unsigned char ucWeight);
    const char *GetName() const;
    bool HasName() const;
    void SetName(const char *szName);
private:
    /* 0x0000 */ unsigned int m_uLineHash;
    /* 0x0004 */ float m_fDelay;
    /* 0x0008 */ unsigned char m_ucWeight;
    /* 0x000C */ Asura_String m_xName;
};

// guess: Asura_Dialogue_Event_Template: out-of-line functions in Asura_Dialogue.cpp (3)
// pdbx: 0x8AA2, 76 bytes
class Asura_Dialogue_Event_Template {
    friend class Asura_Dialogue_Storage;
    friend class Asura_Chunk_Dialogue_Event_Template;
    friend class Asura_Chunk_Dialogue_Line_Template;
    Asura_Dialogue_Event_Template(const char *szName);
public:
    ~Asura_Dialogue_Event_Template();
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ float m_fGain;
    /* 0x0008 */ float m_fInnerRange;
    /* 0x000C */ float m_fOuterRange;
    /* 0x0010 */ float m_fMinGain;
    union {
        /* 0x0014 */ unsigned int m_uFlags;
        struct {
            /* 0x0014:0 */ unsigned int m_bVoiceover : 1;
            /* 0x0014:1 */ unsigned int m_bIgnoreThisFlag : 1;
            /* 0x0014:2 */ unsigned int m_bNoSubtitle : 1;
            /* 0x0014:3 */ unsigned int m_bUseOcclusion : 1;
            /* 0x0014:4 */ unsigned int m_bUseDistanceFilter : 1;
            /* 0x0014:5 */ unsigned int m_bUseEnvironmentalReverb : 1;
            /* 0x0014:6 */ unsigned int m_bBaseSubtitleDurationOnText : 1;
            /* 0x0014:7 */ unsigned int m_bSidechainSource : 1;
        };
    };
    /* 0x0018 */ unsigned int m_uMixerPreset;
    /* 0x001C */ unsigned int m_uDSPChain;
    /* 0x0020 */ unsigned int m_uIntroSoundEvent;
    /* 0x0024 */ unsigned int m_uDuringSoundEvent;
    /* 0x0028 */ unsigned int m_uOutroSoundEvent;
    const Asura_Sound_Mixer_Channel *GetMixerChannel() const;
    /* 0x002C */ Asura_String m_xName;
    /* 0x0038 */ Asura_String m_xMixingChannelName;
private:
    /* 0x0044 */ mutable const Asura_Sound_Mixer_Channel *m_pxMixingChannel;
    /* 0x0048 */ mutable unsigned int m_uMixerHash;
};

// guess: Asura_Dialogue_Line_Template: out-of-line functions in Asura_Dialogue.cpp (2)
// pdbx: 0x8AE0, 28 bytes
class Asura_Dialogue_Line_Template {
    friend class Asura_Dialogue_Storage;
    Asura_Dialogue_Line_Template(const char *szName);
public:
    ~Asura_Dialogue_Line_Template();
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ bool m_bStreamed;
    /* 0x0005 */ bool m_bDynamicLoad;
    /* 0x0008 */ Asura_String m_xName;
    /* 0x0014 */ unsigned short m_usCompressionQualityPS3;
    /* 0x0016 */ unsigned short m_usCompressionQuality360;
    /* 0x0018 */ unsigned short m_usCompressionQualityPC;
};

// guess: Asura_Dialogue_Storage: out-of-line functions in Asura_Dialogue.cpp (12)
// pdbx: 0x1CA35, 1 bytes
class Asura_Dialogue_Storage {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void ResetInGameState();
    static const Asura_Dialogue_Event *FindEvent(unsigned int uHashID);
    static const Asura_Dialogue_Line *FindLine(unsigned int uHashID);
    static const Asura_Dialogue_Event_Template *FindEventTemplate(unsigned int uHashID);
    static const Asura_Dialogue_Line_Template *FindLineTemplate(unsigned int uHashID);
    static Asura_Dialogue_Event *CreateEventA(const char *szName, bool &bAlreadyExists);
    static Asura_Dialogue_Line *CreateLine(const char *szName, bool &bAlreadyExists);
    static Asura_Dialogue_Event_Template *CreateEventTemplate(const char *szName, bool &bAlreadyExists);
    static Asura_Dialogue_Line_Template *CreateLineTemplate(const char *szName, bool &bAlreadyExists);
private:
    static void ResetInGameStateCallback(unsigned int uHash, Asura_Dialogue_Event *pxEvent);
    static Asura_ResourceSet<Asura_Dialogue_Event,unsigned int,10> s_xEventContainer;
    static Asura_ResourceSet<Asura_Dialogue_Line,unsigned int,10> s_xLineContainer;
    static Asura_ResourceSet<Asura_Dialogue_Event_Template,unsigned int,4> s_xEventTemplateContainer;
    static Asura_ResourceSet<Asura_Dialogue_Line_Template,unsigned int,4> s_xLineTemplateContainer;
};

// guess: Asura_Dialogue_Text: read by 21 modules; narrowest common header (21 readers)
// pdbx: 0x88CB, 8 bytes
class Asura_Dialogue_Text {
public:
    /* 0x0000 */ int m_iLanguage;
    /* 0x0004 */ wchar_t *m_wszText;
};

// guess: Asura_Message_Dialogue_NotifyFinished: read by 3 modules; narrowest common header (21 readers)
// pdbx: 0x1CA3F, 8 bytes
class Asura_Message_Dialogue_NotifyFinished {
public:
    /* 0x0000 */ int m_iMessageData;
    /* 0x0004 */ ASURA_DIALOGUE_COMPLETION_REASON m_eReason;
};

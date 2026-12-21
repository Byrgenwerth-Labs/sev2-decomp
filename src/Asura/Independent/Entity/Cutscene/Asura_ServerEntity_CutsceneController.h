#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_String;




















// pdbx: 0x1065C, 64 bytes, vtable 0x0194A310
class Asura_ServerEntity_CutsceneController : public Asura_Entity_Server {
public:
    Asura_ServerEntity_CutsceneController(unsigned short usClassification, const Asura_String &cutsceneName, unsigned int guid);
    Asura_ServerEntity_CutsceneController(unsigned short usClassification, unsigned int guid);
    virtual ~Asura_ServerEntity_CutsceneController();
    static Asura_Entity *Create(unsigned int uGuid);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00D45460
    const Asura_String *GetCutsceneName() const { return &CutsceneName; }


    // match: 0x00DAE1E0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    float GetTimer() const;
    unsigned int GetEnabledEvents() const;
    bool GetDisabled() const;
    bool GetPlaying() const;
    bool GetCheckStartActiveFlag() const;
    void SetDisabled(bool bDisable);
    void ReInitialise(float fTimer, unsigned int uEnabledEvents, bool bPlaying, bool bDisabled, bool bCheckStartActiveFlag);
    void UpdatePlayingFlag();
    static const Asura_Hashed_List<Asura_ServerEntity_CutsceneController> *GetList();
    static Asura_ServerEntity_CutsceneController *FindEntity(unsigned int);
    typedef Asura_Entity_Server PARENT;
private:
    void Activate(bool bCutsceneStartsActive, float fTimer);
    /* 0x0028 */ Asura_String CutsceneName;
    union {
        /* 0x0034 */ unsigned int m_uStateFlags;
        struct {
            /* 0x0034:0 */ unsigned int m_uCheckStartActiveFlag : 1;
            /* 0x0034:1 */ unsigned int m_uDisabled : 1;
            /* 0x0034:2 */ unsigned int m_uManuallyDisabled : 1;
            /* 0x0034:3 */ unsigned int m_uPlaying : 1;
            /* 0x0034:4 */ unsigned int m_uCheckForCutsceneRestartAfterLoad : 1;
            /* 0x0034:5 */ unsigned int m_uTriggerMessagesOnly : 1;
            /* 0x0034:6 */ unsigned int m_uSkipMessagesAfterLoad : 1;
            /* 0x0034:7 */ unsigned int m_uUnusedStateFlags : 25;
        };
    };
    /* 0x0038 */ unsigned int m_uEnabledEvents;
    /* 0x003C */ float m_fTimer;
    static Asura_Hashed_List<Asura_ServerEntity_CutsceneController> s_xList;
};






// match: 0x016573F0
inline const Asura_Hashed_List<Asura_ServerEntity_CutsceneController> *Asura_ServerEntity_CutsceneController::GetList() { return &s_xList; }

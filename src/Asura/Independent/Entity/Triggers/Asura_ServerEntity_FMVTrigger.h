#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

class Asura_Chunk_Stream;
class Asura_Entity;

// guess: Asura_ServerEntity_FMVTrigger: out-of-line functions in Asura_ServerEntity_FMVTrigger.cpp (9)
// pdbx: 0x1F54E, 60 bytes, vtable 0x019581C0
class Asura_ServerEntity_FMVTrigger : public Asura_ServerEntity_Trigger {
public:
    Asura_ServerEntity_FMVTrigger(unsigned short usClassification);
    Asura_ServerEntity_FMVTrigger(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);
protected:
    static const int iCHUNK_VERSION;
    virtual void OnTrigger();
    virtual bool ShouldTrigger();
    virtual bool IsTriggered() const;
    virtual void Update();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void PlatformProject_PlayFMV() const;
    /* 0x0028 */ Asura_String m_xFMVName;
    /* 0x0034 */ int m_iRenderStyle;
    /* 0x0038 */ unsigned char m_ucSecondsBeforeSkipAllowed;
    /* 0x0039 */ bool m_bPlayAtStart;
    /* 0x003A */ bool m_bHasBeenTriggered;
    /* 0x003B */ bool m_bLoop;
};

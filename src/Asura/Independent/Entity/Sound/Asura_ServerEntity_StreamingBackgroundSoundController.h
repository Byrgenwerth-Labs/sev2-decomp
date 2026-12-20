#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;

// vtable: 0x01955B18
// pdbx: 0x1C61E, 44 bytes, vtable 0x01955B18
class Asura_ServerEntity_StreamingBackgroundSoundController : public Asura_Entity_Server {
public:
    enum {
        CHUNK_VERSION = 0,
    };
    typedef Asura_Entity_Server PARENT;
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    Asura_ServerEntity_StreamingBackgroundSoundController(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_StreamingBackgroundSoundController();
    // match: 0x00E66AA0
    virtual bool HasClientEntities() const { return false; }
    void SetSoundID(unsigned int);
    unsigned int GetSoundID() const;
    // match: 0x00E66AE0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    void SendFlagMessage(unsigned int uFlagsToSet, unsigned int uFlags);
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
private:
    /* 0x0028 */ unsigned int m_uSoundID;
};

// guess: Asura_Message_StreamingBackgroundSoundFlags: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x1C644, 12 bytes
class Asura_Message_StreamingBackgroundSoundFlags {
public:
    /* 0x0000 */ unsigned int m_uFlagsToSet;
    /* 0x0004 */ unsigned int m_uFlags;
    /* 0x0008 */ unsigned int m_uSoundID;
};

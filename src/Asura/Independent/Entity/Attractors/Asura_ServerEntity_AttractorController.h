#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;

// vtable: 0x01949F20
class Asura_ServerEntity_AttractorController : public Asura_Entity_Server {
public:
    enum {
        CHUNK_VERSION = 0,
    };
    typedef Asura_Entity_Server PARENT;
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    Asura_ServerEntity_AttractorController(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_AttractorController();









    // match: 0x00DAC970
    virtual bool HasClientEntities() const { return false; }
    void SetToolsAttractorID(unsigned int);
    unsigned int GetToolsAttractorID() const;



    // match: 0x00DAC9B0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
    void SendAttractorFlagMessage(unsigned int uFlagsToSet, unsigned int uFlags);
    /* 0x0028 */ unsigned int m_uNumCompiledAttractorIDs;
    /* 0x002C */ unsigned int *m_puCompiledAttractorIDs;
private:
    /* 0x0030 */ unsigned int m_uToolsAttractorID;
public:
};

// guess: Asura_Message_AttractorFlags: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x18F5A, 12 bytes
class Asura_Message_AttractorFlags {
public:
    /* 0x0000 */ unsigned int m_uFlagsToSet;
    /* 0x0004 */ unsigned int m_uFlags;
    /* 0x0008 */ unsigned int m_uNumAttractorIDs;
};

// guess: Asura_Message_AttractorSetLinks: read by 1 modules; narrowest common header (4 readers)
// pdbx: 0x18F5C, 8 bytes
class Asura_Message_AttractorSetLinks {
public:
    /* 0x0000 */ unsigned int m_uAttractorID;
    /* 0x0004 */ unsigned int m_uNumAttractorLinkIDs;
};

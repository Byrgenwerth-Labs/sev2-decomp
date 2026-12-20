#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
class Asura_Message;

// vtable: 0x01958CC8
// pdbx: 0x1E08C, 60 bytes, vtable 0x01958CC8
class Asura_ServerEntity_ProxyTrigger : public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
    virtual ~Asura_ServerEntity_ProxyTrigger();
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(unsigned int uGuid);
    // match: 0x00E86010
    virtual bool HasClientEntities() const { return false; }
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    int GetTargetClass() const;
protected:
    // match: 0x00E86050
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_ServerEntity_ProxyTrigger(unsigned short usClassification, unsigned int uGuid);
    void Initialise();
    virtual void PostLoadInitialise();
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
    void ForwardMessage(const Asura_Message *pxMessage, unsigned int uToGuid);
    /* 0x0028 */ int m_iTargetClass;
    /* 0x002C */ Asura_LinkList<unsigned int> m_xTargetList;
    union {
        /* 0x0038 */ unsigned int m_uProxyFlags;
        /* 0x0038:0 */ unsigned int m_bUseTargetEvents : 1;
    };
};

#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
class Asura_Message;

// vtable: 0x01949C90
class Asura_ServerEntity_EnvTextureAnimControl : public Asura_Entity_Server {
public:
    Asura_ServerEntity_EnvTextureAnimControl(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);






















    // match: 0x00DABFD0
    virtual bool HasClientEntities() const { return false; }
    virtual bool HandleMessage(const Asura_Message *pxMessage);



    // match: 0x00DAC010
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();
    unsigned int GetAnimHash() const;
protected:
    virtual void MakeClientUpdateMessage();
    /* 0x0028 */ unsigned int m_uAnimHash;
    /* 0x002C */ unsigned int m_uSequence;
    /* 0x0030 */ float m_fSpeed;
};

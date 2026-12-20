#pragma once

#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_MessageHash.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23EFE, 8 bytes
class Asura_Message_CountedTrigger_SetTriggerCount : public Asura_Message_CountedTrigger_MessageHash {
public:
    typedef Asura_Message_CountedTrigger_MessageHash PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTriggerCount(int);
    // match: 0x00E7BD70
    int GetTriggerCount() const { return m_iTriggerCount; }
protected:
    static void EditMessageBlockHash(Asura_StaticMessage *);
private:
    /* 0x0004 */ int m_iTriggerCount;
};

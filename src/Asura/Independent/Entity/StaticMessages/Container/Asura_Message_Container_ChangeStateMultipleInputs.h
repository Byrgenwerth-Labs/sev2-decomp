#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F50, 32 bytes
class Asura_Message_Container_ChangeStateMultipleInputs : public Asura_StaticMessage_Base {
public:
    enum {
        ASURA_MESSAGE_CONTAINER_MULTIPLE_INPUTS_SIZE = 8,
    };
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);












































    // match: 0x00F24CD0
    const unsigned int *GetStateHashes() const { return m_auStateHash; }
    unsigned int GetStateHash(unsigned int) const;
    unsigned int *GetStateHash(unsigned int);
    void SetStateHash(unsigned int, unsigned int);
private:
    /* 0x0000 */ unsigned int m_auStateHash[8];
public:
};

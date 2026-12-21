#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;
// RULE-EXCEPTION: R1, PDB defines distinct class Asura_Message_CutsceneEventID (0x23F47) here separate from CutsceneController struct (0x1FCD7)
// guess: Asura_Message_CutsceneEventID: out-of-line functions in Asura_Message_CutsceneEventID.cpp (2)
// pdbx: 0x23F47, 4 bytes
class Asura_Message_CutsceneEventID : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetEventID(int);
    int GetEventID() const;
private:
    /* 0x0000 */ int m_iEventID;
public:
};

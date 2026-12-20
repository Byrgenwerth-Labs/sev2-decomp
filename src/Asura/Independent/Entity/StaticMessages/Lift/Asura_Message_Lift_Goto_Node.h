#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F3D, 8 bytes
class Asura_Message_Lift_Goto_Node : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetTeleportToNode(bool);
    bool GetTeleportToNode() const;
    void SetNodeGuid(unsigned int);
    unsigned int GetNodeGuid() const;
private:
    union {
        /* 0x0000 */ unsigned int m_uFlags;
        struct {
            /* 0x0000:0 */ unsigned int m_bTeleportToNode : 1;
            /* 0x0000:1 */ unsigned int m_uSpareFlags : 31;
        };
    };
    /* 0x0004 */ unsigned int m_uNodeGuid;
    static Asura_Message_Lift_Goto_Node *s_pxLiftGotoNodeMessage;
public:
};

































// match: 0x00E2C230
inline bool Asura_Message_Lift_Goto_Node::GetTeleportToNode() const { return m_uFlags & 1; }
// match: 0x00E2C270
inline unsigned int Asura_Message_Lift_Goto_Node::GetNodeGuid() const { return m_uNodeGuid; }

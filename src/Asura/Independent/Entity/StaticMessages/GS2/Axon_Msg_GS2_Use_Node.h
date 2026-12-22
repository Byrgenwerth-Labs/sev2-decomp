#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234AA, 8 bytes
class Axon_Msg_GS2_Use_Node : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 3,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
































    // match: 0x017FC880
    void SetNodeGuid(unsigned int uGuid) { m_uNodeGuid = uGuid; }
    // match: 0x017FBBE0
    unsigned int GetNodeGuid() const { return m_uNodeGuid; }
    // match: 0x017FC8D0
    void SetTeleportToNode(bool bVal) { m_bTeleportToNode = bVal; }
    // match: 0x017FBC20
    bool GetTeleportToNode() const { return m_bTeleportToNode; }
    // match: 0x01812690
    void SetMustCreateNewGS2Behaviour(bool bVal) { m_bMustCreateNewGS2Behaviour = bVal; }
    bool GetMustCreateNewGS2Behaviour() const { return m_bMustCreateNewGS2Behaviour; } // match: 0x0187E1F0
    static unsigned int GetCurrentVersion();
protected:
    static void SetGS2UseNodeGuid(unsigned int);
    static void SelectGS2UseNodeGuid();
private:
    /* 0x0000 */ unsigned int m_uNodeGuid;
    /* 0x0004 */ bool m_bTeleportToNode;
    /* 0x0005 */ bool m_bMustCreateNewGS2Behaviour;
    static Axon_Msg_GS2_Use_Node *s_pxGS2UseNodeMessage;
};

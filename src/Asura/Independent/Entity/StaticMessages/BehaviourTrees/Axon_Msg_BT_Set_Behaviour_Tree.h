#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234A8, 8 bytes
class Axon_Msg_BT_Set_Behaviour_Tree : public Asura_StaticMessage_Base {
public:
    enum Axon_BT_Action {
        ACTION_ADD = 0,
        ACTION_REPLACE = 1,
    };
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetAction(int);
    int GetAction() const;
    bool IsActionAdd() const;
    bool IsActionReplace() const;
    void SetBTHashID(unsigned int);
    unsigned int GetBTHashID() const;
private:
    /* 0x0000 */ int m_iAction;
    /* 0x0004 */ unsigned int m_uBTHashID;
public:
};

























// match: 0x0187E150
inline bool Axon_Msg_BT_Set_Behaviour_Tree::IsActionAdd() const { return m_iAction == ACTION_ADD; }
inline bool Axon_Msg_BT_Set_Behaviour_Tree::IsActionReplace() const { return m_iAction == ACTION_REPLACE; }

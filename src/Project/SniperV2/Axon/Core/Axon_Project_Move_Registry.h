#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Axon_System.h"

class Asura_Chunk_Stream;
class Asura_Msg_Move;
class Axon_Behaviour;

// pdbx: 0x166BE, 4 bytes, vtable 0x019C682C
class Sniper2_MoveMsgRuntimeData {
public:
    Sniper2_MoveMsgRuntimeData();
    virtual ~Sniper2_MoveMsgRuntimeData(); // vtable +0x00
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x04
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x08
    virtual bool UpdateMessageData(Axon_Behaviour &xOwnerBehaviour, Asura_Msg_Move *pxMessageData); // vtable +0x0C
};

// pdbx: 0x166D9, 8 bytes, vtable 0x019C69F4
class Sniper2_Move_DescNode : public Axon_Move_DescNode {
public:
    typedef Axon_Move_DescNode PARENT;
    Sniper2_Move_DescNode(const char *szName);
    virtual ~Sniper2_Move_DescNode();
    virtual Asura_Msg_Move *CreateMoveMessage() const = 0;
    virtual unsigned int GetSizeOfMoveMessage() const = 0;
    virtual void WriteToChunkStream(Asura_Msg_Move *, Asura_Chunk_Stream &) const = 0;
    virtual void ReadFromChunkStream(Asura_Msg_Move *, Asura_Chunk_Stream &) const = 0;
    virtual unsigned int GetSizeOfChunkData(Asura_Msg_Move *) const = 0;
    virtual void ClearFlags(Asura_Msg_Move *) = 0;
    virtual Sniper2_MoveMsgRuntimeData *CreateRuntimeData() const = 0; // vtable +0x20
    virtual void WriteRuntimeDataToChunkStream(Sniper2_MoveMsgRuntimeData *, Asura_Chunk_Stream &) const = 0; // vtable +0x24
    virtual void ReadRuntimeDataFromChunkStream(Sniper2_MoveMsgRuntimeData *, Asura_Chunk_Stream &) const = 0; // vtable +0x28
    virtual bool UpdateMessageData(Axon_Behaviour &, Asura_Msg_Move *, Sniper2_MoveMsgRuntimeData *) = 0; // vtable +0x2C
    virtual bool HasRuntimeData() const = 0; // vtable +0x30
};

// pdbx: 0x166E7, 36 bytes, vtable 0x019C6854
class Axon_Project_Move_Registry : public Axon_Move_Registry {
public:
    typedef Axon_Move_Registry PARENT;
    Axon_Project_Move_Registry();
    virtual ~Axon_Project_Move_Registry();
protected:
    virtual void AddMoves();
};

// guess: Sniper2_AIMoveWithPosAndOriMsgRuntimeData: out-of-line functions in Axon_Project_Move_Registry.cpp (5)
// pdbx: 0x17787, 484 bytes, vtable 0x019C6840
class Sniper2_AIMoveWithPosAndOriMsgRuntimeData : public Sniper2_MoveMsgRuntimeData {
public:
    typedef Sniper2_MoveMsgRuntimeData PARENT;
    Sniper2_AIMoveWithPosAndOriMsgRuntimeData();
    virtual ~Sniper2_AIMoveWithPosAndOriMsgRuntimeData();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool UpdateMessageData(Axon_Behaviour &xOwnerBehaviour, Asura_Msg_Move *pxMessageData);
protected:
    /* 0x0004 */ Axon_MetaValue m_xDestinationPosition;
    /* 0x0024 */ Axon_MetaValue m_xDestinationOrientation;
    /* 0x0044 */ Axon_MetaValue m_xLeaveAnimAtEnd;
    /* 0x0064 */ Axon_MetaValue m_xPosMovementMode;
    /* 0x0084 */ Axon_MetaValue m_xOriMovementMode;
    /* 0x00A4 */ Axon_MetaValue m_xTweenInTime;
    /* 0x00C4 */ Axon_MetaValue m_xTweenOutTime;
    /* 0x00E4 */ Axon_MetaValue m_xIsAnimatedTween;
    /* 0x0104 */ Axon_MetaValue m_xAnimationHashID;
    /* 0x0124 */ Axon_MetaValue m_xIsLooped;
    /* 0x0144 */ Axon_MetaValue m_xMovementState;
    /* 0x0164 */ Axon_MetaValue m_xPlayInMoveGroup;
    /* 0x0184 */ Axon_MetaValue m_xMovementSpeed;
    /* 0x01A4 */ Axon_MetaValue m_xUseAnimDuration;
    /* 0x01C4 */ Axon_MetaValue m_xInterpolationDuration;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
};

// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Sniper2_Move_Desc : public Sniper2_Move_DescNode {
public:
    typedef Sniper2_Move_DescNode PARENT;
    Sniper2_Move_Desc(const char *);
    virtual ~Sniper2_Move_Desc();
    virtual Asura_Msg_Move *CreateMoveMessage() const;
    virtual unsigned int GetSizeOfMoveMessage() const;
    virtual void WriteToChunkStream(Asura_Msg_Move *, Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Msg_Move *, Asura_Chunk_Stream &) const;
    virtual void ClearFlags(Asura_Msg_Move *);
    virtual unsigned int GetSizeOfChunkData(Asura_Msg_Move *) const;
    virtual Sniper2_MoveMsgRuntimeData *CreateRuntimeData() const;
    virtual void WriteRuntimeDataToChunkStream(Sniper2_MoveMsgRuntimeData *, Asura_Chunk_Stream &) const;
    virtual void ReadRuntimeDataFromChunkStream(Sniper2_MoveMsgRuntimeData *, Asura_Chunk_Stream &) const;
    virtual bool UpdateMessageData(Axon_Behaviour &, Asura_Msg_Move *, Sniper2_MoveMsgRuntimeData *);
    virtual bool HasRuntimeData() const;
};

// guess: Sniper2_PlayerMoveMsgRuntimeData: out-of-line functions in Axon_Project_Move_Registry.cpp (5)
// pdbx: 0x17775, 36 bytes, vtable 0x019C6818
class Sniper2_PlayerMoveMsgRuntimeData : public Sniper2_MoveMsgRuntimeData {
public:
    typedef Sniper2_MoveMsgRuntimeData PARENT;
    Sniper2_PlayerMoveMsgRuntimeData();
    virtual ~Sniper2_PlayerMoveMsgRuntimeData();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool UpdateMessageData(Axon_Behaviour &xOwnerBehaviour, Asura_Msg_Move *pxMessageData);
protected:
    /* 0x0004 */ Axon_MetaValue m_xDestinationPosition;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
};

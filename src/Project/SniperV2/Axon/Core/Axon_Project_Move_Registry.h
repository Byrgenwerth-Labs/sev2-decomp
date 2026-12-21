#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Axon_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"

class Asura_Chunk_Stream;
class Axon_Behaviour;

// vtable: 0x019C682C
// pdbx: 0x166BE, 4 bytes, vtable 0x019C682C
class Sniper2_MoveMsgRuntimeData {
public:
    // match: 0x01435710
    Sniper2_MoveMsgRuntimeData() {}
    // match: 0x01435890
    virtual ~Sniper2_MoveMsgRuntimeData() {} // vtable +0x00
    // match: 0x01435760
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const {} // vtable +0x04
    // match: 0x014357A0
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &) {} // vtable +0x08
    // match: 0x014357E0
    virtual bool UpdateMessageData(Axon_Behaviour &, Asura_Msg_Move *) { return true; } // vtable +0x0C
};

// guess: Sniper2_PlayerMoveMsgRuntimeData: out-of-line functions in Axon_Project_Move_Registry.cpp (5)
// vtable: 0x019C6818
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
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
};

// guess: Sniper2_AIMoveWithPosAndOriMsgRuntimeData: out-of-line functions in Axon_Project_Move_Registry.cpp (5)
// vtable: 0x019C6840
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
    static const unsigned int uCURRENT_CHUNK_VERSION = 4;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
};

// vtable: 0x019C69F4
// pdbx: 0x166D9, 8 bytes, vtable 0x019C69F4
class Sniper2_Move_DescNode : public Axon_Move_DescNode {
public:
    typedef Axon_Move_DescNode PARENT;
    // match: 0x01438470
    Sniper2_Move_DescNode(const char *szName) : Axon_Move_DescNode(szName) {}
    // match: 0x01438660
    virtual ~Sniper2_Move_DescNode() {}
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

// vtable: 0x019C6854
// pdbx: 0x166E7, 36 bytes, vtable 0x019C6854
class Axon_Project_Move_Registry : public Axon_Move_Registry {
public:
    typedef Axon_Move_Registry PARENT;
    Axon_Project_Move_Registry();
    virtual ~Axon_Project_Move_Registry();
protected:
    virtual void AddMoves();
};






































































// vtable: 0x019C69B4
// vtable: 0x019C6AC4
// pdbx: class template (2 instances in PDB)
template <typename T1, typename T2>
class Sniper2_Move_Desc : public Sniper2_Move_DescNode {
public:
    typedef Sniper2_Move_DescNode PARENT;
    // match: 0x014383C0
    Sniper2_Move_Desc(const char *szName) : Sniper2_Move_DescNode(szName) {}
    // match: 0x01439230
    virtual ~Sniper2_Move_Desc() {}

    // match: 0x014386C0
    virtual Asura_Msg_Move *CreateMoveMessage() const { return new T1; }
    // match: 0x01438760
    virtual unsigned int GetSizeOfMoveMessage() const { return sizeof(T1); }
    // match: 0x014387A0
    virtual void WriteToChunkStream(Asura_Msg_Move *pxMoveMsg, Asura_Chunk_Stream &xStream) const {
        if (pxMoveMsg == NULL) {
            return;
        }
        pxMoveMsg->WriteToChunkStream(xStream);
    }
    // match: 0x01438800
    virtual void ReadFromChunkStream(Asura_Msg_Move *pxMoveMsg, Asura_Chunk_Stream &xStream) const {
        if (pxMoveMsg == NULL) {
            return;
        }
        pxMoveMsg->ReadFromChunkStream(xStream);
    }
    // match: 0x01438860
    virtual void ClearFlags(Asura_Msg_Move *pxMoveMsg) {
        if (pxMoveMsg == NULL) {
            return;
        }
        pxMoveMsg->ClearFlags();
    }
    // match: 0x014388C0
    virtual unsigned int GetSizeOfChunkData(Asura_Msg_Move *pxMoveMsg) const {
        if (pxMoveMsg == NULL) {
            return 0u;
        }
        return pxMoveMsg->GetSizeOfChunkData();
    }






    // match: 0x01438920
    virtual Sniper2_MoveMsgRuntimeData *CreateRuntimeData() const
    {
        if (HasRuntimeData()) {
            return new T2;
        }
        return NULL;
    }
    // match: 0x014389F0
    virtual void WriteRuntimeDataToChunkStream(Sniper2_MoveMsgRuntimeData *pxRuntimeData, Asura_Chunk_Stream &xStream) const
    {
        if (!HasRuntimeData()) {
            return;
        }
        if (pxRuntimeData == NULL) {
            return;
        }
        pxRuntimeData->WriteToChunkStream(xStream);
    }
    // match: 0x01438A90
    virtual void ReadRuntimeDataFromChunkStream(Sniper2_MoveMsgRuntimeData *pxRuntimeData, Asura_Chunk_Stream &xStream) const
    {
        if (!HasRuntimeData()) {
            return;
        }
        if (pxRuntimeData == NULL) {
            return;
        }
        pxRuntimeData->ReadFromChunkStream(xStream);
    }
    // match: 0x01438B30
    virtual bool UpdateMessageData(Axon_Behaviour &xOwnerBehaviour, Asura_Msg_Move *pxMessageData, Sniper2_MoveMsgRuntimeData *pxRuntimeData)
    {
        if (!HasRuntimeData()) {
            return true;
        }
        if (pxRuntimeData == NULL) {
            return false;
        }
        return pxRuntimeData->UpdateMessageData(xOwnerBehaviour, pxMessageData);
    }
    // match: 0x01438BE0
    virtual bool HasRuntimeData() const { return sizeof(T2) > sizeof(Sniper2_MoveMsgRuntimeData); }
};





// match: 0x0143B8B0
inline Axon_Project_Move_Registry::Axon_Project_Move_Registry() { }

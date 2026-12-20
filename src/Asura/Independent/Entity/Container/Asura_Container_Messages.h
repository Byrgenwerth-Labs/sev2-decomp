#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"

class Asura_ClientEntity_Container;
class Asura_Container_InputState;
class Asura_Message_Container_OverrideState;
class Asura_NetMsg;
class Asura_Physics_Object;
class Asura_ServerEntity_Container;

// pdbx: 0xE080, 28 bytes
class Asura_Container_PosOrient {
public:
    Asura_Container_PosOrient();
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrient;
};

// pdbx: 0xE08D, 52 bytes
class Asura_Container_PosOrientVel : public Asura_Container_PosOrient {
public:
    Asura_Container_PosOrientVel();
    void SetDataFromPhysics(const Asura_Physics_Object *pxPhysics);
    /* 0x001C */ Asura_Vector_3 m_xLinVelocity;
    /* 0x0028 */ Asura_Vector_3 m_xAngVelocity;
};

// pdbx: 0xE099, 24 bytes
class Asura_Container_Velocity {
public:
    Asura_Container_Velocity();
    /* 0x0000 */ Asura_Vector_3 m_xLinVelocity;
    /* 0x000C */ Asura_Vector_3 m_xAngVelocity;
};

// pdbx: 0xE0A6, 32 bytes
class Asura_Container_PhysicsParam : public Asura_Container_PosOrient {
public:
    Asura_Container_PhysicsParam();
    void Reset();
    /* 0x001C */ unsigned int m_uUniqueID;
};

// pdbx: 0xE0AD, 8 bytes
class Asura_Container_FloatParam {
public:
    Asura_Container_FloatParam();
    Asura_Container_FloatParam(unsigned int uUniqueID, float fFloatValue);
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ float m_fFloatValue;
};

// pdbx: 0xE0B2, 4 bytes
class Asura_Container_ForcedOffInstanceParam {
public:
    Asura_Container_ForcedOffInstanceParam();
    /* 0x0000 */ unsigned int m_uUniqueID;
};

// pdbx: 0xE0BF, 44 bytes
class Asura_Container_SharedMeshCachedData {
public:
    Asura_Container_SharedMeshCachedData();
    void Reset();
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ Asura_Quat m_xSharedOrientQuat;
    /* 0x0014 */ Asura_Vector_3 m_xSharedPosition_Centre;
    /* 0x0020 */ Asura_Vector_3 m_xSharedPosition_Pivot;
};

// pdbx: 0xE0F0, 56 bytes, vtable 0x0195D424
class Asura_Container_Create_Stream : public Asura_Chunk_Memory_Stream {
public:
    Asura_Container_Create_Stream();
    Asura_Container_Create_Stream(const unsigned int uSizeOfBlock, const void *pStartOfBlock);
    unsigned int GetNumWritten() const;
    void IncrementNumWritten();
    void ResetNumWritten();
    Asura_Container_Create_Stream &operator<<(const Asura_Container_SharedMeshCachedData &xParam);
    Asura_Container_Create_Stream &operator<<(const Asura_Container_FloatParam &xParam);
    Asura_Container_Create_Stream &operator<<(const Asura_Container_PhysicsParam &xParam);
    Asura_Container_Create_Stream &operator<<(const Asura_Message_Container_OverrideState &xParam);
    Asura_Container_Create_Stream &operator<<(const Asura_Container_ForcedOffInstanceParam &xParam);
    Asura_Container_Create_Stream &operator<<(const unsigned int &uParam);
    Asura_Container_Create_Stream &operator>>(Asura_Container_SharedMeshCachedData &xParam);
    Asura_Container_Create_Stream &operator>>(Asura_Container_FloatParam &xParam);
    Asura_Container_Create_Stream &operator>>(Asura_Container_PhysicsParam &xParam);
    Asura_Container_Create_Stream &operator>>(Asura_Message_Container_OverrideState &xParam);
    Asura_Container_Create_Stream &operator>>(Asura_Container_ForcedOffInstanceParam &xParam);
    Asura_Container_Create_Stream &operator>>(unsigned int &uParam);
private:
    /* 0x0034 */ unsigned int m_uNumWritten;
};

// pdbx: 0xE108, 8 bytes
class Asura_Message_Container_ClientUpdate {
public:
    void FillIn(const Asura_ServerEntity_Container *pxServer);
    void FillOut(Asura_ClientEntity_Container *pxClient, float fServerTime) const;
    static void RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
protected:
    void FillOutInputState(const Asura_ClientEntity_Container *pxClient, Asura_Container_InputState &xInputState) const;
    void FillInInputState(const Asura_ServerEntity_Container *pxServer);
    /* 0x0000 */ unsigned char m_aucStateIndex[8];
};

// pdbx: 0xE11B, 40 bytes
class Asura_Message_Container_ClientUpdate_Extended1 : public Asura_Message_Container_ClientUpdate {
public:
    void FillIn(const Asura_ServerEntity_Container *pxServer);
    void FillOut(Asura_ClientEntity_Container *pxClient, float fServerTime) const;
    static void RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
protected:
    /* 0x0008 */ Asura_Container_PhysicsParam m_xPhysicsParam;
};

// pdbx: 0xE12F, 172 bytes
class Asura_Message_Container_ClientUpdate_Extended : public Asura_Message_Container_ClientUpdate {
public:
    void FillIn(const Asura_ServerEntity_Container *pxServer);
    void FillOut(Asura_ClientEntity_Container *pxClient, float fServerTime) const;
    static void RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
protected:
    /* 0x0008 */ unsigned int m_uNumPhysicsParam;
    /* 0x000C */ Asura_Container_PhysicsParam m_axPhysicsParam[5];
};

// guess: Asura_Message_Container_Create: out-of-line functions in Asura_Container_Messages.cpp (2)
// pdbx: 0x1E897, 52 bytes
class Asura_Message_Container_Create {
public:
    void FillIn(Asura_Container_Create_Stream &xStream, const Asura_ServerEntity_Container *pxServer);
    void FillOut(Asura_Container_Create_Stream &xStream, Asura_ClientEntity_Container *pxClient, float fServerTime) const;
protected:
    /* 0x0000 */ unsigned int m_uContainerHash;
    /* 0x0004 */ unsigned char m_ucNumInputStates;
    /* 0x0005 */ unsigned char m_ucNumPhysicsParam;
    /* 0x0006 */ unsigned char m_ucNumFloatParam;
    /* 0x0007 */ unsigned char m_ucMaxNumFloatParam;
    /* 0x0008 */ unsigned char m_ucNumForcedOffInstances;
    /* 0x0009 */ unsigned char m_ucNumOverrideStates;
    /* 0x000A */ unsigned char m_ucNumSharedMeshCachedData;
    /* 0x000B */ unsigned char m_ucNumProjectBytes;
    /* 0x000C */ Asura_Container_PosOrient m_xOriginPosOri;
    /* 0x0028 */ char m_acPFXCollisionData[4];
    /* 0x002C */ float m_fPFXCollisionOffset;
    /* 0x0030:0 */ unsigned char m_bExternallyControlled : 1;
    /* 0x0030:1 */ unsigned char m_bDisableShadows : 1;
    /* 0x0030:2 */ unsigned char m_bDisableCSMShadows : 1;
};

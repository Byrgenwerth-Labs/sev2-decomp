#pragma once
#include "ChunkSystem/Asura_Chunk_Stream.h"
class Asura_ClientEntity_Container;
class Asura_Container_InputState;
class Asura_Message_Container_OverrideState;
class Asura_NetMsg;
class Asura_Physics_Object;
class Asura_ServerEntity_Container;























































// 0xE080: 28 bytes, unique name VAsura_Container_PosOrient@@, property 0x0A26
class Asura_Container_PosOrient {
public:
    // match: 0x00E1F9D0
    // Asura_Container_PosOrient::Asura_Container_PosOrient
    Asura_Container_PosOrient() : m_xPosition(Asura_Maths::ZeroVector3), m_xOrient(Asura_Maths::IdentityQuat) { }
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrient;
};





// 0xE08D: 52 bytes, unique name VAsura_Container_PosOrientVel@@, property 0x0A26
class Asura_Container_PosOrientVel : public Asura_Container_PosOrient {
    // base Asura_Container_PosOrient at 0
public:


    // match: 0x00E1F950
    // Asura_Container_PosOrientVel::Asura_Container_PosOrientVel
    Asura_Container_PosOrientVel() : m_xLinVelocity(Asura_Maths::ZeroVector3), m_xAngVelocity(Asura_Maths::ZeroVector3) { }
    void SetDataFromPhysics(const Asura_Physics_Object *);
    /* 0x001C */ Asura_Vector_3 m_xLinVelocity;
    /* 0x0028 */ Asura_Vector_3 m_xAngVelocity;
};







// 0xE099: 24 bytes, unique name VAsura_Container_Velocity@@, property 0x0A26
class Asura_Container_Velocity {
public:

    // match: 0x00F239D0
    // Asura_Container_Velocity::Asura_Container_Velocity
    Asura_Container_Velocity() : m_xLinVelocity(Asura_Maths::ZeroVector3), m_xAngVelocity(Asura_Maths::ZeroVector3) { }
    /* 0x0000 */ Asura_Vector_3 m_xLinVelocity;
    /* 0x000C */ Asura_Vector_3 m_xAngVelocity;
};





// 0xE0A6: 32 bytes, unique name VAsura_Container_PhysicsParam@@, property 0x0226
class Asura_Container_PhysicsParam : public Asura_Container_PosOrient {
    // base Asura_Container_PosOrient at 0
public:
    // match: 0x00ECC820
    // Asura_Container_PhysicsParam::Asura_Container_PhysicsParam
    Asura_Container_PhysicsParam() : m_uUniqueID(0xFFFFFFFF) { }
    // match: 0x00EEADB0
    // Asura_Container_PhysicsParam::Reset
    void Reset() {  // pdbx: line 122
        m_xPosition.Zero();
        m_xOrient.Identity();
        m_uUniqueID = 0xFFFFFFFF;
    } // pdbx: the closing brace's line entry is line 126
    /* 0x001C */ unsigned int m_uUniqueID;
};






// 0xE0AD: 8 bytes, unique name VAsura_Container_FloatParam@@, property 0x0202
class Asura_Container_FloatParam {
public:

    // match: 0x00ECCE90
    // Asura_Container_FloatParam::Asura_Container_FloatParam
    Asura_Container_FloatParam() : m_uUniqueID(0xFFFFFFFF) { m_fFloatValue = 0.0f; }


    // match: 0x00F1B6E0
    // Asura_Container_FloatParam::Asura_Container_FloatParam
    Asura_Container_FloatParam(unsigned int uUniqueID, float fFloatValue) : m_uUniqueID(uUniqueID) { m_fFloatValue = fFloatValue; }
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ float m_fFloatValue;
};




// 0xE0B2: 4 bytes, unique name VAsura_Container_ForcedOffInstanceParam@@, property 0x0202
class Asura_Container_ForcedOffInstanceParam {
public:
    // match: 0x00ECD060
    // Asura_Container_ForcedOffInstanceParam::Asura_Container_ForcedOffInstanceParam
    Asura_Container_ForcedOffInstanceParam() : m_uUniqueID(0xFFFFFFFF) { }
    /* 0x0000 */ unsigned int m_uUniqueID;
};
















// 0xE0BF: 44 bytes, unique name VAsura_Container_SharedMeshCachedData@@, property 0x0226
class Asura_Container_SharedMeshCachedData {
public:
    // match: 0x00ECD1C0
    // Asura_Container_SharedMeshCachedData::Asura_Container_SharedMeshCachedData
    Asura_Container_SharedMeshCachedData() { Reset(); }
    // match: 0x00ECD240
    // Asura_Container_SharedMeshCachedData::Reset
    void Reset() {  // pdbx: line 186
        m_uUniqueID = 0xFFFFFFFF;
        m_xSharedOrientQuat.Identity();
        m_xSharedPosition_Centre.Zero();
        m_xSharedPosition_Pivot.Zero();
    } // pdbx: the closing brace's line entry is line 191
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ Asura_Quat m_xSharedOrientQuat;
    /* 0x0014 */ Asura_Vector_3 m_xSharedPosition_Centre;
    /* 0x0020 */ Asura_Vector_3 m_xSharedPosition_Pivot;
};






// vtable: 0x0195D424
// 0xE0F0: 56 bytes, unique name VAsura_Container_Create_Stream@@, property 0x0226
class Asura_Container_Create_Stream : public Asura_Chunk_Memory_Stream {
    // base Asura_Chunk_Memory_Stream at 0
public:

    // match: 0x00F29D60
    // Asura_Container_Create_Stream::Asura_Container_Create_Stream
    Asura_Container_Create_Stream() : Asura_Chunk_Memory_Stream(16384u, true), m_uNumWritten(0u) { }



    // match: 0x00ECB840
    // Asura_Container_Create_Stream::Asura_Container_Create_Stream
    Asura_Container_Create_Stream(const unsigned int uSizeOfBlock, const void *pStartOfBlock) : Asura_Chunk_Memory_Stream(uSizeOfBlock, pStartOfBlock), m_uNumWritten(0u) { }
    // match: 0x00F29900
    // Asura_Container_Create_Stream::GetNumWritten
    unsigned int GetNumWritten() const { return m_uNumWritten; }  // pdbx: line 219
    // match: 0x00EE8E90
    // Asura_Container_Create_Stream::IncrementNumWritten
    void IncrementNumWritten() { m_uNumWritten = m_uNumWritten + 1; }  // pdbx: line 220
    // match: 0x00F29940
    // Asura_Container_Create_Stream::ResetNumWritten
    void ResetNumWritten() { m_uNumWritten = 0u; }  // pdbx: line 221
    Asura_Container_Create_Stream &operator<<(const Asura_Container_SharedMeshCachedData &);
    Asura_Container_Create_Stream &operator<<(const Asura_Container_FloatParam &);
    Asura_Container_Create_Stream &operator<<(const Asura_Container_PhysicsParam &);
    Asura_Container_Create_Stream &operator<<(const Asura_Message_Container_OverrideState &);
    Asura_Container_Create_Stream &operator<<(const Asura_Container_ForcedOffInstanceParam &);






    // match: 0x00EE9A20
    // Asura_Container_Create_Stream::operator<<
    Asura_Container_Create_Stream &operator<<(const unsigned int &uParam)
    {
        Asura_Chunk_Memory_Stream &xStream = *this;
        xStream << uParam;
        return *this;
    }
    Asura_Container_Create_Stream &operator>>(Asura_Container_SharedMeshCachedData &);
    Asura_Container_Create_Stream &operator>>(Asura_Container_FloatParam &);
    Asura_Container_Create_Stream &operator>>(Asura_Container_PhysicsParam &);
    Asura_Container_Create_Stream &operator>>(Asura_Message_Container_OverrideState &);
    Asura_Container_Create_Stream &operator>>(Asura_Container_ForcedOffInstanceParam &);
    // match: 0x00EEA190
    // Asura_Container_Create_Stream::operator>>
    Asura_Container_Create_Stream &operator>>(unsigned int &uParam)  // pdbx: line 248
    {
        Asura_Chunk_Memory_Stream &xStream = *this;
        xStream >> uParam;
        return *this;
    } // pdbx: the closing brace's line entry is line 252
private:
    /* 0x0034 */ unsigned int m_uNumWritten;
};












































// 0xE108: 8 bytes, unique name VAsura_Message_Container_ClientUpdate@@, property 0x0200
class Asura_Message_Container_ClientUpdate {
public:
    void FillIn(const Asura_ServerEntity_Container *);
    void FillOut(Asura_ClientEntity_Container *, float) const;
    static void RegisterFields(unsigned short, unsigned short);
    static void RegisterFields(Asura_NetMsg *);


    // match: 0x00EEAB00
    // Asura_Message_Container_ClientUpdate::GetNumFields
    static unsigned char GetNumFields() { return 8; }
protected:
    void FillOutInputState(const Asura_ClientEntity_Container *, Asura_Container_InputState &) const;
    void FillInInputState(const Asura_ServerEntity_Container *);
    /* 0x0000 */ unsigned char m_aucStateIndex[8];
};















// 0xE11B: 40 bytes, unique name VAsura_Message_Container_ClientUpdate_Extended1@@, property 0x0226
class Asura_Message_Container_ClientUpdate_Extended1 : public Asura_Message_Container_ClientUpdate {
    // base Asura_Message_Container_ClientUpdate at 0
public:
    void FillIn(const Asura_ServerEntity_Container *);
    void FillOut(Asura_ClientEntity_Container *, float) const;
    static void RegisterFields(unsigned short, unsigned short);
    static void RegisterFields(Asura_NetMsg *);
    // match: 0x00EEB140
    // Asura_Message_Container_ClientUpdate_Extended1::GetNumFields
    static unsigned char GetNumFields() { return Asura_Message_Container_ClientUpdate::GetNumFields() + 3; }
protected:
    /* 0x0008 */ Asura_Container_PhysicsParam m_xPhysicsParam;
};







// 0xE12F: 172 bytes, unique name VAsura_Message_Container_ClientUpdate_Extended@@, property 0x0226
class Asura_Message_Container_ClientUpdate_Extended : public Asura_Message_Container_ClientUpdate {
    // base Asura_Message_Container_ClientUpdate at 0
public:
    void FillIn(const Asura_ServerEntity_Container *);
    void FillOut(Asura_ClientEntity_Container *, float) const;
    static void RegisterFields(unsigned short, unsigned short);
    static void RegisterFields(Asura_NetMsg *);
    // match: 0x00EEB910
    // Asura_Message_Container_ClientUpdate_Extended::GetNumFields
    static unsigned char GetNumFields() { return Asura_Message_Container_ClientUpdate::GetNumFields() + 16; }
protected:
    /* 0x0008 */ unsigned int m_uNumPhysicsParam;
    /* 0x000C */ Asura_Container_PhysicsParam m_axPhysicsParam[5];
};

// guess: Asura_Message_Container_Create: its out-of-line functions are in asura_container_messages.cpp (2)
// 0x1E897: 52 bytes, unique name VAsura_Message_Container_Create@@, property 0x0226
class Asura_Message_Container_Create {
public:
    void FillIn(Asura_Container_Create_Stream &, const Asura_ServerEntity_Container *);
    void FillOut(Asura_Container_Create_Stream &, Asura_ClientEntity_Container *, float) const;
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

// pdbx: c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h
// pdbx: 20 inline functions in 20 definitions; modules that read it: 47
// pdbx: a class's inline functions are written in its body, in the order of its field list
// pdbx: (overloads in declaration order), each on its line where the lines before it allow, else with
// pdbx: its line in a comment; the PDB does not tell a body written in the class from an inline
// pdbx: definition after it. Member templates, free functions and the functions of classes without a
// pdbx: complete type are written at their lines, qualified. A template's definition is written as one
// pdbx: of its instances.

#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
class Asura_NetMsg;
struct Asura_StaticMessage;
class Sniper2_ServerEntity_PhysicalObject;

// pdbx: 0xD263, 60 bytes
class Sniper2_Message_PhysicalObject_ClientUpdate {
public:
    void FillPhysicalObject(const Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject);





























    // match: 0x0152FE30
    bool IsDestructible() const { return m_bIsDestructible; }
    static void RegisterFields(Asura_NetMsg *pxNetMsg);


    // match: 0x01594C40
    static unsigned char GetNumFields() { return 10; }
    union {
        struct {
            /* 0x0000:0 */ unsigned int m_bIsDestructible : 1;
            /* 0x0000:1 */ unsigned int m_bHasBrain : 1;
        };
        /* 0x0000 */ unsigned int m_uSniper2PhysicalObjectFlags;
    };
    /* 0x0004 */ Asura_Quat m_xOrientation;
    /* 0x0014 */ Asura_Vector_3 m_xPosition;
    /* 0x0020 */ float m_fHealth;
    /* 0x0024 */ unsigned int m_uShapeFileID;
    /* 0x0028 */ unsigned int m_uAnimID;
    /* 0x002C */ unsigned int m_uPhysicalObjectFlags;
    /* 0x0030 */ unsigned int m_uParentGuid;
    /* 0x0034 */ unsigned int m_uParentMarkerHashID;
    /* 0x0038 */ unsigned int m_uBlueprintHashID;
};

// pdbx: 0x23678, 52 bytes
class Sniper2_Message_ActorPhysicalObject_ClientUpdate {
public:
    void FillPhysicalObject(const Sniper2_ServerEntity_PhysicalObject *pxPhysicalObject);







    // match: 0x01530140
    bool IsDestructible() const { return m_bIsDestructible; }
    static void RegisterFields(Asura_NetMsg *pxNetMsg);


    // match: 0x01545C10
    static unsigned char GetNumFields() { return 8; }
    union {
        /* 0x0000:0 */ unsigned int m_bIsDestructible : 1;
        /* 0x0000 */ unsigned int m_uSniper2PhysicalObjectFlags;
    };
    /* 0x0004 */ Asura_Quat m_xOrientation;
    /* 0x0014 */ Asura_Vector_3 m_xPosition;
    /* 0x0020 */ float m_fHealth;
    /* 0x0024 */ unsigned int m_uPhysicalObjectFlags;
    /* 0x0028 */ unsigned int m_uParentGuid;
    /* 0x002C */ unsigned int m_uParentMarkerHashID;
    /* 0x0030 */ unsigned int m_uBlueprintHashID;
};

// pdbx: 0x2367F, 16 bytes
class Sniper2_Message_PhysicalObject_SetHealth : public Asura_StaticMessage_Base {
public:
    enum SET_HEALTH_METHOD {
        SET_HEALTH_DIRECTLY = 0,
        SET_HEALTH_PERCENTAGE = 1,
        SET_HEALTH_OFFSET = 2,
        NUM_SET_HEALTH_TYPES = 3,
    };
    enum {
        CURRENT_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x01519560
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }

    void ApplyToEntity(Sniper2_ServerEntity_PhysicalObject &xObject) const;
    float GetValue() const;
    unsigned int GetDamageSource() const;
    unsigned int GetDamageType() const;
    Sniper2_Message_PhysicalObject_SetHealth::SET_HEALTH_METHOD GetSetMethod() const;
private:
    float CalculateNewHealth(Sniper2_ServerEntity_PhysicalObject &xObject, float &fCurrentHealth) const;
    /* 0x0000 */ float m_fValue;
    /* 0x0004 */ Sniper2_Message_PhysicalObject_SetHealth::SET_HEALTH_METHOD m_eSetHealthMethod;
    /* 0x0008 */ unsigned int m_uDamageType;
    /* 0x000C */ unsigned int m_uDamageFromGuid;
    static const char *s_aszTypeNames[3]; static const char *s_aszTypeHelp[3];
public:
    typedef Asura_StaticMessage_Base PARENT;
};

// match: 0x0153C390
inline float Sniper2_Message_PhysicalObject_SetHealth::GetValue() const { return m_fValue; }
// match: 0x0153C120
inline unsigned int Sniper2_Message_PhysicalObject_SetHealth::GetDamageSource() const { return m_uDamageFromGuid; }
// match: 0x0153C160
inline unsigned int Sniper2_Message_PhysicalObject_SetHealth::GetDamageType() const { return m_uDamageType; }
// match: 0x0153C3D0
inline Sniper2_Message_PhysicalObject_SetHealth::SET_HEALTH_METHOD Sniper2_Message_PhysicalObject_SetHealth::GetSetMethod() const { return m_eSetHealthMethod; }

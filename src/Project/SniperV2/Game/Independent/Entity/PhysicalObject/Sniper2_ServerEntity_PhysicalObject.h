#pragma once
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Asura_Entity_Classification.h"
class ApplyForceMsg_ImpulseData;
class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Collision_Object;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Physics_Object;
class Asura_Quat;
class Asura_Vector_3;
class Sniper2_EntityDamage_ApplyToEntity;
class Sniper2_EntityDamage_RequestVictim;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
enum SNIPER2_HEALTH_ITEM_TYPE { // guess: this header: 107 modules record it; the narrowest header they all read (141 readers)
    SNIPER2_HEALTH_RESTORE = 0,
    SNIPER2_HEALTH_RESTORE_TIME_LIMITED = 1,
    NUM_HEALTH_TYPES = 2,
};
// vtable: 0x019DE718
// vtable: 0x019DE7B0
// vtable: 0x019DE848
class Sniper2_ServerEntity_PhysicalObject : virtual public Asura_ServerEntity_PhysicalObject {
public:
    // match: 0x0143D0A0
    static Sniper2_ServerEntity_PhysicalObject *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Sniper2_ServerEntity_PhysicalObject> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient); // vtable +0x00
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0x04
    virtual void Update();




    // match: 0x01542B70
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    void MakeCreateMessage();
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients);
    virtual void SetLinVelocity(const Asura_Vector_3 &xVelocity);
    virtual const Asura_Vector_3 &GetVelocity() const;
    virtual void SetPosition(const Asura_Vector_3 &xPosition);
    virtual const Asura_Vector_3 &GetPosition() const;



    // match: 0x0153C960
    virtual const Asura_Vector_3 &GetPreviousPosition() const { return m_xPreviousPosition; } // vtable +0x08
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation);
    virtual const Asura_Matrix_3x3 &GetOrientation() const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const;
    bool GetBoundingSphere(Asura_Vector_3 &xBSCentre, float &fBSRadius) const;
    bool GetObjectSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const;
    bool GetWorldSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const;
    const Asura_Vector_3 GetCentreOfMass() const;
    bool GetAABB(Asura_Bounding_Box &xAABB) const;
    void SetIgnoreForSurfaceReorientation(bool bIgnore);
    // match: 0x01440390
    Asura_Physics_Object *GetPhysicsObject() const { return m_pxDynamicObject; }
    // match: 0x01541F80
    bool IsIgnoredForSurfaceReorientation() const { return m_bIgnoreForSurfaceReorientation; }
    // match: 0x0158BDC0
    const Asura_Collision_Object *GetCollisionObject() const { return m_pxDynamicObject == NULL ? NULL : m_pxDynamicObject->GetCollisionObject(); }
    static bool CanUseForSurfaceReorientation(unsigned int uGuid);
    virtual void SendDamageMessageToClient(const Sniper2_EntityDamage_ApplyToEntity &xDamage); // vtable +0x0C

    // match: 0x015C4310
    bool HasPhysicsObject() const { return m_pxDynamicObject != NULL; }
    // match: 0x015C3C50
    void SetOwnerGuid(unsigned int uOwner) { m_uOwnerGuid = uOwner; }
    // match: 0x0143D100
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    // match: 0x0153C9A0
    virtual bool IsADeadBody() const { return false; } // vtable +0x10
    // match: 0x0153C9E0
    virtual bool ShouldTakeDamage(const Sniper2_EntityDamage_RequestVictim &xDamage) { return true; } // vtable +0x14
    // match: 0x0153CA20
    virtual void RegisterDamageAsKnowledge(unsigned int uSourceGuid, float fDamageAmount, unsigned int uDamageType) {} // vtable +0x18
    // match: 0x0153CA60
    virtual unsigned int GetSurfaceTypeHash() const { return m_uSurfaceTypeHash; } // vtable +0x1C
    // match: 0x0153CAA0
    virtual unsigned int GetCFXHash() const { return m_uCFXHash; } // vtable +0x20
    // match: 0x0153CAE0
    virtual void SetSurfaceTypeHash(const unsigned int uHash) { m_uSurfaceTypeHash = uHash; } // vtable +0x24
    // match: 0x0153CB30
    virtual void SetCFXHash(const unsigned int uHash) { m_uCFXHash = uHash; } // vtable +0x28
    // match: 0x015421B0
    void SetAllegianceBPHashID(const unsigned int uAllegianceBPHashID) { m_uAllegianceBPHashID = uAllegianceBPHashID; }
    // match: 0x0144AA60
    unsigned int GetAllegianceBPHashID() const { return m_uAllegianceBPHashID; }

    static Asura_Entity *Create(const unsigned int uGuid) { return new Sniper2_ServerEntity_PhysicalObject(AsuraEntityClass_PhysicalObject, uGuid); } // match: 0x0150EB60 // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    // match: 0x0153CB80
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return NULL; } // vtable +0x2C
    // match: 0x0153CBC0
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const { return NULL; } // vtable +0x30
    virtual void OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid);
    virtual bool GetExplosionHitPosition(Asura_Vector_3 &xLocation, float &fBSRadius) const; // vtable +0x34
    virtual void PostSpawnInitialise(const unsigned int uSpawnController, const unsigned int uSpawnPoint);











    // match: 0x0153CC00
    virtual bool IsPlayer() const { return false; } // vtable +0x38
    // match: 0x0153CC40
    virtual bool IsAIActor() const { return false; } // vtable +0x3C
    // match: 0x0153CC80
    virtual const Asura_Vector_3 &GetAimDirection() const { return Asura_Maths::ZeroVector3; } // vtable +0x40
    // match: 0x0153E1A0
    bool HasBeenTagged() const { return m_bIsTagged; }
    // match: 0x0153E1E0
    void SetIsTagged(bool bTagged) { m_bIsTagged = bTagged; }
    // match: 0x0153CCC0
    virtual bool IsHostileToPlayer(bool bCheckAlive) const { return false; } // vtable +0x44
    virtual void TeleportByStaticMessage(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation); // vtable +0x48
protected:
    Sniper2_ServerEntity_PhysicalObject(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_PhysicalObject();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void MakeDead();








    // match: 0x0153CD00
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage) {} // vtable +0x4C
    // match: 0x0153CD40
    virtual void BeforeDeath(unsigned int uAttackerID) {} // vtable +0x50
    virtual void OnOutOfWorld(); // vtable +0x54
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    void ScoreKill(const Sniper2_EntityDamage_RequestVictim &xDamage);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    /* 0x0008 */ Asura_Vector_3 m_xLinVelocity;
    /* 0x0014 */ Asura_Vector_3 m_xPreviousPosition;
    /* 0x0020 */ Asura_Vector_3 m_xPosition;
    /* 0x002C */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0050 */ unsigned int m_uOwnerGuid;
    /* 0x0054 */ unsigned int m_uCFXHash;
    /* 0x0058 */ unsigned int m_uSurfaceTypeHash;
    /* 0x005C */ unsigned int m_uAllegianceBPHashID;
    /* 0x0060 */ unsigned int m_uLastAttacker;
    /* 0x0064 */ unsigned int m_uBulletCamBlueprintOverride;
    /* 0x0068 */ bool m_bIsTagged;
public:
    typedef Asura_ServerEntity_PhysicalObject PARENT_ASURA;
private:
    union {
        /* 0x006C */ unsigned int m_uFlags;
        struct {
            /* 0x006C:0 */ unsigned int m_bResetNoCollFlagOnUnhide : 1;
            /* 0x006C:1 */ unsigned int m_bIgnoreForSurfaceReorientation : 1;
        };
    };
    /* 0x0070 */ float m_fDamageTime;
    /* 0x0074 */ float m_fDamageRate;
    /* 0x0078 */ unsigned int m_uTimedAttackerGuid;
    enum { CURRENT_CHUNK_VERSION = 8 };
    static Asura_Hashed_List<Sniper2_ServerEntity_PhysicalObject> s_xList;
};

// guess: placement: the PDB records no header; its constant order has this one next to uSNIPER2_MAX_DAMAGED_BODY_PARTS (Sniper2_Bullet_Camera.h)
const unsigned int uSNIPER2_DAMAGED_BODY_PART_CONTAINER_FIRST_ATTACHMENT_ID = 0xC01A3A6A;

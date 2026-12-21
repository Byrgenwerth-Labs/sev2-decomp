#pragma once

#include "Animation/Sniper2_Animation_ProjectData.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Classified_List.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Physics/Asura_Physics_Object.h"

class Asura_AVector3;
class Asura_Animation;
class Asura_Chunk_Memory_Stream;
template <typename T> class Asura_Classified_List;
template <typename T1, typename T2, typename T3> class Asura_ConstIterator_List;
template <typename T1, typename T2, typename T3> class Asura_Iterator_List;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Physics_Object;
class Asura_Vector_3;
class Axon_GS2_AnimSequenceData_Handler;
struct Sniper2_DetailedLOS_BoneSurfaceIntersection;
class Sniper2_DetailedLOS_Result;
class Sniper2_EntityDamage_ApplyDirectional;
class Sniper2_EntityDamage_ApplyExit_ToEntity;
class Sniper2_EntityDamage_ApplyToEntity;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
class Sniper2_Message_ActorPhysicalObject_ClientUpdate;
class Sniper2_Message_PhysicalObject_ClientUpdate;
class Sniper2_Vertebrate_AnimationHandler;

























































// pdbx: 2 complete definitions; of the class's 56 functions here and 94 in all, each declares:
//   0xD1E4  420 bytes  52 here, 74 in all
//   0x247E2  424 bytes  56 here, 92 in all  (written)
// pdbx: vtable for Asura_Entity_Client
// vtable: 0x019DDEF8
// pdbx: vtable for Asura_Entity
// vtable: 0x019DDFB0
// vtable: 0x019DE020
// 0x247E2: 424 bytes, unique name VSniper2_ClientEntity_PhysicalObject@@, property 0x0236
class Sniper2_ClientEntity_PhysicalObject : virtual public Asura_ClientEntity_PhysicalObject {
    // vbase Asura_ClientEntity_PhysicalObject at 4 (vbptr offset; virtual base index in vtoff)
    // ivbase Asura_Entity at 4 (vbptr offset; virtual base index in vtoff)
    /* 0x0000 */ // vfptr (<vtshape 44> *)
public:
    // match: 0x014D5B40
    // Sniper2_ClientEntity_PhysicalObject::FindEntity
    static Sniper2_ClientEntity_PhysicalObject *FindEntity(unsigned int uGUID, bool bIgnoreDestroyedEntities) { return Sniper2_ClientEntity_PhysicalObject::s_xList.FindObject(uGUID, bIgnoreDestroyedEntities); }
    // match: 0x01744970
    // Sniper2_ClientEntity_PhysicalObject::FindObject
    static Sniper2_ClientEntity_PhysicalObject *FindObject(unsigned int uGUID, bool bIgnoreDestroyedEntities) { return Sniper2_ClientEntity_PhysicalObject::s_xList.FindObject(uGUID, bIgnoreDestroyedEntities); }
    // match: 0x01742F70
    // Sniper2_ClientEntity_PhysicalObject::GetList
    static Asura_Classified_List<Sniper2_ClientEntity_PhysicalObject> *GetList() { return &Sniper2_ClientEntity_PhysicalObject::s_xList; }
    static void Create(const Asura_Message *);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &, float); // vtable +0x00
    virtual bool HandleMessage(const Asura_Message *);
    virtual void Update();
    virtual void Render();
    virtual bool LOSTest(const Asura_LOS_InputData *, Asura_LOS_OutputData *);
    bool DetailedLOSTest(const Asura_LOS_InputData *, Asura_LOS_OutputData *, const Asura_Vector_3);
    void SetLinVelocity(const Asura_Vector_3 &);
    // match: 0x0152E5E0
    // Sniper2_ClientEntity_PhysicalObject::GetPhysicsObjectHandle
    virtual int GetPhysicsObjectHandle() const { return m_pxDynamicObject ? m_pxDynamicObject->GetHandle() : -1; }  // vtable +0x04
    virtual void TeleportTo(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    virtual const Asura_Vector_3 &GetCurrentPosition() const;
    virtual const Asura_Matrix_3x3 &GetCurrentOrientation() const;
    virtual void GetCurrentVelocity(Asura_Vector_3 &) const;


    // match: 0x0152E660
    // Sniper2_ClientEntity_PhysicalObject::DoesntUpdateRemotePositionWhenDeadAndIsDead
    virtual bool DoesntUpdateRemotePositionWhenDeadAndIsDead() const { return false; }  // vtable +0x08
    // match: 0x0152E6A0
    // Sniper2_ClientEntity_PhysicalObject::IsLocalPlayer
    virtual bool IsLocalPlayer() const { return false; }  // vtable +0x0C
    void SetIgnoreForSurfaceReorientation(bool);
    // match: 0x01535FE0
    // Sniper2_ClientEntity_PhysicalObject::IsIgnoredForSurfaceReorientation
    bool IsIgnoredForSurfaceReorientation() const { return m_uFlags & 1; }
    static bool CanUseForSurfaceReorientation(unsigned int);
    bool GetObjectSpaceMarkerPoint(const unsigned int, Asura_Vector_3 *, Asura_Matrix_3x3 *) const;
    bool GetWorldSpaceMarkerPoint(const unsigned int, Asura_Vector_3 *, Asura_Matrix_3x3 *) const;
    // match: 0x015272D0
    // Sniper2_ClientEntity_PhysicalObject::GetPhysicsObject
    Asura_Physics_Object *GetPhysicsObject() const { return m_pxDynamicObject; }
    Asura_Physics_Object *GetControllingPhysicsObject() const;
    virtual void PostCreateInitialise();



    // match: 0x0152E6E0
    // Sniper2_ClientEntity_PhysicalObject::MakeRagdoll
    virtual bool MakeRagdoll(const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition, const Asura_Vector_3 *pxRagdollPosOverride, const Asura_Matrix_3x3 *pxRagdollOriOverride) { return false; }  // vtable +0x10
    // match: 0x0152E720
    // Sniper2_ClientEntity_PhysicalObject::IsADeadBody
    virtual bool IsADeadBody() const { return false; }  // vtable +0x14
    // match: 0x0152E760
    // Sniper2_ClientEntity_PhysicalObject::IsRagDollAsleep
    virtual bool IsRagDollAsleep() const { return false; }  // vtable +0x18
    // match: 0x0152E7A0
    // Sniper2_ClientEntity_PhysicalObject::WakeUpRagdoll
    virtual void WakeUpRagdoll() const { }  // vtable +0x1C
    // match: 0x016D4460
    // Sniper2_ClientEntity_PhysicalObject::IsDestructible
    bool IsDestructible() const { return m_uFlags >> 2 & 1; }
    void SetDestructible(bool);
    // match: 0x0155A2A0
    // Sniper2_ClientEntity_PhysicalObject::IsInitialised
    bool IsInitialised() const { return m_uFlags >> 3 & 1; }
    // match: 0x0152E7E0
    // Sniper2_ClientEntity_PhysicalObject::GetPlayerInfoGuid
    virtual unsigned int GetPlayerInfoGuid() const { return 999u; }  // vtable +0x20
    // match: 0x0152E820
    // Sniper2_ClientEntity_PhysicalObject::GetSurfaceTypeHash
    virtual unsigned int GetSurfaceTypeHash() const { return m_uSurfaceTypeHash; }  // vtable +0x24
    // match: 0x0152E860
    // Sniper2_ClientEntity_PhysicalObject::GetCFXHash
    virtual unsigned int GetCFXHash() const { return m_uCFXHash; }  // vtable +0x28
    // match: 0x0152E8A0
    // Sniper2_ClientEntity_PhysicalObject::SetSurfaceTypeHash
    virtual void SetSurfaceTypeHash(const unsigned int uHash) { m_uSurfaceTypeHash = uHash; }  // vtable +0x2C
    // match: 0x0152E8F0
    // Sniper2_ClientEntity_PhysicalObject::SetCFXHash
    virtual void SetCFXHash(const unsigned int uHash) { m_uCFXHash = uHash; }  // vtable +0x30
    // match: 0x0154CE60
    // Sniper2_ClientEntity_PhysicalObject::GetAllegianceBPHashID
    unsigned int GetAllegianceBPHashID() const { return m_uAllegianceBPHashID; }
    bool GetDoBulletCam() const;
    // match: 0x015319B0
    // Sniper2_ClientEntity_PhysicalObject::GetSmoothedVelocity
    const Asura_Vector_3 &GetSmoothedVelocity() const { return m_xSmoothedVelocity; }
    static void SetPredictiveLOS(const Asura_Vector_3 &, float, bool);
    static void UnsetPredictiveLOS();
    static void SetLOSIgnoreGuid(unsigned int);
    static void UnsetLOSIgnoreGuid();
    // match: 0x016D44B0
    // Sniper2_ClientEntity_PhysicalObject::GetLastPredictiveLOSHitEntityPos
    static const Asura_Vector_3 &GetLastPredictiveLOSHitEntityPos() { return Sniper2_ClientEntity_PhysicalObject::s_xLastPredictiveLOSHitEntityPos; }
    // match: 0x016D44F0
    // Sniper2_ClientEntity_PhysicalObject::GetLastDetailedLOS_Result
    const Sniper2_DetailedLOS_Result *GetLastDetailedLOS_Result() const { return m_pxDetailedLOS_Result; }
    static void ReportTagToPlayerTaggingSystem(const Sniper2_ClientEntity_PhysicalObject *);
    static void CreateConsoleVars();
    unsigned int GetBulletCamBlueprintHash() const;
    virtual void GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &, const Asura_Vector_3 &) const; // vtable +0x34
    // match: 0x0152E940
    // Sniper2_ClientEntity_PhysicalObject::ChangeToNewWeapon
    virtual bool ChangeToNewWeapon(const bool bInstant, unsigned int uExtendAnimHash, unsigned int uExtendDeltaAnimHash) { return false; }  // vtable +0x38
    // match: 0x0152E980
    // Sniper2_ClientEntity_PhysicalObject::IsPlayer
    virtual bool IsPlayer() const { return false; }  // vtable +0x3C
    // match: 0x0152E9C0
    // Sniper2_ClientEntity_PhysicalObject::IsAIActor
    virtual bool IsAIActor() const { return false; }  // vtable +0x40
    // match: 0x0152EA00
    // Sniper2_ClientEntity_PhysicalObject::GetCurrentAIVisionTimer
    virtual float GetCurrentAIVisionTimer(unsigned int uPlayer) const { return 0.0f; }  // vtable +0x44
    // match: 0x0152EA40
    // Sniper2_ClientEntity_PhysicalObject::GetCurrentAlertState
    virtual unsigned int GetCurrentAlertState() const { return 0u; }  // vtable +0x48
    // match: 0x0152EA80
    // Sniper2_ClientEntity_PhysicalObject::GetInventorySystem
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return NULL; }  // vtable +0x4C
    // match: 0x0152EAC0
    // Sniper2_ClientEntity_PhysicalObject::GetCurrentWeapon
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const { return NULL; }  // vtable +0x50
    // match: 0x0152EB00
    // Sniper2_ClientEntity_PhysicalObject::GetAnimationHandler
    virtual const Sniper2_Vertebrate_AnimationHandler *GetAnimationHandler() const { return NULL; }  // vtable +0x58
    // match: 0x0152EB40
    // Sniper2_ClientEntity_PhysicalObject::GetAnimationHandler
    virtual Sniper2_Vertebrate_AnimationHandler *GetAnimationHandler() { return NULL; }  // vtable +0x54
    virtual Asura_Animation *GetAnimation() const;
    // match: 0x0152EB80
    // Sniper2_ClientEntity_PhysicalObject::BeginWeaponActivation
    virtual bool BeginWeaponActivation() { return true; }  // vtable +0x5C
    // match: 0x0152EBC0
    // Sniper2_ClientEntity_PhysicalObject::EndWeaponActivation
    virtual bool EndWeaponActivation() { return true; }  // vtable +0x60
    // match: 0x0152EC00
    // Sniper2_ClientEntity_PhysicalObject::BeginWeaponDeactivation
    virtual bool BeginWeaponDeactivation(unsigned int uDeactivationAnim, unsigned int uDeactivationDeltaAnim, const bool bCalculateMovement) { return true; }  // vtable +0x64
    // match: 0x0152EC40
    // Sniper2_ClientEntity_PhysicalObject::EndWeaponDeactivation
    virtual bool EndWeaponDeactivation() { return true; }  // vtable +0x68
    // match: 0x0152EC80
    // Sniper2_ClientEntity_PhysicalObject::GetAimDirection
    virtual void GetAimDirection(Asura_AVector3 &xAimDir) const { xAimDir = Asura_Maths::ZeroAVector3; }  // vtable +0x6C
    // match: 0x0152ECE0
    // Sniper2_ClientEntity_PhysicalObject::IsAttachWeakSpot
    virtual bool IsAttachWeakSpot(const unsigned int uAttachMarker) const { return false; }  // vtable +0x70
    // match: 0x0152ED20
    // Sniper2_ClientEntity_PhysicalObject::SupportsTagging
    virtual bool SupportsTagging() const { return false; }  // vtable +0x74
    // match: 0x01530B10
    // Sniper2_ClientEntity_PhysicalObject::HasBeenTagged
    bool HasBeenTagged() const { return m_uFlags >> 4 & 1; }
    // match: 0x01530B60
    // Sniper2_ClientEntity_PhysicalObject::SetTagged
    void SetTagged(bool bTagged) { m_uFlags = m_uFlags & 0xFFFFFFEF | (bTagged & 1) << 4; }
    const Sniper2_Animation_ProjectData &GetAnimProjectData() const;
    // match: 0x016E3840
    // Sniper2_ClientEntity_PhysicalObject::GetAnimProjectData
    Sniper2_Animation_ProjectData &GetAnimProjectData() { return m_xAnimProjectData; }
    // match: 0x0152ED60
    // Sniper2_ClientEntity_PhysicalObject::GetEntryWoundFromBoneID
    virtual unsigned int GetEntryWoundFromBoneID(int iBoneID) const { return 0u; }  // vtable +0x78
    // match: 0x0152EDA0
    // Sniper2_ClientEntity_PhysicalObject::GetExitWoundFromBoneID
    virtual unsigned int GetExitWoundFromBoneID(int iBoneID) const { return 0u; }  // vtable +0x7C
    // match: 0x0152EDE0
    // Sniper2_ClientEntity_PhysicalObject::IsXRaySupported
    virtual bool IsXRaySupported() const { return false; }  // vtable +0x80
    // match: 0x0152EE20
    // Sniper2_ClientEntity_PhysicalObject::RegisterControlledByBulletCam
    virtual void RegisterControlledByBulletCam(const Asura_Vector_3 &xPredictedPosition, const Asura_Matrix_3x3 &xPredictedOrientation, const bool bFatalHit, const bool bFirer, const bool bIndirectRegistration)  // vtable +0x84
    {
        m_bControlledByBulletCam = true;
    }
    // match: 0x0152EE60
    // Sniper2_ClientEntity_PhysicalObject::UnregisterControlledByBulletCam
    virtual void UnregisterControlledByBulletCam() { m_bControlledByBulletCam = false; }  // vtable +0x88
    // match: 0x015880E0
    // Sniper2_ClientEntity_PhysicalObject::IsControlledByBulletCam
    bool IsControlledByBulletCam() const { return m_bControlledByBulletCam; }
    // match: 0x01498AF0
    // Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest
    static void SetUseIgnoreForAIVisionFlagInLOSTest(const bool bUseIgnoreForAIVision) { Sniper2_ClientEntity_PhysicalObject::s_bUseIgnoreForAIVisionFlagInLOSTest = bUseIgnoreForAIVision; }
    // match: 0x01542400
    // Sniper2_ClientEntity_PhysicalObject::UseIgnoreForAIVisionFlagInLOSTest
    static bool UseIgnoreForAIVisionFlagInLOSTest() { return Sniper2_ClientEntity_PhysicalObject::s_bUseIgnoreForAIVisionFlagInLOSTest; }
    // match: 0x0152EEA0
    // Sniper2_ClientEntity_PhysicalObject::IsHostileToPlayer
    virtual bool IsHostileToPlayer(bool bCheckAlive) const { return false; }  // vtable +0x8C
protected:
    Sniper2_ClientEntity_PhysicalObject(unsigned short);
    virtual ~Sniper2_ClientEntity_PhysicalObject();
    void ProcessClientUpdate(const Sniper2_Message_PhysicalObject_ClientUpdate *, float, bool);
    void ProcessClientUpdate(const Sniper2_Message_ActorPhysicalObject_ClientUpdate *, float, bool);
    // match: 0x0152EEE0
    // Sniper2_ClientEntity_PhysicalObject::OnDeath
    virtual void OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage) { }  // vtable +0x90
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &, const bool); // vtable +0x94
    virtual void ApplyExitEffect(const Sniper2_EntityDamage_ApplyExit_ToEntity &); // vtable +0x98
    // match: 0x0152EF20
    // Sniper2_ClientEntity_PhysicalObject::SetupDynamicObject
    virtual void SetupDynamicObject(unsigned int uPhysicalObjectFlags) { }  // vtable +0x9C
    bool PlaySoundEvent(unsigned int, float, int *, const Asura_Vector_3 *);
    // match: 0x0152EF60
    // Sniper2_ClientEntity_PhysicalObject::ShouldCreateDamageEffect
    virtual bool ShouldCreateDamageEffect(const Sniper2_EntityDamage_ApplyDirectional &xDamage) const { return true; }  // vtable +0xA0
    virtual bool InitialiseMovementSystem(); // vtable +0xA4
    virtual Axon_GS2_AnimSequenceData_Handler *CreateAnimSequenceHandler();
    void UpdateSmoothedVelocity();
    // match: 0x0152EFA0
    // Sniper2_ClientEntity_PhysicalObject::SetDetailedLOSSkin
    virtual unsigned int SetDetailedLOSSkin() { return 3u; }  // vtable +0xA8
    // match: 0x0152EFE0
    // Sniper2_ClientEntity_PhysicalObject::UnsetDetailedLOSSkin
    virtual void UnsetDetailedLOSSkin() { }  // vtable +0xAC
    /* 0x0008 */ Asura_Vector_3 m_xSmoothedVelocity;
    /* 0x0014 */ Asura_Vector_3 m_xLastPosForSmoothedVelocity;
    static const unsigned int uVELOCITYSMOOTHINGFRAMES = 2;
    /* 0x0020 */ Asura_Vector_3 m_axSmoothedVelocitySamples[2];
    /* 0x0038 */ unsigned int m_uNextVelocitySmoothSample;
    /* 0x003C */ float m_fVelocitySmoothSampleTimer;
    /* 0x0040 */ Asura_Physics_Object *m_pxDynamicObject;
    /* 0x0044 */ unsigned int m_uCFXHash;
    /* 0x0048 */ unsigned int m_uSurfaceTypeHash;
    /* 0x004C */ unsigned int m_uAllegianceBPHashID;
    /* 0x0050 */ unsigned int m_uBulletCamBlueprintOverride;
    /* 0x0054 */ Sniper2_DetailedLOS_Result *m_pxDetailedLOS_Result;
    /* 0x0058 */ Sniper2_Animation_ProjectData m_xAnimProjectData;
    /* 0x0074 */ bool m_bControlledByBulletCam;
    static bool s_bUsePredictiveLOS;
    static bool s_bFullDetailPredictiveLOS;
    static bool s_bUseIgnoreForAIVisionFlagInLOSTest;
    static Asura_Vector_3 s_xPredictiveLOSOrigin;
    static float s_fPredictiveLOSSpeed;
    static Asura_Vector_3 s_xLastPredictiveLOSHitEntityPos;
    static unsigned int s_uLOSIgnoreGuid;
public:
    typedef Asura_ClientEntity_PhysicalObject PARENT_ASURA;
private:
    union {
        /* 0x0078 */ unsigned int m_uFlags;
        struct {
            /* 0x0078:0 */ unsigned int m_bIgnoreForSurfaceReorientation : 1;
            /* 0x0078:1 */ unsigned int m_bHandledCreationMessage : 1;
            /* 0x0078:2 */ unsigned int m_bIsDestructible : 1;
            /* 0x0078:3 */ unsigned int m_bIsInitialised : 1;
            /* 0x0078:4 */ unsigned int m_bTagged : 1;
            /* 0x0078:5 */ unsigned int m_bIgnoreForAIVisionLOS : 1;
        };
    };
    static Asura_Classified_List<Sniper2_ClientEntity_PhysicalObject> s_xList;
};

// guess: Sniper2_DetailedLOS_Result: its out-of-line functions are in sniper2_cliententity_physicalobject.cpp (10)
// pdbx: 2 complete definitions; of the class's 0 functions here and 11 in all, each declares:
//   0xD241  72 bytes  0 here, 10 in all
//   0x23676  80 bytes  0 here, 10 in all  (written)
// 0x23676: 80 bytes, unique name VSniper2_DetailedLOS_Result@@, property 0x0226
class Sniper2_DetailedLOS_Result {
public:
    Sniper2_DetailedLOS_Result();
    ~Sniper2_DetailedLOS_Result();
    void Reset(unsigned int);
    void PruneIntersectionList();
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *GetFirstBoneImpact() const;
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *GetLastBoneExit() const;
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > BeginBoneIntersectionIteration();
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > BeginBoneIntersectionIteration() const;
    void AddBoneIntersection(Sniper2_DetailedLOS_BoneSurfaceIntersection *, Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > &);
    /* 0x0000 */ Asura_Vector_3 m_xFinalExitPoint;
    /* 0x000C */ unsigned int m_uImpactSurface;
    /* 0x0010 */ unsigned int m_uExitSurface;
    /* 0x0014 */ int m_iFirstAttachID;
    /* 0x0018 */ float m_fFirstAttachDist;
    /* 0x001C */ int m_iExitAttachID;
    /* 0x0020 */ unsigned int m_uNumBones;
    /* 0x0024 */ bool *m_pbBonesHit;
    /* 0x0028 */ bool m_bBoneHit;
    /* 0x002C */ unsigned int m_uFrameStamp;
private:
    void ClearBoneIntersections();
    /* 0x0030 */ Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *> m_xBoneIntersections;
};

// pdbx: c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\sniper2_cliententity_physicalobject.h
// pdbx: 56 inline functions in 56 definitions; modules that read it: 215
// pdbx: a class's inline functions are written in its body, in the order of its field list
// (overloads in declaration order), each on its line where the lines before it allow, else with
// its line in a comment; the PDB does not tell a body written in the class from an inline
// definition after it. Member templates, free functions and the functions of classes without a
// complete type are written at their lines, qualified. A template's definition is written as one
// of its instances.

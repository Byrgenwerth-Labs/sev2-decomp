#pragma once

#include "Animation/Sniper2_Animation_ProjectData.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Classified_List.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"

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

// pdbx: 0x247E2, 424 bytes, vtable 0x019DE020
class Sniper2_ClientEntity_PhysicalObject : virtual public Asura_ClientEntity_PhysicalObject {
public:
    static Sniper2_ClientEntity_PhysicalObject *FindEntity(unsigned int uGUID, bool bIgnoreDestroyedEntities);
    // match: 0x01744970
    static Sniper2_ClientEntity_PhysicalObject *FindObject(unsigned int uGUID, bool bIgnoreDestroyedEntities) { return s_xList.FindObject(uGUID, bIgnoreDestroyedEntities); }
    // match: 0x01742F70
    static Asura_Classified_List<Sniper2_ClientEntity_PhysicalObject> *GetList() { return &s_xList; }
    static void Create(const Asura_Message *);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime); // vtable +0x00
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void Render();
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData);
    bool DetailedLOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData, Asura_Vector_3 xOffset);
    void SetLinVelocity(const Asura_Vector_3 &);
    virtual int GetPhysicsObjectHandle() const; // vtable +0x04
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual const Asura_Vector_3 &GetCurrentPosition() const;
    virtual const Asura_Matrix_3x3 &GetCurrentOrientation() const;
    virtual void GetCurrentVelocity(Asura_Vector_3 &xVelocity) const;
    virtual bool DoesntUpdateRemotePositionWhenDeadAndIsDead() const; // vtable +0x08
    virtual bool IsLocalPlayer() const; // vtable +0x0C
    void SetIgnoreForSurfaceReorientation(bool bIgnore);
    bool IsIgnoredForSurfaceReorientation() const;
    static bool CanUseForSurfaceReorientation(unsigned int uGuid);
    bool GetObjectSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const;
    bool GetWorldSpaceMarkerPoint(const unsigned int uMarkerPointHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const;
    // match: 0x015272D0
    Asura_Physics_Object *GetPhysicsObject() const { return m_pxDynamicObject; }
    Asura_Physics_Object *GetControllingPhysicsObject() const;
    virtual void PostCreateInitialise();
    virtual bool MakeRagdoll(const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition, const Asura_Vector_3 *pxRagdollPosOverride, const Asura_Matrix_3x3 *pxRagdollOriOverride); // vtable +0x10
    virtual bool IsADeadBody() const; // vtable +0x14
    virtual bool IsRagDollAsleep() const; // vtable +0x18
    virtual void WakeUpRagdoll() const; // vtable +0x1C
    bool IsDestructible() const;
    void SetDestructible(bool);
    bool IsInitialised() const;
    virtual unsigned int GetPlayerInfoGuid() const; // vtable +0x20
    virtual unsigned int GetSurfaceTypeHash() const; // vtable +0x24
    virtual unsigned int GetCFXHash() const; // vtable +0x28
    virtual void SetSurfaceTypeHash(const unsigned int uHash); // vtable +0x2C
    virtual void SetCFXHash(const unsigned int uHash); // vtable +0x30
    unsigned int GetAllegianceBPHashID() const;
    bool GetDoBulletCam() const;
    const Asura_Vector_3 &GetSmoothedVelocity() const;
    static void SetPredictiveLOS(const Asura_Vector_3 &xOrigin, float fSpeed, bool bFullDetail);
    static void UnsetPredictiveLOS();
    static void SetLOSIgnoreGuid(unsigned int uIgnore);
    static void UnsetLOSIgnoreGuid();
    static const Asura_Vector_3 &GetLastPredictiveLOSHitEntityPos();
    const Sniper2_DetailedLOS_Result *GetLastDetailedLOS_Result() const;
    static void ReportTagToPlayerTaggingSystem(const Sniper2_ClientEntity_PhysicalObject *pxPhysObj);
    static void CreateConsoleVars();
    unsigned int GetBulletCamBlueprintHash() const;
    virtual void GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const; // vtable +0x34
    virtual bool ChangeToNewWeapon(const bool bInstant, unsigned int uExtendAnimHash, unsigned int uExtendDeltaAnimHash); // vtable +0x38
    virtual bool IsPlayer() const; // vtable +0x3C
    virtual bool IsAIActor() const; // vtable +0x40
    virtual float GetCurrentAIVisionTimer(unsigned int uPlayer) const; // vtable +0x44
    virtual unsigned int GetCurrentAlertState() const; // vtable +0x48
    virtual Sniper2_Inventory_System *GetInventorySystem() const; // vtable +0x4C
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const; // vtable +0x50
    virtual const Sniper2_Vertebrate_AnimationHandler *GetAnimationHandler() const; // vtable +0x58
    virtual Sniper2_Vertebrate_AnimationHandler *GetAnimationHandler(); // vtable +0x54
    virtual Asura_Animation *GetAnimation() const;
    virtual bool BeginWeaponActivation(); // vtable +0x5C
    virtual bool EndWeaponActivation(); // vtable +0x60
    virtual bool BeginWeaponDeactivation(unsigned int uDeactivationAnim, unsigned int uDeactivationDeltaAnim, const bool bCalculateMovement); // vtable +0x64
    virtual bool EndWeaponDeactivation(); // vtable +0x68
    virtual void GetAimDirection(Asura_AVector3 &xAimDir) const; // vtable +0x6C
    virtual bool IsAttachWeakSpot(const unsigned int uAttachMarker) const; // vtable +0x70
    virtual bool SupportsTagging() const; // vtable +0x74
    bool HasBeenTagged() const;
    void SetTagged(bool bTagged);
    const Sniper2_Animation_ProjectData &GetAnimProjectData() const;
    Sniper2_Animation_ProjectData &GetAnimProjectData();
    virtual unsigned int GetEntryWoundFromBoneID(int iBoneID) const; // vtable +0x78
    virtual unsigned int GetExitWoundFromBoneID(int iBoneID) const; // vtable +0x7C
    virtual bool IsXRaySupported() const; // vtable +0x80
    virtual void RegisterControlledByBulletCam(const Asura_Vector_3 &xPredictedPosition, const Asura_Matrix_3x3 &xPredictedOrientation, const bool bFatalHit, const bool bFirer, const bool bIndirectRegistration); // vtable +0x84
    virtual void UnregisterControlledByBulletCam(); // vtable +0x88
    bool IsControlledByBulletCam() const;
    // match: 0x01498AF0
    static void SetUseIgnoreForAIVisionFlagInLOSTest(const bool bUseIgnoreForAIVision) { s_bUseIgnoreForAIVisionFlagInLOSTest = bUseIgnoreForAIVision; }
    static bool UseIgnoreForAIVisionFlagInLOSTest();
    virtual bool IsHostileToPlayer(bool bCheckAlive) const; // vtable +0x8C
protected:
    Sniper2_ClientEntity_PhysicalObject(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_PhysicalObject();
    void ProcessClientUpdate(const Sniper2_Message_PhysicalObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    void ProcessClientUpdate(const Sniper2_Message_ActorPhysicalObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    virtual void OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage); // vtable +0x90
    virtual void OnApplyDamage(const Sniper2_EntityDamage_ApplyToEntity &xDamage, const bool bJustDied); // vtable +0x94
    virtual void ApplyExitEffect(const Sniper2_EntityDamage_ApplyExit_ToEntity &xExitEffect); // vtable +0x98
    virtual void SetupDynamicObject(unsigned int uPhysicalObjectFlags); // vtable +0x9C
    bool PlaySoundEvent(unsigned int uHashID, float fVol, int *pxHandle, const Asura_Vector_3 *pxSoundPos);
    virtual bool ShouldCreateDamageEffect(const Sniper2_EntityDamage_ApplyDirectional &xDamage) const; // vtable +0xA0
    virtual bool InitialiseMovementSystem(); // vtable +0xA4
    virtual Axon_GS2_AnimSequenceData_Handler *CreateAnimSequenceHandler();
    void UpdateSmoothedVelocity();
    virtual unsigned int SetDetailedLOSSkin(); // vtable +0xA8
    virtual void UnsetDetailedLOSSkin(); // vtable +0xAC
    /* 0x0008 */ Asura_Vector_3 m_xSmoothedVelocity;
    /* 0x0014 */ Asura_Vector_3 m_xLastPosForSmoothedVelocity;
    static const unsigned int uVELOCITYSMOOTHINGFRAMES;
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

// guess: Sniper2_DetailedLOS_Result: out-of-line functions in Sniper2_ClientEntity_PhysicalObject.cpp (10)
// pdbx: 0x23676, 80 bytes
class Sniper2_DetailedLOS_Result {
public:
    Sniper2_DetailedLOS_Result();
    ~Sniper2_DetailedLOS_Result();
    void Reset(unsigned int uNumBones);
    void PruneIntersectionList();
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *GetFirstBoneImpact() const;
    const Sniper2_DetailedLOS_BoneSurfaceIntersection *GetLastBoneExit() const;
    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > BeginBoneIntersectionIteration();
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > BeginBoneIntersectionIteration() const;
    void AddBoneIntersection(Sniper2_DetailedLOS_BoneSurfaceIntersection *pxIntersection, Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_DetailedLOS_BoneSurfaceIntersection *>,Sniper2_DetailedLOS_BoneSurfaceIntersection *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_DetailedLOS_BoneSurfaceIntersection *> > &xIterator);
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




























// match: 0x016E3840
inline Sniper2_Animation_ProjectData &Sniper2_ClientEntity_PhysicalObject::GetAnimProjectData() { return m_xAnimProjectData; }

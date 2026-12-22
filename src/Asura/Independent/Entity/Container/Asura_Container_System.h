#pragma once
#include "Collections/Asura_CollectionHelper_Iteration_DeferredOp.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
class Asura_Animation;
class Asura_ClientContainerInstance;
template <typename T1, typename T2, typename T3> class Asura_Collection_BinaryTree;
template <typename T1, typename T2, typename T3> class Asura_Collection_HashTable;
template <typename T1, typename T2> class Asura_Collection_MultiMap;
template <typename T1, typename T2, typename T3> class Asura_Collection_SortedVector;
template <typename T> class Asura_Collection_Vector;
class Asura_Container;
class Asura_ContainerIdentifier_ClientInstance;
class Asura_ContainerInterface_ClientInstance;
class Asura_Container_Handle;
class Asura_Container_PhysicsBlock;
class Asura_Container_PhysicsBlock_Storage;
template <typename T> struct Asura_Default_Hash;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T> class Asura_ReferenceWrapper;
template <typename T1, typename T2, int N1> class Asura_ResourceSet;
class Asura_ServerContainerInstance;
class Asura_ServerContainerInstance_Interface;
class Asura_Vector_2;




















// pdbx: 0x13C78, 48 bytes, vtable 0x0195ECDC
// vtable: 0x0195ECDC
class Asura_ContainerHeuristic_Base {
public:


    // match: 0x00EEBE40
    virtual ~Asura_ContainerHeuristic_Base() { } // vtable +0x00
    virtual void BeginScoring() = 0; // vtable +0x04
    virtual bool CalculateScore(const unsigned int, const Asura_Container_PhysicsBlock &, unsigned int &, bool &) const = 0; // vtable +0x08
    virtual void EndScoring() = 0; // vtable +0x0C
protected:
    /* 0x0004 */ mutable Asura_Bounding_Box m_xObjectAABB;
    /* 0x001C */ mutable Asura_Vector_3 m_xObjectCentre;
    /* 0x0028 */ mutable float m_fObjectRadius;
    /* 0x002C */ mutable unsigned int m_uLastFrameRendered;
    Asura_ContainerHeuristic_Base();
private:
    Asura_ContainerHeuristic_Base(const Asura_ContainerHeuristic_Base &);
    Asura_ContainerHeuristic_Base &operator=(const Asura_ContainerHeuristic_Base &);
};




































































class Asura_ContainerInstance_HeuristicScore {
public:

    // match: 0x00EEDC60
    Asura_ContainerInstance_HeuristicScore(const unsigned int uGuid, const unsigned int uUniqueID, const unsigned int uScore, const bool bAlwaysCull) : m_uGuid(uGuid), m_uUniqueID(uUniqueID), m_uScore(uScore), m_bAlwaysCull(bAlwaysCull) { }


    // match: 0x00EF37E0
    Asura_ContainerInstance_HeuristicScore(const Asura_ContainerInstance_HeuristicScore &xOther) : m_uGuid(xOther.m_uGuid), m_uUniqueID(xOther.m_uUniqueID), m_uScore(xOther.m_uScore), m_bAlwaysCull(xOther.m_bAlwaysCull) { }
private:
    Asura_ContainerInstance_HeuristicScore();
public:
    Asura_ContainerInstance_HeuristicScore &operator=(const Asura_ContainerInstance_HeuristicScore &xOther) { m_uGuid = xOther.m_uGuid; m_uUniqueID = xOther.m_uUniqueID; m_uScore = xOther.m_uScore; m_bAlwaysCull = xOther.m_bAlwaysCull; return *this; } // match: 0x00EF8F20







    // match: 0x00EF8B30
    bool operator<(const Asura_ContainerInstance_HeuristicScore &xOther) const
    {

        return (!m_bAlwaysCull && xOther.m_bAlwaysCull) || (m_bAlwaysCull == xOther.m_bAlwaysCull && m_uScore < xOther.m_uScore);
    }


    bool operator>(const Asura_ContainerInstance_HeuristicScore &) const;
    bool operator==(const Asura_ContainerInstance_HeuristicScore &) const;
    bool operator<=(const Asura_ContainerInstance_HeuristicScore &) const;
    bool operator>=(const Asura_ContainerInstance_HeuristicScore &) const;
    bool operator!=(const Asura_ContainerInstance_HeuristicScore &) const;















    // match: 0x00EEDCD0
    unsigned int GetGuid() const { return m_uGuid; }
    unsigned int GetUniqueID() const { return m_uUniqueID; } // match: 0x00EEDD10
    unsigned int GetScore() const { return m_uScore; } // match: 0x00EEF650
    bool ShouldAlwaysCull() const { return m_bAlwaysCull; } // match: 0x00EEDD50







private:
    /* 0x0000 */ unsigned int m_uGuid;
    /* 0x0004 */ unsigned int m_uUniqueID;
    /* 0x0008 */ unsigned int m_uScore;
    /* 0x000C */ bool m_bAlwaysCull;
};

































class Asura_Container_System {
    friend class Asura_Chunk_Container; // guess: Asura_Chunk_Container::Process (0x00C19BD0 +0x0110) calls the private AddContainer
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void DebugRender();
    static Asura_Container_Handle RegisterClientInstanceInterface(Asura_ContainerInterface_ClientInstance &xInterface);
    static bool UnregisterClientInstanceInterface(Asura_Container_Handle xInstanceHandle);
    static Asura_ContainerInterface_ClientInstance *FindClientInstanceInterface(const Asura_Container_Handle &xHandle);
    static bool RegisterExternalMovement(const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool UnregisterExternalMovement(const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool RegisterTick(const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool UnregisterTick(const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool IsInTickRegister(const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool RegisterTimer(const float fDuration, const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool UnregisterTimer(const Asura_ContainerIdentifier_ClientInstance &xIdentifier);
    static bool RegisterClientEntityForHandleEvents(unsigned int uGuid);
    static bool RegisterServerEntityForHandleEvents(unsigned int uGuid);
    static Asura_Container *FindContainer(unsigned int uContainerHash);
    static Asura_ClientContainerInstance *CreateClientInstance(unsigned int uContainerHash, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    static Asura_ServerContainerInstance *CreateServerInstance(unsigned int uContainerHash, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    static Asura_ClientContainerInstance *CreateClientInstanceBase(unsigned int uContainerHash, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    static bool IsBaseClassification(const unsigned int uClassification, const Asura_ContainerInterface_ClientInstance &xInterface);
    static void DestroyClientInstance(Asura_ClientContainerInstance *pxInstance);
    static void DestroyServerInstance(Asura_ServerContainerInstance *pxInstance);
    // match: 0x00F2AAC0
    static Asura_ResourceSet<Asura_Container,unsigned int,10> &GetSet() { return Asura_Container_System::s_xContainerSet; }
    // match: 0x00E9F900
    static bool IsDoingStateChange() { return Asura_Container_System::s_bDoingStateChange; }
    // match: 0x00B9F3F0
    static void SetDoingStateChange(bool bChanging) { Asura_Container_System::s_bDoingStateChange = bChanging; }
    static bool IsDoingActivate();
    // match: 0x00ECDCF0
    static void SetDoingActivate(bool bActivating) { Asura_Container_System::s_bDoingActivate = bActivating; }
    static bool IsDoingDeactivate();
    // match: 0x00ECDDF0
    static void SetDoingDeactivate(bool bDeactivating) { Asura_Container_System::s_bDoingDeactivate = bDeactivating; }
    static bool IsDoingCreate();









    // match: 0x00EEA200
    static void SetDoingCreate(bool bCreating) { s_bDoingCreate = bCreating; }
    static bool IsDoingCreateOrActivate() { return s_bDoingCreate || s_bDoingActivate; } // match: 0x00EA5670
    static bool IsDoingDamageOverrideChange();
    static void SetDoingDamageOverrideChange(bool bChanging) { Asura_Container_System::s_bDoingDamageOverrideChange = bChanging; } // match: 0x00ECEB80
    static void SetReportObjectCollisions(bool);
    static void SetReportEnvironmentCollisions(bool);
    static bool GetReportObjectCollisions() { return Asura_Container_System::s_bReportObjectCollision; } // match: 0x00EA1290
    static bool GetReportEnvironmentCollisions() { return Asura_Container_System::s_bReportEnvironmentCollision; } // match: 0x00EA12D0
    static bool GetReportObjectCollisionFX() { return Asura_Container_System::s_bReportObjectCollisionFX; } // match: 0x00EA1310
    static bool GetReportEnvironmentCollisionFX() { return Asura_Container_System::s_bReportEnvironmentCollisionFX; } // match: 0x00EA1350
    static void SetEnableHeartbeats(bool);
    static bool GetEnableHeartbeats() { return Asura_Container_System::s_bEnableHeartbeats; } // match: 0x00F23130
    static bool GetDebugRenderOffInstances() { return Asura_Container_System::s_bDebugRenderOffInstances; } // match: 0x00EACEB0
    static unsigned int GetClientEntityDebugRenderGuid() { return Asura_Container_System::s_uClientEntityDebugRenderGuid; } // match: 0x00ECD7C0
    // match: 0x01692BA0
    static void SetReportObjectCollisionFX(bool bReport) { s_bReportObjectCollisionFX = bReport; }
    // match: 0x01692BE0
    static void SetReportEnvironmentCollisionFX(bool bReport) { s_bReportEnvironmentCollisionFX = bReport; }
    static unsigned int GetServerEntityDebugRenderGuid() { return Asura_Container_System::s_uServerEntityDebugRenderGuid; } // match: 0x00F2FF20
    static unsigned int GetPrimitiveRenderCategory() { return Asura_Container_System::s_uPrimitiveRenderCategory; } // match: 0x00EA4EC0
    static bool GetDebugRenderInstanceStates() { return Asura_Container_System::s_bDebugRenderInstanceStates; } // match: 0x00E9BDB0
    static bool GetDebugRenderLinearForceVolumes() { return Asura_Container_System::s_bDebugRenderLinearForceVolumes; } // match: 0x00EB85D0
    static float GetRenderLinearImpulseDuration() { return Asura_Container_System::s_fRenderLinearImpulseDuration; } // match: 0x00EA4F00
    static void SetMaxPhysicsBlocksBeforeCulling(const unsigned int);
    static void SetPhysicsBlockCullingHeuristic(Asura_ContainerHeuristic_Base *);
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > PhysicsBlockStorageCollection;
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > PhysicsBlockCollection;
    typedef Asura_Collection_Vector<Asura_ContainerInstance_HeuristicScore> HeuristicScoreCollection;
    typedef Asura_Collection_BinaryTree<Asura_Container_Handle,Asura_ReferenceWrapper<Asura_ContainerInterface_ClientInstance>,Asura_GeneralPurposeFunctors::LessThan<Asura_Container_Handle> > ClientInstanceInterfaceCollection;
    typedef Asura_Collection_MultiMap<float,Asura_ContainerIdentifier_ClientInstance> ClientInstanceTimerCollection;
    typedef Asura_Collection_SortedVector<Asura_ContainerIdentifier_ClientInstance,Asura_ContainerIdentifier_ClientInstance,Asura_GeneralPurposeFunctors::LessThan<Asura_ContainerIdentifier_ClientInstance> > ClientInstanceExternalMovementCollection;
    typedef Asura_Collection_SortedVector<Asura_ContainerIdentifier_ClientInstance,Asura_ContainerIdentifier_ClientInstance,Asura_GeneralPurposeFunctors::LessThan<Asura_ContainerIdentifier_ClientInstance> > ClientInstanceTickCollection;
    typedef Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > EntityGuidHashTable;
private:
    static bool AddContainer(Asura_Container *pxContainer);
    static void UpdateCulling();
    static void UpdateExternalMovement();
    static void UpdateTimers();
    static void UpdateTicks();
    static void UpdateClientEvents();
    static void UpdateServerEvents();
    static bool ConsoleCommand_DumpExternalMovementData(bool bHelp);
    static bool ConsoleCommand_DumpTickData(bool bHelp);
    static bool ConsoleCommand_DumpTimerData(bool bHelp);
    static void DebugRenderClientInterfaces();
    static void DebugRenderCulling(Asura_Vector_2 &xTextPosition);
    static void DebugRenderExternalMovements(Asura_Vector_2 &xTextPosition);
    static void DebugRenderTimers(Asura_Vector_2 &xTextPosition);
    static void DebugRenderTicks(Asura_Vector_2 &xTextPosition);
    static Asura_ResourceSet<Asura_Container,unsigned int,10> s_xContainerSet;
    static bool s_bDoingStateChange;
    static bool s_bDoingActivate;
    static bool s_bDoingDeactivate;
    static bool s_bDoingCreate;
    static bool s_bDoingDamageOverrideChange;
    static bool s_bReportObjectCollision;
    static bool s_bReportEnvironmentCollision;
    static bool s_bReportObjectCollisionFX;
    static bool s_bReportEnvironmentCollisionFX;
    static bool s_bEnableHeartbeats;
    static unsigned int s_uMaxPhysicsBlocksBeforeCulling;
    static Asura_ContainerHeuristic_Base *s_pxPhysicsBlockCullingHeuristic;
    static Asura_Collection_Vector<Asura_ContainerInstance_HeuristicScore> s_xPhysicsBlockCullingHeuristicScores;
    static Asura_Container_Handle s_xCurrentClientInstanceInterfaceHandle;
    static Asura_Collection_BinaryTree<Asura_Container_Handle,Asura_ReferenceWrapper<Asura_ContainerInterface_ClientInstance>,Asura_GeneralPurposeFunctors::LessThan<Asura_Container_Handle> > s_xClientInstanceInterfaces;
    static Asura_Collection_MultiMap<float,Asura_ContainerIdentifier_ClientInstance> s_xClientInstanceTimers;
    static Asura_Collection_SortedVector<Asura_ContainerIdentifier_ClientInstance,Asura_ContainerIdentifier_ClientInstance,Asura_GeneralPurposeFunctors::LessThan<Asura_ContainerIdentifier_ClientInstance> > s_xClientInstanceTicks;
    static Asura_Collection_SortedVector<Asura_ContainerIdentifier_ClientInstance,Asura_ContainerIdentifier_ClientInstance,Asura_GeneralPurposeFunctors::LessThan<Asura_ContainerIdentifier_ClientInstance> > s_xClientInstanceExternalMovements;
    static Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > s_xClientEntityEvents;
    static Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > s_xServerEntityEvents;
    static bool s_bDebugRenderOffInstances;
    static unsigned int s_uClientEntityDebugRenderGuid;
    static unsigned int s_uServerEntityDebugRenderGuid;
    static unsigned int s_uPrimitiveRenderCategory;
    static bool s_bDebugRenderInstanceStates;
    static bool s_bDebugRenderLinearForceVolumes;
    static float s_fRenderLinearImpulseDuration;
    static unsigned int s_uMaxClientInstancesTimers;
    static unsigned int s_uMaxClientInstancesTicks;
    static unsigned int s_uMaxClientInstancesExternalMovements;
};
// guess: Asura_AnimationAttachment_RenderCB: read by 2 modules; narrowest common header (16 readers)
class Asura_AnimationAttachment_RenderCB {
public:
    Asura_AnimationAttachment_RenderCB();
    virtual ~Asura_AnimationAttachment_RenderCB(); // vtable +0x00
    virtual void CB(const Asura_Animation &, const unsigned int); // vtable +0x04
};

// guess: Asura_ContainerHeuristic_CurrentCameraVisibility: out-of-line functions in Asura_Container_System.cpp (7)
// vtable: 0x0195ECF0
class Asura_ContainerHeuristic_CurrentCameraVisibility : public Asura_ContainerHeuristic_Base {
public:
    Asura_ContainerHeuristic_CurrentCameraVisibility();
private:
    Asura_ContainerHeuristic_CurrentCameraVisibility(const Asura_ContainerHeuristic_CurrentCameraVisibility &);
public:
    virtual void BeginScoring();
    virtual bool CalculateScore(const unsigned int uOwnerGuid, const Asura_Container_PhysicsBlock &xPhysicsBlock, unsigned int &uScore, bool &bAlwaysCull) const;
    virtual void EndScoring();
protected:
    /* 0x0030 */ Asura_Vector_3 m_xCameraPosition;
    /* 0x003C */ Asura_Vector_3 m_xCameraForwards;
    float CalculateObjectNearFarValue() const;
    float CalculateObjectLookAtValue() const;
    float CalculateObjectLastFrameRenderedValue() const;
public:
    typedef Asura_ContainerHeuristic_Base PARENT;
private:
    Asura_ContainerHeuristic_CurrentCameraVisibility &operator=(const Asura_ContainerHeuristic_CurrentCameraVisibility &);
};

// guess: Asura_Message_Container_OverrideState: read by 4 modules; narrowest common header (16 readers)

class Asura_Message_Container_OverrideState {
public:
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ unsigned int m_uStateOverrideFlags;
    /* 0x0008 */ unsigned int m_auStateHash[8];
};


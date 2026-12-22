#pragma once

#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Events/Asura_Event.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_ContainerInstance.h"
#include "Entity/Container/Asura_ContainerState.h"

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_ClientContainerInstance_BaseConstraint;
class Asura_ClientContainerInstance_Mesh;
template <typename T> class Asura_ConstIterator_RandomAccess;
class Asura_Container;
class Asura_Container_BaseConstraint;
class Asura_Container_Collection;
class Asura_Container_Create_Stream;
class Asura_Container_Health;
class Asura_Container_InputStateWithOverride;
class Asura_Container_Mesh;
class Asura_Container_OneBodyConstraint;
class Asura_Container_OverrideFlags;
class Asura_Container_PhysicsParam;
class Asura_Container_PosOrient;
class Asura_Container_PosOrientVel;
class Asura_Container_SharedMeshCachedData;
class Asura_Container_TwoBodyConstraint;
class Asura_Container_UID_Relative;
class Asura_Container_WaypointBlocker;
class Asura_EventContextCollection;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_Physics_Object;
template <typename T> class Asura_ReferenceWrapper;
class Asura_ServerContainerInstance;
class Asura_ServerContainerInstance_Collection;
class Asura_ServerContainerInstance_Health;
class Asura_ServerContainerInstance_Interface;
class Asura_ServerContainerInstance_Mesh;
class Asura_ServerEntity_Container;
class Asura_Vector_2;
class Asura_Vector_3;

// pdbx: 0xE531, 8 bytes, vtable 0x0195901C
class Asura_Container_ServerFunctor : public Asura_Container_Functor {
public:
    Asura_Container_ServerFunctor();
    virtual void Process(const Asura_ServerContainerInstance *) = 0; // vtable +0x08
};

// pdbx: 0xE597, 8 bytes, vtable 0x019630B0
class Asura_Container_ServerFunctor_NonConst : public Asura_Container_Functor {
public:
    Asura_Container_ServerFunctor_NonConst();
    virtual void Process(Asura_ServerContainerInstance *) = 0; // vtable +0x08
};

// pdbx: 0xE5A2, 16 bytes
class Asura_ServerContainerInstance_Properties {
public:
    Asura_ServerContainerInstance_Properties(Asura_ServerEntity_Container *pxOwner, unsigned int uEntityGuid);
    /* 0x0000 */ unsigned int m_uNumFloatParam;
    /* 0x0004 */ unsigned int m_uNumHealthInstances;
    unsigned int GetOwnerGuid() const;
private:
    /* 0x0008 */ Asura_ServerEntity_Container *const m_pxOwner;
    /* 0x000C */ const unsigned int m_uEntityGuid;
};

// pdbx: 0x24876, 44 bytes, vtable 0x01961BF8
class Asura_ServerContainerInstance : public Asura_ContainerInstance {
public:
    typedef Asura_ContainerInstance PARENT;
    Asura_ServerContainerInstance(const Asura_Container &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual ~Asura_ServerContainerInstance();
    unsigned int GetClassification() const;
    unsigned int GetContainerHash() const;
    // match: 0x00F003B0
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    float GetLastActivationTime() const;
    virtual void Initialise(Asura_ServerContainerInstance_Collection *, Asura_ServerContainerInstance_Properties &) = 0; // vtable +0x08
    const Asura_Container &GetBaseContainer() const;
    virtual void FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int &uNumLeftToWrite) const; // vtable +0x10
    virtual void FillPhysicsParam(Asura_Container_Create_Stream &xStream) const; // vtable +0x0C
    virtual void FillFloatParam(Asura_Container_Create_Stream &xStream) const; // vtable +0x14
    virtual void FillForcedOffInstanceParam(Asura_Container_Create_Stream &xStream) const; // vtable +0x18
    virtual void FillOverrideStates(Asura_Container_Create_Stream &xStream) const; // vtable +0x1C
    virtual void FillSharedMeshCachedData(Asura_Container_Create_Stream &xStream) const; // vtable +0x20
    virtual bool StorePhysicsParam(const Asura_Physics_Object *pxPhysics); // vtable +0x24
    virtual void ClampPosition(const Asura_Bounding_Box &xWorldBB); // vtable +0x28
    virtual void ResetPhysicsParam(); // vtable +0x2C
    virtual bool GetPhysicsVelocity(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const; // vtable +0x30
    virtual bool GetPhysicsPosition(Asura_Vector_3 &xPosition) const; // vtable +0x34
    virtual const Asura_Container_PosOrientVel *GetStoredPhysicsData() const; // vtable +0x38
    virtual bool GetCachedAABB(Asura_Bounding_Box &xAABB) const; // vtable +0x3C
    virtual Asura_ServerContainerInstance *FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID); // vtable +0x40
    Asura_ServerContainerInstance *FindFromUniqueID_Safe(unsigned int uUniqueID, unsigned int uHash, unsigned int uClass);
    Asura_ServerContainerInstance *FindFromUniqueID(unsigned int uUniqueID);
    Asura_ServerContainerInstance_Mesh *FindFromUniqueID_Mesh(unsigned int uUniqueID);
    Asura_ServerContainerInstance_Collection *FindFromUniqueID_Collection(unsigned int uUniqueID);
    Asura_ServerContainerInstance_Collection *FindFromUniqueID_CollectionOrParent(unsigned int uUniqueID);
    virtual bool ForceOff(); // vtable +0x44
    bool IsForcedOff() const;
    Asura_ServerContainerInstance *GetParent();
    const Asura_ServerContainerInstance_Collection *GetParentCollection() const;
    Asura_ServerContainerInstance_Collection *GetParentCollection();
    virtual void PreStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor); // vtable +0x48
    virtual bool ChangeState(const Asura_Container_InputState &xInputState, Asura_Container_ServerFunctor_NonConst *pxFunctor); // vtable +0x4C
    virtual void PostStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor); // vtable +0x50
    virtual const Asura_Container_InputState &GetInputState() const; // vtable +0x54
    bool IsOff() const;
    static void ReadAllData(Asura_Chunk_Stream &xStream, Asura_ServerContainerInstance *pxInstance, Asura_ServerEntity_Container &xServerEntity);
    static void WriteAllData(Asura_Chunk_Stream &xStream, Asura_ServerContainerInstance *pxInstance);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity); // vtable +0x58
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x5C
    virtual void Traverse(Asura_Container_ServerFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const; // vtable +0x64
    virtual void Traverse(Asura_Container_ServerFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags); // vtable +0x60
    void Traverse(Asura_Container_ServerFunctor &xFunctor) const;
    void Traverse(Asura_Container_ServerFunctor_NonConst &xFunctor);
    virtual bool HasOnParentStateChangeEvent() const; // vtable +0x68
    void DebugRender_Default(Asura_Vector_2 &xTextPosition, const char *szElementName) const;
    void BlockLink(bool bBlock);
    void UnblockLinks();
    void BlockLinkAtRuntime(bool bBlock);
protected:
    /* 0x001C */ Asura_ServerContainerInstance_Collection *m_pxParentCollection;
    /* 0x0020 */ Asura_ServerContainerInstance_Interface &m_xInterface;
    /* 0x0024 */ unsigned int m_uOwnerGuid;
    /* 0x0028 */ float m_fLastActivationTime;
    void WriteHeader(Asura_Chunk_Stream &xStream, unsigned int uSize, unsigned short usVersion) const;
    static unsigned int SkipHeader(Asura_Chunk_Stream &xStream);
    static void SkipAllData(Asura_Chunk_Stream &xStream, int iVersion);
};

// pdbx: 0xE68A, 124 bytes, vtable 0x01961EB8
class Asura_ServerContainerInstance_Collection : public Asura_ServerContainerInstance {
public:
    typedef Asura_ServerContainerInstance PARENT;
    typedef Asura_Container_Collection ContainerType;
    typedef Asura_Collection_Vector<Asura_ServerContainerInstance *> ChildCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > ChildIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > ChildConstIterator;
    typedef Asura_Collection_Vector<Asura_Event::Cache *> EventCacheCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > EventCacheIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > EventCacheConstIterator;
    Asura_ServerContainerInstance_Collection(const Asura_Container_Collection &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual ~Asura_ServerContainerInstance_Collection();
    virtual void Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData);
    virtual void FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int &uNumLeftToWrite) const;
    virtual void FillPhysicsParam(Asura_Container_Create_Stream &xStream) const;
    virtual void FillFloatParam(Asura_Container_Create_Stream &xStream) const;
    virtual void FillForcedOffInstanceParam(Asura_Container_Create_Stream &xStream) const;
    virtual void FillOverrideStates(Asura_Container_Create_Stream &xStream) const;
    virtual void FillSharedMeshCachedData(Asura_Container_Create_Stream &xStream) const;
    virtual bool StorePhysicsParam(const Asura_Physics_Object *pxPhysics);
    virtual void ClampPosition(const Asura_Bounding_Box &xWorldBB);
    virtual void ResetPhysicsParam();
    virtual bool GetPhysicsVelocity(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const;
    virtual const Asura_Container_PosOrientVel *GetStoredPhysicsData() const;
    virtual Asura_ServerContainerInstance *FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID);
    Asura_ServerContainerInstance *FindFromHash(unsigned int uHash);
    virtual void PreStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor);
    virtual bool ChangeState(const Asura_Container_InputState &xInputState, Asura_Container_ServerFunctor_NonConst *pxFunctor);
    virtual void PostStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor);
    void SetInputStateOverride(const Asura_Container_InputStateWithOverride &xNewInputState);
    void SetInputStateOverrideFlags(const Asura_Container_OverrideFlags &);
    void SetInputStateOverrideStickyFlag();
    void ResetInputStateOverride();
    const Asura_Container_OverrideFlags &GetInputStateOverrideFlags() const;
    bool HasInputStateOverrides() const;
    virtual bool ForceOff();
    virtual const Asura_Container_InputState &GetInputState() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_ServerContainerInstance_Health *FindHealth(bool bEnabledOnly);
    bool HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const;
    virtual void Traverse(Asura_Container_ServerFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const;
    virtual void Traverse(Asura_Container_ServerFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags);
    unsigned int GetNumChildren() const;
    Asura_Collection_Vector<Asura_ServerContainerInstance *> &GetChildCollection();
    const Asura_Collection_Vector<Asura_ServerContainerInstance *> &GetChildCollection() const;
    Asura_ServerContainerInstance *GetChild(unsigned int uIndex);
    // match: 0x00EFD810
    const Asura_Container_Collection &GetContainer() const { return static_cast<const Asura_Container_Collection &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    bool HasEvents() const;
    void HandleEvents(Asura_EventContextCollection &xContexts);
    Asura_Collection_Vector<Asura_Event::Cache *> &GetEventCacheCollection();
    const Asura_Collection_Vector<Asura_Event::Cache *> &GetEventCacheCollection() const;
    void OnAnimFinished(const Asura_ClientContainerInstance_Mesh &xMesh);
    virtual bool HasOnParentStateChangeEvent() const;
protected:
    void DeleteAllChildren();
    void DeleteAllEvents();
    void RefreshTraversalFlags();
    /* 0x002C */ Asura_Collection_Vector<Asura_ServerContainerInstance *> m_xChildCollection;
    /* 0x003C */ Asura_Collection_Vector<Asura_Event::Cache *> m_xEventCacheCollection;
    /* 0x004C */ Asura_Container_PosOrientVel *m_pxPosOrientData;
    /* 0x0050 */ Asura_Container_SharedMeshCachedData *m_pxSharedMeshCachedData;
    /* 0x0054 */ Asura_Container_InputState m_xInputState;
    /* 0x0078 */ Asura_Container_OverrideFlags m_xStateOverrideFlags;
};

// pdbx: 0xE735, 48 bytes, vtable 0x019620E0
class Asura_ServerContainerInstance_Health : public Asura_ServerContainerInstance {
public:
    typedef Asura_ServerContainerInstance PARENT;
    typedef Asura_Container_Health ContainerType;
    Asura_ServerContainerInstance_Health(const Asura_Container_Health &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual void Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData);
    virtual void FillFloatParam(Asura_Container_Create_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetHealthPercent() const;
    float GetInitialHealth() const;
    float GetMaxHealth() const;
    float GetHealth() const;
    void SetHealth(float fHealth);
    bool ApplyDamage(float fDamage);
    const Asura_Container_Health &GetContainer() const;
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    void ClampToRange();
    /* 0x002C */ float m_fHealth;
};

// pdbx: 0xE6AA, 76 bytes, vtable 0x019621F8
class Asura_ServerContainerInstance_Mesh : public Asura_ServerContainerInstance {
public:
    typedef Asura_ServerContainerInstance PARENT;
    typedef Asura_Container_Mesh ContainerType;
    Asura_ServerContainerInstance_Mesh(const Asura_Container_Mesh &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual ~Asura_ServerContainerInstance_Mesh();
    virtual void Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData);
    virtual void FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int &uNumLeftToWrite) const;
    virtual void FillPhysicsParam(Asura_Container_Create_Stream &xStream) const;
    virtual void FillFloatParam(Asura_Container_Create_Stream &xStream) const;
    virtual bool StorePhysicsParam(const Asura_Physics_Object *pxPhysics);
    virtual void ClampPosition(const Asura_Bounding_Box &xWorldBB);
    virtual void ResetPhysicsParam();
    virtual bool GetPhysicsVelocity(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const;
    virtual bool GetPhysicsPosition(Asura_Vector_3 &xPosition) const;
    virtual const Asura_Container_PosOrientVel *GetStoredPhysicsData() const;
    virtual bool GetCachedAABB(Asura_Bounding_Box &xAABB) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_Container_Mesh &GetContainer() const;
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    bool IsIgnoreForDamage() const;
    void SetCurrentAnimTimer(float fTimer) const;
    float GetCurrentAnimTimer() const;
protected:
    /* 0x002C */ Asura_Container_PosOrientVel *m_pxPosOrientData;
    /* 0x0030 */ float m_fCurrentAnimTimer;
    /* 0x0034 */ Asura_Bounding_Box m_xRenderAABB;
};

// pdbx: 0xE74B, 48 bytes, vtable 0x01962320
class Asura_ServerContainerInstance_BaseConstraint : public Asura_ServerContainerInstance {
public:
    typedef Asura_ServerContainerInstance PARENT;
    Asura_ServerContainerInstance_BaseConstraint(const Asura_Container_BaseConstraint &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual ~Asura_ServerContainerInstance_BaseConstraint();
    virtual void Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData);
    virtual void FillFloatParam(Asura_Container_Create_Stream &xStream) const;
    const Asura_Container_BaseConstraint &GetContainer() const;
    float GetHealth() const;
    float GetInitialHealth() const;
    void SetHealth(float fHealth);
    virtual void CopyDataFromClientInstance(const Asura_ClientContainerInstance_BaseConstraint *pxClientInstance); // vtable +0x6C
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    /* 0x002C */ float m_fHealth;
};

// pdbx: 0xE762, 52 bytes, vtable 0x01962488
class Asura_ServerContainerInstance_TwoBodyConstraint : public Asura_ServerContainerInstance_BaseConstraint {
public:
    typedef Asura_ServerContainerInstance_BaseConstraint PARENT;
    typedef Asura_Container_TwoBodyConstraint ContainerType;
    Asura_ServerContainerInstance_TwoBodyConstraint(const Asura_Container_TwoBodyConstraint &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual ~Asura_ServerContainerInstance_TwoBodyConstraint();
    const Asura_Container_TwoBodyConstraint &GetContainer() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void CopyDataFromClientInstance(const Asura_ClientContainerInstance_BaseConstraint *pxClientInstance);
    bool GetRelativePosOri(Asura_Container_PosOrient &xBodyA, Asura_Container_PosOrient &xBodyB) const;
protected:
    /* 0x0030 */ Asura_Container_PosOrient *m_pxRelative;
};

// pdbx: 0xE775, 48 bytes, vtable 0x01962718
class Asura_ServerContainerInstance_OneBodyConstraint : public Asura_ServerContainerInstance_BaseConstraint {
public:
    typedef Asura_ServerContainerInstance_BaseConstraint PARENT;
    typedef Asura_Container_OneBodyConstraint ContainerType;
    Asura_ServerContainerInstance_OneBodyConstraint(const Asura_Container_OneBodyConstraint &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    const Asura_Container_OneBodyConstraint &GetContainer() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
};

// pdbx: 0xE788, 44 bytes, vtable 0x019625D0
class Asura_ServerContainerInstance_WaypointBlocker : public Asura_ServerContainerInstance {
public:
    typedef Asura_ServerContainerInstance PARENT;
    typedef Asura_Container_WaypointBlocker ContainerType;
    Asura_ServerContainerInstance_WaypointBlocker(const Asura_Container_WaypointBlocker &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    virtual ~Asura_ServerContainerInstance_WaypointBlocker();
    virtual void Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData);
    const Asura_Container_WaypointBlocker &GetContainer() const;
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
};






















































































































































































































































































































































































































// pdbx: 0xE647, 40 bytes
class Asura_ServerContainerInstance_Interface {
public:
    // match: 0x00E41580
    Asura_ServerContainerInstance_Interface() : m_pxEventContext(NULL), m_pxServerEntity(NULL) {}
private:
    Asura_ServerContainerInstance_Interface(const Asura_ServerContainerInstance_Interface &);
public:
    bool RegisterForHandleEvents(Asura_ServerContainerInstance_Collection &xCollection, bool bIncludeParent, bool bIncludeChildren);
    bool UnregisterForHandleEvents(const Asura_ServerContainerInstance_Collection &xCollection);
    void HandleEvents(Asura_EventContextCollection &xContexts);
    void SetEventContext(Asura_EventContextCollection *pxEventContext);
    Asura_EventContextCollection *GetEventContext();
    void InitialiseEventContext();
    void SetServerEntity(Asura_ServerEntity_Container *pxServerEntity);
    Asura_ServerEntity_Container *GetServerEntity();
    const Asura_ServerEntity_Container *GetServerEntity() const;
    bool RegisterConstraint(Asura_ServerContainerInstance_BaseConstraint &xConstraint);
    bool UnregisterConstraint(const Asura_ServerContainerInstance_BaseConstraint &xConstraint);
    bool HasConstraints() const;
    void TraverseConstraints(Asura_Container_ServerFunctor &xFunctor) const;
    void TraverseConstraints(Asura_Container_ServerFunctor_NonConst &xFunctor);
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > HandleEventInstanceCollection;
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > ConstraintInstanceCollection;
private:
    /* 0x0000 */ Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xHandleEventInstances;
    /* 0x0010 */ Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xConstraintInstances;
    /* 0x0020 */ Asura_EventContextCollection *m_pxEventContext;
    /* 0x0024 */ Asura_ServerEntity_Container *m_pxServerEntity;
    Asura_ServerContainerInstance_Interface &operator=(const Asura_ServerContainerInstance_Interface &);
};

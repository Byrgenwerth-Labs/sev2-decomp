#pragma once

#include "Collections/Asura_Collection_Vector.h"

class Asura_Bounding_Box;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_OBB;
class Asura_Physics_Broadphase_Entry;
class Asura_Physics_Ragdoll;
class Asura_Physics_RigidBodyInstance;

// pdbx: 0x590C, 1 bytes
class Asura_Physics_Broadphase_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static void DebugRender();
    static void AddConsoleCmdsAndVars();
    static bool DoesBoundingBoxIntersectObjects(const Asura_Bounding_Box &xAABB, const int iHandleOfObjectToIgnore, const bool bIgnoreDynamic, const bool bIgnoreStatic);
    static bool DoesBoundingBoxIntersectObjects(const Asura_OBB &xOBB, const int iHandleOfObjectToIgnore, const bool bIgnoreDynamic, const bool bIgnoreStatic);
    // match: 0x010F99A0
    static void NotifyOfChangeToStaticObjects() { s_bStaticObjectsChanged = true; }
    static void ResetStaticBroadphase();
    static void ResetExternalControlBroadphase();
    static void ResetDynamicBroadphase();
    static void ResetRagdollBroadphase();
    // match: 0x010D9640
    static bool IsDynamicBroadphaseValid() { return s_bIsDynamicBroadphaseValid; }
    // match: 0x010D0A50
    static void SetDynamicBroadphaseAsValid() { s_bIsDynamicBroadphaseValid = true; }
    // match: 0x010D0A90
    static void SetDynamicBroadphaseAsInvalid() { s_bIsDynamicBroadphaseValid = false; }
    static void AddObjectToStaticBroadphase(Asura_Physics_Ragdoll *pxInstance, const bool bMakePairings);
    static void AddObjectToStaticBroadphase(Asura_Physics_RigidBodyInstance *pxInstance, const bool bMakePairings, const bool bRememberObject);
    static void AddObjectToDynamicBroadphase(Asura_Physics_Ragdoll *pxInstance, const bool bMakePairings);
    static void AddObjectToDynamicBroadphase(Asura_Physics_RigidBodyInstance *pxInstance, const bool bMakePairings, const bool bRememberObject);
    static void AddObjectToExternalControlBroadphase(Asura_Physics_Ragdoll *pxInstance, const bool bMakePairings);
    static void AddObjectToExternalControlBroadphase(Asura_Physics_RigidBodyInstance *pxInstance, const bool bMakePairings, const bool bRememberObject);
    static void UpdateIfStaticObjectsHaveChanged();
private:
    static bool s_bIsDynamicBroadphaseValid;
    static bool s_bStaticObjectsChanged;
    static unsigned int s_uDebugRenderCategory;
};

// pdbx: 0x5920, 4 bytes
class Asura_Physics_Broadphase_Query {
public:
    Asura_Physics_Broadphase_Query();
    ~Asura_Physics_Broadphase_Query();
    void Reset();
    void MakeQuery(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstStatics, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics);
    void MakeQuery_StandardActorMovement(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics);
    // match: 0x00D89970
    const Asura_Physics_Broadphase_Entry *GetFirstEntry() const { return m_pxFirstEntry; }
    void AddEntry(Asura_Physics_RigidBodyInstance *pxInstance);
private:
    void MakeQuery_InvalidDynamicBroadphase(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics);
    void MakeQuery_ValidDynamicBroadphase(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics);
    /* 0x0000 */ Asura_Physics_Broadphase_Entry *m_pxFirstEntry;
};
// pdbx: 0x5930, 8 bytes
class Asura_Physics_Broadphase_Entry {
public:
    static Asura_Physics_Broadphase_Entry *Create(Asura_Physics_RigidBodyInstance *pxInstance, Asura_Physics_Broadphase_Entry *pxNextEntry);
    static void Destroy(const Asura_Physics_Broadphase_Entry *pxEntry);
    // match: 0x00D899B0
    Asura_Physics_RigidBodyInstance *GetInstance() const { return m_pxInstance; }
    // match: 0x00D899F0
    const Asura_Physics_Broadphase_Entry *GetNextEntry() const { return m_pxNextEntry; }
    static void RemoveEntriesByType(Asura_Physics_Broadphase_Entry **ppxFirstEntry, bool bExternalControl, bool bActors, bool bDynamics);
private:
    // match: 0x010D9D00
    Asura_Physics_Broadphase_Entry() {}
    // match: 0x010D9F60
    ~Asura_Physics_Broadphase_Entry() {}
    /* 0x0000 */ Asura_Physics_RigidBodyInstance *m_pxInstance;
    /* 0x0004 */ Asura_Physics_Broadphase_Entry *m_pxNextEntry;
};
// pdbx: 0x59CD, 16 bytes
class Asura_Ragdoll_Broadphase_Query {
public:
    Asura_Ragdoll_Broadphase_Query();
    ~Asura_Ragdoll_Broadphase_Query();
    void Reset();
    void MakeQuery(const Asura_Bounding_Box &xBroadphaseAABB);
    // match: 0x00EB9680
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Physics_Ragdoll *> > GetIterator() { return m_xRagdollVector.GetBegin(); }
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Physics_Ragdoll *> > GetIterator() const;
private:
    /* 0x0000 */ Asura_Collection_Vector<Asura_Physics_Ragdoll *> m_xRagdollVector;
};
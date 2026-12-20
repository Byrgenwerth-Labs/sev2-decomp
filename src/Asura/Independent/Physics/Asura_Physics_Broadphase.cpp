#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_SpatialHash.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Core/Asura_MempoolFactory_Template.h"
#include "Rendering/Asura_Primitive_Render.h"

// data: 0x01BCF730
bool Asura_Physics_Broadphase_System::s_bIsDynamicBroadphaseValid = false;
// data: 0x01BCF731
bool Asura_Physics_Broadphase_System::s_bStaticObjectsChanged = false;
// data: 0x01BCF734
unsigned int Asura_Physics_Broadphase_System::s_uDebugRenderCategory = 0;

// data: 0x01BCF738
static Asura_Physics_SpatialHash<Asura_Physics_RigidBodyInstance> g_xDynamicObjects_SpatialHash;
// data: 0x01BCFF50
static Asura_Physics_SpatialHash<Asura_Physics_RigidBodyInstance> g_xStaticObjects_SpatialHash;
// data: 0x01BD0768
static Asura_Physics_SpatialHash<Asura_Physics_RigidBodyInstance> g_xExternalObjects_SpatialHash;







// match: 0x010D8B50
// Asura_Physics_Broadphase_System::AddConsoleCmdsAndVars
void Asura_Physics_Broadphase_System::AddConsoleCmdsAndVars()
{


}
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::Initialise is line 47, but line 44 is the first free one
// match: 0x010D8B80
// Asura_Physics_Broadphase_System::Initialise
void Asura_Physics_Broadphase_System::Initialise()
{
    Asura_Physics_Broadphase_System::s_bStaticObjectsChanged = true;
    Asura_Physics_Broadphase_System::s_uDebugRenderCategory = Asura_Primitive_Render::RegisterCategory("Physics.Broadphase", false);
} // pdbx: the closing brace's line entry is line 51
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::Shutdown is line 54, but line 52 is the first free one
// match: 0x010D8BE0
// Asura_Physics_Broadphase_System::Shutdown
void Asura_Physics_Broadphase_System::Shutdown()
{
} // pdbx: the closing brace's line entry is line 56
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::Reset is line 59, but line 58 is the first free one
// match: 0x010D8C10
// Asura_Physics_Broadphase_System::Reset
void Asura_Physics_Broadphase_System::Reset()
{
    g_xDynamicObjects_SpatialHash.ResetBetweenLevels();
    g_xStaticObjects_SpatialHash.ResetBetweenLevels();
    g_xExternalObjects_SpatialHash.ResetBetweenLevels();
    Asura_Physics_Broadphase_System::s_bStaticObjectsChanged = true;
} // pdbx: the closing brace's line entry is line 65
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::Update is line 68, but line 68 is the first free one
// match: 0x010D8C80
// Asura_Physics_Broadphase_System::Update
void Asura_Physics_Broadphase_System::Update()
{
} // pdbx: the closing brace's line entry is line 69
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects is line 73, but line 74 is the first free one
// match: 0x010D8CB0
// Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects
bool Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects(const Asura_Bounding_Box &xAABB, const int iHandleOfObjectToIgnore, const bool bIgnoreDynamic, const bool bIgnoreStatic)
{
    Asura_OBB xOBB(xAABB);
    if (!bIgnoreStatic) {
        Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged();
        if (g_xStaticObjects_SpatialHash.DoesOBBIntersectAnyObjects(xOBB, iHandleOfObjectToIgnore)) {
            return true;
        }
    }
    if (!bIgnoreDynamic && g_xDynamicObjects_SpatialHash.DoesOBBIntersectAnyObjects(xOBB, iHandleOfObjectToIgnore)) {
        return true;
    }
    if (!bIgnoreDynamic && g_xExternalObjects_SpatialHash.DoesOBBIntersectAnyObjects(xOBB, iHandleOfObjectToIgnore)) {
        return true;
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects is line 101, but line 98 is the first free one
// match: 0x010D8DD0
// Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects
bool Asura_Physics_Broadphase_System::DoesBoundingBoxIntersectObjects(const Asura_OBB &xOBB, const int iHandleOfObjectToIgnore, const bool bIgnoreDynamic, const bool bIgnoreStatic)
{
    if (!bIgnoreStatic) {
        Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged();
        if (g_xStaticObjects_SpatialHash.DoesOBBIntersectAnyObjects(xOBB, iHandleOfObjectToIgnore)) {

            return true;
        }
    }

    if (!bIgnoreDynamic) {
        if (g_xDynamicObjects_SpatialHash.DoesOBBIntersectAnyObjects(xOBB, iHandleOfObjectToIgnore)) {
            return true;
        }
    }

    if (!bIgnoreDynamic) {
        if (g_xExternalObjects_SpatialHash.DoesOBBIntersectAnyObjects(xOBB, iHandleOfObjectToIgnore)) {
            return true;
        }
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::ResetStaticBroadphase is line 127, but line 124 is the first free one
// match: 0x010D8EB0
// Asura_Physics_Broadphase_System::ResetStaticBroadphase
void Asura_Physics_Broadphase_System::ResetStaticBroadphase()
{
    g_xStaticObjects_SpatialHash.ResetBetweenLevels();
} // pdbx: the closing brace's line entry is line 129
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::ResetExternalControlBroadphase is line 132, but line 131 is the first free one
// match: 0x010D8F00
// Asura_Physics_Broadphase_System::ResetExternalControlBroadphase
void Asura_Physics_Broadphase_System::ResetExternalControlBroadphase()
{
    g_xExternalObjects_SpatialHash.ResetBetweenLevels();
} // pdbx: the closing brace's line entry is line 134
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::ResetDynamicBroadphase is line 137, but line 138 is the first free one
// match: 0x010D8F50
// Asura_Physics_Broadphase_System::ResetDynamicBroadphase
void Asura_Physics_Broadphase_System::ResetDynamicBroadphase()
{
    g_xDynamicObjects_SpatialHash.ResetBetweenLevels();
    Asura_Physics_Broadphase_System::SetDynamicBroadphaseAsInvalid();
} // pdbx: the closing brace's line entry is line 141
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::ResetRagdollBroadphase is line 144, but line 146 is the first free one
// match: 0x010D8FB0
// Asura_Physics_Broadphase_System::ResetRagdollBroadphase
void Asura_Physics_Broadphase_System::ResetRagdollBroadphase()
{
} // pdbx: the closing brace's line entry is line 146
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase is line 149, but line 152 is the first free one
// match: 0x010D8FE0
// Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase
void Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase(Asura_Physics_Ragdoll *pxInstance, const bool bMakePairings)
{
    g_xStaticObjects_SpatialHash.AddObject<Asura_Physics_Ragdoll>(pxInstance, pxInstance->GetBroadphaseAABB(), bMakePairings, false);
} // pdbx: the closing brace's line entry is line 151
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase is line 154, but line 159 is the first free one
// match: 0x010D9050
// Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase
void Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase(Asura_Physics_Ragdoll *pxInstance, const bool bMakePairings)
{
    g_xDynamicObjects_SpatialHash.AddObject<Asura_Physics_Ragdoll>(pxInstance, pxInstance->GetBroadphaseAABB(), bMakePairings, false);
} // pdbx: the closing brace's line entry is line 156
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase is line 159, but line 166 is the first free one
// match: 0x010D90C0
// Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase
void Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase(Asura_Physics_Ragdoll *pxInstance, const bool bMakePairings)
{
    g_xExternalObjects_SpatialHash.AddObject<Asura_Physics_Ragdoll>(pxInstance, pxInstance->GetBroadphaseAABB(), bMakePairings, false);
} // pdbx: the closing brace's line entry is line 161
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase is line 170, but line 173 is the first free one
// match: 0x010D9130
// Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase
void Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase(Asura_Physics_RigidBodyInstance *pxInstance, const bool bMakePairings, const bool bRememberObject)
{
    g_xStaticObjects_SpatialHash.AddObject<Asura_Physics_RigidBodyInstance>(pxInstance, pxInstance->GetBroadphaseAABB(), bMakePairings, bRememberObject);
} // pdbx: the closing brace's line entry is line 172
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase is line 175, but line 180 is the first free one
// match: 0x010D91A0
// Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase
void Asura_Physics_Broadphase_System::AddObjectToDynamicBroadphase(Asura_Physics_RigidBodyInstance *pxInstance, const bool bMakePairings, const bool bRememberObject)
{
    g_xDynamicObjects_SpatialHash.AddObject<Asura_Physics_RigidBodyInstance>(pxInstance, pxInstance->GetBroadphaseAABB(), bMakePairings, bRememberObject);
} // pdbx: the closing brace's line entry is line 177
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase is line 180, but line 187 is the first free one
// match: 0x010D9210
// Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase
void Asura_Physics_Broadphase_System::AddObjectToExternalControlBroadphase(Asura_Physics_RigidBodyInstance *pxInstance, const bool bMakePairings, const bool bRememberObject)
{
    g_xExternalObjects_SpatialHash.AddObject<Asura_Physics_RigidBodyInstance>(pxInstance, pxInstance->GetBroadphaseAABB(), bMakePairings, bRememberObject);
} // pdbx: the closing brace's line entry is line 182
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::DebugRender is line 191, but line 194 is the first free one
// match: 0x010D9280
// Asura_Physics_Broadphase_System::DebugRender
void Asura_Physics_Broadphase_System::DebugRender()
{
    if (Asura_Primitive_Render::IsCategoryActive(Asura_Physics_Broadphase_System::s_uDebugRenderCategory)) {
        Asura_Primitive_Render::SetRenderParams(0.0f, Asura_Physics_Broadphase_System::s_uDebugRenderCategory, false);
    }
} // pdbx: the closing brace's line entry is line 196
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged is line 199, but line 203 is the first free one





// match: 0x010D9300
// Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged
void Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged()
{
    Asura_Physics_RigidBodyInstance *pxInstance;
    if (Asura_Physics_Broadphase_System::s_bStaticObjectsChanged) {
        Asura_Physics_Broadphase_System::s_bStaticObjectsChanged = false;
        Asura_Physics_Broadphase_System::ResetStaticBroadphase();
        pxInstance = Asura_Physics_RigidBodyInstance::GetStaticList();
        for (; pxInstance != NULL; pxInstance = pxInstance->GetNextInstance()) {





            ASURA_ASSERT(!(pxInstance->GetObjectCollisionReportList()), "Code bug: orphaned object collision report");
            if (pxInstance->IsMeshDefinitionInvalid()) {
                continue;
            }
            if (pxInstance->IsIgnore()) {
                continue;
            }
            Asura_Physics_Broadphase_System::AddObjectToStaticBroadphase(pxInstance, false, true);
        }
    }
} // pdbx: the closing brace's line entry is line 222
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::Asura_Physics_Broadphase_Query is line 230, but line 226 is the first free one
// match: 0x010D9440
// Asura_Physics_Broadphase_Query::Asura_Physics_Broadphase_Query
Asura_Physics_Broadphase_Query::Asura_Physics_Broadphase_Query()
    : m_pxFirstEntry(NULL)
{
} // pdbx: the closing brace's line entry is line 231
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::~Asura_Physics_Broadphase_Query is line 234, but line 233 is the first free one
// match: 0x010D9490
// Asura_Physics_Broadphase_Query::~Asura_Physics_Broadphase_Query
Asura_Physics_Broadphase_Query::~Asura_Physics_Broadphase_Query()
{
    Reset();
} // pdbx: the closing brace's line entry is line 236
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::Reset is line 239, but line 240 is the first free one
// match: 0x010D94E0
// Asura_Physics_Broadphase_Query::Reset
void Asura_Physics_Broadphase_Query::Reset()
{
    const Asura_Physics_Broadphase_Entry *pxEntry;
    const Asura_Physics_Broadphase_Entry *pxNext;
    pxEntry = m_pxFirstEntry;
    while (pxEntry != NULL) {
        pxNext = pxEntry->GetNextEntry();
        Asura_Physics_Broadphase_Entry::Destroy(pxEntry);
        pxEntry = pxNext;
    }
    m_pxFirstEntry = NULL;
} // pdbx: the closing brace's line entry is line 252
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::MakeQuery is line 256, but line 255 is the first free one
// match: 0x010D9570
// Asura_Physics_Broadphase_Query::MakeQuery
void Asura_Physics_Broadphase_Query::MakeQuery(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstStatics, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics)
{
    Reset();
    if (bTestAgainstStatics) {
        Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged();
        g_xStaticObjects_SpatialHash.BroadphaseQuery(xBroadphaseAABB, this);
    }

    if (Asura_Physics_Broadphase_System::IsDynamicBroadphaseValid()) {

        MakeQuery_ValidDynamicBroadphase(xBroadphaseAABB, bTestAgainstExternalControl, bTestAgainstActors, bTestAgainstDynamics);

        return;
    }
    MakeQuery_InvalidDynamicBroadphase(xBroadphaseAABB, bTestAgainstExternalControl, bTestAgainstActors, bTestAgainstDynamics);

}

// match: 0x010D9680
void Asura_Physics_Broadphase_Query::MakeQuery_StandardActorMovement(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics)
{
    Reset();
    if (bTestAgainstExternalControl) {
        g_xExternalObjects_SpatialHash.BroadphaseQuery(xBroadphaseAABB, this);
    }
    Asura_Physics_Broadphase_System::UpdateIfStaticObjectsHaveChanged();
    g_xStaticObjects_SpatialHash.BroadphaseQuery(xBroadphaseAABB, this);
    if (bTestAgainstActors || bTestAgainstDynamics) {
        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance()) {
            if (pxInstance->IsIgnore()) {
                continue;
            }
            if (pxInstance->GetIgnoreDynamicObjects()) {
                continue;
            }
            const bool bActor = pxInstance->IsActor();
            if (bActor) {
                if (!bTestAgainstActors) {
                    continue;
                }
            } else {
                if (!bTestAgainstDynamics || !pxInstance->GetActorsDontPushMe()) {
                    continue;
                }
            }
            if (pxInstance->GetBroadphaseAABB().Intersects(xBroadphaseAABB)) {
                AddEntry(pxInstance);
            }
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::AddEntry is line 326, but line 326 is the first free one
// match: 0x010D98A0
// Asura_Physics_Broadphase_Query::AddEntry
void Asura_Physics_Broadphase_Query::AddEntry(Asura_Physics_RigidBodyInstance *pxInstance)
{
    const Asura_Physics_Broadphase_Entry *pxEntry;
    Asura_Physics_Broadphase_Entry *pxNewEntry;
    pxEntry = m_pxFirstEntry;
    for (; pxEntry != NULL; pxEntry = pxEntry->GetNextEntry()) {
        if (pxEntry->GetInstance() == pxInstance) {
            return;
        }
    }
    pxNewEntry = Asura_Physics_Broadphase_Entry::Create(pxInstance, m_pxFirstEntry);
    m_pxFirstEntry = pxNewEntry;
} // pdbx: the closing brace's line entry is line 337
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::MakeQuery_InvalidDynamicBroadphase is line 342, but line 342 is the first free one
// match: 0x010D9950
// Asura_Physics_Broadphase_Query::MakeQuery_InvalidDynamicBroadphase
void Asura_Physics_Broadphase_Query::MakeQuery_InvalidDynamicBroadphase(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics)
{
    if (bTestAgainstExternalControl) {
        g_xExternalObjects_SpatialHash.BroadphaseQuery(xBroadphaseAABB, this);
    }

    if (bTestAgainstActors && bTestAgainstDynamics) {
        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance()) {
            if (pxInstance->IsIgnore()) {
                continue;
            }
            if (pxInstance->GetBroadphaseAABB().Intersects(xBroadphaseAABB)) {
                AddEntry(pxInstance);
            }
        }
        return;
    }
    if (bTestAgainstDynamics) {
        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance()) {
            if (pxInstance->IsActor()) {
                continue;
            }
            if (pxInstance->IsIgnore()) {
                continue;
            }
            if (pxInstance->GetBroadphaseAABB().Intersects(xBroadphaseAABB)) {
                AddEntry(pxInstance);
            }
        }
        return;
    }
    if (bTestAgainstActors) {
        for (Asura_Physics_RigidBodyInstance *pxInstance = Asura_Physics_RigidBodyInstance::GetDynamicList(); pxInstance != NULL; pxInstance = pxInstance->GetNextInstance()) {
            if (!pxInstance->IsActor()) {
                continue;
            }
            if (pxInstance->IsIgnore()) {
                continue;
            }
            if (pxInstance->GetBroadphaseAABB().Intersects(xBroadphaseAABB)) {
                AddEntry(pxInstance);
            }
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Query::MakeQuery_ValidDynamicBroadphase is line 398, but line 399 is the first free one
// match: 0x010D9B60
void Asura_Physics_Broadphase_Query::MakeQuery_ValidDynamicBroadphase(const Asura_Bounding_Box &xBroadphaseAABB, bool bTestAgainstExternalControl, bool bTestAgainstActors, bool bTestAgainstDynamics)
{
    if (bTestAgainstDynamics || bTestAgainstActors) {
        g_xDynamicObjects_SpatialHash.BroadphaseQuery(xBroadphaseAABB, this);
        Asura_Physics_Broadphase_Entry::RemoveEntriesByType(&m_pxFirstEntry, !bTestAgainstExternalControl, !bTestAgainstActors, !bTestAgainstDynamics);
    }
    if (bTestAgainstExternalControl) {
        g_xExternalObjects_SpatialHash.BroadphaseQuery(xBroadphaseAABB, this);
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_Broadphase_Entry::Create is line 417, but line 414 is the first free one


































// match: 0x010D9C40
Asura_Physics_Broadphase_Entry *Asura_Physics_Broadphase_Entry::Create(Asura_Physics_RigidBodyInstance *pxInstance, Asura_Physics_Broadphase_Entry *pxNextEntry) {
    Asura_Physics_Broadphase_Entry *pxEntry = new Asura_Physics_Broadphase_Entry;
    pxEntry->m_pxInstance = pxInstance;
    pxEntry->m_pxNextEntry = pxNextEntry;
    return pxEntry;
} // pdbx: the closing brace's line entry is line 424
// match: 0x010D9D40
void Asura_Physics_Broadphase_Entry::RemoveEntriesByType(Asura_Physics_Broadphase_Entry **ppxFirstEntry, bool bExternalControl, bool bActors, bool bDynamics)
{
    if (bExternalControl || bActors || bDynamics) {
        Asura_Physics_Broadphase_Entry **ppxCurrent = ppxFirstEntry;
        while (*ppxCurrent != NULL) {
            Asura_Physics_RigidBodyInstance *pxInstance = (*ppxCurrent)->GetInstance();
            if ((bActors && pxInstance->IsActor()) || (bDynamics && pxInstance->IsDynamic()) || (bExternalControl && pxInstance->IsExternallyControlled())) {
                Asura_Physics_Broadphase_Entry *pxEraseTarget = *ppxCurrent;
                *ppxCurrent = (*ppxCurrent)->m_pxNextEntry;
                Asura_Physics_Broadphase_Entry::Destroy(pxEraseTarget);
            } else {
                ppxCurrent = &(*ppxCurrent)->m_pxNextEntry;
            }
        }
    }
}

// match: 0x010D9E60
void Asura_Physics_Broadphase_Entry::Destroy(const Asura_Physics_Broadphase_Entry *pxEntry)
{
    delete pxEntry;
}
// pdbx: overlap: the first line entry of Asura_Ragdoll_Broadphase_Query::Asura_Ragdoll_Broadphase_Query is line 469, but line 474 is the first free one
// match: 0x010D9FA0
// Asura_Ragdoll_Broadphase_Query::Asura_Ragdoll_Broadphase_Query
Asura_Ragdoll_Broadphase_Query::Asura_Ragdoll_Broadphase_Query()
    : m_xRagdollVector(10u, NULL)
{
} // pdbx: the closing brace's line entry is line 471
// pdbx: overlap: the first line entry of Asura_Ragdoll_Broadphase_Query::~Asura_Ragdoll_Broadphase_Query is line 474, but line 481 is the first free one
// match: 0x010DA000
// Asura_Ragdoll_Broadphase_Query::~Asura_Ragdoll_Broadphase_Query
Asura_Ragdoll_Broadphase_Query::~Asura_Ragdoll_Broadphase_Query()
{
    Reset();
} // pdbx: the closing brace's line entry is line 476
// pdbx: overlap: the first line entry of Asura_Ragdoll_Broadphase_Query::Reset is line 479, but line 488 is the first free one
// match: 0x010DA060
// Asura_Ragdoll_Broadphase_Query::Reset
void Asura_Ragdoll_Broadphase_Query::Reset()
{
    m_xRagdollVector.Clear();
} // pdbx: the closing brace's line entry is line 481
// pdbx: overlap: the first line entry of Asura_Ragdoll_Broadphase_Query::MakeQuery is line 484, but line 495 is the first free one
// match: 0x010DA0B0
void Asura_Ragdoll_Broadphase_Query::MakeQuery(const Asura_Bounding_Box &xBroadphaseAABB)
{
    Reset();
    Asura_TrackingHandlePool_Iterator<Asura_Physics_Ragdoll> xIterator = Asura_Physics_Ragdoll_System::s_xFactory.GetPool()->GetIterator();
    for (xIterator.Begin(); !xIterator.End(); xIterator.Next()) {
        Asura_Physics_Ragdoll *pxRagdoll = xIterator.GetCurrentPointer();
        const Asura_Bounding_Box &xRagdollAABB = pxRagdoll->GetBoundingBox();
        if (xRagdollAABB.Intersects(xBroadphaseAABB)) {
            if (m_xRagdollVector.IsFull()) {
                m_xRagdollVector.Reserve(m_xRagdollVector.GetSize() + 10);
            }
            m_xRagdollVector.PushBack(pxRagdoll);
        }
    }
}

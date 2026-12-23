#pragma once

#include "ProjectSettings/Asura_PhysicsConfiguration.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_Island.h"
#include "Physics/Asura_Physics_Pairing.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_RigidBody.h"

template <typename T>
class Asura_Physics_SpatialHash_Entry {
public:
    // match: 0x010DD320
    Asura_Physics_SpatialHash_Entry(T *const pxData, const unsigned int uHash, Asura_Physics_SpatialHash_Entry<T> *const pxNextEntry)
        : m_pxData(pxData), m_uHash(uHash), m_pxNextEntry(pxNextEntry) {}
    // match: 0x010DD380
    ~Asura_Physics_SpatialHash_Entry() {}
    // match: 0x010DB0B0
    T *GetData() const { return m_pxData; }
    // match: 0x010DD520
    template <typename U>
    bool Contains(const U *const pxData) const { return false; }
    // match: 0x010DCD20
    bool Contains(const T *const pxData) const { return pxData == m_pxData; }
    Asura_OBB CreateOBB() const;
    // match: 0x010DB0F0
    const Asura_Bounding_Box &GetBroadphaseAABB() const { return m_pxData->GetBroadphaseAABB(); }
    // match: 0x010DB150
    bool IsIgnore() const { return m_pxData->IsIgnore(); }
    bool IsExternallyControlled() const;
    bool HasHandle(const int uHandle) const;
    // match: 0x010DB1B0
    unsigned int GetHashID() const { return m_uHash; }
    // match: 0x010DB1F0
    Asura_Physics_SpatialHash_Entry<T> *GetNext() const { return m_pxNextEntry; }
private:
    /* 0x0000 */ T *m_pxData;
    /* 0x0004 */ unsigned int m_uHash;
    /* 0x0008 */ Asura_Physics_SpatialHash_Entry<T> *m_pxNextEntry;
};

// match: 0x010D8A50
template <>
Asura_OBB Asura_Physics_SpatialHash_Entry<Asura_Physics_Ragdoll>::CreateOBB() const
{
    return Asura_OBB(m_pxData->GetBroadphaseAABB());
}

// match: 0x010D8AC0
template <>
inline Asura_OBB Asura_Physics_SpatialHash_Entry<Asura_Physics_RigidBodyInstance>::CreateOBB() const
{
    return Asura_OBB(m_pxData->GetHalfExtents(), m_pxData->GetCollisionMeshCentre(), m_pxData->GetOrientation());
}

// match: 0x010DAA70
template <>
inline bool Asura_Physics_SpatialHash_Entry<Asura_Physics_RigidBodyInstance>::HasHandle(const int uHandle) const
{
    return m_pxData->GetHandle() == uHandle;
}

template <typename T>
class Asura_Physics_SpatialHash {
    static const unsigned int uHASH_ENTRIES = 511;
    typedef Asura_Physics_SpatialHash_Entry<T> EntryType;
public:
    // match: 0x010DDA40
    Asura_Physics_SpatialHash()
    {
        for (unsigned int u = 0; u < uHASH_ENTRIES; u++)
        {
            m_apxFirstNodes[u] = NULL;
        }
        m_pxBigObjectList = NULL;
        m_pxSmallObjectList = NULL;
        

































m_pucBuffer = new unsigned char[ASURA_PHYSICS_SPATIALHASHSIZE];
        m_pucFreeMem = m_pucBuffer;
        m_fLargestObjectExtent = 0.0f;
        m_fBestGuessSpatialHashScale = 0.125f;
    }

    // match: 0x010DB230
    void Reset()
    {
        for (unsigned int u = 0; u < uHASH_ENTRIES; u++)
        {
            m_apxFirstNodes[u] = NULL;
        }
        m_pxBigObjectList = NULL;
        m_pxSmallObjectList = NULL;
        m_pucFreeMem = m_pucBuffer;
        if (m_fLargestObjectExtent != 0.0f)
        {
            m_fBestGuessSpatialHashScale = 1.0f / (m_fLargestObjectExtent);    // the parentheses give the load order
        }
        else
        {
            m_fBestGuessSpatialHashScale = 0.125f;
        }
        m_fLargestObjectExtent = 0.0f;
    }

    // match: 0x010DA250
    void ResetBetweenLevels()
    {
        m_fLargestObjectExtent = 0.0f;
        Reset();
    }

    // match: 0x010DDB60
    ~Asura_Physics_SpatialHash()
    {
        delete[] m_pucBuffer;
    }
    // match: 0x010DC8A0
    template <typename U>
    void AddObjectToList(U *const pxInstance, bool bMakePairings, bool bBigObject, bool bRememberObject)
    {
        if (bMakePairings) {
            {
                EntryType *pxNode = m_pxBigObjectList;
                while (pxNode != NULL) {
                    ReportCollision(pxInstance, pxNode);
                    pxNode = pxNode->GetNext();
                }
            }
            if (bBigObject)
            {
                EntryType *pxNode = m_pxSmallObjectList;
                while (pxNode != NULL)
                {
                    ReportCollision(pxInstance, pxNode);
                    pxNode = pxNode->GetNext();
                }
            }
        }
        if (bRememberObject)
        {
            AddMatchingTypeToList(pxInstance, bBigObject ? m_pxBigObjectList : m_pxSmallObjectList, 0);
        }
    }
    // match: 0x010DC750
    template <typename U>
    void AddObjectWithHash(const unsigned int uHash, U *const pxInstance, const bool bMakePairings, const bool bAddObjectToHash)
    {
        unsigned int uHashEntry = uHash % uHASH_ENTRIES;
        EntryType *pxNode = m_apxFirstNodes[uHashEntry];
        if (pxNode != NULL)
        {
            if (bMakePairings)
            {
                while (pxNode != NULL)
                {
                    if (pxNode->GetHashID() == uHash)
                    {
                        if (pxNode->Contains(pxInstance))
                        {
                            return;
                        }
                        ReportCollision(pxInstance, pxNode);
                    }
                    pxNode = pxNode->GetNext();
                }
            }
            else
            {
                while (pxNode != NULL)
                {
                    if (pxNode->GetHashID() == uHash)
                    {
                        if (pxNode->Contains(pxInstance))
                        {
                            return;
                        }
                    }
                    pxNode = pxNode->GetNext();
                }
            }
        }
        if (pxNode == NULL && bAddObjectToHash)
        {
            AddMatchingTypeToList(pxInstance, m_apxFirstNodes[uHashEntry], uHash);
        }
    }
    // match: 0x010DB970
    template <typename U>
    void AddObject(U *const pxInstance, const Asura_Bounding_Box &xBoundingBox, const bool bMakePairings, const bool bRememberObject)
    {
        Asura_Vector_3 xExtents = xBoundingBox.CalculateExtents();
        const float fMaxDimension = Asura_Maths::Max<float>(Asura_Maths::Max<float>(xExtents.GetX(), xExtents.GetY()), xExtents.GetZ());
        if (fMaxDimension > 257.0f || xExtents.AnyComponentIsNaN())
        {
            





































ASURA_ASSERTF(false, "Very large object (max edge length %.02f metres) being added to Physics spatial hash. This is either a huge object and/or an object moving insanely fast. Entity guid is %d.", Asura_Maths::FtoD(fMaxDimension), pxInstance->GetAssociatedEntityGuid());
            return;
        }
        m_fLargestObjectExtent = Asura_Maths::Max<float>(fMaxDimension, m_fLargestObjectExtent);
        int iMinX = Asura_Maths::FloatToInt(xBoundingBox.MinX * m_fBestGuessSpatialHashScale);
        int iMinY = Asura_Maths::FloatToInt(xBoundingBox.MinY * m_fBestGuessSpatialHashScale);
        int iMinZ = Asura_Maths::FloatToInt(xBoundingBox.MinZ * m_fBestGuessSpatialHashScale);
        int iMaxX = Asura_Maths::FloatToInt(xBoundingBox.MaxX * m_fBestGuessSpatialHashScale);
        int iMaxY = Asura_Maths::FloatToInt(xBoundingBox.MaxY * m_fBestGuessSpatialHashScale);
        int iMaxZ = Asura_Maths::FloatToInt(xBoundingBox.MaxZ * m_fBestGuessSpatialHashScale);
        int iNumberOfEntries = (iMaxX - iMinX + 1) * (iMaxY - iMinY + 1) * (iMaxZ - iMinZ + 1);
        bool bAddToSpatialHashes = (iNumberOfEntries <= 16);
        if (bAddToSpatialHashes)
        {
            for (int iX = iMinX; iX <= iMaxX; iX++)
            {
                for (int iY = iMinY; iY <= iMaxY; iY++)
                {
                    for (int iZ = iMinZ; iZ <= iMaxZ; iZ++)
                    {
                        unsigned int uHash = GetHash(iX, iY, iZ);
                        AddObjectWithHash(uHash, pxInstance, bMakePairings, bRememberObject);
                    }
                }
            }
        }
        bool bBigObject = !bAddToSpatialHashes;
        AddObjectToList(pxInstance, bMakePairings, bBigObject, bRememberObject);
    }

    // match: 0x010DB350
    bool TestForIntersection(const unsigned int uHash, const Asura_OBB &xOBB, int iHandleToIgnore)
    {
        unsigned int uHashEntry = uHash % uHASH_ENTRIES;
        for (EntryType *pxNode = m_apxFirstNodes[uHashEntry]; pxNode != NULL; pxNode = pxNode->GetNext())
        {
            if (pxNode->GetHashID() == uHash)
            {
                if (pxNode->HasHandle(iHandleToIgnore))
                {
                    continue;
                }
                if (pxNode->IsIgnore())
                {
                    continue;
                }
                if (pxNode->CreateOBB().Intersects(xOBB))
                {
                    return true;
                }
            }
        }
        return false;
    }
    // match: 0x010DA2C0
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    bool DoesOBBIntersectAnyObjects(const Asura_OBB &xOBB, int iHandleToIgnore)
    {
        Asura_Bounding_Box xAABB;
        xOBB.CalculateEnclosingAABB(xAABB);
        Asura_Vector_3 xExtents = xAABB.CalculateExtents();
        const float fMaxDimension = Asura_Maths::Max<float>(Asura_Maths::Max<float>(xExtents.GetX(), xExtents.GetY()), xExtents.GetZ());
        if (fMaxDimension > 257.0f || xExtents.AnyComponentIsNaN())
        {
            
















ASURA_ASSERTF(false, "DoesOBBIntersectAnyObjects: Very large AABB being used (max length %.02f metres).", Asura_Maths::FtoD(fMaxDimension));
            return false;
        }
        int iMinX = Asura_Maths::FloatToInt(xAABB.MinX * m_fBestGuessSpatialHashScale);
        int iMinY = Asura_Maths::FloatToInt(xAABB.MinY * m_fBestGuessSpatialHashScale);
        int iMinZ = Asura_Maths::FloatToInt(xAABB.MinZ * m_fBestGuessSpatialHashScale);
        int iMaxX = Asura_Maths::FloatToInt(xAABB.MaxX * m_fBestGuessSpatialHashScale);
        int iMaxY = Asura_Maths::FloatToInt(xAABB.MaxY * m_fBestGuessSpatialHashScale);
        int iMaxZ = Asura_Maths::FloatToInt(xAABB.MaxZ * m_fBestGuessSpatialHashScale);
        int iNumberOfEntries = (iMaxX - iMinX + 1) * (iMaxY - iMinY + 1) * (iMaxZ - iMinZ + 1);
        bool bUseSpatialHashes = (iNumberOfEntries <= 16);
        if (bUseSpatialHashes)
        {
            for (int iX = iMinX; iX <= iMaxX; iX++)
            {
                for (int iY = iMinY; iY <= iMaxY; iY++)
                {
                    for (int iZ = iMinZ; iZ <= iMaxZ; iZ++)
                    {
                        unsigned int uHash = GetHash(iX, iY, iZ);
                        if (TestForIntersection(uHash, xOBB, iHandleToIgnore))
                        {
                            return true;
                        }
                    }
                }
            }
        }
        else
        {
            for (EntryType *pxNode = m_pxSmallObjectList; pxNode != NULL; pxNode = pxNode->GetNext())
            {
                if (pxNode->HasHandle(iHandleToIgnore))
                {
                    continue;
                }
                if (pxNode->IsIgnore())
                {
                    continue;
                }
                if (pxNode->CreateOBB().Intersects(xOBB))
                {
                    return true;
                }
            }
        }
        {
            for (EntryType *pxNode = m_pxBigObjectList; pxNode != NULL; pxNode = pxNode->GetNext()) {
                if (pxNode->HasHandle(iHandleToIgnore))
                {
                    continue;
                }
                if (pxNode->IsIgnore())
                {
                    continue;
                }
                if (pxNode->CreateOBB().Intersects(xOBB)) {
                    return true;
                }
            }
        }
        return false;
    }

    // match: 0x010DAAD0
    void BroadphaseQuery(const Asura_Bounding_Box &xAABB, Asura_Physics_Broadphase_Query *pxQuery)
    {
        Asura_Vector_3 xExtents = xAABB.CalculateExtents();
        const float fMaxDimension = Asura_Maths::Max<float>(Asura_Maths::Max<float>(xExtents.GetX(), xExtents.GetY()), xExtents.GetZ());
        if (fMaxDimension > 257.0f || xExtents.AnyComponentIsNaN())
        {
            




ASURA_ASSERTF(false, "BroadphaseQuery: Very large AABB being used (max length %.02f metres).", Asura_Maths::FtoD(fMaxDimension));
            return;
        }
        int iMinX = Asura_Maths::FloatToInt(xAABB.MinX * m_fBestGuessSpatialHashScale);
        int iMinY = Asura_Maths::FloatToInt(xAABB.MinY * m_fBestGuessSpatialHashScale);
        int iMinZ = Asura_Maths::FloatToInt(xAABB.MinZ * m_fBestGuessSpatialHashScale);
        int iMaxX = Asura_Maths::FloatToInt(xAABB.MaxX * m_fBestGuessSpatialHashScale);
        int iMaxY = Asura_Maths::FloatToInt(xAABB.MaxY * m_fBestGuessSpatialHashScale);
        int iMaxZ = Asura_Maths::FloatToInt(xAABB.MaxZ * m_fBestGuessSpatialHashScale);
        int iNumberOfEntries = (iMaxX - iMinX + 1) * (iMaxY - iMinY + 1) * (iMaxZ - iMinZ + 1);
        bool bUseSpatialHashes = (iNumberOfEntries <= 16);
        if (bUseSpatialHashes)
        {
            for (int iX = iMinX; iX <= iMaxX; iX++)
            {
                for (int iY = iMinY; iY <= iMaxY; iY++)
                {
                    for (int iZ = iMinZ; iZ <= iMaxZ; iZ++)
                    {
                        unsigned int uHash = GetHash(iX, iY, iZ);
                        unsigned int uHashEntry = uHash % uHASH_ENTRIES;
                        for (EntryType *pxNode = m_apxFirstNodes[uHashEntry]; pxNode != NULL; pxNode = pxNode->GetNext())
                        {
                            if (pxNode->GetHashID() == uHash)
                            {
                                if (pxNode->IsIgnore())
                                {
                                    continue;
                                }
                                if (pxNode->GetBroadphaseAABB().Intersects(xAABB))
                                {
                                    pxQuery->AddEntry(pxNode->GetData());
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (EntryType *pxNode = m_pxSmallObjectList; pxNode != NULL; pxNode = pxNode->GetNext())
            {
                if (pxNode->IsIgnore())
                {
                    continue;
                }
                if (pxNode->GetBroadphaseAABB().Intersects(xAABB))
                {
                    pxQuery->AddEntry(pxNode->GetData());
                }
            }
        }
        for (EntryType *pxNode = m_pxBigObjectList; pxNode != NULL; pxNode = pxNode->GetNext())
        {
            if (pxNode->IsIgnore())
            {
                continue;
            }
            if (pxNode->GetBroadphaseAABB().Intersects(xAABB))
            {
                pxQuery->AddEntry(pxNode->GetData());
            }
        }
    }
    float GetBestGuessSpatialHashScale(); unsigned int GetNumberOfHashNodes(); unsigned int GetNumberOfEntries(unsigned int uHash);
private:
    // match: 0x010DB450
    unsigned int GetHash(int iX, int iY, int iZ)
    {
        return iX * 7 + iY * 503 + iZ * 24847;
    }

    // match: 0x010DCD70
    void ReportCollision(Asura_Physics_Ragdoll *const pxRagdoll, const EntryType *const pxNode)
    {
        if (pxRagdoll->ShouldIgnoreObject(pxNode->GetData()))
        {
            return;
        }
        if (pxRagdoll->GetBroadphaseAABB().Intersects(pxNode->GetData()->GetBroadphaseAABB()))
        {
            Asura_Physics_Island::AssignSameIsland(pxRagdoll, pxNode->GetData());
            pxRagdoll->AddToCollisionList(pxNode->GetData());
        }
    }

    void ReportCollision(T *const pxInstance, const EntryType *const pxNode);

    // match: 0x010DD560
    template <typename U>
    void AddMatchingTypeToList(U *const pxInstance, EntryType *&pxListHead, unsigned int uHash)
    {
        













































ASURA_ASSERT(false, "Cannot add object to spatial hash - type mismatch");
    }

    // match: 0x010DD1C0
    void AddMatchingTypeToList(T *const pxInstance, EntryType *&pxListHead, unsigned int uHash)
    {
        EntryType *pxNode = static_cast<EntryType *>(static_cast<void *>(m_pucFreeMem));
        m_pucFreeMem += sizeof(EntryType);
        ASURA_ASSERT(m_pucFreeMem < m_pucBuffer + ASURA_PHYSICS_SPATIALHASHSIZE, "spatial hash memory overrun");
        if (m_pucFreeMem >= m_pucBuffer + ASURA_PHYSICS_SPATIALHASHSIZE)
        {
            return;
        }
        *pxNode = EntryType(pxInstance, uHash, pxListHead);
        pxListHead = pxNode;
    }

    /* 0x0000 */ EntryType *m_apxFirstNodes[511];
    /* 0x07FC */ EntryType *m_pxBigObjectList;
    /* 0x0800 */ EntryType *m_pxSmallObjectList;
    /* 0x0804 */ unsigned char *m_pucFreeMem;
    /* 0x0808 */ unsigned char *m_pucBuffer;
    /* 0x080C */ float m_fLargestObjectExtent;
    /* 0x0810 */ float m_fBestGuessSpatialHashScale;
};

// match: 0x010DCB30
template <>
inline void Asura_Physics_SpatialHash<Asura_Physics_RigidBodyInstance>::ReportCollision(Asura_Physics_RigidBodyInstance *const pxInstance, const Asura_Physics_SpatialHash_Entry<Asura_Physics_RigidBodyInstance> *const pxNode)
{
    if (pxInstance->GetHandle() < pxNode->GetData()->GetHandle())
    {
        Asura_Physics_Pairing::GetOrCreatePairing(pxInstance, pxNode->GetData(), true);
        return;
    }
    Asura_Physics_Pairing::GetOrCreatePairing(pxNode->GetData(), pxInstance, true);
}

#pragma once

#include "Core/Asura_Mempool.h"

class Asura_AVector3;
class Asura_Physics_RigidBodyInstance;
class Asura_Physics_Solver_Data;

template <typename T>
class Asura_MempoolHashListTemplate_Node {
public:
    /* 0x0000 */ unsigned int m_uHash;
    /* 0x0004 */ Asura_MempoolHashListTemplate_Node<T> *m_pxNext;
    /* 0x0008 */ T m_xData;
};
















// pdbx: 0x1CD97, 56 bytes
template <typename T>
class Asura_MempoolHashListTemplate {
public:
    // match: 0x0110B7A0
    Asura_MempoolHashListTemplate(unsigned int uNumberOfNodesPerMempool)
        : m_xMempool(uNumberOfNodesPerMempool, sizeof(Asura_MempoolHashListTemplate_Node<T>), __FILE__, __LINE__)
    {
        m_pxHead = NULL;
    }
    // match: 0x0110B820
    ~Asura_MempoolHashListTemplate()
    {
        FreeAll();
    }
    // match: 0x010D6E20
    void Reset()
    {
        FreeAll();
        m_pxHead = NULL;
    }
    // match: 0x0110AA50
    T *AddNode(const unsigned int uHash, bool &bNewNodeCreated)
    {
        bNewNodeCreated = false;
        Asura_MempoolHashListTemplate_Node<T> *pxNode = m_pxHead;
        while (pxNode != NULL)
        {
            if (uHash == pxNode->m_uHash)
            {
                return &pxNode->m_xData;
            }
            pxNode = pxNode->m_pxNext;
        }
        pxNode = static_cast<Asura_MempoolHashListTemplate_Node<T> *>(m_xMempool.Allocate());
        if (pxNode == NULL)
        {
            return NULL;
        }
        pxNode->m_uHash = uHash;
        pxNode->m_pxNext = m_pxHead;
        m_pxHead = pxNode;
        bNewNodeCreated = true;
        return &m_pxHead->m_xData;
    }
    // match: 0x0110AB30
    void RemoveBrokenParings()
    {
        Asura_MempoolHashListTemplate_Node<T> **ppxNextNode = &m_pxHead;
        while (*ppxNextNode != NULL)
        {
            Asura_MempoolHashListTemplate_Node<T> *pxNode = *ppxNextNode;
            bool bShouldDelete = pxNode->m_xData.IsBroken();
            if (bShouldDelete)
            {
                *ppxNextNode = pxNode->m_pxNext;
                pxNode->m_xData.OnDeletion(false);
                m_xMempool.Deallocate(pxNode);
            }
            else
            {
                ppxNextNode = &pxNode->m_pxNext;
            }
        }
    }
    void DeleteNode(T *);
    // match: 0x0112EAA0
    void RemoveNodesUsingInstance(const Asura_Physics_RigidBodyInstance *pxInstance)
    {
        Asura_MempoolHashListTemplate_Node<T> **ppxNextNode = &m_pxHead;
        while (*ppxNextNode != NULL)
        {
            Asura_MempoolHashListTemplate_Node<T> *pxNode = *ppxNextNode;
            bool bShouldDelete = pxNode->m_xData.UsesInstance(pxInstance);
            if (bShouldDelete)
            {
                *ppxNextNode = pxNode->m_pxNext;
                pxNode->m_xData.OnDeletion(true);
                m_xMempool.Deallocate(pxNode);
            }
            else
            {
                ppxNextNode = &pxNode->m_pxNext;
            }
        }
    }
protected:
    // match: 0x010D7970
    void FreeAll()
    {
        Asura_MempoolHashListTemplate_Node<T> *pxNode = m_pxHead;
        while (pxNode != NULL)
        {
            Asura_MempoolHashListTemplate_Node<T> *pxNodeToDelete = pxNode;
            pxNode = pxNode->m_pxNext;
            pxNodeToDelete->m_xData.OnDeletion(false);
            m_xMempool.Deallocate(pxNodeToDelete);
        }
        m_xMempool.Reset();
    }
    /* 0x0000 */ Asura_ResizingMempool m_xMempool;
    /* 0x0034 */ Asura_MempoolHashListTemplate_Node<T> *m_pxHead;
};

// pdbx: 0x1CD8B, 28 bytes
class Asura_Physics_Pairing {
public:
    // match: 0x010CF120
    static void Initialise() { s_uNumberOfActivePairings = 0; }
    // match: 0x010CF280
    static void Reset()
    {
        s_uNumberOfActivePairings = 0;
        s_xPairingsList.Reset();
    }
    // match: 0x010CF500
    static void Shutdown() { s_xPairingsList.Reset(); }
    static unsigned int GetNumberOfActivePairings();
    static Asura_Physics_Pairing *GetOrCreatePairing(Asura_Physics_RigidBodyInstance *, Asura_Physics_RigidBodyInstance *, bool);
    // match: 0x0111EC30
    static void RemovePairingsUsingInstance(const Asura_Physics_RigidBodyInstance *pxInstance) { s_xPairingsList.RemoveNodesUsingInstance(pxInstance); }
    static bool AreAnyInstancesPairedWithThisOneWideAwake(Asura_Physics_RigidBodyInstance *);
    static void RemoveBrokenParings();
    bool Update(Asura_Physics_Solver_Data *);
    static void Destroy(Asura_Physics_Pairing *);
    void OnDeletion(bool);
    bool UsesInstance(const Asura_Physics_RigidBodyInstance *) const;
    bool IsBroken() const;
    // match: 0x01133270
    Asura_Physics_RigidBodyInstance *GetInstanceA() const { return m_pxInstanceA; }
    // match: 0x011332B0
    Asura_Physics_RigidBodyInstance *GetInstanceB() const { return m_pxInstanceB; }
    // match: 0x010D1650
    unsigned int GetPairingHashID() const { return m_uPairingHashID; }
private:
    bool ShouldResolveCollision() const;
    bool ShouldAddCollisionFXReport();
    void AddCollisionFXReport(const Asura_AVector3 &, const Asura_AVector3 &);
    void NotifyObjectsOfCollision(const Asura_AVector3 &);
    void CalculateCollisionResponses(unsigned int, const Asura_AVector3 *, const Asura_AVector3 *, const Asura_AVector3 &);
    void CalculateCollisionResponses(Asura_Physics_RigidBodyInstance *, Asura_Physics_RigidBodyInstance *, unsigned int, const Asura_AVector3 *, const Asura_AVector3 &);
    void AddContactsToSolver(Asura_Physics_RigidBodyInstance *const, Asura_Physics_RigidBodyInstance *const, Asura_AVector3 *const, Asura_AVector3 *const, const unsigned int, const Asura_AVector3 &, const float);
    unsigned int FindContactPointsFromSupportFeatures(Asura_AVector3 *, Asura_AVector3 *, const Asura_AVector3 &);
    bool FindContactPoints_MPR();
    bool FindContactPoints_MPR_Concave(Asura_Physics_RigidBodyInstance *, Asura_Physics_RigidBodyInstance *);
    bool FindContactPoints_SweptOBBs();
    bool FindContactPoints_SweptOBBs2();
    bool FindContactPoints_SweptOBBVsSweptPolygons(Asura_Physics_RigidBodyInstance *, Asura_Physics_RigidBodyInstance *);
    bool FindContactPoints_SweptOBBVsSweptSphere(Asura_Physics_RigidBodyInstance *, Asura_Physics_RigidBodyInstance *);
    bool FindContactPoints_SweptSphereVsSweptPolygons(Asura_Physics_RigidBodyInstance *, Asura_Physics_RigidBodyInstance *);
    /* 0x0000 */ unsigned int m_uLastUpdateStamp;
    /* 0x0004 */ unsigned int m_uFXReportStamp;
    /* 0x0008 */ unsigned int m_uPairingHashID;
    /* 0x000C */ Asura_Physics_RigidBodyInstance *m_pxInstanceA;
    /* 0x0010 */ Asura_Physics_RigidBodyInstance *m_pxInstanceB;
    /* 0x0014 */ float m_fMassCoefficient;
    /* 0x0018 */ Asura_Physics_Solver_Data *m_pxSolver;
    static unsigned int s_uNumberOfActivePairings;
    static Asura_MempoolHashListTemplate<Asura_Physics_Pairing> s_xPairingsList;
};

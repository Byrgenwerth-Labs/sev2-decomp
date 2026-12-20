#pragma once

class Asura_Physics_Constraint_OneBody;
class Asura_Physics_Constraint_TwoBody;
class Asura_Physics_Island_ObjectNode;
class Asura_Physics_Island_PairingNode;
class Asura_Physics_Island_RagdollNode;
class Asura_Physics_Island_SingleBodyConstraintNode;
class Asura_Physics_Island_TwoBodyConstraintNode;
#include "Physics/Asura_Physics_Pairing.h"
class Asura_Physics_Ragdoll;
#include "Physics/Asura_Physics_RigidBody.h"

// pdbx: 0x1CCEB, 12 bytes
class Asura_Physics_MemoryPool {
public:
    Asura_Physics_MemoryPool(unsigned int uSize);
    void Reset();
    ~Asura_Physics_MemoryPool();
    unsigned char *AllocateBytes(unsigned int uBytes);
private:
    /* 0x0000 */ unsigned char *m_pucFreeMem;
    /* 0x0004 */ unsigned char *m_pucBuffer;
    /* 0x0008 */ unsigned char *m_pucEndOfBuffer;
};

// pdbx: 0x1CDAA, 8 bytes
class Asura_Physics_Island_ObjectNode {
public:
    /* 0x0000 */ Asura_Physics_RigidBodyInstance *m_pxData;
    /* 0x0004 */ Asura_Physics_Island_ObjectNode *m_pxNextNode;
};

// pdbx: 0x1CDAC, 8 bytes
class Asura_Physics_Island_SingleBodyConstraintNode {
public:
    /* 0x0000 */ Asura_Physics_Constraint_OneBody *m_pxData;
    /* 0x0004 */ Asura_Physics_Island_SingleBodyConstraintNode *m_pxNextNode;
};

// pdbx: 0x1CDAE, 8 bytes
class Asura_Physics_Island_TwoBodyConstraintNode {
public:
    /* 0x0000 */ Asura_Physics_Constraint_TwoBody *m_pxData;
    /* 0x0004 */ Asura_Physics_Island_TwoBodyConstraintNode *m_pxNextNode;
};

// pdbx: 0x1CDA1, 8 bytes
class Asura_Physics_Island_PairingNode {
public:
    // match: 0x0110B160
    Asura_Physics_Island_PairingNode(Asura_Physics_Pairing *const pxData) : m_pxData(pxData) {}
    // match: 0x0110B1B0
    unsigned int GetID() const { return m_pxData->GetPairingHashID(); }
    /* 0x0000 */ Asura_Physics_Pairing *m_pxData;
    /* 0x0004 */ Asura_Physics_Island_PairingNode *m_pxNextNode;
};

// pdbx: 0x1CDA8, 8 bytes
class Asura_Physics_Island_RagdollNode {
public:
    Asura_Physics_Island_RagdollNode(Asura_Physics_Ragdoll *const pxData);
    unsigned int GetID() const;
    /* 0x0000 */ Asura_Physics_Island_RagdollNode *m_pxNextNode;
    /* 0x0004 */ Asura_Physics_Ragdoll *m_pxData;
};

// pdbx: 0x1CD6B, 28 bytes
class Asura_Physics_Island {
    typedef Asura_Physics_Island_ObjectNode ObjectNode;
    typedef Asura_Physics_Island_RagdollNode RagdollNode;
public:
    static void ResetAllIslands();
    void Initialise();
    Asura_Physics_Island_ObjectNode *GetFirstObjectNode();
    Asura_Physics_Island_PairingNode *GetFirstPairingNode();
    Asura_Physics_Island_RagdollNode *GetFirstRagdollNode() { return m_pxRagdollNode; }
    Asura_Physics_Island_SingleBodyConstraintNode *GetFirstSingleBodyConstraintNode();
    Asura_Physics_Island_TwoBodyConstraintNode *GetFirstTwoBodyConstraintNode();
    // match: 0x0113D3D0
    void RequestWakeAllObjects() { m_bRequestWakeAllObjects = true; }
    bool ShouldWakeAllObjects() { return m_bRequestWakeAllObjects; }
    static Asura_Physics_Island *GetFirstIsland();
    static Asura_Physics_Island *Create();
    void MergeIsland(Asura_Physics_Island *pxOtherIsland);
    void Add(Asura_Physics_RigidBodyInstance *pxObject);
    void Add(Asura_Physics_Ragdoll *const pxRagdoll);
    // match: 0x0113D410
    void Add(Asura_Physics_Constraint_OneBody *const pxConstraint) { AddNode(pxConstraint, m_pxSingleBodyConstraintNode); }
    // match: 0x0113FA50
    void Add(Asura_Physics_Constraint_TwoBody *const pxConstraint) { AddNode(pxConstraint, m_pxTwoBodyConstraintNode); }
    Asura_Physics_Island *GetNextIsland();
    Asura_Physics_Island *GetNext();



























































































    // match: 0x010DD610
    template <typename T1, typename T2>
    static void AssignSameIsland(T1 *pxInstanceA, T2 *pxInstanceB)
    {

















        if (!pxInstanceA->GetIsland() && !pxInstanceB->GetIsland())
        {
            Asura_Physics_Island *pxIsland = Asura_Physics_Island::Create();


            pxIsland->Add(pxInstanceA);

            pxIsland->Add(pxInstanceB);



        }
        else if (pxInstanceA->GetIsland() && pxInstanceB->GetIsland())
        {





            if (pxInstanceA->GetIsland() != pxInstanceB->GetIsland())
            {


                pxInstanceA->GetIsland()->MergeIsland(pxInstanceB->GetIsland());


                ASURA_ASSERT(pxInstanceA->GetIsland() == pxInstanceB->GetIsland(), "This should be the same island");
            }
        }
        else
        {
            ASURA_ASSERT(s_pxFirstIsland, "There should be at least one island in this list at this point");

            if (pxInstanceA->GetIsland())
            {

                Asura_Physics_Island *pxIsland = pxInstanceA->GetIsland();

                ASURA_ASSERT(pxInstanceA->IsDynamic(), "Only dynamic objects should have an island");
                ASURA_ASSERT(!pxInstanceB->GetIsland(), "B shouldn't have an island");


                pxIsland->Add(pxInstanceB);
            }

            else
            {

                Asura_Physics_Island *pxIsland = pxInstanceB->GetIsland();

                ASURA_ASSERT(pxInstanceB->IsDynamic(), "Only dynamic objects should have an island");
                ASURA_ASSERT(!pxInstanceA->GetIsland(), "A shouldn't have an island");


                pxIsland->Add(pxInstanceA);
            }
        }

        ASURA_ASSERT(s_pxFirstIsland, "There should be at least one island in this list");
    }
    // match: 0x01103550
    static void AssignSameIsland(Asura_Physics_RigidBodyInstance *pxInstanceA, Asura_Physics_RigidBodyInstance *pxInstanceB, Asura_Physics_Pairing *pxPairing)
    {
        const bool bTestForPairingDuplication = (pxInstanceA->GetIsland() && pxInstanceA->GetIsland() == pxInstanceB->GetIsland());

        AssignSameIsland<Asura_Physics_RigidBodyInstance, Asura_Physics_RigidBodyInstance>(pxInstanceA, pxInstanceB);




        Asura_Physics_Island *const pxIsland = pxInstanceA->GetIsland() ? pxInstanceA->GetIsland() : pxInstanceB->GetIsland();

        ASURA_ASSERT(pxIsland, "At least one of these objects should have an island");

        if (pxIsland && pxPairing && (!bTestForPairingDuplication || !pxIsland->IsPairingPresent(pxPairing)))
        {
            pxIsland->AddPairing(pxPairing);
        }
    }










































































































    // match: 0x011036D0
    bool IsPairingPresent(const Asura_Physics_Pairing *pxPairing) const
    {
        Asura_Physics_Island_PairingNode *pxNode = m_pxPairingNode;
        while (pxNode != NULL)
        {
            if (pxNode->m_pxData == pxPairing)
            {
                return true;
            }
            pxNode = pxNode->m_pxNextNode;
        }
        return false;
    }
    // match: 0x01103740
    void AddPairing(Asura_Physics_Pairing *pxPairing)
    {
        ASURA_ASSERT(s_pxFirstIsland, "Calling island member fn when there are no islands - dangling island pointer");

        AddNodeSorted<Asura_Physics_Pairing, Asura_Physics_Island_PairingNode>(pxPairing, m_pxPairingNode);
    }

    /* 0x0000 */ Asura_Physics_Island_ObjectNode *m_pxObjectNode;
    /* 0x0004 */ Asura_Physics_Island_PairingNode *m_pxPairingNode;
    /* 0x0008 */ Asura_Physics_Island_SingleBodyConstraintNode *m_pxSingleBodyConstraintNode;
    /* 0x000C */ Asura_Physics_Island_TwoBodyConstraintNode *m_pxTwoBodyConstraintNode;
    /* 0x0010 */ Asura_Physics_Island_RagdollNode *m_pxRagdollNode;
private:
    Asura_Physics_Island();
    ~Asura_Physics_Island();
    template <typename NodeType>
    void AddNodeAfter(NodeType *const pxNewNode, NodeType *&pxListHead, NodeType *pxLocation);


















    // match: 0x0110AFE0
    template <typename T, typename NodeType>
    void AddNodeSorted(T *const pxData, NodeType *&pxListHead)
    {
        if (pxData != NULL)
        {
            NodeType xTmpNode(pxData);
            const unsigned int uId = xTmpNode.GetID();
            NodeType *pxPrevNode = NULL;
            NodeType *pxNextNode = pxListHead;


            while (pxNextNode != NULL && pxNextNode->GetID() < uId)
            {
                ASURA_ASSERT(pxPrevNode != pxNextNode, "Adjacent nodes are identicle");
                pxPrevNode = pxNextNode;
                pxNextNode = pxNextNode->m_pxNextNode;
            }
            if (pxNextNode == NULL || pxNextNode->GetID() != uId)
            {
                AddAfter<T, NodeType>(pxData, pxListHead, pxPrevNode);
            }
        }
    }



    // match: 0x0110B3C0
    template <typename T, typename NodeType>
    void AddAfter(T *pxData, NodeType *&pxListHead, NodeType *pxLocation)
    {
        if (pxData != NULL)
        {
            NodeType *pxNewNode = reinterpret_cast<NodeType *>(s_xMemory.AllocateBytes(sizeof(NodeType))); // RULE-EXCEPTION: R4, pool returns raw bytes

            ASURA_ASSERT(pxNewNode, "Failed to create new pairing node");
            if (pxNewNode != NULL)
            {
                pxNewNode->m_pxData = pxData;
                AddNodeAfter<NodeType>(pxNewNode, pxListHead, pxLocation);
            }
        }
    }

    // match: 0x01141270
    template <typename T, typename NodeType>
    void AddNode(T *const pxData, NodeType *&pxListHead)
    {
        NodeType *pxNode = reinterpret_cast<NodeType *>(s_xMemory.AllocateBytes(sizeof(NodeType))); // RULE-EXCEPTION: R4, pool returns raw bytes
        if (pxNode != NULL)
        {
            pxNode->m_pxNextNode = pxListHead;
            pxNode->m_pxData = pxData;
            pxListHead = pxNode;
        }
    }

    /* 0x0014 */ Asura_Physics_Island *m_pxNextIsland;
    /* 0x0018 */ bool m_bRequestWakeAllObjects;
    static Asura_Physics_Island *s_pxFirstIsland;
    static Asura_Physics_MemoryPool s_xMemory;
};

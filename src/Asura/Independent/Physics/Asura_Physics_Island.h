#pragma once

class Asura_Physics_Constraint_OneBody;
class Asura_Physics_Constraint_TwoBody;
class Asura_Physics_Island_ObjectNode;
class Asura_Physics_Island_PairingNode;
class Asura_Physics_Island_RagdollNode;
class Asura_Physics_Island_SingleBodyConstraintNode;
class Asura_Physics_Island_TwoBodyConstraintNode;
class Asura_Physics_Pairing;
class Asura_Physics_Ragdoll;
class Asura_Physics_RigidBodyInstance;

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
    Asura_Physics_Island_PairingNode(Asura_Physics_Pairing *const pxData);
    unsigned int GetID() const;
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
    void RequestWakeAllObjects();
    bool ShouldWakeAllObjects() { return m_bRequestWakeAllObjects; }
    static Asura_Physics_Island *GetFirstIsland();
    static Asura_Physics_Island *Create();

    template <typename T1, typename T2>
    static void AssignSameIsland(T1 *pxInstanceA, T2 *pxInstanceB);

    static void AssignSameIsland(Asura_Physics_RigidBodyInstance *pxInstanceA, Asura_Physics_RigidBodyInstance *pxInstanceB, Asura_Physics_Pairing *pxPairing);
    void MergeIsland(Asura_Physics_Island *pxOtherIsland);
    void Add(Asura_Physics_RigidBodyInstance *pxObject);
    void Add(Asura_Physics_Ragdoll *const pxRagdoll);
    void Add(Asura_Physics_Constraint_OneBody *const pxConstraint);
    void Add(Asura_Physics_Constraint_TwoBody *const pxConstraint);
    bool IsPairingPresent(const Asura_Physics_Pairing *) const;
    void AddPairing(Asura_Physics_Pairing *);
    Asura_Physics_Island *GetNextIsland();
    Asura_Physics_Island *GetNext();

    /* 0x0000 */ Asura_Physics_Island_ObjectNode *m_pxObjectNode;
    /* 0x0004 */ Asura_Physics_Island_PairingNode *m_pxPairingNode;
    /* 0x0008 */ Asura_Physics_Island_SingleBodyConstraintNode *m_pxSingleBodyConstraintNode;
    /* 0x000C */ Asura_Physics_Island_TwoBodyConstraintNode *m_pxTwoBodyConstraintNode;
    /* 0x0010 */ Asura_Physics_Island_RagdollNode *m_pxRagdollNode;
private:
    Asura_Physics_Island();
    ~Asura_Physics_Island();
    /* 0x0014 */ Asura_Physics_Island *m_pxNextIsland;
    /* 0x0018 */ bool m_bRequestWakeAllObjects;
    static Asura_Physics_Island *s_pxFirstIsland;
    static Asura_Physics_MemoryPool s_xMemory;
};











































































// match: 0x010DD610
template <typename T1, typename T2>
void Asura_Physics_Island::AssignSameIsland(T1 *pxInstanceA, T2 *pxInstanceB)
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

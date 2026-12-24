#pragma once

#include "Core/Asura_MemPool.h"
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
// vtable: 0x019D4398
// vtable: 0x01A249AC
// pdbx: class template (2 instances in PDB)
template <typename T>
class Axon_Knowledge_System {
public:


































    // match: 0x0188CC50
    Axon_Knowledge_System() {}
    // match: 0x0188CCA0
    virtual ~Axon_Knowledge_System() {}
    // match: 0x0143D490
    static void CreateStorage() {
        if (s_pxKnowledgeMempool == NULL) {

            s_pxKnowledgeMempool = new Asura_ResizingMempool(s_iMempoolPageSize, sizeof(T), __FILE__, __LINE__);
        }
    }
    // match: 0x0143D550
    static void DestroyStorage() {
        if (s_pxKnowledgeMempool != NULL) {

            if (!s_pxKnowledgeMempool->IsEmpty()) {

                unsigned int uKnowledgeCount = 0;
                for (Asura_ResizingMempool_ConstIterator xMPIter(*s_pxKnowledgeMempool); !xMPIter.Done(); xMPIter.Next()) {

                    uKnowledgeCount++;
                }
                ASURA_ASSERTF(false, "Axon_Knowledge_System::DestroyStorage - there are still %u knowledges allocated", uKnowledgeCount);
            }

            delete s_pxKnowledgeMempool;
            s_pxKnowledgeMempool = NULL;
        }
    }
    static void ResetStorage();






    // match: 0x0188CCE0
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &) = 0;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const = 0;
    virtual void Initialise() {} // match: 0x014BF760
    virtual void Update(const float fTimeslice) {} // match: 0x014BF7A0
    virtual void Shutdown() {} // match: 0x014BF7E0
    // match: 0x0188CDE0
    virtual bool HandleMessage(const Asura_Message *pxMessage) { return false; }
    // match: 0x0188CE20
    virtual void RenderDebugInfo() {}
    T *CreateKnowledge();
    void DestroyKnowledge(T *&pxKnowledge);
    // match: 0x0188E110
    static unsigned int GetNewKnowledgeID() { return ++s_uCurrentKnowledgeID; }
    // match: 0x0188E160
    static void RegisterKnowledgeID(const unsigned int uKnowledgeID) { s_uCurrentKnowledgeID = Asura_Maths::Max(s_uCurrentKnowledgeID, uKnowledgeID); }
    static void SetMempoolPageSize(const int);
protected:
    static int s_iMempoolPageSize;
    static Asura_ResizingMempool *s_pxKnowledgeMempool;
    static unsigned int s_uCurrentKnowledgeID;
};

template <typename T>
Asura_ResizingMempool *Axon_Knowledge_System<T>::s_pxKnowledgeMempool = NULL; // data: 0x01E61DD8, 0x01E6B2EC

template <typename T>
unsigned int Axon_Knowledge_System<T>::s_uCurrentKnowledgeID = 0; // data: 0x01E61EFC, 0x01E6B2E0

#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x0188EA40
template <typename T>
inline T *Axon_Knowledge_System<T>::CreateKnowledge()
{
    void *pMemory = s_pxKnowledgeMempool->Allocate();
    if (pMemory != NULL) {
        return new (pMemory) T();
    } else {
        return NULL;
    }
}
#include "Core/Asura_MemoryManagement_DebugOn.h"

// match: 0x0188EC10
template <typename T>
inline void Axon_Knowledge_System<T>::DestroyKnowledge(T *&pxKnowledge)
{
    s_pxKnowledgeMempool->Deallocate(pxKnowledge);
    pxKnowledge = NULL;
}

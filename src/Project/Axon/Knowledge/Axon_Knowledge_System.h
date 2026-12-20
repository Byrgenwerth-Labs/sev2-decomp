#pragma once

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_ResizingMempool;

// pdbx: class template (2 instances in PDB)
template <typename T>
class Axon_Knowledge_System {
public:




































    Axon_Knowledge_System() {}
    virtual ~Axon_Knowledge_System() {}
    static void CreateStorage();
    static void DestroyStorage();
    static void ResetStorage();































    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint) {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &) = 0;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const = 0;
    virtual void Initialise() {}
    virtual void Update(const float fTimeslice) {}
    virtual void Shutdown() {}
    virtual bool HandleMessage(const Asura_Message *pxMessage) { return false; }

    virtual void RenderDebugInfo() {}
    T *CreateKnowledge();
    void DestroyKnowledge(T *&);
    static unsigned int GetNewKnowledgeID();
    static void RegisterKnowledgeID(const unsigned int);
    static void SetMempoolPageSize(const int);
protected:
    static int s_iMempoolPageSize;
    static Asura_ResizingMempool *s_pxKnowledgeMempool;
    static unsigned int s_uCurrentKnowledgeID;
};

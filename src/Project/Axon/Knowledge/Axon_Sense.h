#pragma once

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
template <typename T> class Axon_Knowledge_System;

// pdbx: class template (2 instances in PDB)
template <typename T>
class Axon_Sense {
public:
    Axon_Sense(Axon_Knowledge_System<T> *);
    virtual ~Axon_Sense(); // vtable +0x00
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &); // vtable +0x04
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &) = 0; // vtable +0x08
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const = 0; // vtable +0x0C
    virtual void Update(const float) = 0; // vtable +0x10
    virtual bool HandleMessage(const Asura_Message *); // vtable +0x14
    virtual void RenderDebugInfo(); // vtable +0x18
    void SetPosition(const Asura_Vector_3 &);
    void SetDirection(const Asura_Vector_3 &);
protected:
    Axon_Knowledge_System<T> *GetKnowledgeSystem() const;
    /* 0x0004 */ Axon_Knowledge_System<T> *m_pxKnowledgeSystem;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Vector_3 m_xDirection;
};

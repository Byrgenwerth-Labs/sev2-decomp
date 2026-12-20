#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;
class Axon_Behaviour;
struct Axon_ChooseNode_ObjectData;

// pdbx: 0x76F5, 8 bytes, vtable 0x01A16CE8
class Axon_ChooseNode_PickItem {
public:
    Axon_ChooseNode_PickItem(const unsigned int uType);
    Axon_ChooseNode_PickItem(const Axon_ChooseNode_PickItem &xRHS);
    virtual ~Axon_ChooseNode_PickItem(); // vtable +0x00
    unsigned int GetType() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour); // vtable +0x0C
    virtual bool Pick(Axon_ChooseNode_ObjectData *, const unsigned int, unsigned int &) = 0; // vtable +0x10
    virtual void PostPickShutdown(); // vtable +0x14
    virtual Axon_ChooseNode_PickItem *Clone() const = 0; // vtable +0x18
    static Axon_ChooseNode_PickItem *Create(const unsigned int uType);
    static void Destroy(Axon_ChooseNode_PickItem *pxPickItem);
private:
    static Axon_ChooseNode_PickItem *Project_Create(const unsigned int uType);
    Axon_ChooseNode_PickItem &operator=(const Axon_ChooseNode_PickItem &);
    /* 0x0004 */ const unsigned int m_uType;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x7719, 8 bytes, vtable 0x01A16E34
class Axon_ChooseNode_PickItem_Best : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_Best();
    Axon_ChooseNode_PickItem_Best(const Axon_ChooseNode_PickItem_Best &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_PickItem *Clone() const;
    virtual bool Pick(Axon_ChooseNode_ObjectData *axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x772D, 44 bytes, vtable 0x01A16ED4
class Axon_ChooseNode_PickItem_TopX : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_TopX();
    Axon_ChooseNode_PickItem_TopX(const Axon_ChooseNode_PickItem_TopX &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_PickItem *Clone() const;
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual bool Pick(Axon_ChooseNode_ObjectData *axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    /* 0x0008 */ Axon_MetaValue m_xCount;
    /* 0x0028 */ int m_iCount;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x7741, 44 bytes, vtable 0x01A16EF8
class Axon_ChooseNode_PickItem_TopXPercent : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_TopXPercent();
    Axon_ChooseNode_PickItem_TopXPercent(const Axon_ChooseNode_PickItem_TopXPercent &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_PickItem *Clone() const;
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual bool Pick(Axon_ChooseNode_ObjectData *axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    /* 0x0008 */ Axon_MetaValue m_xPercent;
    /* 0x0028 */ float m_fPercent;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x7755, 44 bytes, vtable 0x01A16F1C
class Axon_ChooseNode_PickItem_TopXScorePercent : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_TopXScorePercent();
    Axon_ChooseNode_PickItem_TopXScorePercent(const Axon_ChooseNode_PickItem_TopXScorePercent &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual Axon_ChooseNode_PickItem *Clone() const;
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual bool Pick(Axon_ChooseNode_ObjectData *axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    /* 0x0008 */ Axon_MetaValue m_xPercent;
    /* 0x0028 */ float m_fPercent;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

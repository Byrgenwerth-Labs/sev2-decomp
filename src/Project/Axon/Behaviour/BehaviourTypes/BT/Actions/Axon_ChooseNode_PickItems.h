#pragma once

#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;
class Axon_Behaviour;
struct Axon_ChooseNode_ObjectData;

// guess: Axon_ChooseNode_PickItemTypes: by its name; its values are the types of the PickItem classes below
// pdbx: 0x7675, 4 bytes
enum Axon_ChooseNode_PickItemTypes {
    AXON_CN_PIT_BEST = 0,
    AXON_CN_PIT_TOP_X = 1,
    AXON_CN_PIT_TOP_X_PERCENT = 2,
    AXON_CN_PIT_TOP_X_SCORE_PERCENT = 3,
    AXON_CN_PIT_FIRST_PROJECT_SPECIFIC = 100000,
};

// vtable: 0x01A16CE8
class Axon_ChooseNode_PickItem {
public:
    Axon_ChooseNode_PickItem(const unsigned int uType);
    Axon_ChooseNode_PickItem(const Axon_ChooseNode_PickItem &xRHS);
    // match: 0x018281D0
    virtual ~Axon_ChooseNode_PickItem() {} // vtable +0x00
    unsigned int GetType() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    // match: 0x018280E0
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour) { return true; } // vtable +0x0C
    virtual bool Pick(Axon_ChooseNode_ObjectData *const, const unsigned int, unsigned int &) = 0; // vtable +0x10
    // match: 0x01828120
    virtual void PostPickShutdown() {} // vtable +0x14
    virtual Axon_ChooseNode_PickItem *Clone() const = 0; // vtable +0x18
    static Axon_ChooseNode_PickItem *Create(const unsigned int uType);
    static void Destroy(Axon_ChooseNode_PickItem *pxPickItem);
private:
    static Axon_ChooseNode_PickItem *Project_Create(const unsigned int uType);
    Axon_ChooseNode_PickItem &operator=(const Axon_ChooseNode_PickItem &);
    /* 0x0004 */ const unsigned int m_uType;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};

Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Axon_ChooseNode_PickItem &xValue);
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Axon_ChooseNode_PickItem &xValue);










// match: 0x01859B90
inline unsigned int Axon_ChooseNode_PickItem::GetType() const { return m_uType; }














































































// vtable: 0x01A16E34
class Axon_ChooseNode_PickItem_Best : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_Best();
    Axon_ChooseNode_PickItem_Best(const Axon_ChooseNode_PickItem_Best &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

    // match: 0x01828890
    virtual Axon_ChooseNode_PickItem *Clone() const { return new Axon_ChooseNode_PickItem_Best(*this); }
    virtual bool Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};




















// vtable: 0x01A16ED4
class Axon_ChooseNode_PickItem_TopX : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_TopX();
    Axon_ChooseNode_PickItem_TopX(const Axon_ChooseNode_PickItem_TopX &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01828E30
    virtual Axon_ChooseNode_PickItem *Clone() const { return new Axon_ChooseNode_PickItem_TopX(*this); }
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual bool Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    /* 0x0008 */ Axon_MetaValue m_xCount;
    /* 0x0028 */ int m_iCount;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};




































// vtable: 0x01A16EF8
class Axon_ChooseNode_PickItem_TopXPercent : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_TopXPercent();
    Axon_ChooseNode_PickItem_TopXPercent(const Axon_ChooseNode_PickItem_TopXPercent &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01829510
    virtual Axon_ChooseNode_PickItem *Clone() const { return new Axon_ChooseNode_PickItem_TopXPercent(*this); }
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual bool Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    /* 0x0008 */ Axon_MetaValue m_xPercent;
    /* 0x0028 */ float m_fPercent;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};




































// vtable: 0x01A16F1C
class Axon_ChooseNode_PickItem_TopXScorePercent : public Axon_ChooseNode_PickItem {
public:
    typedef Axon_ChooseNode_PickItem PARENT;
    Axon_ChooseNode_PickItem_TopXScorePercent();
    Axon_ChooseNode_PickItem_TopXScorePercent(const Axon_ChooseNode_PickItem_TopXScorePercent &xRHS);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x01829C40
    virtual Axon_ChooseNode_PickItem *Clone() const { return new Axon_ChooseNode_PickItem_TopXScorePercent(*this); }
    virtual bool PrePickInitialise(const Axon_Behaviour &xOwnerBehaviour);
    virtual bool Pick(Axon_ChooseNode_ObjectData *const axODs, const unsigned int uNumODs, unsigned int &uChosenIndex);
private:
    /* 0x0008 */ Axon_MetaValue m_xPercent;
    /* 0x0028 */ float m_fPercent;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};

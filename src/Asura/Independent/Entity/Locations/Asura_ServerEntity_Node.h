#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
template <typename T1, typename T2, int N1> class Asura_KDTree;
class Asura_Message;
class Asura_Vector_3;

// vtable: 0x0194C280
class Asura_ServerEntity_Node : public Asura_Entity_Server {
public:
    enum {
        CURRENT_CHUNK_VERSION = 3,
    };
    typedef Asura_Entity_Server PARENT;
    Asura_ServerEntity_Node(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_Node();


















    template <typename RF>
    static void FindNodesInRange(const Asura_Vector_3 &xPosition, const float fRange, RF &xRF);
    static Asura_Entity *Create(const unsigned int uGuid);
    // match: 0x00DD57F0
    virtual bool HasClientEntities() const { return false; }
    // match: 0x00DD5830
    virtual bool IsAvailable() const { return IsValid() && IsEntityActive() && !IsOccupied(); }
    // match: 0x00DD58D0
    bool IsOccupied() const { return m_bIsOccupied; }
    bool IsSmoothOverNode() const;
    // match: 0x00DD5920
    bool IsValid() const { return m_bIsValid; }
    // match: 0x00B3FCC0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x00DD5970
    virtual void SetIsOccupied(const bool bIsOccupied) { m_bIsOccupied = bIsOccupied; }
    void SetPosition(const Asura_Vector_3 &xPos);
    // match: 0x00DE1E40
    unsigned int GetNumberLinks() const { return m_uNumberOfSplines; }
    // match: 0x00DE1E90
    unsigned int GetLink(unsigned int uIndex) const {
        ASURA_ASSERT(uIndex < m_uNumberOfSplines, "Sanity check");
        return m_puSplines[uIndex];
    }
    unsigned int GetNumIncomingLinks() const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x00DD59D0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x00DD6E40
    static Asura_Hashed_List<Asura_ServerEntity_Node> *GetList() { return &s_xNodeList; }
    static Asura_ServerEntity_Node *FindEntity(const unsigned int uGuid);
    bool operator==(const Asura_ServerEntity_Node &xOther) const;
    static void CreateKDTree();
    static void ResetKDTree();
protected:
    // match: 0x00DE3AA0
    Asura_Vector_3 &GetDebugTextPos() { return m_xDebugTextPos; }
    bool DebugTextPosOnScreen() const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
private:
    union {
        /* 0x0028 */ unsigned int m_uNodeFlags;
        struct {
            /* 0x0028:0 */ unsigned int m_bObsoleteIsActive : 1;
            /* 0x0028:1 */ unsigned int m_bIsOccupied : 1;
            /* 0x0028:2 */ unsigned int m_usSplittingPlane : 2;
            /* 0x0028:4 */ unsigned int m_uNumberOfSplines : 8;
            /* 0x0028:12 */ unsigned int m_bIsSmoothOverNode : 1;
            /* 0x0028:13 */ unsigned int m_bIsValid : 1;
            /* 0x0028:14 */ unsigned int m_uTraverseHelper : 2;
            /* 0x0028:16 */ unsigned int SpareBits_NodeFlags : 16;
        };
    };
    /* 0x002C */ Asura_Vector_3 m_xPosition;
    /* 0x0038 */ unsigned int *m_puSplines;
    /* 0x003C */ Asura_Vector_3 m_xDebugTextPos;
    /* 0x0048 */ bool m_bDebugTextPosOnScreen;
public:
private:
    static Asura_Hashed_List<Asura_ServerEntity_Node> s_xNodeList;
    static Asura_KDTree<Asura_ServerEntity_Node const *,Asura_Vector_3,3> s_xNodeKDTree;
};





















// match: 0x00DD9DC0
inline Asura_ServerEntity_Node *Asura_ServerEntity_Node::FindEntity(const unsigned int uGuid)
{
    return s_xNodeList.FindEntity(uGuid, true);
}

// match: 0x00DDA6E0
inline bool Asura_ServerEntity_Node::DebugTextPosOnScreen() const
{
    return m_bDebugTextPosOnScreen;
}
































































































































// match: 0x018305D0
template <typename RF>
void Asura_ServerEntity_Node::FindNodesInRange(const Asura_Vector_3 &xPosition, const float fRange, RF &xRF)
{
    s_xNodeKDTree.FindAllInRange(xPosition, fRange, xRF);
}

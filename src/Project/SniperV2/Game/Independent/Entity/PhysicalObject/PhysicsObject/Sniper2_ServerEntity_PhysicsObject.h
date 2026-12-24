#pragma once
#include "Entity/Asura_Entity_Classification.h"
#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;
// vtable: 0x019E21C8
// vtable: 0x019E2260
// vtable: 0x019E22F8
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ServerEntity_PhysicsObject : public Sniper2_ServerEntity_PhysicalObject, virtual public Asura_ServerEntity_PhysicsObject {
public:
    Sniper2_ServerEntity_PhysicsObject(unsigned short usClassification, unsigned int uGUID, bool bAllocateDynamicsBlock);
    virtual ~Sniper2_ServerEntity_PhysicsObject();














    // match: 0x0150ED40
    static Asura_Entity *Create(unsigned int uGUID) { return new Sniper2_ServerEntity_PhysicsObject(AsuraEntityClass_PhysicsObject, uGUID, true); }
    // match: 0x01455D60
    static Sniper2_ServerEntity_PhysicsObject *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }

    // match: 0x0160EB60
    static const Asura_Hashed_List<Sniper2_ServerEntity_PhysicsObject> *GetList() { return &s_xList; }

    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void PostLoadInitialise();
    void SetExitenceTiedToActor(unsigned int);
    bool ShouldDisableClientUpdate() const;














    // match: 0x015949C0
    bool IsIgnoredForMoves() const { return m_bIgnoreForMoves; }
    void SetIgnoredForMoves(bool);
    // match: 0x01594A00
    bool IsIgnoredForCover() const { return m_bIgnoreForCover; }
    void SetIgnoredForCover(bool);
    // match: 0x01594A40
    bool IsIgnoredForProne() const { return m_bIgnoreForProne; }
    void SetIgnoredForProne(bool);
    // match: 0x01455DC0
    bool IsUsedForNearMiss() const { return m_bUseForNearMiss; }
    void SetUseForNearMiss(bool);
protected:
    virtual void MakeClientUpdateMessage();
    virtual void MakeDead();
private:
    /* 0x007C */ unsigned int m_uExistenceTiedTo;
    /* 0x0080 */ bool m_bTrueStatic;
    /* 0x0081 */ bool m_bDestroyOnDeath;
    /* 0x0082 */ bool m_bIgnoreForMoves;
    /* 0x0083 */ bool m_bIgnoreForCover;
    /* 0x0084 */ bool m_bIgnoreForProne;
    /* 0x0085 */ bool m_bUseForNearMiss;
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
    typedef Asura_ServerEntity_PhysicsObject PARENT_ASURA;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_PhysicsObject> s_xList;
};
#pragma warning(pop)

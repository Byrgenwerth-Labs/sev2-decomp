#pragma once

#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
#include "Core/Asura_HashedList.h" // guess: the body of FindEntity needs the complete list
class Asura_Message;
class Sniper2_Message_PhysicsObject_ClientUpdate;
// vtable: 0x019E1D00
// vtable: 0x019E1DB8
// vtable: 0x019E1E28
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ClientEntity_PhysicsObject : public Sniper2_ClientEntity_PhysicalObject, virtual public Asura_ClientEntity_PhysicsObject {
public:
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    static Sniper2_ClientEntity_PhysicsObject *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); } // match: 0x01721970
    static const Asura_Hashed_List<Sniper2_ClientEntity_PhysicsObject> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    bool IsIgnoredForMoves() { return m_bIgnoreForMoves; } // match: 0x017219D0
    bool IsIgnoredForCover() { return m_bIgnoreForCover; } // match: 0x01721A10
    bool IsIgnoredForProne() { return m_bIgnoreForProne; } // match: 0x01721A50
protected:
    Sniper2_ClientEntity_PhysicsObject(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_PhysicsObject();
    virtual void PostCreateInitialise();
    virtual void SetupDynamicObject(unsigned int uPhysicalObjectFlags);
    void ProcessClientUpdate(const Sniper2_Message_PhysicsObject_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    virtual void MakeDead();
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
    typedef Asura_ClientEntity_PhysicsObject PARENT_ASURA;
private:
    /* 0x007C */ bool m_bIgnoreForMoves;
    /* 0x007D */ bool m_bIgnoreForCover;
    /* 0x007E */ bool m_bIgnoreForProne;
    static Asura_Hashed_List<Sniper2_ClientEntity_PhysicsObject> s_xList;
public:
    // match: 0x01594410
    virtual void Update() { Asura_ClientEntity_PhysicsObject::Update(); Sniper2_ClientEntity_PhysicalObject::Update(); }
    // match: 0x01593BB0
    void SetIgnoredForMoves(bool bIgnore) { m_bIgnoreForMoves = bIgnore; }
    // match: 0x01593C00
    void SetIgnoredForCover(bool bIgnore) { m_bIgnoreForCover = bIgnore; }
    // match: 0x01593C50
    void SetIgnoredForProne(bool bIgnore) { m_bIgnoreForProne = bIgnore; }
};
#pragma warning(pop)

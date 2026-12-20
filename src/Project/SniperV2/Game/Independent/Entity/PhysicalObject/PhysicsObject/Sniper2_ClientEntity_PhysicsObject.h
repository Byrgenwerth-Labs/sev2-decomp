#pragma once

#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"

class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Sniper2_Message_PhysicsObject_ClientUpdate;

// pdbx: 0x24B5C, 432 bytes, vtable 0x019E1E28
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ClientEntity_PhysicsObject : public Sniper2_ClientEntity_PhysicalObject, virtual public Asura_ClientEntity_PhysicsObject {
public:
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    static Sniper2_ClientEntity_PhysicsObject *FindEntity(unsigned int uGUID);
    static const Asura_Hashed_List<Sniper2_ClientEntity_PhysicsObject> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    bool IsIgnoredForMoves();
    void SetIgnoredForMoves(bool bIgnore);
    bool IsIgnoredForCover();
    void SetIgnoredForCover(bool bIgnore);
    bool IsIgnoredForProne();
    void SetIgnoredForProne(bool bIgnore);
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
};
#pragma warning(pop)

#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"

class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T> class Asura_DynamicBVH;
class Asura_Entity;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// guess: the PDB gives this enum no header; the server and the client pickup test these two bits of m_uPickupFlags
enum {
    ASURA_PICKUPFLAG_IS_HIDDEN = 1,
    ASURA_PICKUPFLAG_IS_DROPPED = 2,
};

// vtable: 0x01953960
// vtable: 0x019539F8
// vtable: 0x01953A8C
class Asura_ServerEntity_PickupObject : virtual public Asura_ServerEntity_PhysicalObject {
    friend class Asura_UpdateMsgData_PickupObject; // guess: Asura_UpdateMsgData_PickupObject::FillPickupObject (0x00E1E370 +0x0029) reads the protected m_uPickupFlags directly
public:
    enum {
        CURRENT_CHUNK_VERSION = 1003,
        MIN_CHUNK_VERSION_FOR_RETAIL = 1,
    };
    static const Asura_DynamicBVH<Asura_ServerEntity_PickupObject> &GetPickupObjectBVH();
    static Asura_ServerEntity_PickupObject *FindEntity(unsigned int);
















    // match: 0x00E42910
    static const Asura_Hashed_List<Asura_ServerEntity_PickupObject> *GetList() { return &s_xList; }
    static void Reset();
    static Asura_ServerEntity_PickupObject *Create(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, unsigned int uPickupHash, bool bDropped);
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0x00
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual void Pickup(); // vtable +0x04
    bool IsHidden() const;
    void SetHidden(bool bSet);
    bool IsDropped() const;
    void SetDropped(bool bSet);









    // match: 0x00E41F50
    bool IsDestructionRequested() const { return m_fDestructTimer > 0.0f; }
    const Asura_Vector_3 &GetRespawnPosition() const;
    const Asura_Matrix_3x3 &GetRespawnOrientation() const;
    void SetRespawnPosition(const Asura_Vector_3 &);
    void SetRespawnOrientation(const Asura_Matrix_3x3 &);
    void GetWorldSpaceBB(Asura_Bounding_Box &xBB) const;
protected:
    Asura_ServerEntity_PickupObject(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_PickupObject();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void OnPickup(); // vtable +0x08
    virtual void OnRespawn(); // vtable +0x0C
    virtual void OnDropped(); // vtable +0x10
    /* 0x0008 */ Asura_ContainerWrapper_ServerInstance m_xContainer;
    /* 0x003C */ unsigned int m_uContainerHash;
    /* 0x0040 */ Asura_Vector_3 m_xRespawnPosition;
    /* 0x004C */ Asura_Matrix_3x3 m_xRespawnOrientation;
    /* 0x0070 */ float m_fRemovalTimeWhenDropped;
    /* 0x0074 */ float m_fRespawnTime;
    /* 0x0078 */ unsigned int m_uPickupFlags;
    /* 0x007C */ float m_fRespawnTimer;
    /* 0x0080 */ float m_fDropTimer;
    /* 0x0084 */ unsigned int m_iQuantity;
    /* 0x0088 */ int m_iMaxToSpawn;
    /* 0x008C */ int m_iNumSpawned;
    /* 0x0090 */ float m_fDestructTimer;
private:
    void InitContainer();
    static Asura_Hashed_List<Asura_ServerEntity_PickupObject> s_xList;
    static Asura_DynamicBVH<Asura_ServerEntity_PickupObject> s_xBVHTree;
    static bool s_bListHasChanged;
public:
    typedef Asura_ServerEntity_PhysicalObject PARENT;
};

// guess: the PDB gives the next two classes no header; only Asura_ServerEntity_PickupObject.cpp defines and uses their functions
class PickupEntityBVH_BBRetrievalWrapper {
public:
    static void GetAABB(Asura_ServerEntity_PickupObject &xEntity, Asura_Bounding_Box &xAABB);
};

class PickupEntityBVH_Iterator : public Asura_Hashed_List_It<Asura_ServerEntity_PickupObject> {
public:
    PickupEntityBVH_Iterator(const Asura_Hashed_List<Asura_ServerEntity_PickupObject> *pxList);
    void Next();
};

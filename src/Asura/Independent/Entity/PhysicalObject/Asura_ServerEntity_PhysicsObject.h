#pragma once

#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Physics/Asura_Physics_Object.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x019535E8
// vtable: 0x01953680
// pdbx: 0x14F45, 160 bytes
class Asura_ServerEntity_PhysicsObject : virtual public Asura_ServerEntity_PhysicalObject {
public:
    // match: 0x00E879F0
    static Asura_ServerEntity_PhysicsObject *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Asura_ServerEntity_PhysicsObject> *GetList();














    // match: 0x01595D10
    bool GetClientUpdated() const { return m_bClientUpdated; }
    // match: 0x00E40C90
    virtual bool HandleMessage(const Asura_Message *pxMsg) { return false; }
    // match: 0x00E3F870
    bool IsStatic() const { return (m_uPhysicalObjectFlags & 2) != 0; }
    // match: 0x01595D50
    void SetClientUpdated(bool bUpdated) { m_bClientUpdated = bUpdated; }
    void SetupPhysicsObject(ASURA_PHYSICS_OBJECT_TYPE ePhysicsObjectType, bool bUpdateWaypointBlocking);
    // match: 0x00E40C20
    virtual void Update() {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    Asura_ServerEntity_PhysicsObject(unsigned short usClassification, bool bAllocateDynamicsBlock);
    virtual ~Asura_ServerEntity_PhysicsObject();
    virtual void MakeClientUpdateMessage();
    virtual void ForceUpdateMessage();
public:
    typedef Asura_ServerEntity_PhysicalObject PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_PhysicsObject> s_xList;
    /* 0x0004 */ bool m_bClientUpdated;
};
// pdbx: 0x14F6C, 80 bytes
class Asura_MsgData_PhysicsObject_ClientUpdate : public Asura_Message_PhysicalObject_ClientUpdate {
public:
    void FillPhysics(const Asura_ServerEntity_PhysicsObject *pxPhysicsObj);
    typedef Asura_Message_PhysicalObject_ClientUpdate PARENT;
};
// match: 0x00E40D50
inline void Asura_ServerEntity_PhysicsObject::ForceUpdateMessage()
{
    m_bClientUpdated = false;
}










// match: 0x00E401F0
inline void Asura_MsgData_PhysicsObject_ClientUpdate::FillPhysics(const Asura_ServerEntity_PhysicsObject *pxPhysicsObj)
{
    FillPhysical(pxPhysicsObj);
}

#pragma once

#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_Trap.h"
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_OBB;
class Sniper2_Message_CreateTrap;
// vtable: 0x019E86A8
// vtable: 0x019E8740
// guess: Sniper2_ServerEntity_TripMine: out-of-line functions in Sniper2_ServerEntity_TripMine.cpp (10)
// vtable: 0x019E87D8
class Sniper2_ServerEntity_TripMine : public Sniper2_ServerEntity_Trap {
public:
    Sniper2_ServerEntity_TripMine(unsigned int uGuid, unsigned int uOwnerGuid, unsigned short usClassification);
    virtual ~Sniper2_ServerEntity_TripMine();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void HandleCreateMessage(const Sniper2_Message_CreateTrap &xData);
    static Sniper2_ServerEntity_TripMine *Create(const Asura_Message *pxMsg);
    static Sniper2_ServerEntity_TripMine *Create(const Sniper2_Message_CreateTrap *pxData, const unsigned int uOwnerGuid);
    static Asura_Entity *CreateForChunkRead(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ServerEntity_TripMine> *GetList();
    static Sniper2_ServerEntity_TripMine *FindEntity(unsigned int);
protected:
    virtual void GetTriggerOBB(Asura_OBB &xOBB) const;
    /* 0x00C4 */ Asura_Vector_3 m_xWireEndPosition;
    /* 0x00D0 */ Asura_Quat m_xWireEndOrientation;
public:
    typedef Sniper2_ServerEntity_Trap PARENT;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
    static Asura_Hashed_List<Sniper2_ServerEntity_TripMine> s_xList;
};

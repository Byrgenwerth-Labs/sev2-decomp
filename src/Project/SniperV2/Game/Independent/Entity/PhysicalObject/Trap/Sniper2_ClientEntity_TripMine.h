#pragma once

#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_Trap.h"
#include "Inventory/Items/Sniper2_InventoryItem_TripMine.h"

class Asura_Animation;
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_TripWire_BoneDataModifier_Entity;













// pdbx: 0x24D96, 512 bytes, vtable 0x019E8258
// vtable: 0x019E8130
// vtable: 0x019E81E8
// vtable: 0x019E8258
class Sniper2_ClientEntity_TripMine : public Sniper2_ClientEntity_Trap {



public:
    Sniper2_ClientEntity_TripMine(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_TripMine();
    virtual void Render();
    virtual void GetRenderAABB(Asura_Bounding_Box &xAABB) const;
    void GetWireEndPosition(Asura_Vector_3 &xPosition) const;
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    virtual void PostCreateInitialise();
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    // match: 0x01523050
    // Sniper2_ClientEntity_TripMine::GetList
    static const Asura_Hashed_List<Sniper2_ClientEntity_TripMine> *GetList() { return &s_xList; }
    static Sniper2_ClientEntity_TripMine *FindEntity(unsigned int);
protected:
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void CreatePlacementEffect() const;
    /* 0x00A4 */ unsigned int m_uWireEndSpikeSkinHash;
    /* 0x00A8 */ unsigned int m_uWireSkinHash;
    /* 0x00AC */ Asura_Animation *m_pxWireEndSpike;
    /* 0x00B0 */ Asura_Animation *m_pxWire;
    /* 0x00B4 */ Sniper2_TripWire_BoneDataModifier_Entity *m_pxWireEndModifier;
    /* 0x00B8 */ Asura_Vector_3 m_xWireEndSpikePosition;
    /* 0x00C4 */ Asura_Quat m_xWireEndSpikeOrientation;
    typedef Sniper2_ClientEntity_Trap PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_TripMine> s_xList;
};










// pdbx: 0x15F5C, 20 bytes, vtable 0x019E83E0
// vtable: 0x019E83E0
class Sniper2_TripWire_BoneDataModifier_Entity : public Sniper2_TripWire_BoneDataModifier {

public:
    Sniper2_TripWire_BoneDataModifier_Entity(Asura_Animation *pxWire, const Sniper2_ClientEntity_TripMine &xOwner);
    // match: 0x015D0A40
    // Sniper2_TripWire_BoneDataModifier_Entity::~Sniper2_TripWire_BoneDataModifier_Entity
    virtual ~Sniper2_TripWire_BoneDataModifier_Entity() { }
protected:
    virtual void GetWireEndPosition(Asura_Vector_3 &xPosition) const;
private:
    /* 0x0010 */ const Sniper2_ClientEntity_TripMine &m_xOwner;
    typedef Sniper2_TripWire_BoneDataModifier PARENT;
};

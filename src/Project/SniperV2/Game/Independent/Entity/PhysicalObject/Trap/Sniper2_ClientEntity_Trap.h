#pragma once

#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
class Asura_GUIMenu_Element_Image;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Sniper2_EntityDamage_ApplyToEntity;
static const float fPLACEMENT_CFX_LOS_DISTANCE = 0.5f;
// vtable: 0x019E7E68
// vtable: 0x019E7F20
// vtable: 0x019E7F90
class Sniper2_ClientEntity_Trap : public Sniper2_ClientEntity_PhysicalObject {
public:
    Sniper2_ClientEntity_Trap(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_Trap();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void OnDeath(const Sniper2_EntityDamage_ApplyToEntity &xDamage);
    void MakeExplosion();
    void SetOwnerGuid(unsigned int uGuid);
    // match: 0x01563AC0
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    unsigned int GetPlayerWhoDestroyedThisTrap();
    bool WasTrapShot();
    // match: 0x015CEA80
    void SetCreationTimeStamp(float fTime) { m_fCreationTime = fTime; }
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    // match: 0x015CF0E0
    virtual void PostCreateInitialise() { CreatePlacementEffect(); }
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    static const Asura_Hashed_List<Sniper2_ClientEntity_Trap> *GetList();
    // match: 0x01563B00
    static Sniper2_ClientEntity_Trap *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
protected:
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void CreatePlacementEffect() const; // vtable +0xB0
    /* 0x007C */ unsigned int m_uOwnerGuid;
    /* 0x0080 */ unsigned int m_uPFXExplosion;
    /* 0x0084 */ unsigned int m_uFusePFXID;
    /* 0x0088 */ unsigned int m_uShakeBP;
    /* 0x008C */ Asura_GUIMenu_Element_Image *m_pxIcon;
    /* 0x0090 */ bool m_bVisible;
    /* 0x0091 */ bool m_bWasShot;
    /* 0x0094 */ unsigned int m_uDestroyedBy;
    /* 0x0098 */ float m_fCreationTime;
    /* 0x009C */ float m_fTimeBeforeActive;
    /* 0x00A0 */ unsigned int m_uPlacementCFX;
public:
    typedef Sniper2_ClientEntity_PhysicalObject PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_Trap> s_xList;
};

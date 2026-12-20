#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"

template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x12464, 76 bytes, vtable 0x019EFF88
class Sniper2_ServerEntity_GhostImage : public Asura_Entity_Server {
public:
    Sniper2_ServerEntity_GhostImage(unsigned short uClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_GhostImage();
    static Sniper2_ServerEntity_GhostImage *FindEntity(const unsigned int);
    static const Asura_Hashed_List<Sniper2_ServerEntity_GhostImage> *GetList();
    static Asura_Entity *Create(unsigned int uGuid);
    static Sniper2_ServerEntity_GhostImage *Create(unsigned int uGuid, Asura_Vector_3 xPos, Asura_Matrix_3x3 xOri, unsigned int uOwnerGuid);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x016464B0
    virtual bool GetHasCreateMessage() const { return false; }
    void SetIsGhostImageVisible(bool bVisible);
    // match: 0x01645F00
    bool GetIsGhostImageVisible() { return m_bIsVisible; }
    // match: 0x01646880
    void SetGhostImageOrientation(Asura_Quat xOri) { m_xOrientation = xOri; }
    // match: 0x01645F40
    Asura_Quat GetGhostImageOrientation() { return m_xOrientation; }
    // match: 0x016468E0
    void SetGhostImagePosition(Asura_Vector_3 xPos) { m_xPosition = xPos; }
    // match: 0x01645FB0
    Asura_Vector_3 GetGhostImagePosition() { return m_xPosition; }
    // match: 0x01646940
    void SetGhostImageOwnerGuid(unsigned int uOwnerGuid) { m_uOwnerGuid = uOwnerGuid; }
    // match: 0x01646010
    unsigned int GetGhostImageOwnerGuid() { return m_uOwnerGuid; }
private:
    virtual void MakeClientUpdateMessage();
    static Asura_Hashed_List<Sniper2_ServerEntity_GhostImage> s_xList;
    /* 0x0028 */ unsigned int m_uOwnerGuid;
    /* 0x002C */ bool m_bIsVisible;
    /* 0x0030 */ Asura_Vector_3 m_xPosition;
    /* 0x003C */ Asura_Quat m_xOrientation;
public:
    typedef Asura_Entity_Server PARENT;
};

#pragma once

#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"

class Asura_NetMsg;
class Sniper2_ServerEntity_PhysicsObject;

// pdbx: 0x24D98, 64 bytes
class Sniper2_Message_PhysicsObject_ClientUpdate : public Sniper2_Message_PhysicalObject_ClientUpdate {
public:
    typedef Sniper2_Message_PhysicalObject_ClientUpdate PARENT;
    void FillPhysicsObject(const Sniper2_ServerEntity_PhysicsObject *pxPhysicsObject);






























    // match: 0x01593CA0
    bool IsIgnoredForMoves() const { return m_bIgnoreForMoves; }
    // match: 0x01593CE0
    bool IsIgnoredForCover() const { return m_bIgnoreForCover; }
    // match: 0x01593D20
    bool IsIgnoredForProne() const { return m_bIgnoreForProne; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x01594BF0
    static unsigned char GetNumFields() { return PARENT::GetNumFields() + 3; }
private:
    /* 0x003C */ bool m_bIgnoreForMoves;
    /* 0x003D */ bool m_bIgnoreForCover;
    /* 0x003E */ bool m_bIgnoreForProne;
};

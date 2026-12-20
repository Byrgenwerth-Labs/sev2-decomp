#pragma once

class Asura_ServerEntity_PickupObject;

// pdbx: 0x15F65, 4 bytes
class Asura_UpdateMsgData_PickupObject {
public:
    void FillPickupObject(const Asura_ServerEntity_PickupObject *pxPickupObject);
    unsigned int GetPickupFlags() const;
    static unsigned char GetNumFields();
    /* 0x0000 */ unsigned int m_uPickupFlags;
};

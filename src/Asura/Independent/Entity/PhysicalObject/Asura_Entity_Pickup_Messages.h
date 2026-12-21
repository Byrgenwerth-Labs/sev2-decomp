#pragma once

class Asura_ServerEntity_PickupObject;





































// pdbx: 0x15F65, 4 bytes
class Asura_UpdateMsgData_PickupObject {
public:
    void FillPickupObject(const Asura_ServerEntity_PickupObject *pxPickupObject);
    unsigned int GetPickupFlags() const;

    // match: 0x015CB1A0
    static unsigned char GetNumFields() { return 1; }
    /* 0x0000 */ unsigned int m_uPickupFlags;
};

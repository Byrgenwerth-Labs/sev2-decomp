#pragma once

#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Core/Asura_BitPacker.h"

class Sniper2_EntityDamage_Message_Trail {
public:
    static void Receive(Sniper2_BulletTrail_Data &xData, const void *pData);
    static void Send(const Sniper2_BulletTrail_Data &xData, unsigned int uFrom, float fDelay);
protected:
    void SetDamage(const Sniper2_BulletTrail_Data &xData);
    void GetDamage(Sniper2_BulletTrail_Data &xData, const void *pData);
    unsigned short GetMessageID() const;
    unsigned int GetDataSize() const;
    const void *GetData() const;
    void Pack(const Sniper2_BulletTrail_Data &xData);
    void Unpack(Sniper2_BulletTrail_Data &xData);
private:
    Sniper2_BulletTrail_Data m_xData;
    Asura_BitPacker m_xBitPacker;
    Asura_BitUnpacker m_xBitUnpacker;
    Sniper2_EntityDamage_Message_Trail(const void *pData);
    Sniper2_EntityDamage_Message_Trail(const Sniper2_EntityDamage_Message_Trail &);
    // match: 0x01608A80
    ~Sniper2_EntityDamage_Message_Trail() {}
    Sniper2_EntityDamage_Message_Trail &operator=(const Sniper2_EntityDamage_Message_Trail &);
};

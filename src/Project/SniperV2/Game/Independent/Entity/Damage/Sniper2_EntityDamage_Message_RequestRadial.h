#pragma once

#include "Core/Asura_BitPacker.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"

// pdbx: 0x1306B, 104 bytes
class Sniper2_Message_EntityDamage_RequestRadial {
public:
    static void Receive(Sniper2_EntityDamage_RequestRadial &xData, const void *pData);
    static void Send(const Sniper2_EntityDamage_RequestRadial &xData, unsigned int uFrom, float fDelay, unsigned int uPathIndex);
protected:
    void SetDamage(const Sniper2_EntityDamage_RequestRadial &xData);
    void GetDamage(Sniper2_EntityDamage_RequestRadial &xData, const void *pData);
    unsigned short GetMessageID() const;
    unsigned int GetDataSize() const;
    const void *GetData() const;
    void Pack(const Sniper2_EntityDamage_RequestRadial &xData);
    void Unpack(Sniper2_EntityDamage_RequestRadial &xData);
private:
    /* 0x0000 */ Sniper2_EntityDamage_RequestRadial m_xData;
    /* 0x0048 */ Asura_BitPacker m_xBitPacker;
    /* 0x005C */ Asura_BitUnpacker m_xBitUnpacker;
    Sniper2_Message_EntityDamage_RequestRadial(const void *pData);
    Sniper2_Message_EntityDamage_RequestRadial(const Sniper2_Message_EntityDamage_RequestRadial &);
    ~Sniper2_Message_EntityDamage_RequestRadial();
    Sniper2_Message_EntityDamage_RequestRadial &operator=(const Sniper2_Message_EntityDamage_RequestRadial &);
};




























// match: 0x01607200
inline Sniper2_Message_EntityDamage_RequestRadial::~Sniper2_Message_EntityDamage_RequestRadial() {}

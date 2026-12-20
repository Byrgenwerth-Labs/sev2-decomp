#pragma once

#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Core/Asura_BitPacker.h"

class Sniper2_Message_EntityDamage_ApplyToEnvironment {
public:
    static void Receive(Sniper2_EntityDamage_ApplyToEnvironment &xData, const void *pData);
    static void Send(const Sniper2_EntityDamage_ApplyToEnvironment &xData, unsigned int uFrom, unsigned int uTo, float fDelay, unsigned int uPathIndex);
protected:
    void SetDamage(const Sniper2_EntityDamage_ApplyToEnvironment &xData);
    void GetDamage(Sniper2_EntityDamage_ApplyToEnvironment &xData, const void *pData);
    unsigned short GetMessageID() const;
    unsigned int GetDataSize() const;
    const void *GetData() const;
    void Pack(const Sniper2_EntityDamage_ApplyToEnvironment &xData);
    void Unpack(Sniper2_EntityDamage_ApplyToEnvironment &xData);
private:
    Sniper2_EntityDamage_ApplyToEnvironment m_xData;
    Asura_BitPacker m_xBitPacker;
    Asura_BitUnpacker m_xBitUnpacker;
    Sniper2_Message_EntityDamage_ApplyToEnvironment(const void *pData);
    Sniper2_Message_EntityDamage_ApplyToEnvironment(const Sniper2_Message_EntityDamage_ApplyToEnvironment &);
    // match: 0x01606850
    ~Sniper2_Message_EntityDamage_ApplyToEnvironment() {}
    Sniper2_Message_EntityDamage_ApplyToEnvironment &operator=(const Sniper2_Message_EntityDamage_ApplyToEnvironment &);
};

#pragma once

#include "Core/Asura_BitPacker.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/Sniper2_Messages.h"
class Sniper2_Message_EntityDamage_RequestVictim_Cache_Entry;

// pdbx: 0x12F1F, 140 bytes
class Sniper2_Message_EntityDamage_RequestVictim {
public:
    static void Receive(Sniper2_EntityDamage_RequestVictim &xData, const void *pData);
    static void Send(const Sniper2_EntityDamage_RequestVictim &xData, unsigned int uFrom, unsigned int uTo, float fDelay, const bool bImmediate, const unsigned int uPathIndex);
    static void FlushCachedVictimMessage(const unsigned int uVictimGuid);
    static void FlushAllCachedVictimMessages();
protected:
    void SetDamage(const Sniper2_EntityDamage_RequestVictim &xData);
    void GetDamage(Sniper2_EntityDamage_RequestVictim &xData, const void *pData);
    unsigned short GetMessageID() const;
    unsigned int GetDataSize() const;
    const void *GetData() const;
    void Pack(const Sniper2_EntityDamage_RequestVictim &xData);
    void Unpack(Sniper2_EntityDamage_RequestVictim &xData);
private:
    /* 0x0000 */ Sniper2_EntityDamage_RequestVictim m_xData;
    /* 0x006C */ Asura_BitPacker m_xBitPacker;
    /* 0x0080 */ Asura_BitUnpacker m_xBitUnpacker;
    static Sniper2_Message_EntityDamage_RequestVictim_Cache_Entry s_axRequestVictimCache[10];
    static unsigned int s_uCacheIndex;
    Sniper2_Message_EntityDamage_RequestVictim(const void *pData);
    Sniper2_Message_EntityDamage_RequestVictim(const Sniper2_Message_EntityDamage_RequestVictim &);
    // match: 0x01607B90
    ~Sniper2_Message_EntityDamage_RequestVictim() {}
    Sniper2_Message_EntityDamage_RequestVictim &operator=(const Sniper2_Message_EntityDamage_RequestVictim &);
};

// guess: Sniper2_Message_EntityDamage_RequestVictim_Cache_Entry: read by 1 modules; narrowest common header (11 readers)
// pdbx: 0x12F2C, 120 bytes
class Sniper2_Message_EntityDamage_RequestVictim_Cache_Entry {
public:
    /* 0x0000 */ Sniper2_EntityDamage_RequestVictim m_xRequestVictimData;
    /* 0x006C */ unsigned int m_uFromGuid;
    /* 0x0070 */ unsigned int m_uToGuid;
    /* 0x0074 */ bool m_bSent;
};

#pragma once

#include "Core/Asura_BitPacker.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"

// vtable: 0x019EB9AC
class Sniper2_Message_EntityDamage_ApplyToEntity {
public:
    static void Receive(Sniper2_EntityDamage_ApplyToEntity &xData, const void *pData);
    static void Send(const Sniper2_EntityDamage_ApplyToEntity &xData, unsigned int uFrom, unsigned int uTo);
protected:
    void SetDamage(const Sniper2_EntityDamage_ApplyToEntity &xData);
    void GetDamage(Sniper2_EntityDamage_ApplyToEntity &xData, const void *pData);
    virtual unsigned short GetMessageID() const; // vtable +0x00
    unsigned int GetDataSize() const;
    const void *GetData() const;
    void Pack(const Sniper2_EntityDamage_ApplyToEntity &xData);
    void Unpack(Sniper2_EntityDamage_ApplyToEntity &xData);
private:
    /* 0x0004 */ Sniper2_EntityDamage_ApplyToEntity m_xData;
    /* 0x0078 */ Asura_BitPacker m_xBitPacker;
    /* 0x008C */ Asura_BitUnpacker m_xBitUnpacker;
    Sniper2_Message_EntityDamage_ApplyToEntity(const void *pData);
    Sniper2_Message_EntityDamage_ApplyToEntity(const Sniper2_Message_EntityDamage_ApplyToEntity &);
    // match: 0x01605350
    ~Sniper2_Message_EntityDamage_ApplyToEntity() {}
    Sniper2_Message_EntityDamage_ApplyToEntity &operator=(const Sniper2_Message_EntityDamage_ApplyToEntity &);
};

// vtable: 0x019EBA68
class Sniper2_Message_EntityDamage_ApplyExit_ToEntity {
public:
    static void Receive(Sniper2_EntityDamage_ApplyExit_ToEntity &xData, const void *pxData);
    static void Send(const Sniper2_EntityDamage_ApplyExit_ToEntity &xData, unsigned int uFrom, unsigned int uTo, float fDelay, unsigned int uPathIndex);
protected:
    void SetDamage(const Sniper2_EntityDamage_ApplyExit_ToEntity &xData);
    void GetDamage(Sniper2_EntityDamage_ApplyExit_ToEntity &xData, const void *pData);
    virtual unsigned short GetMessageID() const; // vtable +0x00
    unsigned int GetDataSize() const;
    const void *GetData() const;
    void Pack(const Sniper2_EntityDamage_ApplyExit_ToEntity &xData);
    void Unpack(Sniper2_EntityDamage_ApplyExit_ToEntity &xData);
private:
    /* 0x0004 */ Sniper2_EntityDamage_ApplyExit_ToEntity m_xData;
    /* 0x0054 */ Asura_BitPacker m_xBitPacker;
    /* 0x0068 */ Asura_BitUnpacker m_xBitUnpacker;
    Sniper2_Message_EntityDamage_ApplyExit_ToEntity(const void *pxData);
    Sniper2_Message_EntityDamage_ApplyExit_ToEntity(const Sniper2_Message_EntityDamage_ApplyExit_ToEntity &);
    // match: 0x01606470
    ~Sniper2_Message_EntityDamage_ApplyExit_ToEntity() {}
    Sniper2_Message_EntityDamage_ApplyExit_ToEntity &operator=(const Sniper2_Message_EntityDamage_ApplyExit_ToEntity &);
};

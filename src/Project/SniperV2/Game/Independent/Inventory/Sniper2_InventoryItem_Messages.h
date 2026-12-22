#pragma once

// pdbx: 0xAF92, 8 bytes
class Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem();
    ~Sniper2_Message_InventoryItem();
    // match: 0x016A5380
    void SetGroupHash(const unsigned int uHash) { m_uGroupHash = uHash; }
    // match: 0x0144D040
    unsigned int GetGroupHash() const { return m_uGroupHash; }
    // match: 0x016A53D0
    void SetItemHash(const unsigned int uHash) { m_uItemHash = uHash; }
    // match: 0x016A3EA0
    unsigned int GetItemHash() const { return m_uItemHash; }
    /* 0x0000 */ unsigned int m_uGroupHash;
    /* 0x0004 */ unsigned int m_uItemHash;
};
// pdbx: 0xAF9D, 12 bytes
class Sniper2_Message_InventoryItem_Reload : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_Reload();
    ~Sniper2_Message_InventoryItem_Reload();
    // match: 0x016CA9F0
    void SetRoundsInGun(const unsigned short usRoundsInGun) { m_usRoundsInGun = usRoundsInGun; }
    // match: 0x016CBF10
    unsigned short GetRoundsInGun() const { return m_usRoundsInGun; }
    // match: 0x016CAA40
    void SetRoundsInReserve(const unsigned short usRoundsInReserve) { m_usRoundsInReserve = usRoundsInReserve; }
    // match: 0x016CBF50
    unsigned short GetRoundsInReserve() const { return m_usRoundsInReserve; }
    /* 0x0008 */ unsigned short m_usRoundsInGun;
    /* 0x000A */ unsigned short m_usRoundsInReserve;
};
// pdbx: 0x24795, 16 bytes
class Sniper2_Message_InventoryItem_Collect : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_Collect();
    ~Sniper2_Message_InventoryItem_Collect();




































    // match: 0x016A5420
    void SetQuantity(const unsigned int uQuantity) { m_uQuantity = uQuantity; }
    // match: 0x016A5470
    void SetSpawnPickup(const bool bSpawnPickup) { m_bSpawnPickup = bSpawnPickup; }
    // match: 0x016A54C0
    void SetFillGun(const bool bFillGun) { m_bFillGun = bFillGun; }
    // match: 0x016A3EE0
    unsigned int GetQuantity() const { return m_uQuantity; }
    // match: 0x016A3F20
    bool GetSpawnPickup() const { return m_bSpawnPickup; }
    // match: 0x016A3F60
    bool GetFillGun() const { return m_bFillGun; }
private:
    /* 0x0008 */ unsigned int m_uQuantity;
    /* 0x000C */ bool m_bSpawnPickup;
    /* 0x000D */ bool m_bFillGun;
};


class Sniper2_Message_InventoryItem_BeginUsing : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_BeginUsing();
    ~Sniper2_Message_InventoryItem_BeginUsing();



    // match: 0x016A9A80
    void SetTransitionType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message transition type %d", uType); m_uTransitionType = uType; }
    unsigned int GetTransitionType() const;
    // match: 0x016A9B60
    void SetUsageType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message for usage type %d", uType); m_uUsageType = uType; }
    unsigned int GetUsageType() const;
    // match: 0x016A9C50
    void SetQuantity(const unsigned int uQuantity) { ASURA_ASSERTF(uQuantity < (1 << 16), "Not enough bits in message for quantity %d", uQuantity); m_uQuantity = uQuantity; }
    unsigned int GetQuantity() const;
    union {
        /* 0x0008 */ unsigned int m_uFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_uTransitionType : 8;
            /* 0x0008:8 */ unsigned int m_uUsageType : 8;
            /* 0x0008:16 */ unsigned int m_uQuantity : 16;
        };
    };
};

// pdbx: 0xAFC0, 12 bytes
class Sniper2_Message_InventoryItem_BeginIdling : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_BeginIdling();
    ~Sniper2_Message_InventoryItem_BeginIdling();








    // match: 0x016A8B10
    void SetTransitionType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message transition type %d", uType); m_uTransitionType = uType; }
    unsigned int GetTransitionType() const;
    // match: 0x016A8C00
    void SetUsageType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message for usage type %d", uType); m_uUsageType = uType; }
    unsigned int GetUsageType() const;
    // match: 0x016A8CF0
    void SetQuantity(const unsigned int uQuantity) { ASURA_ASSERTF(uQuantity < (1 << 16), "Not enough bits in message for quantity %d", uQuantity); m_uQuantity = uQuantity; }
    unsigned int GetQuantity() const;
    union {
        /* 0x0008 */ unsigned int m_uFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_uTransitionType : 8;
            /* 0x0008:8 */ unsigned int m_uUsageType : 8;
            /* 0x0008:16 */ unsigned int m_uQuantity : 16;
        };
    };
};

// pdbx: 0xAFCB, 12 bytes
class Sniper2_Message_InventoryItem_RequestBeginUsage : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_RequestBeginUsage();
    ~Sniper2_Message_InventoryItem_RequestBeginUsage();






    // match: 0x016AC0E0
    void SetTransitionType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message transition type %d", uType); m_uTransitionType = uType; }
    unsigned int GetTransitionType() const;
    // match: 0x016AC1D0
    void SetUsageType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message for usage type %d", uType); m_uUsageType = uType; }
    unsigned int GetUsageType() const;
    union {
        /* 0x0008 */ unsigned int m_uFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_uTransitionType : 8;
            /* 0x0008:8 */ unsigned int m_uUsageType : 8;
        };
    };
};

// pdbx: 0xAFD8, 12 bytes
class Sniper2_Message_InventoryItem_RequestEndUsage : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_RequestEndUsage();
    ~Sniper2_Message_InventoryItem_RequestEndUsage();






    // match: 0x016AC4C0
    void SetTransitionType(const unsigned int uType) { ASURA_ASSERTF(uType < (1 << 8), "Not enough bits in message transition type %d", uType); m_uTransitionType = uType; }
    unsigned int GetTransitionType() const;
    // match: 0x016AC5B0
    void SetInstant(bool bInstant) { m_bInstant = bInstant; }
    // match: 0x016AD1D0
    bool IsInstant() const { return m_bInstant; }
    union {
        /* 0x0008 */ unsigned int m_uFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_uTransitionType : 8;
            /* 0x0008:8 */ unsigned int m_bInstant : 1;
        };
    };
};

// match: 0x016ACFA0
inline unsigned int Sniper2_Message_InventoryItem_BeginUsing::GetTransitionType() const { return m_uTransitionType; }
// match: 0x0144D080
inline unsigned int Sniper2_Message_InventoryItem_BeginUsing::GetUsageType() const { return m_uUsageType; }
// match: 0x016ACFF0
inline unsigned int Sniper2_Message_InventoryItem_BeginUsing::GetQuantity() const { return m_uQuantity; }
// match: 0x016AD040
inline unsigned int Sniper2_Message_InventoryItem_BeginIdling::GetTransitionType() const { return m_uTransitionType; }
inline unsigned int Sniper2_Message_InventoryItem_BeginIdling::GetUsageType() const { return m_uUsageType; }
// match: 0x016AD090
inline unsigned int Sniper2_Message_InventoryItem_BeginIdling::GetQuantity() const { return m_uQuantity; }
// match: 0x016AD0E0
inline unsigned int Sniper2_Message_InventoryItem_RequestBeginUsage::GetTransitionType() const { return m_uTransitionType; }
// match: 0x016AD130
inline unsigned int Sniper2_Message_InventoryItem_RequestBeginUsage::GetUsageType() const { return m_uUsageType; }
// match: 0x016AD180
inline unsigned int Sniper2_Message_InventoryItem_RequestEndUsage::GetTransitionType() const { return m_uTransitionType; }

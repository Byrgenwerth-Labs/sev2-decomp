#pragma once

// pdbx: 0xAF92, 8 bytes
class Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem();
    ~Sniper2_Message_InventoryItem();
    void SetGroupHash(const unsigned int uHash);
    unsigned int GetGroupHash() const;
    void SetItemHash(const unsigned int uHash);
    unsigned int GetItemHash() const;
    /* 0x0000 */ unsigned int m_uGroupHash;
    /* 0x0004 */ unsigned int m_uItemHash;
};

// pdbx: 0xAF9D, 12 bytes
class Sniper2_Message_InventoryItem_Reload : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_Reload();
    ~Sniper2_Message_InventoryItem_Reload();
    void SetRoundsInGun(const unsigned short usRoundsInGun);
    unsigned short GetRoundsInGun() const;
    void SetRoundsInReserve(const unsigned short usRoundsInReserve);
    unsigned short GetRoundsInReserve() const;
    /* 0x0008 */ unsigned short m_usRoundsInGun;
    /* 0x000A */ unsigned short m_usRoundsInReserve;
};

// pdbx: 0x24795, 16 bytes
class Sniper2_Message_InventoryItem_Collect : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_Collect();
    ~Sniper2_Message_InventoryItem_Collect();
    void SetQuantity(const unsigned int uQuantity);
    void SetSpawnPickup(const bool bSpawnPickup);
    void SetFillGun(const bool bFillGun);
    unsigned int GetQuantity() const;
    bool GetSpawnPickup() const;
    bool GetFillGun() const;
private:
    /* 0x0008 */ unsigned int m_uQuantity;
    /* 0x000C */ bool m_bSpawnPickup;
    /* 0x000D */ bool m_bFillGun;
};

// pdbx: 0xAFB5, 12 bytes
class Sniper2_Message_InventoryItem_BeginUsing : public Sniper2_Message_InventoryItem {
public:
    Sniper2_Message_InventoryItem_BeginUsing();
    ~Sniper2_Message_InventoryItem_BeginUsing();
    void SetTransitionType(const unsigned int uType);
    unsigned int GetTransitionType() const;
    void SetUsageType(const unsigned int uType);
    unsigned int GetUsageType() const;
    void SetQuantity(const unsigned int uQuantity);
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
    void SetTransitionType(const unsigned int uType);
    unsigned int GetTransitionType() const;
    void SetUsageType(const unsigned int uType);
    unsigned int GetUsageType() const;
    void SetQuantity(const unsigned int uQuantity);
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
    void SetTransitionType(const unsigned int uType);
    unsigned int GetTransitionType() const;
    void SetUsageType(const unsigned int uType);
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
    void SetTransitionType(const unsigned int uType);
    unsigned int GetTransitionType() const;
    void SetInstant(bool bInstant);
    bool IsInstant() const;
    union {
        /* 0x0008 */ unsigned int m_uFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_uTransitionType : 8;
            /* 0x0008:8 */ unsigned int m_bInstant : 1;
        };
    };
};

#pragma once
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
class Asura_Blueprint;
class Asura_Chunk_Stream;
struct Asura_StaticMessage;
class Sniper2_Message_EndLevel : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 3,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const; void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x014F1000
    bool GetIsSuccess() const { return m_bIsSuccess; }
    // match: 0x014F1040
    unsigned int GetTextHashID() const { return m_uTextHashID; }
    // match: 0x014F1080
    unsigned int GetEndGameState() const { return m_uEndGameState; }
    // match: 0x014F06F0
    bool GetDisableFade() const { return m_bDisableFade; }
    void SetTextHashID(unsigned int);
    // match: 0x014F8C50
    void SetEndGameState(unsigned int uEndGameState) { m_uEndGameState = uEndGameState; }
    void SetDisableFade(bool);
    typedef Asura_StaticMessage_Base PARENT;
    // match: 0x014F8C00
    void SetIsSuccess(bool bSuccess) { m_bIsSuccess = bSuccess; }
private:
    /* 0x0000 */ bool m_bIsSuccess;
    /* 0x0004 */ unsigned int m_uTextHashID;
    /* 0x0008 */ unsigned int m_uEndGameState;
    /* 0x000C */ bool m_bDisableFade;
};
class Sniper2_Message_ConvertPlayerToAI : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x0157E530
    unsigned int GetGS2NodeGuid() const { return m_uGS2NodeGuid; }
    typedef Asura_StaticMessage_Base PARENT;
private:
    /* 0x0000 */ unsigned int m_uGS2NodeGuid;
    static Sniper2_Message_ConvertPlayerToAI *s_pxCurrentMessage;
public:
};
// pdbx: 0x24898, 4 bytes
class Sniper2_Message_HUD_Prompt_Request : public Asura_StaticMessage_Base {
public:
    void Initialise(Asura_StaticMessage *pxMessage);
    // match: 0x01683720
    unsigned int GetKeyID() const { return m_uPromptID; }
protected:
    /* 0x0000 */ unsigned int m_uPromptID;
    static char *s_szControlMaps[55];
    static Sniper2_Message_HUD_Prompt_Request *s_pxCurrentMessage;
public:
    typedef Asura_StaticMessage_Base PARENT;
};
// pdbx: 0x2489B, 16 bytes
class Sniper2_Message_Add_Tutorial_Prompt : public Sniper2_Message_HUD_Prompt_Request {
public:
    enum {
        CURRENT_CHUNK_VERSION = 10,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x01683760
    unsigned int GetPageID() const { return m_uPageHash; }
    unsigned int GetTextID() const { return m_uTextHash; } // match: 0x016837A0
    bool UseTimer() const { return m_bUseTimer; } // match: 0x016837E0
    // match: 0x01683820
    bool HighPriority() const { return m_bPriorityPrompt; }
    typedef Sniper2_Message_HUD_Prompt_Request PARENT;
private:
    /* 0x0004 */ bool m_bUseCustomText;
    /* 0x0005 */ bool m_bUseTimer;
    /* 0x0006 */ bool m_bPriorityPrompt;
    /* 0x0008 */ unsigned int m_uPageHash;
    /* 0x000C */ unsigned int m_uTextHash;
};
// pdbx: 0x236E1, 12 bytes
class Sniper2_Message_LockZoom : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x015539E0
    unsigned int GetTarget() const { return m_uTarget; }
    // match: 0x01553A20
    float GetCone() const { return m_fCone; }
    // match: 0x01553A60
    bool GetLockCamera() const { return m_bLockCamera; }
protected:
    /* 0x0000 */ unsigned int m_uTarget;
    /* 0x0004 */ float m_fCone;
    /* 0x0008 */ bool m_bLockCamera;
public:
    typedef Asura_StaticMessage_Base PARENT;
};
// pdbx: 0x236E4, 12 bytes
class Sniper2_Message_GiveWeapon : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x01553AA0
    unsigned int GetWeapon() const { return m_uWeapon; }
    // match: 0x01553AE0
    int GetQuantity() const { return m_iQuantity; }
    // match: 0x01553B20
    bool GetSpawnPickup() const { return m_bSpawnPickup; }
protected:
    /* 0x0000 */ unsigned int m_uWeapon;
    /* 0x0004 */ int m_iQuantity;
    /* 0x0008 */ bool m_bSpawnPickup;
public:
    typedef Asura_StaticMessage_Base PARENT;
};
// pdbx: 0x248A6, 4 bytes
class Sniper2_Message_SetBulletCamOverrideBlueprint : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x01531020
    unsigned int GetOverrideBlueprint() const { return m_uOverrideBlueprint; }
protected:
    /* 0x0000 */ unsigned int m_uOverrideBlueprint;
public:
    typedef Asura_StaticMessage_Base PARENT;
};
// guess: Sniper2_Message_Auto_Tag: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DDD, 1 bytes
class Sniper2_Message_Auto_Tag : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};
// guess: Sniper2_Message_ConvertAIToPlayer: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DDA, 1 bytes
class Sniper2_Message_ConvertAIToPlayer : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};
// guess: Sniper2_Message_DisableControls: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (4)
// pdbx: 0x239F9, 12 bytes
class Sniper2_Message_DisableControls : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    bool GetControlFlagged(unsigned int uControlID) const;
protected:
    static const unsigned int uBITFIELD_SIZE = 2;
    /* 0x0000 */ unsigned int m_uBitfieldSize;
    /* 0x0004 */ unsigned int m_auControlBitfields[2];
public:
    typedef Asura_StaticMessage_Base PARENT;
};
class Sniper2_Message_EnableControls : public Sniper2_Message_DisableControls {
};
// guess: Sniper2_Message_ForceCrouch: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD6, 1 bytes
class Sniper2_Message_ForceCrouch : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_ForceProne: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD7, 1 bytes
class Sniper2_Message_ForceProne : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_ForceScoped: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD4, 1 bytes
class Sniper2_Message_ForceScoped : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_ForceUnScoped: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD5, 1 bytes
class Sniper2_Message_ForceUnScoped : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_InfiltrateMode: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD8, 1 bytes
class Sniper2_Message_InfiltrateMode : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_Remove_Tutorial_Prompt: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x24CDD, 4 bytes
class Sniper2_Message_Remove_Tutorial_Prompt : public Sniper2_Message_HUD_Prompt_Request {
public:
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Sniper2_Message_HUD_Prompt_Request PARENT;
};

// guess: Sniper2_Message_ReturnToCheckpoint: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x24DE0, 1 bytes
class Sniper2_Message_ReturnToCheckpoint : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_SaveCheckpoint: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD3, 1 bytes
class Sniper2_Message_SaveCheckpoint : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_SquadOrAI_Leave_Turret: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23936, 1 bytes
class Sniper2_Message_SquadOrAI_Leave_Turret : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_SquadOrAI_Use_Turret: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23935, 4 bytes
class Sniper2_Message_SquadOrAI_Use_Turret : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    /* 0x0000 */ unsigned int m_uTurretToUseGuid;
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_Squad_AddOrRemove_Member: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23939, 8 bytes
class Sniper2_Message_Squad_AddOrRemove_Member : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    /* 0x0000 */ bool m_bAdd;
    /* 0x0004 */ unsigned int m_uGuidOfEntity;
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_Turret_Force_Occupier_Off: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DD9, 1 bytes
class Sniper2_Message_Turret_Force_Occupier_Off : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

// guess: Sniper2_Message_UnlockZoom: out-of-line functions in Sniper2_StaticMessage_Classes.cpp (3)
// pdbx: 0x23DDF, 1 bytes
class Sniper2_Message_UnlockZoom : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};





















// pdbx: 0x236D4, 16 bytes
class Sniper2_Message_ForceState : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x01511F50
    void SetWeaponSlotToUse(SNIPER2_WEAPON_SLOT eSlot) { m_uWeaponSlot = eSlot; }
    // match: 0x01511FA0
    void SetStanceToUse(Sniper2_ActorStance eStance) { m_uStance = eStance; }
    void SetAimingState(bool);
    void ForceStance(bool);
    void ForceAiming(bool);
    void ForceWeapon(bool);
    // match: 0x01553820
    SNIPER2_WEAPON_SLOT GetWeaponSlotToUse() const { return static_cast<SNIPER2_WEAPON_SLOT>(m_uWeaponSlot); }
    // match: 0x01553860
    bool GetAimingState() const { return m_bAiming; }
    // match: 0x015538A0
    Sniper2_ActorStance GetStanceToUse() const { return static_cast<Sniper2_ActorStance>(m_uStance); }
    // match: 0x015538E0
    bool IsForcingStance() const { return m_bForceStance; }
    // match: 0x01553920
    bool IsForcingAiming() const { return m_bForceADS; }
    // match: 0x01553960
    bool IsForcingWeapon() const { return m_bForceWeapon; }
    // match: 0x015539A0
    bool IsInstantTransition() const { return m_bInstantTransition; }
private:
    /* 0x0000 */ unsigned int m_uWeaponSlot;
    /* 0x0004 */ unsigned int m_uStance;
    /* 0x0008 */ bool m_bAiming;
    /* 0x0009 */ bool m_bForceStance;
    /* 0x000A */ bool m_bForceADS;
    /* 0x000B */ bool m_bForceWeapon;
    /* 0x000C */ bool m_bInstantTransition;
public:
};

































































































































































































































































































































































// pdbx: 0xEC9B, 12 bytes
class Enemy_Description {
public:
    // match: 0x0151D970
    Enemy_Description() : m_uEnemyBP(0), m_uEnemyBPType(0), m_uEnemyCount(1) {

    }
    /* 0x0000 */ unsigned int m_uEnemyBP;
    /* 0x0004 */ unsigned int m_uEnemyBPType;
    /* 0x0008 */ unsigned int m_uEnemyCount;
    const Enemy_Description &operator=(const Enemy_Description &xOther);
    Asura_Blueprint *GetBlueprint() const;
};
// pdbx: 0x236E7, 188 bytes
class Sniper2_Message_Incoming_Wave_Description : public Asura_StaticMessage_Base {
public:
    enum {
        uMAX_ENEMY_TYPES_PER_WAVE = 15,
    };
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x01700410
    const Enemy_Description *GetDescriptionByIndex(unsigned int uIndex) const { return uIndex < 15 ? &m_axEnemyDescriptionList[uIndex] : NULL; }
    unsigned int GetMaxDescriptionsPerWave() const;
    // match: 0x01700480
    unsigned int GetDescriptionsCount() const { return m_uDescriptionCount; }
    // match: 0x017004C0
    unsigned int GetWaveCount() const { return m_uWaveCount; }
protected:
    /* 0x0000 */ unsigned int m_uDescriptionCount;
    /* 0x0004 */ unsigned int m_uWaveCount;
public:
protected:
    /* 0x0008 */ Enemy_Description m_axEnemyDescriptionList[15];
public:
    typedef Asura_StaticMessage_Base PARENT;
private:
    static Sniper2_Message_Incoming_Wave_Description *s_pxThis;
};




















// pdbx: 0x236EB, 1 bytes
class Sniper2_Message_Display_Round_Stats : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    // match: 0x0151AAD0
    void Initialise(Asura_StaticMessage *pxMessage) {}
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    typedef Asura_StaticMessage_Base PARENT;
};

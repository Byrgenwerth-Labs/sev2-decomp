#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

template <typename T> class Asura_AbstractClassFactory;
class Asura_Chunk_Stream;
class Sniper2_Actor_AnimStateData;
class Sniper2_Actor_AnimStateData_Directional_Region;
class Sniper2_Actor_AnimStateData_RegionAngle;

// guess: SNIPER2_WEAPON_SLOT: read by 223 modules; narrowest common header (256 readers)
// pdbx: 0x9CC0, 4 bytes
enum SNIPER2_WEAPON_SLOT {
    SNIPER2_WEAPON_SLOT_SNIPERRIFLE = 0,
    SNIPER2_WEAPON_SLOT_PISTOL = 1,
    SNIPER2_WEAPON_SLOT_OTHER = 2,
    SNIPER2_WEAPON_SLOT_BINOS = 3,
    SNIPER2_WEAPON_SLOT_NUMSLOTS = 4,
};

// guess: Sniper2_ActorStance: read by 242 modules; narrowest common header (256 readers)
// pdbx: 0x9CD0, 4 bytes
enum Sniper2_ActorStance {
    SNIPER2_CROUCH = 0,
    SNIPER2_PRONE = 1,
    SNIPER2_STAND = 2,
    SNIPER2_INCAPACITATED = 3,
    SNIPER2_NUM_STANCES = 4,
};

// guess: Sniper2_AimingState: read by 256 modules; narrowest common header (256 readers)
// pdbx: 0x96FE, 4 bytes
enum Sniper2_AimingState {
    SNIPER2_AIMINGSTATE_BEGIN = 0,
    SNIPER2_AIM_WEAPON = 0,
    SNIPER2_AIM_GRENADE = 1,
    SNIPER2_AIM_LOW = 2,
    SNIPER2_AIM_NEUTRAL = 3,
    SNIPER2_AIMINGSTATE_END = 4,
};

// guess: Sniper2_MovementSpeed: read by 256 modules; narrowest common header (256 readers)
// pdbx: 0x96FC, 4 bytes
enum Sniper2_MovementSpeed {
    SNIPER2_MOVESPEED_BEGIN = 0,
    SNIPER2_MOVESPEED_IDLE = 0,
    SNIPER2_MOVESPEED_SLOW = 1,
    SNIPER2_MOVESPEED_MEDIUM = 2,
    SNIPER2_MOVESPEED_FAST = 3,
    SNIPER2_MOVESPEED_END = 4,
};

// guess: Sniper2_MovementState: read by 256 modules; narrowest common header (256 readers)
// pdbx: 0x96FA, 4 bytes
enum Sniper2_MovementState {
    SNIPER2_MOVESTATE_BEGIN = 0,
    SNIPER2_MOVESTATE_NORMAL = 0,
    SNIPER2_MOVESTATE_CROUCH = 1,
    SNIPER2_MOVESTATE_PRONE = 2,
    SNIPER2_MOVESTATE_COVER_MID = 3,
    SNIPER2_MOVESTATE_COVER_LEFT = 4,
    SNIPER2_MOVESTATE_COVER_RIGHT = 5,
    SNIPER2_MOVESTATE_INCAPACITATED = 6,
    SNIPER2_MOVESTATE_PATROL = 7,
    SNIPER2_MOVESTATE_CARRY_BODY = 8,
    SNIPER2_MOVESTATE_BEING_CARRIED = 9,
    SNIPER2_MOVESTATE_CROUCH_HIGH = 10,
    SNIPER2_MOVESTATE_END = 11,
};

// pdbx: 0x97C1, 704 bytes
class Sniper2_Actor_AnimWeaponStateData {
    friend class Sniper2_Chunk_AnimStateData;
public:
    Sniper2_Actor_AnimWeaponStateData();
    ~Sniper2_Actor_AnimWeaponStateData();
private:
    static Sniper2_Actor_AnimWeaponStateData *GetWeaponDataByHash(const unsigned int uWeaponHash);
    // match: 0x014E1D60
    static Sniper2_Actor_AnimWeaponStateData *AddNewWeaponData(const unsigned int uWeaponHash)
    {
        return s_xHashTree.AddNode(uWeaponHash);
    }
    static void ResetStorage();
    /* 0x0000 */ Sniper2_Actor_AnimStateData *m_aaapxAnimStateData[4][11][4];
    static Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData> s_xHashTree;
};

// pdbx: 0x9870, 4 bytes, vtable 0x01A04638
class Sniper2_Actor_AnimStateData {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    virtual Sniper2_Actor_AnimStateData *Duplicate() const; // vtable +0x04
    static Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData> &GetClassFactory();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x08
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x0C
    virtual ~Sniper2_Actor_AnimStateData(); // vtable +0x10
    virtual unsigned int GetAnimHash() const; // vtable +0x14
    virtual float GetAnimDurationModifier() const; // vtable +0x18
    virtual unsigned int GetWeaponHoldAnimHash() const; // vtable +0x1C
    virtual unsigned int GetWeaponLoweredAnimHash() const; // vtable +0x20
    virtual float GetWeaponLoweredMinTimer() const; // vtable +0x24
    virtual float GetWeaponLoweredMaxTimer() const; // vtable +0x28
    virtual unsigned int GetAimDownUpAnimHash() const; // vtable +0x2C
    virtual unsigned int GetAimRightLeftAnimHash() const; // vtable +0x30
    virtual unsigned int GetLookDownUpAnimHash() const; // vtable +0x34
    virtual unsigned int GetMovesBPHashID() const; // vtable +0x38
    virtual unsigned int GetMovesRightFootBPHashID() const; // vtable +0x3C
    virtual unsigned int GetBankLeftAnimHash() const; // vtable +0x40
    virtual unsigned int GetBankRightAnimHash() const; // vtable +0x44
    virtual unsigned int GetTurn45LeftAnimHash() const; // vtable +0x48
    virtual unsigned int GetTurn45RightAnimHash() const; // vtable +0x4C
    virtual unsigned int GetTurn90LeftAnimHash() const; // vtable +0x50
    virtual unsigned int GetTurn90RightAnimHash() const; // vtable +0x54
    virtual unsigned int GetTurn180LeftAnimHash() const; // vtable +0x58
    virtual unsigned int GetTurn180RightAnimHash() const; // vtable +0x5C
    virtual float GetAimMaxRightLeft() const; // vtable +0x60
    virtual float GetAimMaxDownUp() const; // vtable +0x64
    virtual unsigned int GetFidgetAnimTemplateID() const; // vtable +0x68
    virtual unsigned int GetHitReactionBPHash() const; // vtable +0x6C
    virtual unsigned int GetAnimBlendTemplateBlueprintHash() const; // vtable +0x70
    virtual unsigned int GetNumBlendRegions() const; // vtable +0x74
    virtual const Sniper2_Actor_AnimStateData_Directional_Region *GetBlendRegion(unsigned int uBlendRegion) const; // vtable +0x78
    virtual bool IsDirectional() const = 0; // vtable +0x7C
    static Sniper2_Actor_AnimStateData *CreateFromChunkStream(Asura_Chunk_Stream &xStream);
    static const Sniper2_Actor_AnimStateData *GetAnimStateData(const unsigned int uWeaponHash, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed);
    static const char *GetStateText(Sniper2_MovementState eMovementState, bool bTreatCoverAsOneState);
    static const char *GetStateText(Sniper2_MovementSpeed eMovementSpeed);
    static const char *GetStateText(Sniper2_AimingState eAimingState);
    static bool GetStateDescription(char *szOutputBuffer, unsigned int uBufferSize, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed);
    static void ResetStorage();
protected:
    Sniper2_Actor_AnimStateData();
public:
};

// pdbx: 0x98B9, 32 bytes, vtable 0x01A04870
class Sniper2_Actor_AnimStateData_Animation : public Sniper2_Actor_AnimStateData {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 2,
    };
    Sniper2_Actor_AnimStateData_Animation();
    virtual ~Sniper2_Actor_AnimStateData_Animation();
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual unsigned int GetAnimHash() const;
    virtual float GetAnimDurationModifier() const;
    virtual unsigned int GetMovesBPHashID() const;
    virtual unsigned int GetMovesRightFootBPHashID() const;
    virtual unsigned int GetHitReactionBPHash() const;
    virtual float GetAimMaxRightLeft() const;
    virtual float GetAimMaxDownUp() const;
    virtual bool IsDirectional() const;
protected:
    /* 0x0004 */ unsigned int m_uAnimHash;
    /* 0x0008 */ float m_fAnimDurationModifier;
    /* 0x000C */ unsigned int m_uMovesBPHash;
    /* 0x0010 */ unsigned int m_uMovesRightFootBPHash;
    /* 0x0014 */ unsigned int m_uHitReactionBP;
    /* 0x0018 */ float m_fMaxRightToLeft;
    /* 0x001C */ float m_fMaxDownToUp;
public:
    typedef Sniper2_Actor_AnimStateData PARENT;
};

// pdbx: 0x98CF, 64 bytes, vtable 0x01A04910
class Sniper2_Actor_AnimStateData_NonDirectional : public Sniper2_Actor_AnimStateData_Animation {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 1,
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_NonDirectional();
    virtual ~Sniper2_Actor_AnimStateData_NonDirectional();
    virtual unsigned int GetWeaponHoldAnimHash() const;
    virtual unsigned int GetWeaponLoweredAnimHash() const;
    virtual float GetWeaponLoweredMinTimer() const;
    virtual float GetWeaponLoweredMaxTimer() const;
    virtual unsigned int GetAimDownUpAnimHash() const;
    virtual unsigned int GetAimRightLeftAnimHash() const;
    virtual unsigned int GetLookDownUpAnimHash() const;
    virtual unsigned int GetFidgetAnimTemplateID() const;
protected:
    /* 0x0020 */ unsigned int m_uWeaponHoldAnimHash;
    /* 0x0024 */ unsigned int m_uWeaponLoweredAnimHash;
    /* 0x0028 */ float m_fWeaponLoweredMinTimer;
    /* 0x002C */ float m_fWeaponLoweredMaxTimer;
    /* 0x0030 */ unsigned int m_uAimDownUpAnimHash;
    /* 0x0034 */ unsigned int m_uAimRightLeftAnimHash;
    /* 0x0038 */ unsigned int m_uLookDownUpAnimHash;
    /* 0x003C */ unsigned int m_uFidgetAnimTemplateID;
public:
    typedef Sniper2_Actor_AnimStateData_Animation PARENT;
};

// pdbx: 0x98E3, 88 bytes, vtable 0x01A049B0
class Sniper2_Actor_AnimStateData_Idle : public Sniper2_Actor_AnimStateData_NonDirectional {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 1,
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_Idle();
    virtual ~Sniper2_Actor_AnimStateData_Idle();
    virtual unsigned int GetTurn45LeftAnimHash() const;
    virtual unsigned int GetTurn45RightAnimHash() const;
    virtual unsigned int GetTurn90LeftAnimHash() const;
    virtual unsigned int GetTurn90RightAnimHash() const;
    virtual unsigned int GetTurn180LeftAnimHash() const;
    virtual unsigned int GetTurn180RightAnimHash() const;
protected:
    /* 0x0040 */ unsigned int m_uTurn45LeftAnimHash;
    /* 0x0044 */ unsigned int m_uTurn45RightAnimHash;
    /* 0x0048 */ unsigned int m_uTurn90LeftAnimHash;
    /* 0x004C */ unsigned int m_uTurn90RightAnimHash;
    /* 0x0050 */ unsigned int m_uTurn180LeftAnimHash;
    /* 0x0054 */ unsigned int m_uTurn180RightAnimHash;
public:
    typedef Sniper2_Actor_AnimStateData_NonDirectional PARENT;
};

// pdbx: 0x98F7, 32 bytes, vtable 0x01A04A50
class Sniper2_Actor_AnimStateData_Directional : public Sniper2_Actor_AnimStateData {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 1,
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_Directional();
    virtual ~Sniper2_Actor_AnimStateData_Directional();
    virtual unsigned int GetAnimBlendTemplateBlueprintHash() const;
    virtual unsigned int GetNumBlendRegions() const;
    virtual const Sniper2_Actor_AnimStateData_Directional_Region *GetBlendRegion(unsigned int uBlendRegion) const;
    virtual bool IsDirectional() const;
    virtual unsigned int GetFidgetAnimTemplateID() const;
protected:
    /* 0x0004 */ unsigned int m_uBlendTemplateHash;
    /* 0x0008 */ unsigned int m_uNumBlendRegions;
    /* 0x000C */ Sniper2_Actor_AnimStateData_Directional_Region *m_apxRegions[4];
    /* 0x001C */ unsigned int m_uFidgetAnimTemplateID;
public:
    typedef Sniper2_Actor_AnimStateData PARENT;
};

// pdbx: 0x24717, 112 bytes
class Sniper2_Actor_AnimStateData_Directional_Region {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 0,
    };
    Sniper2_Actor_AnimStateData_Directional_Region(const Sniper2_Actor_AnimStateData_Directional &xParent);
private:
    Sniper2_Actor_AnimStateData_Directional_Region();
public:
    ~Sniper2_Actor_AnimStateData_Directional_Region();
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    unsigned int GetNumAnims() const;
    float GetTweenAngleACW() const;
    float GetTweenAngleCW() const;
    float GetAngle(const unsigned int uAnimItr) const;
    unsigned int GetTweenOnAnimFlags(const unsigned int uAnimItr) const;
    const Sniper2_Actor_AnimStateData_RegionAngle *GetAnimData(const unsigned int uAnimItr) const;
    unsigned int GetWeaponHoldAnimHash() const;
    unsigned int GetWeaponLoweredAnimHash() const;
    float GetWeaponLoweredMinTimer() const;
    float GetWeaponLoweredMaxTimer() const;
    unsigned int GetAimDownUpAnimHash() const;
    unsigned int GetAimRightLeftAnimHash() const;
    unsigned int GetLookDownUpAnimHash() const;
    unsigned int GetBankLeftAnimHash() const;
    unsigned int GetBankRightAnimHash() const;
    unsigned int GetFidgetAnimTemplateID() const;
private:
    /* 0x0000 */ const Sniper2_Actor_AnimStateData_Directional &m_xParent;
    /* 0x0004 */ float m_fTweenAngleACW;
    /* 0x0008 */ float m_fTweenAngleCW;
    /* 0x000C */ unsigned int m_uNumAnims;
    /* 0x0010 */ float m_afAngle[5];
    /* 0x0024 */ unsigned int m_auTweenOnAnimFlags[5];
    /* 0x0038 */ Sniper2_Actor_AnimStateData_RegionAngle *m_apxAnimData[5];
    /* 0x004C */ unsigned int m_uWeaponHoldAnimHash;
    /* 0x0050 */ unsigned int m_uWeaponLoweredAnimHash;
    /* 0x0054 */ float m_fWeaponLoweredMinTimer;
    /* 0x0058 */ float m_fWeaponLoweredMaxTimer;
    /* 0x005C */ unsigned int m_uAimDownUpAnimHash;
    /* 0x0060 */ unsigned int m_uAimRightLeftAnimHash;
    /* 0x0064 */ unsigned int m_uLookDownUpAnimHash;
    /* 0x0068 */ unsigned int m_uBankLeftAnimHash;
    /* 0x006C */ unsigned int m_uBankRightAnimHash;
public:
};

// pdbx: 0x24719, 36 bytes, vtable 0x01A04C98
class Sniper2_Actor_AnimStateData_RegionAngle : public Sniper2_Actor_AnimStateData_Animation {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 0,
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_RegionAngle(const Sniper2_Actor_AnimStateData_Directional_Region &xParent);
    virtual ~Sniper2_Actor_AnimStateData_RegionAngle();
    virtual unsigned int GetWeaponHoldAnimHash() const;
    virtual unsigned int GetWeaponLoweredAnimHash() const;
    virtual float GetWeaponLoweredMinTimer() const;
    virtual float GetWeaponLoweredMaxTimer() const;
    virtual unsigned int GetAimDownUpAnimHash() const;
    virtual unsigned int GetAimRightLeftAnimHash() const;
    virtual unsigned int GetLookDownUpAnimHash() const;
    virtual unsigned int GetBankLeftAnimHash() const;
    virtual unsigned int GetBankRightAnimHash() const;
    virtual unsigned int GetFidgetAnimTemplateID() const;
protected:
    /* 0x0020 */ const Sniper2_Actor_AnimStateData_Directional_Region &m_xParent;
public:
    typedef Sniper2_Actor_AnimStateData_Animation PARENT;
};

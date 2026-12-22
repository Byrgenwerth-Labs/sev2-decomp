#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Maths.h"

#define SNIPER2_ACTOR_ANIMSTATEDATA_MAX_BLEND_REGIONS 4
#define SNIPER2_ACTOR_ANIMSTATEDATA_MAX_ANIMS_PER_REGION 5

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

// guess: header-defined (Sniper2_Actor_AnimStateData.obj and Axon_Project_Brain.obj each hold a copy)
static const char *const g_aszSpeed[4] = {
    "Idle",
    "Slow",
    "Medium",
    "Fast",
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
    friend class Sniper2_Actor_AnimStateData;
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

// vtable: 0x01A04638
class Sniper2_Actor_AnimStateData {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x016E4FE0
    virtual Sniper2_Actor_AnimStateData *Duplicate() const
    {
        Sniper2_Actor_AnimStateData *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass, true))
        {
            return pxNewClass;
        }
        else
        {
            return NULL;
        }
    } // vtable +0x04
    // match: 0x016E4DE0
    static Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData> &GetClassFactory()
    {
        static Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData> xClassFactory;
        return xClassFactory;
    }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x08
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x0C
    virtual ~Sniper2_Actor_AnimStateData(); // vtable +0x10
    // match: 0x016E50A0
    virtual unsigned int GetAnimHash() const { return 0u; } // vtable +0x14
    // match: 0x016E50E0
    virtual float GetAnimDurationModifier() const { return 1.0f; } // vtable +0x18
    // match: 0x016E5120
    virtual unsigned int GetWeaponHoldAnimHash() const { return 0u; } // vtable +0x1C
    // match: 0x016E5160
    virtual unsigned int GetWeaponLoweredAnimHash() const { return 0u; } // vtable +0x20
    // match: 0x016E51A0
    virtual float GetWeaponLoweredMinTimer() const { return 0.0f; } // vtable +0x24
    // match: 0x016E51E0
    virtual float GetWeaponLoweredMaxTimer() const { return 1.0f; } // vtable +0x28
    // match: 0x016E5220
    virtual unsigned int GetAimDownUpAnimHash() const { return 0u; } // vtable +0x2C
    // match: 0x016E5260
    virtual unsigned int GetAimRightLeftAnimHash() const { return 0u; } // vtable +0x30
    // match: 0x016E52A0
    virtual unsigned int GetLookDownUpAnimHash() const { return 0u; } // vtable +0x34
    // match: 0x016E52E0
    virtual unsigned int GetMovesBPHashID() const { return 0u; } // vtable +0x38
    // match: 0x016E5320
    virtual unsigned int GetMovesRightFootBPHashID() const { return 0u; } // vtable +0x3C
    // match: 0x016E5360
    virtual unsigned int GetBankLeftAnimHash() const { return 0u; } // vtable +0x40
    // match: 0x016E53A0
    virtual unsigned int GetBankRightAnimHash() const { return 0u; } // vtable +0x44
    // match: 0x016E53E0
    virtual unsigned int GetTurn45LeftAnimHash() const { return 0u; } // vtable +0x48
    // match: 0x016E5420
    virtual unsigned int GetTurn45RightAnimHash() const { return 0u; } // vtable +0x4C
    // match: 0x016E5460
    virtual unsigned int GetTurn90LeftAnimHash() const { return 0u; } // vtable +0x50
    // match: 0x016E54A0
    virtual unsigned int GetTurn90RightAnimHash() const { return 0u; } // vtable +0x54
    // match: 0x016E54E0
    virtual unsigned int GetTurn180LeftAnimHash() const { return 0u; } // vtable +0x58
    // match: 0x016E5520
    virtual unsigned int GetTurn180RightAnimHash() const { return 0u; } // vtable +0x5C
    // match: 0x016E5560
    virtual float GetAimMaxRightLeft() const { return Asura_Maths::Deg90; } // vtable +0x60
    // match: 0x016E55A0
    virtual float GetAimMaxDownUp() const { return Asura_Maths::Deg90; } // vtable +0x64
    // match: 0x016E55E0
    virtual unsigned int GetFidgetAnimTemplateID() const { return 0xFFFFFFFFu; } // vtable +0x68
    // match: 0x016E5620
    virtual unsigned int GetHitReactionBPHash() const { return 0u; } // vtable +0x6C
    // match: 0x016E5660
    virtual unsigned int GetAnimBlendTemplateBlueprintHash() const { return 0u; } // vtable +0x70
    // match: 0x016E56A0
    virtual unsigned int GetNumBlendRegions() const { return 0u; } // vtable +0x74
    // match: 0x016E56E0
    virtual const Sniper2_Actor_AnimStateData_Directional_Region *GetBlendRegion(unsigned int) const
    {
        return NULL;
    } // vtable +0x78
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

// vtable: 0x01A04870
class Sniper2_Actor_AnimStateData_Animation : public Sniper2_Actor_AnimStateData {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 2,
    };
    Sniper2_Actor_AnimStateData_Animation();
    // match: 0x016E6670
    virtual ~Sniper2_Actor_AnimStateData_Animation() {}
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x016E6400
    virtual unsigned int GetAnimHash() const { return m_uAnimHash; }
    // match: 0x016E6440
    virtual float GetAnimDurationModifier() const { return m_fAnimDurationModifier; }
    // match: 0x016E6480
    virtual unsigned int GetMovesBPHashID() const { return m_uMovesBPHash; }
    // match: 0x016E64C0
    virtual unsigned int GetMovesRightFootBPHashID() const { return m_uMovesRightFootBPHash; }
    // match: 0x016E6500
    virtual unsigned int GetHitReactionBPHash() const { return m_uHitReactionBP; }
    // match: 0x016E6540
    virtual float GetAimMaxRightLeft() const { return m_fMaxRightToLeft; }
    // match: 0x016E6580
    virtual float GetAimMaxDownUp() const { return m_fMaxDownToUp; }
    // match: 0x016E65C0
    virtual bool IsDirectional() const { return false; }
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

// vtable: 0x01A04910
class Sniper2_Actor_AnimStateData_NonDirectional : public Sniper2_Actor_AnimStateData_Animation {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 1,
    };
    // match: 0x016E6A80
    static unsigned int GetStaticClassHash() { return 0x0F5125B8u; }
    // match: 0x016E6A30
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_NonDirectional();
    // match: 0x016E6D30
    virtual ~Sniper2_Actor_AnimStateData_NonDirectional() {}
    // match: 0x016E6AC0
    virtual unsigned int GetWeaponHoldAnimHash() const { return m_uWeaponHoldAnimHash; }
    // match: 0x016E6B00
    virtual unsigned int GetWeaponLoweredAnimHash() const { return m_uWeaponLoweredAnimHash; }
    // match: 0x016E6B40
    virtual float GetWeaponLoweredMinTimer() const { return m_fWeaponLoweredMinTimer; }
    // match: 0x016E6B80
    virtual float GetWeaponLoweredMaxTimer() const { return m_fWeaponLoweredMaxTimer; }
    // match: 0x016E6BC0
    virtual unsigned int GetAimDownUpAnimHash() const { return m_uAimDownUpAnimHash; }
    // match: 0x016E6C00
    virtual unsigned int GetAimRightLeftAnimHash() const { return m_uAimRightLeftAnimHash; }
    // match: 0x016E6C40
    virtual unsigned int GetLookDownUpAnimHash() const { return m_uLookDownUpAnimHash; }
    // match: 0x016E6C80
    virtual unsigned int GetFidgetAnimTemplateID() const { return m_uFidgetAnimTemplateID; }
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

// vtable: 0x01A049B0
class Sniper2_Actor_AnimStateData_Idle : public Sniper2_Actor_AnimStateData_NonDirectional {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 1,
    };
    // match: 0x016E7150
    static unsigned int GetStaticClassHash() { return 0xAA26D04Fu; }
    // match: 0x016E7100
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_Idle();
    // match: 0x016E7380
    virtual ~Sniper2_Actor_AnimStateData_Idle() {}
    // match: 0x016E7190
    virtual unsigned int GetTurn45LeftAnimHash() const { return m_uTurn45LeftAnimHash; }
    // match: 0x016E71D0
    virtual unsigned int GetTurn45RightAnimHash() const { return m_uTurn45RightAnimHash; }
    // match: 0x016E7210
    virtual unsigned int GetTurn90LeftAnimHash() const { return m_uTurn90LeftAnimHash; }
    // match: 0x016E7250
    virtual unsigned int GetTurn90RightAnimHash() const { return m_uTurn90RightAnimHash; }
    // match: 0x016E7290
    virtual unsigned int GetTurn180LeftAnimHash() const { return m_uTurn180LeftAnimHash; }
    // match: 0x016E72D0
    virtual unsigned int GetTurn180RightAnimHash() const { return m_uTurn180RightAnimHash; }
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

// vtable: 0x01A04A50
class Sniper2_Actor_AnimStateData_Directional : public Sniper2_Actor_AnimStateData {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 1,
    };
    // match: 0x016E7790
    static unsigned int GetStaticClassHash() { return 0x59952F0Fu; }
    // match: 0x016E7740
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_Directional();
    virtual ~Sniper2_Actor_AnimStateData_Directional();
    // match: 0x016E77D0
    virtual unsigned int GetAnimBlendTemplateBlueprintHash() const { return m_uBlendTemplateHash; }
    // match: 0x016E7810
    virtual unsigned int GetNumBlendRegions() const { return m_uNumBlendRegions; }
    virtual const Sniper2_Actor_AnimStateData_Directional_Region *GetBlendRegion(unsigned int uBlendRegion) const;
    // match: 0x016E7850
    virtual bool IsDirectional() const { return true; }
    // match: 0x016E7890
    virtual unsigned int GetFidgetAnimTemplateID() const { return m_uFidgetAnimTemplateID; }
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
    // match: 0x01758E70
    unsigned int GetNumAnims() const { return m_uNumAnims; }
    float GetTweenAngleACW() const { return m_fTweenAngleACW; }
    // match: 0x01758EF0
    float GetTweenAngleCW() const { return m_fTweenAngleCW; }
    float GetAngle(const unsigned int uAnimItr) const;
    unsigned int GetTweenOnAnimFlags(const unsigned int uAnimItr) const;
    const Sniper2_Actor_AnimStateData_RegionAngle *GetAnimData(const unsigned int uAnimItr) const;
    // match: 0x016E88D0
    unsigned int GetWeaponHoldAnimHash() const { return m_uWeaponHoldAnimHash; }
    // match: 0x016E8970
    unsigned int GetWeaponLoweredAnimHash() const { return m_uWeaponLoweredAnimHash; }
    // match: 0x016E8A10
    float GetWeaponLoweredMinTimer() const { return m_fWeaponLoweredMinTimer; }
    // match: 0x016E8AB0
    float GetWeaponLoweredMaxTimer() const { return m_fWeaponLoweredMaxTimer; }
    // match: 0x016E8B50
    unsigned int GetAimDownUpAnimHash() const { return m_uAimDownUpAnimHash; }
    // match: 0x016E8BF0
    unsigned int GetAimRightLeftAnimHash() const { return m_uAimRightLeftAnimHash; }
    // match: 0x016E8C90
    unsigned int GetLookDownUpAnimHash() const { return m_uLookDownUpAnimHash; }
    // match: 0x016E8D30
    unsigned int GetBankLeftAnimHash() const { return m_uBankLeftAnimHash; }
    // match: 0x016E8DD0
    unsigned int GetBankRightAnimHash() const { return m_uBankRightAnimHash; }
    // match: 0x016E8E70
    unsigned int GetFidgetAnimTemplateID() const { return m_xParent.GetFidgetAnimTemplateID(); }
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
// vtable: 0x01A04C98
class Sniper2_Actor_AnimStateData_RegionAngle : public Sniper2_Actor_AnimStateData_Animation {
public:
    enum {
        MIN_SUPPORTED_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 0,
    };
    // match: 0x016E8830
    static unsigned int GetStaticClassHash() { return 0x5DA18984u; }
    // match: 0x016E87E0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Sniper2_Actor_AnimStateData_RegionAngle(const Sniper2_Actor_AnimStateData_Directional_Region &xParent);
    // match: 0x016E8780
    virtual ~Sniper2_Actor_AnimStateData_RegionAngle() {}
    // match: 0x016E8870
    virtual unsigned int GetWeaponHoldAnimHash() const { return m_xParent.GetWeaponHoldAnimHash(); }
    // match: 0x016E8910
    virtual unsigned int GetWeaponLoweredAnimHash() const { return m_xParent.GetWeaponLoweredAnimHash(); }
    // match: 0x016E89B0
    virtual float GetWeaponLoweredMinTimer() const { return m_xParent.GetWeaponLoweredMinTimer(); }
    // match: 0x016E8A50
    virtual float GetWeaponLoweredMaxTimer() const { return m_xParent.GetWeaponLoweredMaxTimer(); }
    // match: 0x016E8AF0
    virtual unsigned int GetAimDownUpAnimHash() const { return m_xParent.GetAimDownUpAnimHash(); }
    // match: 0x016E8B90
    virtual unsigned int GetAimRightLeftAnimHash() const { return m_xParent.GetAimRightLeftAnimHash(); }
    // match: 0x016E8C30
    virtual unsigned int GetLookDownUpAnimHash() const { return m_xParent.GetLookDownUpAnimHash(); }
    // match: 0x016E8CD0
    virtual unsigned int GetBankLeftAnimHash() const { return m_xParent.GetBankLeftAnimHash(); }
    // match: 0x016E8D70
    virtual unsigned int GetBankRightAnimHash() const { return m_xParent.GetBankRightAnimHash(); }
    // match: 0x016E8E10
    virtual unsigned int GetFidgetAnimTemplateID() const { return m_xParent.GetFidgetAnimTemplateID(); }
protected:
    /* 0x0020 */ const Sniper2_Actor_AnimStateData_Directional_Region &m_xParent;
public:
    typedef Sniper2_Actor_AnimStateData_Animation PARENT;
};

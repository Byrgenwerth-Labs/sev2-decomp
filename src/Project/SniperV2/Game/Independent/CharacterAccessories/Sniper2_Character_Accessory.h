#pragma once

class Sniper2_ClientEntity_Actor;

// guess: SNIPER2_CHARACTER_ACCESSORY: named after this header
// pdbx: 0x16103, 4 bytes
enum SNIPER2_CHARACTER_ACCESSORY {
    SNIPER2_ACCESSORY_HELMET = 0,
    SNIPER2_ACCESSORY_GLASSES = 1,
    SNIPER2_ACCESSORY_MOUTH = 2,
    SNIPER2_ACCESSORY_TORSO_A = 3,
    SNIPER2_ACCESSORY_TORSO_B = 4,
    SNIPER2_ACCESSORY_LEG_A = 5,
    SNIPER2_ACCESSORY_LEG_B = 6,
    SNIPER2_ACCESSORY_GRENADES = 7,
    SNIPER2_ACCESSORY_NUM = 8,
};

// vtable: 0x01A0F638
class Sniper2_Character_Accessory {
public:
    Sniper2_Character_Accessory(unsigned int uBlueprintHash);






    // match: 0x017B6FB0
    virtual ~Sniper2_Character_Accessory() {} // vtable +0x00
    virtual void InitFromBlueprint(unsigned int uRootHash, unsigned int uBlueprintHash); // vtable +0x04
    void AttachAccessory(Sniper2_ClientEntity_Actor &xClient);
    void DetachAccessory(Sniper2_ClientEntity_Actor &xClient);
    void DestroyAccessory(Sniper2_ClientEntity_Actor &xClient);
    unsigned int GetAttachmentHash();
protected:
    /* 0x0004 */ unsigned int m_uDLCPackBlueprintHash;
    /* 0x0008 */ unsigned int m_uAttachmentHash;
};

// guess: Sniper2_Message_Actor_PlayBespokeAnim: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x1622C, 4 bytes
struct Sniper2_Message_Actor_PlayBespokeAnim {
    /* 0x0000 */ unsigned int m_uAnim;
    static const unsigned int uCURRENTVERSION;
};

// guess: Sniper2_Message_PlaySoundEvent_Extended: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x16228, 24 bytes
struct Sniper2_Message_PlaySoundEvent_Extended {
    /* 0x0000 */ unsigned int m_uSoundEventHash;
    /* 0x0004 */ bool m_bUsePosition;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ float m_fVolume;
    static const unsigned int uCURRENTVERSION;
};

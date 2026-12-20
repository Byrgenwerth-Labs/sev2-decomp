#pragma once

#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"

class Asura_MetaTag_Query;
class Axon_Gamescene_AnimTemplate_Entry;

// pdbx: 0x24DAE, 212 bytes, vtable 0x019CA25C
class Sniper2_GS2_AnimSequenceData_Handler : public Axon_GS2_AnimSequenceData_Handler {
public:
    Sniper2_GS2_AnimSequenceData_Handler();
    virtual bool CanBeDestroyed() const;
    void DestroyAttachment();
    unsigned int GetAttachmentID() const;
protected:
    virtual void UpdateFromAnimFlags();
    virtual bool CanPlayExitAnim();
    virtual void PlayExitAnim(const Asura_MetaTag_Query &xMetaTagContext, const Axon_Gamescene_AnimTemplate_Entry &xExitEntry);
private:
    /* 0x00CC */ unsigned int m_uAttachmentID;
    /* 0x00D0 */ unsigned int m_uExitAnimControllerHash;
public:
    typedef Axon_GS2_AnimSequenceData_Handler PARENT;
};

// guess: Sniper2_Gamescene_AnimTemplate_System: read by 1 modules; narrowest common header (3 readers)
// pdbx: 0x1750C, 4 bytes, vtable 0x019CA254
class Sniper2_Gamescene_AnimTemplate_System : public Axon_Gamescene_AnimTemplate_System {
};

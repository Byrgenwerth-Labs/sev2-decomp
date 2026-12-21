#pragma once

#include "Entity/Asura_Entity_Renderable.h"

class Asura_Bounding_Box;
class Asura_Cutscene;
class Asura_Message;
// vtable: 0x0194A0A8
// vtable: 0x0194A118
class Asura_ClientEntity_CutsceneController : public Asura_Entity_Renderable {
public:
    Asura_ClientEntity_CutsceneController(unsigned short usClassification);
    virtual ~Asura_ClientEntity_CutsceneController();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void Render();
    virtual void SetTexturePriority();
    const Asura_Cutscene *GetCutscene() const;
protected:
    Asura_Cutscene *GetCutscene();
public:
    bool IsInitialised() const;
    unsigned int GetCutsceneHash() const;
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const;
private:
    /* 0x0058 */ Asura_Cutscene *m_pxCutscene;
    /* 0x005C */ bool m_bInitialised;
    /* 0x005D */ bool m_bPlaying;
    /* 0x0060 */ unsigned int m_uCutsceneHash;
};

// guess: Asura_Message_CutsceneEventState: read by 2 modules; narrowest common header (3 readers)
// pdbx: 0x1FCD9, 4 bytes
struct Asura_Message_CutsceneEventState {
    /* 0x0000 */ unsigned int m_uEnabledEvents;
};

// RULE-EXCEPTION: R1, PDB defines distinct struct Asura_Message_Cutscene_SetCamera (0x1FCDB) in this header separate from StaticMessages class (0x23F4A)
// pdbx: 0x1FCDB, 4 bytes
struct Asura_Message_Cutscene_SetCamera {
    /* 0x0000 */ unsigned int m_uCameraHash;
};

// RULE-EXCEPTION: R1, PDB defines distinct struct Asura_Message_CutsceneEventID (0x1FCD7) in this header separate from StaticMessages class
// pdbx: 0x1FCD7, 4 bytes
struct Asura_Message_CutsceneEventID {
    /* 0x0000 */ int m_iEventID;
};

// guess: Asura_Msg_ActivateCutscene: read by 2 modules; narrowest common header (3 readers)
// pdbx: 0x1FCD5, 16 bytes
struct Asura_Msg_ActivateCutscene {
    enum {
        FLAG_STARTS_ACTIVE = 1,
        FLAG_SKIP_MESSSAGES_AFTER_LOAD = 2,
    };
    /* 0x0000 */ unsigned int m_uHash;
    /* 0x0004 */ float m_fTimer;
    /* 0x0008 */ unsigned int m_uEnabledEvents;
    /* 0x000C */ unsigned char m_ucFlags;
};

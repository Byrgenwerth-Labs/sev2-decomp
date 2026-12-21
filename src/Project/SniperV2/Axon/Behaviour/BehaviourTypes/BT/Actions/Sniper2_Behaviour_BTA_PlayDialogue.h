#pragma once
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Axon_Brain;
class Axon_Project_Brain;

// guess: SNIPER2_DIALOGUE_TYPE: read by 2 modules; narrowest common header (2 readers)
// pdbx: 0xD0A8, 4 bytes
enum SNIPER2_DIALOGUE_TYPE {
    SNIPER2_DIALOGUE_TYPE_HEARDFOOTSTEP = 0,
    SNIPER2_DIALOGUE_TYPE_HEARDPLAYERROCK = 1,
    SNIPER2_DIALOGUE_TYPE_HEARDSHOT = 2,
    SNIPER2_DIALOGUE_TYPE_SPOTENEMY = 3,
    SNIPER2_DIALOGUE_TYPE_OTHER_GRENADE = 4,
    SNIPER2_DIALOGUE_TYPE_OTHER_EXPLOSION = 5,
    SNIPER2_DIALOGUE_TYPE_OTHER_SPOTALLYCORPSE = 6,
    SNIPER2_DIALOGUE_TYPE_OTHER_SPOTALLYDEATH = 7,
    SNIPER2_DIALOGUE_TYPE_OTHER_CHOSERESCUEALLY = 8,
    SNIPER2_DIALOGUE_TYPE_OTHER_RESCUEALLY = 9,
    SNIPER2_DIALOGUE_TYPE_OTHER_SEARCHFORPLAYER = 10,
    SNIPER2_DIALOGUE_TYPE_OTHER_INCAPACITATED = 11,
    SNIPER2_DIALOGUE_TYPE_PASS_RETURNTOPASSIVE = 12,
    SNIPER2_DIALOGUE_TYPE_OTHER_THROWGRENADE = 13,
    SNIPER2_DIALOGUE_TYPE_OTHER_RELOAD = 14,
    SNIPER2_DIALOGUE_TYPE_OTHER_PAIN = 15,
    SNIPER2_DIALOGUE_TYPE_OTHER_DEATH = 16,
    SNIPER2_DIALOGUE_TYPE_AGG_CHATTER = 17,
    SNIPER2_DIALOGUE_TYPE_OTHER_START_FIRING = 18,
    SNIPER2_DIALOGUE_TYPE_OTHER_BECOME_ALERT = 19,
    SNIPER2_DIALOGUE_TYPE_ALERT_CHATTER = 20,
    SNIPER2_DIALOGUE_TYPE_ALERT_FIND_PLAYER = 21,
    SNIPER2_DIALOGUE_TYPE_MAX_TYPES = 22,
};
class Sniper2_Behaviour_BTA_PlayDialogue : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_PlayDialogue(Axon_Brain &xBrain);
    virtual ~Sniper2_Behaviour_BTA_PlayDialogue();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
    void ChooseAndPlayDialogueEventTypeFromReadValue();
    void ProcessHeardFootStep();
    void ProcessHeardRock();
    void ProcessHeardShot();
    void ProcessSpottedEnemy();
    void ProcessAggressiveChatter();
    void ProcessStartFiring();
    void ProcessSearchForPlayer();
protected:
    Axon_Project_Brain &GetProjectBrain() const;
    /* 0x003C */ SNIPER2_DIALOGUE_TYPE m_eDialogueType;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
// match: 0x0148E7A0
inline Axon_Project_Brain &Sniper2_Behaviour_BTA_PlayDialogue::GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }

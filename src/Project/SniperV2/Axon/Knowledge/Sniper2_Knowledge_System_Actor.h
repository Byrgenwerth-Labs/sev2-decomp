#pragma once

#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Core/Axon_Sound_Registry.h"
class Asura_Chunk_Stream;
class Asura_Vector_3;
class Axon_Project_Brain;
class Sniper2_Knowledge;
class Sniper2_Sense_Hearing;
class Sniper2_Sense_Hearing_Actor;
class Sniper2_Sense_Touch;
class Sniper2_Sense_Touch_Actor;
class Sniper2_Sense_Vision;
class Sniper2_Sense_Vision_Actor;
class Sniper2_ServerEntity_Actor;
class Sniper2_SquadTarget;
// vtable: 0x019D4408
class Sniper2_Knowledge_System_Actor : public Sniper2_Knowledge_System {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Sniper2_Knowledge_System PARENT;
    Sniper2_Knowledge_System_Actor(Axon_Project_Brain &xBrain);
    virtual ~Sniper2_Knowledge_System_Actor();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    virtual void Shutdown();
































    // match: 0x014CA770
    Sniper2_ServerEntity_Actor &GetOwnerActor() const { return GetProjectBrain().GetActor(); }
    virtual void UpdatePositionAndDirection(Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection); // vtable +0x4C
    virtual void RenderDebugInfo();

    // match: 0x01453FD0
    Sniper2_Knowledge *GetBestHearingKnowledge() const { return m_pxBestHearingKnowledge; }
    // match: 0x014BFA10
    virtual Sniper2_Knowledge *GetBestKnowledge() const { return m_pxBestThreatKnowledge; }

    Sniper2_Knowledge *GetKnowledgeOfActor(const unsigned int uActorGuid);
    void UpdateKnowledgeFromSquad(const Sniper2_SquadTarget *pxTarget);

    // match: 0x014A6130
    bool HasThreat() const { return m_pxBestThreatKnowledge != NULL; }
    void AddTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance);
    Sniper2_Sense_Hearing_Actor *GetActorHearingSense();
    const Sniper2_Sense_Hearing_Actor *GetActorHearingSense() const;
    Sniper2_Sense_Touch_Actor *GetActorTouchSense();
    Sniper2_Sense_Vision_Actor *GetActorVisionSense();
    bool IsInVision(unsigned int uEntityGuid);
    unsigned int GetResolvedGuid(const unsigned int uGuid) const;
    bool GetClassificationAndPositions(const unsigned int uGuid, unsigned short &usClassification, Asura_Vector_3 &xPosition, Asura_Vector_3 &xEyePosition, Asura_Vector_3 &xUsToThreatVec, float &fUsToThreatDist) const;
    void OnPause();



















    // match: 0x014CA7D0
    bool ShouldDiscardOldKnowledge() const { return GetProjectBrain().ShouldDiscardOldKnowledge(); }


    // match: 0x014C0AC0
    Axon_Project_Brain &GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
protected:
    virtual Sniper2_Sense_Vision *CreateVisionSense();
    virtual Sniper2_Sense_Hearing *CreateHearingSense();
    virtual Sniper2_Sense_Touch *CreateTouchSense();
    void CheckForDialogueEvent(Sniper2_Knowledge *pxVisionKnowledge, Sniper2_Knowledge *pxHearingKnowledge, Sniper2_Knowledge *pxTouchKnowledge);
    virtual void UpdateBestKnowledge(const float fTimeslice); // vtable +0x50
    virtual void UpdateForcedTargetKnowledge(const float fTimeslice); // vtable +0x54
    Sniper2_Knowledge *EvaluateBestKnowledge(Sniper2_Knowledge *pxVisionKnowledgeToConsider, Sniper2_Knowledge *pxHearingKnowledgeToConsider, Sniper2_Knowledge *pxTouchKnowledgeToConsider);
    /* 0x0054 */ Sniper2_Knowledge *m_pxBestThreatKnowledge;
    /* 0x0058 */ Sniper2_Knowledge *m_pxBestHearingKnowledge;
    /* 0x005C */ Sniper2_Knowledge *m_pxForcedTargetKnowledge;
    /* 0x0060 */ unsigned int m_uBestThreatGuid;
    unsigned int GetBestThreatGuid() const;
    /* 0x0064 */ unsigned int m_uLastKnowledgeIDThatPlayedDialogue;
    /* 0x0068 */ bool m_bLastKnowledgeThatPlayedDialogueWasHistorical;
public:
};

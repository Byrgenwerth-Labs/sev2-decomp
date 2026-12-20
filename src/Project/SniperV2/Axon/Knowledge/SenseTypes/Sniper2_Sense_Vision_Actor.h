#pragma once

#include "Knowledge/SenseTypes/Sniper2_Sense_Vision.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System_Actor;
class Sniper2_ServerEntity_Actor;

// guess: Sniper2_Sense_Vision_Actor: out-of-line functions in Sniper2_Sense_Vision_Actor.cpp (28)
// pdbx: 0x24D75, 72 bytes, vtable 0x019D5178
class Sniper2_Sense_Vision_Actor : public Sniper2_Sense_Vision {
public:
    class Sniper2_ActorThreatInfo;
    struct ChunkData;
    class Sniper2_ActorThreatInfo {
    public:
        Sniper2_ActorThreatInfo();
        void Initialise(const Sniper2_ServerEntity_Actor *pxThreatActor, const Asura_Vector_3 &xOurPosition);
        /* 0x0000 */ unsigned int m_uActorGuid;
        /* 0x0004 */ unsigned int m_uActorCarriedGuid;
        /* 0x0008 */ unsigned short m_usClassification;
        /* 0x000C */ Asura_Vector_3 m_xFootPosition;
        /* 0x0018 */ Asura_Vector_3 m_xEyePosition;
        /* 0x0024 */ Asura_Vector_3 m_xDirection;
        /* 0x0030 */ float m_fDistance;
        /* 0x0034 */ Asura_Vector_3 m_xVelocity;
        /* 0x0040 */ unsigned int m_uAllegianceBP;
        /* 0x0044 */ float m_fPlayerLightValue;
        union {
            /* 0x0048 */ unsigned int m_uFlags;
            struct {
                /* 0x0048:0 */ unsigned int m_bInCover : 1;
                /* 0x0048:1 */ unsigned int m_bCrouched : 1;
                /* 0x0048:2 */ unsigned int m_bProne : 1;
                /* 0x0048:3 */ unsigned int m_bDead : 1;
                /* 0x0048:4 */ unsigned int m_bInvisible : 1;
                /* 0x0048:5 */ unsigned int m_bCurrentTarget : 1;
                /* 0x0048:6 */ unsigned int m_bIsPlayer : 1;
            };
        };
    };
    struct ChunkData {
        enum {
            CURRENT_CHUNK_VERSION = 0,
        };
    };
    typedef Sniper2_Sense_Vision PARENT;
    Sniper2_Sense_Vision_Actor(Sniper2_Knowledge_System_Actor *pxKnowledge);
    virtual ~Sniper2_Sense_Vision_Actor();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update(const float fTimeslice);
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual Sniper2_Knowledge *CalculateBestVisionKnowledge(); // vtable +0x28
    virtual void TargetingPrioritiesChanged();
    virtual Sniper2_Knowledge *GetVisionKnowledgeOfActor(const unsigned int uActorGuid) const; // vtable +0x2C
    virtual void RenderDebugInfo();
    bool IsKnowledgeInList(unsigned int uGuid);
    void AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge);
    void DestroyAllKnowledgeExcept(Sniper2_Knowledge *pxKnowledgeToKeep);
    static void AddConsoleCmdsAndVars();
protected:
    Sniper2_Knowledge_System_Actor *GetActorKnowledgeSystem();
    const Sniper2_Knowledge_System_Actor *GetActorKnowledgeSystem() const;
    virtual Sniper2_Knowledge *AddKnowledgeToList(const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo, Sniper2_Knowledge *pxKnowledge); // vtable +0x30
    virtual bool ShouldCullOnLOS(const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo); // vtable +0x34
    void SetFieldOfView(unsigned int uViewConeIndex);
    float ScoreActor(const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo, Sniper2_Knowledge *pxKnowledge);
    void UpdateKnowledgeCanSee(Sniper2_Knowledge *&pxKnowledge, const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo);
    void UpdateKnowledgeCantSee(Sniper2_Knowledge *&pxKnowledge, const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo);
    void UpdateKnowledgeNotSet(Sniper2_Knowledge *&pxKnowledge, const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo);
    void UpdateKnowledgeNew(Sniper2_Knowledge *&pxKnowledge, const Sniper2_Sense_Vision_Actor::Sniper2_ActorThreatInfo &xThreatInfo);
public:
};

#pragma once

#include "Knowledge/SenseTypes/Sniper2_Sense_Touch.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System_Actor;
class Sniper2_ServerEntity_Actor;

// guess: Sniper2_Sense_Touch_Actor: out-of-line functions in Sniper2_Sense_Touch_Actor.cpp (13)
// pdbx: 0x24DFA, 72 bytes, vtable 0x019D4E38
class Sniper2_Sense_Touch_Actor : public Sniper2_Sense_Touch {
public:
    struct ChunkData {
        enum {
            CURRENT_VERSION = 0,
        };
    };
    typedef Sniper2_Sense_Touch PARENT;
    Sniper2_Sense_Touch_Actor(Sniper2_Knowledge_System_Actor *pxKnowledgeSystem);
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update(const float fTimeslice);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual Sniper2_Knowledge *CalculateBestTouchKnowledge(); // vtable +0x34
    virtual void TargetingPrioritiesChanged();
    void AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge);
protected:
    virtual Sniper2_Knowledge_System_Actor *GetActorKnowledgeSystem();
    virtual bool ShouldCullTouch(const unsigned int uGuid);
    virtual void FindTouchedEnemies(); // vtable +0x38
    virtual void AddTouchToKnowledge(const Sniper2_ServerEntity_Actor *const pxTargetEntity, const Sniper2_ServerEntity_Actor &xOwnerActor); // vtable +0x3C
private:
    /* 0x003C */ float m_fPlayerDetectDistance;
    /* 0x0040 */ float m_fPlayerDetectTime;
    /* 0x0044 */ float m_fPlayerBehindUsTime;
public:
};

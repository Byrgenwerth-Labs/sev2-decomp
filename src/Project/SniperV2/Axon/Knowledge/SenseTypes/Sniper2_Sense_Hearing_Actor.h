#pragma once

#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Message;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System_Actor;

// guess: Sniper2_Sense_Hearing_Actor: out-of-line functions in Sniper2_Sense_Hearing_Actor.cpp (20)
// pdbx: 0x24D73, 52 bytes, vtable 0x019D4A9C
class Sniper2_Sense_Hearing_Actor : public Sniper2_Sense_Hearing {
public:
    struct ChunkData {
        enum {
            CURRENT_CHUNK_VERSION = 0,
        };
    };
    typedef Sniper2_Sense_Hearing PARENT;
    Sniper2_Sense_Hearing_Actor(Sniper2_Knowledge_System_Actor *pxKnowledgeSystem);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update(const float fTimeslice);
    virtual Sniper2_Knowledge *CalculateBestHearingKnowledge(); // vtable +0x38
    virtual void TargetingPrioritiesChanged();
    virtual Sniper2_Knowledge *FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID);
    const Sniper2_Knowledge *GetLastInterestingSound();
    bool DoesHaveMoreRecentKnowledgeOf(unsigned int uGuid, float fAge);
    void AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge);
    unsigned int GetNumberOfSoundsInTime(float fTime, unsigned int uSoundType);
    Sniper2_Knowledge *GetMostRecentRicochet();
    Sniper2_Knowledge *GetMostRecentSoundByType(unsigned int uSoundType);
    void DestroyAllKnowledgeExcept(Sniper2_Knowledge *pxKnowledgeToKeep);
protected:
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual bool ShouldCullOnRange(unsigned int uSoundType, float fDistanceToSoundSquared);
    virtual bool ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid);
    Sniper2_Knowledge *FindExistingKnowledgeForUpdate(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID);
    Sniper2_Knowledge_System_Actor *GetActorKnowledgeSystem();
public:
};

#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x014C9270
Sniper2_Sense_Hearing_Actor::Sniper2_Sense_Hearing_Actor(Sniper2_Knowledge_System_Actor *pxKnowledgeSystem)
    : Sniper2_Sense_Hearing(pxKnowledgeSystem)
{
    m_fSensitivity = 1.0f;
}

// match: 0x014C93B0
void Sniper2_Sense_Hearing_Actor::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Sniper2_Sense_Hearing::InitialiseFromBlueprint(xBlueprint);
}

// match: 0x014C9410
// stop: incomplete: chunk-version assert macro form not yet reconstructed
void Sniper2_Sense_Hearing_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
}

// match: 0x014C9530
void Sniper2_Sense_Hearing_Actor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Sniper2_Sense_Hearing::WriteToChunkStream(xStream);
}

// match: 0x014C95A0
// stop: incomplete: knowledge creation/removal message handling not yet reconstructed
bool Sniper2_Sense_Hearing_Actor::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}

// match: 0x014C9C20
// stop: incomplete: per-frame sound-registry processing, knowledge ageing and squad propagation not yet reconstructed
void Sniper2_Sense_Hearing_Actor::Update(const float fTimeslice)
{
}

// match: 0x014CA830
bool Sniper2_Sense_Hearing_Actor::ShouldCullOnRange(unsigned int uSoundType, float fDistanceToSoundSquared)
{
    const float fRange = GetActorKnowledgeSystem()->GetSettings().GetRangeForSoundType(uSoundType);
    if (fDistanceToSoundSquared > fRange * fRange) {
        return true;
    }
    return false;
}

// match: 0x014CA8C0
// stop: incomplete: owner/source culling not yet reconstructed
bool Sniper2_Sense_Hearing_Actor::ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid)
{
    return false;
}

// match: 0x014CAA10
Sniper2_Knowledge_System_Actor *Sniper2_Sense_Hearing_Actor::GetActorKnowledgeSystem()
{
    return static_cast<Sniper2_Knowledge_System_Actor *>(m_pxKnowledgeSystem);
}

// match: 0x014CAA50
// stop: incomplete: best-knowledge selection not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::CalculateBestHearingKnowledge()
{
    return NULL;
}

// match: 0x014CACF0
// stop: incomplete: iterator frame layout differs (ours [ebp-0x24], target [ebp-0x18])
void Sniper2_Sense_Hearing_Actor::TargetingPrioritiesChanged()
{
    Sniper2_Knowledge *pxKnowledge;
    Asura_List_It<Sniper2_Knowledge> xIt(GetList());
    for (; !xIt.Done(); xIt.Next()) {
        pxKnowledge = xIt.GetCurrent();
        if (pxKnowledge != NULL) {
            pxKnowledge->m_bPriorityTarget = GetActorKnowledgeSystem()->IsPriorityTarget(pxKnowledge->m_uSourceGuid);
        }
    }
}

// match: 0x014CADE0
// stop: incomplete: existing-knowledge lookup for update not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::FindExistingKnowledgeForUpdate(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    return NULL;
}

// match: 0x014CB150
// stop: incomplete: existing-knowledge lookup and scoring not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    return NULL;
}

// match: 0x014CB460
// stop: incomplete: last-interesting-sound selection not yet reconstructed
const Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::GetLastInterestingSound()
{
    return NULL;
}

// match: 0x014CB5B0
// stop: incomplete: iterator frame layout differs (ours [ebp-0x24], target [ebp-0x18])
bool Sniper2_Sense_Hearing_Actor::DoesHaveMoreRecentKnowledgeOf(unsigned int uGuid, float fAge)
{
    const Sniper2_Knowledge *pxKnowledge;
    Asura_List_ConstIt<Sniper2_Knowledge> xHearingIter(GetList());
    while (!xHearingIter.Done()) {
        pxKnowledge = xHearingIter.GetCurrent();
        if (pxKnowledge->GetGuid() == uGuid && fAge > pxKnowledge->m_fAge) {
            return true;
        }
        xHearingIter.Next();
    }

    return false;
}

// match: 0x014CB6B0
// stop: incomplete: knowledge update/creation and list insertion not yet reconstructed
void Sniper2_Sense_Hearing_Actor::AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge)
{
}

// match: 0x014CBAC0
// stop: incomplete: sound counting in time window not yet reconstructed
unsigned int Sniper2_Sense_Hearing_Actor::GetNumberOfSoundsInTime(float fTime, unsigned int uSoundType)
{
    return 0;
}

// match: 0x014CBBE0
// stop: incomplete: ricochet selection not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::GetMostRecentRicochet()
{
    return NULL;
}

// match: 0x014CBCC0
// stop: incomplete: most-recent sound lookup not yet reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing_Actor::GetMostRecentSoundByType(unsigned int uSoundType)
{
    return NULL;
}

// match: 0x014CBDF0
// stop: incomplete: knowledge list destruction loop not yet reconstructed
void Sniper2_Sense_Hearing_Actor::DestroyAllKnowledgeExcept(Sniper2_Knowledge *pxKnowledgeToKeep)
{
}

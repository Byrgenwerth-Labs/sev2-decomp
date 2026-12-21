#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Axon_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Core/Axon_Project_System.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

#include "Blackboard/Asura_Blackboard.h"




// data: 0x01E625A8
ValueAndName s_xKnowledgeTypes[11]; // dynamic initializer 0x018E1E70

// match: 0x014C74A0
unsigned int GetMaxKnowledgeTypes()
{
    return 11u;
}

// match: 0x014C74E0
// stop: incomplete: static-local init and ValueAndName table not yet reconstructed
const Asura_String &Sniper2_Sense_Hearing::GetTypeString(unsigned int uType)
{
    static Asura_String ls_xUnknown("Unknown");
    for (unsigned int u = 0u; u < GetMaxKnowledgeTypes(); u = u + 1) {
        if (s_xKnowledgeTypes[u].m_uValue == uType) {
            return s_xKnowledgeTypes[u].m_xName;
        }
    }
    return ls_xUnknown;
}

// match: 0x014C75B0
Sniper2_Sense_Hearing::Sniper2_Sense_Hearing(Sniper2_Knowledge_System *pxKnowledgeSystem)
    : Axon_Sense<Sniper2_Knowledge>(pxKnowledgeSystem)
    , m_fSensitivity(1.0f)
    , m_fModifier(1.0f)
{
}

// match: 0x014C7780
Sniper2_Sense_Hearing::~Sniper2_Sense_Hearing()
{
    DestroyAllKnowledge();
}

// match: 0x014C7650
void Sniper2_Sense_Hearing::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
}

// match: 0x014C7690
void Sniper2_Sense_Hearing::PerFrameUpdate(const float fTimeslice)
{
}

// match: 0x014C76D0
void Sniper2_Sense_Hearing::TargetingPrioritiesChanged()
{
}

// match: 0x014C7800
// stop: incomplete: lifted draft unverified
void Sniper2_Sense_Hearing::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
}

// match: 0x014C7A10
// stop: incomplete: lifted draft unverified
void Sniper2_Sense_Hearing::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
}

// match: 0x014C7C00
// stop: incomplete: lifted draft unverified
void Sniper2_Sense_Hearing::Update(const float fTimeslice)
{
}

// match: 0x014C7FA0
bool Sniper2_Sense_Hearing::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}

// match: 0x014C85B0
// stop: incomplete: lifted draft unverified
Sniper2_Knowledge *Sniper2_Sense_Hearing::GetKnowledgeByID(unsigned int uKnowledgeID)
{
    return NULL;
}

// match: 0x014C84B0
// stop: incomplete: lifted draft unverified
void Sniper2_Sense_Hearing::DestroyAllKnowledge()
{
}

// match: 0x014C7B40
// stop: incomplete: lifted draft unverified
unsigned int Sniper2_Sense_Hearing::GetSoundTypeValueByIndex(unsigned int uIndex)
{
    return SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP + uIndex;
}

// match: 0x014C8690
unsigned int Sniper2_Sense_Hearing::GetMaxSoundTypes()
{
    return 11u;
}

// match: 0x014C82B0
// stop: incomplete: lifted draft unverified
Sniper2_Knowledge *Sniper2_Sense_Hearing::FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    return NULL;
}

// match: 0x014C83C0
// stop: incomplete: lifted draft unverified
Asura_Vector_3 Sniper2_Sense_Hearing::GetPositionOffsetForSoundType(const Asura_Vector_3 &xSourcePosition, unsigned int uSoundType)
{
    return Asura_Vector_3();
}

// match: 0x014C7FE0
// stop: incomplete: lifted draft unverified
bool Sniper2_Sense_Hearing::ShouldCullSound(const Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry)
{
    return false;
}

// match: 0x014C81E0
bool Sniper2_Sense_Hearing::ShouldCullOnRange(unsigned int uSoundType, float fDistanceToSoundSquared)
{
    return false;
}

// match: 0x014C8220
// stop: incomplete: lifted draft unverified
bool Sniper2_Sense_Hearing::ShouldCullOnType(unsigned int uSoundType, const Asura_Vector_3 &xPositionOfSound)
{
    return false;
}

// match: 0x014C8270
bool Sniper2_Sense_Hearing::ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid)
{
    return false;
}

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
static ValueAndName s_xKnowledgeTypes[] = {
    { AXON_SOUND_TYPE_NO_TYPE, "No Type" },
    { SNIPER2_SOUND_TYPE_ENVIRONMENTAL, "Environmental" },
    { AXON_SOUND_TYPE_FOOTSTEP, "Footstep" },
    { SNIPER2_SOUND_TYPE_SNIPER_RICOCHET, "Sniper Ricochet" },
    { AXON_SOUND_TYPE_RICOCHET, "Ricochet" },
    { SNIPER2_SOUND_TYPE_THROWN_OBJECT, "Thrown Object" },
    { SNIPER2_SOUND_TYPE_GRENADE, "Grenade" },
    { SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP, "Loud Footstep" },
    { AXON_SOUND_TYPE_EXPLOSION, "Explosion" },
    { AXON_SOUND_TYPE_GUNFIRE, "Gunfire" },
    { SNIPER2_SOUND_TYPE_SNIPER_FIRE, "Sniper Fire" },
};

// match: 0x014C74A0
unsigned int GetMaxKnowledgeTypes()
{
    return 11u;
}
// match: 0x014C74E0
// stop: relocation CRC only: the guard of ls_xUnknown is $S1 here and $S4 in the target (the translation unit numbers its guards)
const Asura_String &Sniper2_Sense_Hearing::GetTypeString(unsigned int uType)
{
    static Asura_String ls_xUnknown("Unknown");

    for (unsigned int u = 0u; u < GetMaxKnowledgeTypes(); ++u)
    {
        if (s_xKnowledgeTypes[u].m_uValue == uType)
        {
            return s_xKnowledgeTypes[u].m_xName;
        }
    }

    return ls_xUnknown;
}







// match: 0x014C75B0
Sniper2_Sense_Hearing::Sniper2_Sense_Hearing(Sniper2_Knowledge_System *pxKnowledgeSystem)
    : Axon_Sense<Sniper2_Knowledge>(pxKnowledgeSystem), m_fSensitivity(1.0f), m_fModifier(1.0f)
{
}
// match: 0x014C7780
Sniper2_Sense_Hearing::~Sniper2_Sense_Hearing()
{
    DestroyAllKnowledge();
}
// match: 0x014C7800
// stop: incomplete: body not reconstructed
void Sniper2_Sense_Hearing::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
}



































// match: 0x014C7A10
// stop: incomplete: body not reconstructed
void Sniper2_Sense_Hearing::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
}












// match: 0x014C7B40
// stop: incomplete: body not reconstructed (the target reads s_uHearingTypes[uIndex], a table this unit does not define yet)
unsigned int Sniper2_Sense_Hearing::GetSoundTypeValueByIndex(unsigned int uIndex)
{
    return SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP + uIndex;
}





// match: 0x014C7C00
// stop: incomplete: body not reconstructed
void Sniper2_Sense_Hearing::Update(const float fTimeslice)
{
}












































// match: 0x014C7FA0
bool Sniper2_Sense_Hearing::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}
// match: 0x014C7FE0
// stop: incomplete: body not reconstructed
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
// stop: incomplete: body not reconstructed
bool Sniper2_Sense_Hearing::ShouldCullOnType(unsigned int uSoundType, const Asura_Vector_3 &xPositionOfSound)
{
    return false;
}




// match: 0x014C8270
bool Sniper2_Sense_Hearing::ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid)
{
    return false;
}
// match: 0x014C82B0
// stop: incomplete: body not reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing::FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID)
{
    return NULL;
}











// match: 0x014C83C0
// stop: incomplete: body not reconstructed
Asura_Vector_3 Sniper2_Sense_Hearing::GetPositionOffsetForSoundType(const Asura_Vector_3 &xSourcePosition, unsigned int uSoundType)
{
    return Asura_Vector_3();
}


















// match: 0x014C84B0
// stop: incomplete: body not reconstructed
void Sniper2_Sense_Hearing::DestroyAllKnowledge()
{
}










// match: 0x014C85B0
// stop: incomplete: body not reconstructed
Sniper2_Knowledge *Sniper2_Sense_Hearing::GetKnowledgeByID(unsigned int uKnowledgeID)
{
    return NULL;
}










// match: 0x014C8690
unsigned int Sniper2_Sense_Hearing::GetMaxSoundTypes()
{
    return 11u;
}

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
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/Locations/Sniper2_ServerEntity_SoundMasker.h"
































// data: 0x01A33434
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A33438
static unsigned int s_uHearingTypes[11] = {
    AXON_SOUND_TYPE_NO_TYPE,
    AXON_SOUND_TYPE_FOOTSTEP,
    SNIPER2_SOUND_TYPE_SNIPER_RICOCHET,
    AXON_SOUND_TYPE_RICOCHET,
    SNIPER2_SOUND_TYPE_THROWN_OBJECT,
    SNIPER2_SOUND_TYPE_GRENADE,
    SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP,
    AXON_SOUND_TYPE_EXPLOSION,
    AXON_SOUND_TYPE_GUNFIRE,
    SNIPER2_SOUND_TYPE_SNIPER_FIRE,
    SNIPER2_SOUND_TYPE_ENVIRONMENTAL,
};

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
// stop: relocation CRC only: bytes identical, $LN local label base +1 (ours $LN14.. target $LN15..)
void Sniper2_Sense_Hearing::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > 1u) {

        ASURA_ASSERTF(false, "Sniper2_Sense_Hearing::ReadFromChunkStream - unhandled chunk version (%u)", uChunkVersion);
        return;
    }
    if (uChunkVersion == 1u) {
        int iNumKnowledgeEntries;
        xStream >> m_fSensitivity;
        xStream >> m_fModifier;

        xStream >> iNumKnowledgeEntries;
        int i;
        for (i = 0; i < iNumKnowledgeEntries; i = i + 1) {
            Sniper2_Knowledge *pxKnowledge;
            pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            if (pxKnowledge != NULL) {
                pxKnowledge->ReadFromChunkStream(xStream);
                m_xSoundList.AddToList(pxKnowledge, true);
            } else {
                return;
            }
        }
        return;
    }
    if (uChunkVersion == 0u) {
        xStream >> m_fModifier;
    }
}






// match: 0x014C7A10
void Sniper2_Sense_Hearing::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1u;




    xStream << m_fSensitivity;
    xStream << m_fModifier;

    xStream << m_xSoundList.GetNumEntries();
    Asura_List_ConstIt<Sniper2_Knowledge> xKnowledgeIter(m_xSoundList);
    for (; !xKnowledgeIter.Done(); xKnowledgeIter.Next()) {
        xKnowledgeIter.GetCurrent()->WriteToChunkStream(xStream);
    }
}
// match: 0x014C7B40
unsigned int Sniper2_Sense_Hearing::GetSoundTypeValueByIndex(unsigned int uIndex)
{
    if (uIndex >= Sniper2_Sense_Hearing::GetMaxSoundTypes()) {

        ASURA_ASSERT(0, "Index is larger than the total number of sound types");
        return 0u;
    }

    return s_uHearingTypes[uIndex];
}

// match: 0x014C7C00
void Sniper2_Sense_Hearing::Update(const float fTimeslice)
{
    DestroyAllKnowledge();
    if (m_fSensitivity * m_fModifier == 0.0f) {
        return;
    }
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *>,Axon_Project_Sound_Registry::ProjectSoundEntry *,Asura_CollectionNode_DoublyLinkedList_Base<Axon_Project_Sound_Registry::ProjectSoundEntry *> > xSoundEntryIter = Axon_Project_System::GetProjectSoundRegistry()->GetEntries().BeginIteration();
    while (xSoundEntryIter.IsIterating()) {
        const Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry;
        pxEntry = xSoundEntryIter.GetData();
        xSoundEntryIter.Next();
        if (ShouldCullSound(pxEntry)) {
            continue;
        }
        Asura_Vector_3 xDirection = pxEntry->m_xPosition - m_xPosition;
        const float fDistance = xDirection.Normalise();
        Sniper2_Knowledge *pxKnowledge;
        pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
        if (pxKnowledge != NULL) {
            pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
            pxKnowledge->m_uSourceGuid = pxEntry->m_uSourceGuid;
            pxKnowledge->m_uSourceClassification = pxEntry->m_uClassification;
            pxKnowledge->m_iSenseID = 1;
            pxKnowledge->m_uTypeInformation = pxEntry->m_uSoundType;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_fAgeSinceCurrent = 0.0f;
            pxKnowledge->m_xPosition = GetPositionOffsetForSoundType(pxEntry->m_xPosition, pxEntry->m_uSoundType);
            pxKnowledge->m_xFootPosition = pxEntry->m_xPosition;
            pxKnowledge->m_xDirection = xDirection;
            pxKnowledge->m_fDistance = fDistance;
            pxKnowledge->m_fTimer = 0.0f;
            pxKnowledge->m_uActualSource = pxEntry->m_uActualEntity;
            m_xSoundList.AddToList(pxKnowledge, true);
        }
    }
}











// match: 0x014C7FA0
bool Sniper2_Sense_Hearing::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}
// match: 0x014C7FE0
// stop: RTC temp name string $S2 vs target $S5 (3 fewer $S locals earlier in the TU)
bool Sniper2_Sense_Hearing::ShouldCullSound(const Axon_Project_Sound_Registry::ProjectSoundEntry *pxEntry) {
    if (pxEntry == NULL) {
        return true;
    }
    if (ShouldCullOnSource(pxEntry->m_uSoundType, pxEntry->m_uSourceGuid)) {
        return true;
    }
    const Asura_Vector_3 &xToSound = pxEntry->m_xPosition - m_xPosition;
    if (ShouldCullOnRange(pxEntry->m_uSoundType, xToSound.MagnitudeSquared())) {
        return true;
    }
    if (ShouldCullOnType(pxEntry->m_uSoundType, pxEntry->m_xPosition)) {
        return true;
    }
    Sniper2_Knowledge_System *pxKnowledgeSystem = static_cast<Sniper2_Knowledge_System *>(GetKnowledgeSystem());
    Axon_Project_Brain &xBrain = static_cast<Axon_Project_Brain &>(pxKnowledgeSystem->GetBrain());
    Sniper2_ServerEntity_Actor &xActor = xBrain.GetActor();
    if (Sniper2_ServerEntity_SoundMasker::ShouldMaskSoundType(xActor.GetPosition(), pxEntry->m_uSoundType)) {
        return true;
    }
    return false;
}


// match: 0x014C81E0
bool Sniper2_Sense_Hearing::ShouldCullOnRange(unsigned int uSoundType, float fDistanceToSoundSquared)
{
    return false;
}
// match: 0x014C8220
bool Sniper2_Sense_Hearing::ShouldCullOnType(unsigned int uSoundType, const Asura_Vector_3 &xPositionOfSound)
{
    if (uSoundType == 0u) {
        return true;
    }
    return false;
}


// match: 0x014C8270
bool Sniper2_Sense_Hearing::ShouldCullOnSource(unsigned int uSoundType, unsigned int uSourceGuid)
{
    return false;
}
// match: 0x014C82B0
// stop: relocation CRC only: bytes identical, $LN local label base -2 (ours $LN9.. target $LN7..)
Sniper2_Knowledge *Sniper2_Sense_Hearing::FindExistingKnowledge(unsigned int uSourceGuid, unsigned int uSoundType, unsigned int uUniqueID) {
    Asura_List_It<Sniper2_Knowledge> xSoundListIter(GetList());
    while (!xSoundListIter.Done()) {
        if (xSoundListIter.GetCurrent() != NULL) {
            if (xSoundListIter.GetCurrent()->m_uSourceGuid == uSourceGuid) {
                if (xSoundListIter.GetCurrent()->m_uTypeInformation == uSoundType || uSoundType == 0u) {
                    return xSoundListIter.GetCurrent();
                }
            }
        }
        xSoundListIter.Next();
    }
    return NULL;
}
// match: 0x014C83C0
// stop: relocation CRC only: bytes identical, $LN local label base +1 (ours $LN6.. target $LN7..)
Asura_Vector_3 Sniper2_Sense_Hearing::GetPositionOffsetForSoundType(const Asura_Vector_3 &xSourcePosition, unsigned int uSoundType)
{
    Asura_Vector_3 xNewPosition(xSourcePosition);
    switch (uSoundType) {
    case 1u:
    case 0x10000:
        xNewPosition.y = xNewPosition.y - 1.70000005f;
        break;
    }
    return xNewPosition;
}













// match: 0x014C84B0
void Sniper2_Sense_Hearing::DestroyAllKnowledge()
{
    Asura_List_It<Sniper2_Knowledge> xSoundListIter(&m_xSoundList);
    while (!xSoundListIter.Done()) {
        Sniper2_Knowledge *pxToDelete = xSoundListIter.GetCurrent();
        if (pxToDelete != NULL) {
            xSoundListIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
        }
    }
}


// match: 0x014C85B0
Sniper2_Knowledge *Sniper2_Sense_Hearing::GetKnowledgeByID(unsigned int uKnowledgeID)
{
    Asura_List_It<Sniper2_Knowledge> xIt(&m_xSoundList);
    while (!xIt.Done()) {
        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();
        if (pxKnowledge != NULL && pxKnowledge->m_uKnowledgeID == uKnowledgeID) {
            return pxKnowledge;
        }
        xIt.Next();
    }
    return NULL;
}



// match: 0x014C8690
unsigned int Sniper2_Sense_Hearing::GetMaxSoundTypes()
{
    return 11u;
}

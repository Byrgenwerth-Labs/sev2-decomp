#include "Axon_Sense_Hearing.h"
#include "Core/Axon_System.h"
#include "Knowledge/Axon_Knowledge.h"
#include "Knowledge/Axon_Knowledge_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"































// match: 0x0188CED0
Axon_Sense_Hearing::Axon_Sense_Hearing(Axon_Knowledge_System<Axon_Knowledge> *pxKnowledgeSystem)
    : Axon_Sense<Axon_Knowledge>(pxKnowledgeSystem)
    , m_fSensitivity(1.0f)
    , m_fModifier(1.0f)
{
}
// match: 0x0188D020
Axon_Sense_Hearing::~Axon_Sense_Hearing()
{
    DestroyAllKnowledge();
}
// match: 0x0188D0A0
void Axon_Sense_Hearing::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Sense_Hearing::ReadFromChunkStream - unhandled chunk version (%u)", uChunkVersion);
        return;
    }

    if (uChunkVersion == 1) {
        xStream >> m_fSensitivity;
        xStream >> m_fModifier;

        int iNumKnowledgeEntries;
        xStream >> iNumKnowledgeEntries;
        for (int i = 0; i < iNumKnowledgeEntries; ++i) {
            Axon_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            if (pxKnowledge != NULL) {
                pxKnowledge->ReadFromChunkStream(xStream);
                m_xSoundList.AddToList(pxKnowledge, true);
            } else {
                return;
            }
        }
    } else if (uChunkVersion == 0) {
        xStream >> m_fModifier;
    }
}









// match: 0x0188D4F0
void Axon_Sense_Hearing::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_fSensitivity;
    xStream << m_fModifier;
    xStream << m_xSoundList.GetNumEntries();

    for (Asura_List_ConstIt<Axon_Knowledge> xKnowledgeIter(m_xSoundList); !xKnowledgeIter.Done(); xKnowledgeIter.Next()) {
        xKnowledgeIter.GetCurrent()->WriteToChunkStream(xStream);
    }
}





// match: 0x0188D770
void Axon_Sense_Hearing::Update(const float fTimeslice)
{
    DestroyAllKnowledge();

    if (m_fSensitivity * m_fModifier == 0.0f) {
        return;
    }

    Asura_List_ConstIt<Axon_Sound_Registry::SoundEntry> xSoundEntryIter(&Axon_System::GetSoundRegistry()->GetEntryList());
    while (!xSoundEntryIter.Done()) {
        const Axon_Sound_Registry::SoundEntry *pxEntry = xSoundEntryIter.GetCurrent();
        xSoundEntryIter.Next();

        if (ShouldCullSound(pxEntry)) {
            continue;
        }

        Asura_Vector_3 xDirection = pxEntry->m_xPosition - m_xPosition;
        const float fDistance = xDirection.Normalise();

        Axon_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
        if (pxKnowledge != NULL) {
            pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Axon_Knowledge>::GetNewKnowledgeID();
            pxKnowledge->m_uSourceGuid = pxEntry->m_uSourceGuid;
            pxKnowledge->m_uSourceClassification = pxEntry->m_uClassification;
            pxKnowledge->m_iSenseID = 1;
            pxKnowledge->m_uTypeInformation = pxEntry->m_uSoundType;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_xPosition = pxEntry->m_xPosition;
            pxKnowledge->m_xDirection = xDirection;
            pxKnowledge->m_fDistance = fDistance;
            pxKnowledge->m_uProjectData = pxEntry->m_uProjectData;

            m_xSoundList.AddToList(pxKnowledge, true);
        }
    }
}







// match: 0x0188DAF0
bool Axon_Sense_Hearing::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}






// match: 0x0188DB30
bool Axon_Sense_Hearing::ShouldCullSound(const Axon_Sound_Registry::SoundEntry *pxEntry)
{
    const float fEffectiveRange = pxEntry->m_fRange * m_fSensitivity * m_fModifier;
    const Asura_Vector_3 &xToSound = pxEntry->m_xPosition - m_xPosition;
    if (xToSound.MagnitudeSquared() > fEffectiveRange * fEffectiveRange) {
        return true;
    }
    return false;
}



// match: 0x0188DC20
void Axon_Sense_Hearing::DestroyAllKnowledge()
{
    Asura_List_It<Axon_Knowledge> xSoundListIter(&m_xSoundList);
    while (!xSoundListIter.Done()) {
        Axon_Knowledge *pxToDelete = xSoundListIter.GetCurrent();
        if (pxToDelete != NULL) {
            xSoundListIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
        }
    }
}

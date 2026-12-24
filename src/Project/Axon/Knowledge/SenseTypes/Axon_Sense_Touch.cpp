#include "Axon_Sense_Touch.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Axon_Knowledge.h"
#include "Knowledge/Axon_Knowledge_System.h"
#include "Knowledge/SenseTypes/Axon_Sense_Types.h"

// data: 0x01A3B4B4
float Axon_Sense_Touch::s_fTouchDuration = 2.0f;



























// match: 0x0188ECF0
Axon_Sense_Touch::Axon_Sense_Touch(Axon_Knowledge_System<Axon_Knowledge> *pxKnowledgeSystem)
    : Axon_Sense<Axon_Knowledge>(pxKnowledgeSystem)
    , m_fSensitivity(0.0f)
    , m_fModifier(1.0f)
    , m_xTouchList(4, false)
{
}
// match: 0x0188EE40
Axon_Sense_Touch::~Axon_Sense_Touch()
{
    DestroyAllKnowledge();
}
// match: 0x0188EEC0
void Axon_Sense_Touch::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Sense_Touch::ReadFromChunkStream - unhandled chunk version (%u)", uChunkVersion);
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
                m_xTouchList.AddToList(pxKnowledge, true);
            } else {
                return;
            }
        }
    } else if (uChunkVersion == 0) {
        xStream >> m_fModifier;
    }
}



// match: 0x0188F0D0
void Axon_Sense_Touch::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_fSensitivity;
    xStream << m_fModifier;
    xStream << m_xTouchList.GetNumEntries();

    for (Asura_Hashed_List_ConstIt<Axon_Knowledge> xKnowledgeIter(&m_xTouchList, true); !xKnowledgeIter.Done(); xKnowledgeIter.Next()) {
        xKnowledgeIter.GetCurrent()->WriteToChunkStream(xStream);
    }
}



// match: 0x0188F260
void Axon_Sense_Touch::Update(const float fTimeslice)
{
    Asura_Hashed_List_Deleter_It<Axon_Knowledge> xTouchIter(&m_xTouchList);
    while (!xTouchIter.Done()) {
        Axon_Knowledge *pxKnowledge = xTouchIter.GetCurrent();
        pxKnowledge->m_fAge += fTimeslice;
        if (pxKnowledge->m_fAge >= s_fTouchDuration) {
            xTouchIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxKnowledge);
        } else {
            xTouchIter.Next();
        }
    }
}



// match: 0x0188F390
bool Axon_Sense_Touch::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}












// match: 0x0188F3D0
void Axon_Sense_Touch::NewTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance, const float fThreatValue)
{

    ASURA_ASSERT(Asura_Maths::Abs( 1.0f - xDirection.MagnitudeSquared() ) < 1.0e-3f, "Axon_Sense_Touch::NewTouchData - Code Bug: New touch data being created but direction has not been normalised");
    if (ShouldCullTouch(uSourceGuid)) {
        return;
    }
    AddTouchData(uSourceGuid, uClassification, fDamage, xPosition, xDirection, uDamageType, fDistance, fThreatValue);
}



// match: 0x0188F580
void Axon_Sense_Touch::AddTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance, const float fThreatValue)
{
    Axon_Knowledge *pxExistingKnowledge = m_xTouchList.FindObject(uSourceGuid, true);
    if (pxExistingKnowledge != NULL) {
        pxExistingKnowledge->m_uTypeInformation = uDamageType;
        pxExistingKnowledge->m_fAge = 0.0f;
        pxExistingKnowledge->m_xPosition = xPosition;
        pxExistingKnowledge->m_xDirection = xDirection;
        pxExistingKnowledge->m_fDistance = fDistance;
        pxExistingKnowledge->m_fThreatValue = fThreatValue;
    } else {

        Axon_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
        if (pxKnowledge != NULL) {
            pxKnowledge->Reset();
            pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Axon_Knowledge>::GetNewKnowledgeID();
            pxKnowledge->m_uSourceGuid = uSourceGuid;
            pxKnowledge->m_uSourceClassification = uClassification;
            pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_TOUCH;
            pxKnowledge->m_uTypeInformation = uDamageType;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_xPosition = xPosition;
            pxKnowledge->m_xDirection = xDirection;
            pxKnowledge->m_fDistance = fDistance;
            pxKnowledge->m_fThreatValue = fThreatValue;
            m_xTouchList.AddToList(pxKnowledge, true);
        }
    }
}



// match: 0x0188F840
bool Axon_Sense_Touch::ShouldCullTouch(const unsigned int uGuid)
{
    if ((m_fSensitivity * m_fModifier) == 0.0f) {
        return true;
    }
    return false;
}



// match: 0x0188F8B0
void Axon_Sense_Touch::DestroyAllKnowledge()
{
    Asura_Hashed_List_Deleter_It<Axon_Knowledge> xTouchIter(&m_xTouchList);
    while (!xTouchIter.Done()) {
        Axon_Knowledge *pxToDelete = xTouchIter.GetCurrent();
        if (pxToDelete != NULL) {
            xTouchIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
        }
    }
}

#include "Knowledge/SenseTypes/Sniper2_Sense_Touch.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/Axon_Sense.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"


// data: 0x01A3354C
float Sniper2_Sense_Touch::s_fTouchDuration = 240.0f;































// match: 0x014CBFD0
Sniper2_Sense_Touch::Sniper2_Sense_Touch(Sniper2_Knowledge_System *pxKnowledgeSystem)
    : Axon_Sense<Sniper2_Knowledge>(pxKnowledgeSystem), m_fSensitivity(0.0f), m_fModifier(1.0f), m_xTouchList(4u, false)
{
}
// match: 0x014CC1E0
Sniper2_Sense_Touch::~Sniper2_Sense_Touch()
{
    DestroyAllKnowledge();
}
// match: 0x014CC260
void Sniper2_Sense_Touch::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion;
    xStream >> uChunkVersion;

    if (uChunkVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Sense_Touch::ReadFromChunkStream - unhandled chunk version (%u)", uChunkVersion);
        return;
    }



    if (uChunkVersion == 1u) {
        int iNumKnowledgeEntries;
        xStream >> m_fSensitivity;
        xStream >> m_fModifier;


        xStream >> iNumKnowledgeEntries;
        for (int i = 0; i < iNumKnowledgeEntries; ++i) {

            Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
            if (pxKnowledge != NULL) {

                pxKnowledge->ReadFromChunkStream(xStream);
                m_xTouchList.AddToList(pxKnowledge, true);

            } else {

                return;
            }
        }
    }
    else if (uChunkVersion == 0u) {

        xStream >> m_fModifier;
    }
}
// match: 0x014CC470
void Sniper2_Sense_Touch::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;




    xStream << m_fSensitivity;
    xStream << m_fModifier;

    xStream << m_xTouchList.GetNumEntries();
    for (Asura_Hashed_List_ConstIt<Sniper2_Knowledge> xKnowledgeIter(&m_xTouchList, true); !xKnowledgeIter.Done(); xKnowledgeIter.Next()) {

        xKnowledgeIter.GetCurrent()->WriteToChunkStream(xStream);
    }
}
// match: 0x014CC600
void Sniper2_Sense_Touch::Update(const float fTimeslice)
{
    bool bShouldDiscardOldKnowledge = true;

    if (GetActorKnowledgeSystem()) {

        bShouldDiscardOldKnowledge = GetActorKnowledgeSystem()->ShouldDiscardOldKnowledge();
    }


    Asura_Hashed_List_Deleter_It<Sniper2_Knowledge> xTouchIter(&m_xTouchList);
    while (!xTouchIter.Done()) {

        Sniper2_Knowledge *pxKnowledge = xTouchIter.GetCurrent();

        pxKnowledge->m_fAgeSinceCurrent += fTimeslice;

        pxKnowledge->m_fAge += fTimeslice;
        pxKnowledge->m_fAgeSinceCurrent += fTimeslice;

        if (bShouldDiscardOldKnowledge && pxKnowledge->m_fAge >= s_fTouchDuration) {

            xTouchIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxKnowledge);

        } else {

            xTouchIter.Next();
        }
    }
}
// match: 0x014CC7D0
bool Sniper2_Sense_Touch::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}


// match: 0x014CC810
void Sniper2_Sense_Touch::NewTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance)
{


    ASURA_ASSERTF(( xDirection == Asura_Maths::ZeroVector3 || Asura_Maths::Abs( 1.0f - xDirection.MagnitudeSquared() ) < 1.0e-3f ), "Sniper2_Sense_Touch::NewTouchData - Code Bug: New touch data being created but direction (%.3f, %.3f, %.3f) has not been normalised", xDirection.x, xDirection.y, xDirection.z);

    if (ShouldCullTouch(uSourceGuid)) return;
    AddTouchData(uSourceGuid, uClassification, fDamage, xPosition, xDirection, uDamageType, fDistance);
}


// match: 0x014CCA20
void Sniper2_Sense_Touch::AddTouchData(const unsigned int uSourceGuid, const unsigned int uClassification, const float fDamage, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const unsigned int uDamageType, const float fDistance)
{
    Sniper2_Knowledge *pxExistingKnowledge;
    pxExistingKnowledge = m_xTouchList.FindObject(uSourceGuid, true);
    if (pxExistingKnowledge != NULL) {


        pxExistingKnowledge->m_uTypeInformation = uDamageType;
        pxExistingKnowledge->m_fAge = 0.0f;
        pxExistingKnowledge->m_xPosition = xPosition;
        pxExistingKnowledge->m_xFootPosition = xPosition;
        pxExistingKnowledge->m_xDirection = xDirection;
        pxExistingKnowledge->m_fDistance = fDistance;

        return;
    }
    {
        Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
        if (pxKnowledge != NULL) {

            pxKnowledge->Reset();

            pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
            pxKnowledge->m_uSourceGuid = uSourceGuid;
            pxKnowledge->m_uSourceClassification = uClassification;
            pxKnowledge->m_iSenseID = AXON_SENSE_TYPE_TOUCH;
            pxKnowledge->m_uTypeInformation = uDamageType;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_fAgeSinceCurrent = 0.0f;
            pxKnowledge->m_xPosition = xPosition;
            pxKnowledge->m_xFootPosition = xPosition;
            pxKnowledge->m_xDirection = xDirection;
            pxKnowledge->m_fDistance = fDistance;

            m_xTouchList.AddToList(pxKnowledge, true);
        }
    }
}
// match: 0x014CCBE0
bool Sniper2_Sense_Touch::ShouldCullTouch(const unsigned int uGuid)
{

    if (m_fSensitivity * m_fModifier == 0.0f) {

        return true;
    }

    return false;
}
// match: 0x014CCC50
void Sniper2_Sense_Touch::DestroyAllKnowledge()
{
    Asura_Hashed_List_Deleter_It<Sniper2_Knowledge> xTouchIter(&m_xTouchList);
    while (!xTouchIter.Done()) {

        Sniper2_Knowledge *pxToDelete = xTouchIter.GetCurrent();
        if (pxToDelete != NULL) {

            xTouchIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxToDelete);
        }
    }
}
// match: 0x014CCD50
Sniper2_Knowledge *Sniper2_Sense_Touch::GetKnowledgeByID(unsigned int uKnowledgeID)
{
    Asura_Hashed_List_It<Sniper2_Knowledge> xIt(&m_xTouchList, true);
    while (!xIt.Done()) {

        Sniper2_Knowledge *pxKnowledge = xIt.GetCurrent();
        if (pxKnowledge != NULL && pxKnowledge->m_uKnowledgeID == uKnowledgeID) {

            return pxKnowledge;
        }
        xIt.Next();
    }

    return NULL;
}

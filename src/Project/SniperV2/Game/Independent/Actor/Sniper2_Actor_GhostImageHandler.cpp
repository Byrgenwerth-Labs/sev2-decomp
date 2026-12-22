#include "Actor/Sniper2_Actor_GhostImageHandler.h"
#include "Entity/GhostImage/Sniper2_ServerEntity_GhostImage.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/SenseTypes/Axon_Sense_Types.h"
#include "Core/Sniper2_Settings.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"




















// match: 0x016F0C70
Sniper2_Actor_GhostImageHandler::Sniper2_Actor_GhostImageHandler(unsigned int uOwnerGuid)
    : m_uOwnerGuid(uOwnerGuid)
{
    m_pxGhostImage = Sniper2_ServerEntity_GhostImage::Create(Asura_Entity_System::GetCreatedByGameGuid(), Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, m_uOwnerGuid);
}
// match: 0x016F0D10
Sniper2_Actor_GhostImageHandler::~Sniper2_Actor_GhostImageHandler()
{
    if (m_pxGhostImage != NULL)
    {
        m_pxGhostImage->SetAsDestroyed();
    }
}
// match: 0x016F0D90
void Sniper2_Actor_GhostImageHandler::Update() {
    const Asura_Blueprint *pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();

    bool bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxTacticalDiff, 0x4B4D3068, true);

    const Sniper2_Knowledge *pxBestKnowledge = NULL;
    float fBestAge = LargeFloat;


    Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> xActorIt(Sniper2_ServerEntity_Actor::GetList(), true);
    while (bEnabled && !xActorIt.Done())
    {
        Sniper2_ServerEntity_Actor *pxAIActor = xActorIt.GetCurrent();


        if (pxAIActor != NULL && pxAIActor->IsAIActor() && !pxAIActor->IsDead() && pxAIActor->IsEntityActive())
        {
            Axon_Project_Brain *pxBrain = pxAIActor->GetProjectBrain();
            if (pxBrain != NULL)
            {
                const Sniper2_Knowledge *pxActorKnowledge = pxBrain->GetKnowledgeOfActor(m_uOwnerGuid);
                if (pxActorKnowledge != NULL)
                {

                    if (pxActorKnowledge->m_iSenseID == AXON_SENSE_TYPE_VISION)
                    {
                        unsigned int uStateInfo = pxActorKnowledge->m_uStateInformation;
                        if (uStateInfo == Sniper2_Knowledge::STATE_INFO_HISTORICAL)
                        {


                            if (fBestAge > pxActorKnowledge->m_fAge)
                            {
                                pxBestKnowledge = pxActorKnowledge;
                                fBestAge = pxActorKnowledge->m_fAge;
                            }
                        }
                        else if (uStateInfo == Sniper2_Knowledge::STATE_INFO_CURRENT)
                        {

                            m_pxGhostImage->SetIsGhostImageVisible(false);
                            return;
                        }
                    }
                }
            }
        }

        xActorIt.Next();
    }

    if (pxBestKnowledge != NULL)
    {
        Sniper2_ServerEntity_Actor *pxOwner = Sniper2_ServerEntity_Actor::FindEntity(m_uOwnerGuid);

        Asura_Vector_3 xPos(pxBestKnowledge->m_xFootPosition);


        if (!m_pxGhostImage->GetIsGhostImageVisible())
        {
            m_pxGhostImage->SetGhostImagePosition(xPos);

            Asura_Matrix_3x3 xOri(Asura_Maths::IdentityMatrix3x3);
            xOri = pxOwner->GetOrientation();
            Asura_Quat xOriQuat;
            xOriQuat.FromMatrix(xOri);
            m_pxGhostImage->SetGhostImageOrientation(xOriQuat);

            m_pxGhostImage->SetIsGhostImageVisible(true);
        }

    } else {


        m_pxGhostImage->SetIsGhostImageVisible(false);
    }
}

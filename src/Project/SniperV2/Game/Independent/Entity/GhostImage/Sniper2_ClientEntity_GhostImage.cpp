// data: 0x01A369F8
static float xALBEDO_ALPHA_MODIFIER = 1.0f;
// data: 0x01A369FC
static unsigned int uSKIN_EFFECT_BPHASH = 0x8DA90F41u;
// data: 0x01A36A00
static float dbg_fDistToPlayerThreshold = 2.0f;



#include "Entity/GhostImage/Sniper2_ClientEntity_GhostImage.h"
#include "Entity/GhostImage/Sniper2_Message_GhostImage.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
#include "Core/Sniper2_Game_Core.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Network/Sniper2_Player.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Network/Asura_Message.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
// data: 0x01A369F4
unsigned int Sniper2_ClientEntity_GhostImage::s_uGhostImage = 0xBE3800A6u;









// data: 0x01E6613C
Asura_Hashed_List<Sniper2_ClientEntity_GhostImage> Sniper2_ClientEntity_GhostImage::s_xList(2);
// data: 0x01E66150
static Asura_RGBA xALBEDO_MODIFIER_BUDDYIMAGE(1.0f, 0.0f, 0.0f, 1.0f);









// match: 0x01643BF0
// Sniper2_ClientEntity_GhostImage::Sniper2_ClientEntity_GhostImage
Sniper2_ClientEntity_GhostImage::Sniper2_ClientEntity_GhostImage(unsigned short uClassification)
    : Asura_Entity(uClassification, ASURA_GUID_UNREGISTERED), Asura_Entity_Renderable(uClassification), m_bIsVisible(false), m_bCanRender(false), m_bCopyAnim(true), m_bJustCreated(false)
{
    Sniper2_ClientEntity_GhostImage::s_xList.AddToList(this, true);
}
// match: 0x01643D20
Sniper2_ClientEntity_GhostImage::~Sniper2_ClientEntity_GhostImage()
{
    delete m_xAnimProjectData.GetAnimation();

    Sniper2_ClientEntity_GhostImage::s_xList.RemoveFromList(this);
    RemoveFromUpdateableClientList(this);
}
// match: 0x01643EA0
Asura_Entity *Sniper2_ClientEntity_GhostImage::Create(const Asura_Message *pxMsg)
{
    Sniper2_ClientEntity_GhostImage *pxGhostImage = new Sniper2_ClientEntity_GhostImage(SNIPER2_ENTITYCLASS_GHOSTIMAGE);

    pxGhostImage->HandleMessage(pxMsg);

    return pxGhostImage;
}
// match: 0x01643FD0
void Sniper2_ClientEntity_GhostImage::Update()
{
    if (m_bIsVisible) {
        Asura_Animation *pxAnim;
        pxAnim = m_xAnimProjectData.GetAnimation();
        if (pxAnim != NULL) {






            pxAnim->GetRootControllerGroup().Deactivate();
            pxAnim->Update(-1.0f, true);
            pxAnim->GetRootControllerGroup().Activate();
        }

        if (Sniper2_Game_Core::GetPlayer() != NULL) {
            Sniper2_ClientEntity_Actor *pxPlayer;
            pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
            if (pxPlayer != NULL) {


                Asura_Vector_3 xGhostToPlayer = m_xCurrentPosition - pxPlayer->GetCurrentPosition();
                float fDistToPlayer = xGhostToPlayer.Magnitude();
                if (dbg_fDistToPlayerThreshold >= fDistToPlayer && m_bJustCreated) {





                    m_bCanRender = false;

                } else {

                    if (!m_bCanRender) {

                        m_xAnimProjectData.GetSkinEffect()->Reset(true);
                    }
                    m_bCanRender = true;
                    m_bJustCreated = false;
                }
            }
        }
    }

    if (m_xAnimProjectData.GetSkinEffect() != NULL) {

        m_xAnimProjectData.GetSkinEffect()->Update();
        if (m_xAnimProjectData.GetSkinEffect()->IsCompletelyEffected()) {

            m_xAnimProjectData.GetSkinEffect()->Reset(true);
        }
    }
}
// match: 0x01644340
// stop: incomplete: needs src/Project/SniperV2/Game/Independent/SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h
void Sniper2_ClientEntity_GhostImage::PlaySkinEffect() {
    if (m_xAnimProjectData.GetSkinEffect() != NULL)
    {




        m_xAnimProjectData.GetSkinEffect()->Trigger();
    }
}
// match: 0x01644400
bool Sniper2_ClientEntity_GhostImage::HandleMessage(const Asura_Message *pxMsg)
{
    if (pxMsg != NULL) {

        switch (pxMsg->GetMsgID()) {
        case ASURA_MSG_CLIENTUPDATE:
        {
            const Sniper2_Message_GhostImage_ClientUpdate *pxData;
            pxData = static_cast<const Sniper2_Message_GhostImage_ClientUpdate *>(pxMsg->GetData());
            if (pxData != NULL) {

                m_uOwnerGuid = pxData->m_uOwnerGuid;

                if (pxData->m_bIsVisible) {

                    if (!IsUpdateable()) {

                        AddToUpdateableClientList(this);
                    }

                    if (!m_bIsVisible) {

                        m_bCanRender = false;
                        m_bJustCreated = true;



                        if (m_xAnimProjectData.GetSkinEffect() != NULL && m_xAnimProjectData.GetSkinEffect()->IsActive()) {

                            m_xAnimProjectData.GetSkinEffect()->Reset(true);
                        }
                    }
                    Sniper2_ClientEntity_Actor *pxClient;
                    pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
                    if (pxClient != NULL) {



                        if (m_xAnimProjectData.GetAnimation() == NULL) {
                            Asura_Animation *pxNewAnim;
                            pxNewAnim = new Asura_Animation(pxClient->GetSkinHashIDByIndex(0u));
                            pxNewAnim->SetParentEntity(GetGuid());
                            m_xAnimProjectData.SetAnimation(pxNewAnim);
                        }

                        if (m_xAnimProjectData.GetAnimation() != NULL) {

                            m_xAnimProjectData.GetAnimation()->Copy(pxClient->GetAnimation(), true, true, true);
                            m_xAnimProjectData.GetAnimation()->SetRespectMaterialOverrides(true, true);

                            m_xCurrentPosition = pxData->m_xPosition;

                            Asura_Quat xOriQuat = pxData->m_xOrientation;
                            Asura_Matrix_3x3 xOriMat;
                            xOriQuat.ToMatrix(xOriMat);
                            m_xCurrentOrientation = xOriMat;
                        }





                        m_xAnimProjectData.GetAnimation()->GetRootControllerGroup().HandleMessage(Asura_AnimationController::PAUSE_MSG, NULL);


                    if (m_xAnimProjectData.GetSkinEffect() == NULL) {

                        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xBE07CD4E, uSKIN_EFFECT_BPHASH);
                        if (pxBlueprint != NULL) {

                            m_xAnimProjectData.CreateSkinEffectFromBlueprint(*pxBlueprint, m_xAnimProjectData.GetAnimation());
                        }
                    }
                    }

                } else {


                    if (m_bIsVisible && m_bCanRender) {

                        PlaySkinEffect();
                    }
                }

                m_bIsVisible = pxData->m_bIsVisible;
            }
            return true;
        }
        }
    }

    return Asura_Entity::HandleMessage(pxMsg);
}
// match: 0x016449A0
void Sniper2_ClientEntity_GhostImage::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_xAnimProjectData.GetAnimation() != NULL)
    {
        m_xAnimProjectData.GetAnimation()->SetPositionAndOrientation(m_xCurrentPosition, m_xCurrentOrientation);
        m_xAnimProjectData.GetAnimation()->GetCoarseBoundingBox(xAABB);
    }
}

// match: 0x01644A40
void Sniper2_ClientEntity_GhostImage::SetAlbedoModifier(const Asura_Animation *const pxAnim, const unsigned int uContext, Asura_RGBA &xColour)
{
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_GhostImage> xIter(Sniper2_ClientEntity_GhostImage::s_xList, true);
    while (!xIter.Done()) {
        const Sniper2_ClientEntity_GhostImage *pxGhostImage;
        pxGhostImage = xIter.GetCurrent();
        xIter.Next();

        if (pxAnim == pxGhostImage->m_xAnimProjectData.GetAnimation() && Sniper2_Game_Core::GetPlayer() != NULL) {

            if (Sniper2_Game_Core::GetPlayer()->GetPuppetGuid() != pxGhostImage->m_uOwnerGuid) {


                xColour = xALBEDO_MODIFIER_BUDDYIMAGE;

            } else {


                xColour.m_fA = xALBEDO_ALPHA_MODIFIER;
            }

            break;
        }
    }
}
// match: 0x01644BB0
void Sniper2_ClientEntity_GhostImage::Render()
{
    const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    if (pxPlayer != NULL) {

        if (pxPlayer->IsBulletCamActive()) {

            return;
        }
        if (m_xAnimProjectData.GetAnimation() != NULL) {

            bool bEffectRunning = m_xAnimProjectData.GetSkinEffect() != NULL && m_xAnimProjectData.GetSkinEffect()->IsActive();

            if (m_bIsVisible && m_bCanRender || bEffectRunning) {

                Asura_SortedRender::PushCustomRenderer(&m_xAnimProjectData);
                m_xAnimProjectData.GetAnimation()->Render(0u, ~0u);
                Asura_SortedRender::PopCustomRenderer();
            }
        }
    }


}
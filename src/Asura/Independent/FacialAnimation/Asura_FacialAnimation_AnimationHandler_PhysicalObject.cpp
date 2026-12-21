#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Rendering/Asura_Skin_Instance.h"




































// match: 0x013D99B0
Asura_FacialAnimation_AnimationHandler_PhysicalObject::Asura_FacialAnimation_AnimationHandler_PhysicalObject(const unsigned int uOwnerGuid, const unsigned int uFaceHash, const char *szAnimationGroupName, const unsigned int uAnimationGroupPriority, const unsigned int uParentAnimationGroupHash)
    : PARENT(uFaceHash, szAnimationGroupName, uAnimationGroupPriority, uParentAnimationGroupHash), m_uOwnerGuid(uOwnerGuid)
{
}


// match: 0x013D9AA0
// Asura_FacialAnimation_AnimationHandler_PhysicalObject::~Asura_FacialAnimation_AnimationHandler_PhysicalObject
Asura_FacialAnimation_AnimationHandler_PhysicalObject::~Asura_FacialAnimation_AnimationHandler_PhysicalObject()
{
    Asura_ClientEntity_PhysicalObject *pxClient = Asura_ClientEntity_PhysicalObject::FindEntityIncludingDestroyed(m_uOwnerGuid);

    if (pxClient != NULL)
    {
        Asura_Skin_Instance &xShapeInstance = pxClient->GetSkinInstance();
        Asura_Animation *pxAnimation = xShapeInstance.GetAnimation();

        if (pxAnimation != NULL)
        {
            DestroyAnimationGroup(*pxAnimation);
        }
    }
}


// match: 0x013D9B50
// Asura_FacialAnimation_AnimationHandler_PhysicalObject::Update
void Asura_FacialAnimation_AnimationHandler_PhysicalObject::Update(const float fTimeStep)
{
    Asura_ClientEntity_PhysicalObject *pxClient = Asura_ClientEntity_PhysicalObject::FindEntity(m_uOwnerGuid);

    if (pxClient != NULL)
    {
        Asura_Skin_Instance &xShapeInstance = pxClient->GetSkinInstance();
        Asura_Animation *pxAnimation = xShapeInstance.GetAnimation();

        if (pxAnimation != NULL)
        {
            UpdateAnimation(fTimeStep, *pxAnimation);
        }
    }
}

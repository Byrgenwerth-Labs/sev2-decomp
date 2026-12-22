#include "Entity/Ragdoll/Asura_Ragdoll_Wrapper.h"
#include "Animation/Asura_Animation.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Core/Asura_Handle.h"















// data: 0x019551EC
static const float fASURA_PHYSICS_RAGDOLL_FADEOUT_SPEED = 1.0f; // guess: defined in a header the PDB does not name

// data: 0x01BA3374
int Asura_Ragdoll_Wrapper::s_aiHandlerIDs[15];
// data: 0x01BA33B0
Asura_Ragdoll_Wrapper *Asura_Ragdoll_Wrapper::s_apxHandlers[15];
// data: 0x01BA33EC
int Asura_Ragdoll_Wrapper::s_iNextHandlerID;

// data: 0x01BA33FC
Asura_Tracking_Handle_List Asura_Ragdoll_Wrapper::s_xHandlerHandleList(15);











// match: 0x00E5EB10
Asura_Ragdoll_Wrapper::Asura_Ragdoll_Wrapper(unsigned int uOwnerGuid, int iPriority, const Asura_Physics_Ragdoll_Description &xRagdollDesc, Asura_Animation *pxAnimation, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, float fTweenDuration)
{

    m_iHandlerID = -1;

    if (!s_xHandlerHandleList.GetNewHandle(m_iHandlerHandle))
    {
        ASURA_ASSERT(false, "No more handles for ragdolls, RemoveMostObsoleteRagdoll() must've failed");
        return;
    }

    m_iHandlerID = s_iNextHandlerID++;

    s_apxHandlers[m_iHandlerHandle] = this;
    s_aiHandlerIDs[m_iHandlerHandle] = m_iHandlerID;


    m_iPhysicsRagdollHandle = Asura_Physics_Ragdoll_System::CreateRagdoll(xRagdollDesc, pxAnimation, xPosition, xOrientation, fTweenDuration);

    m_iPriority = iPriority;

    m_fFadeOutDuration = 1.0f / fASURA_PHYSICS_RAGDOLL_FADEOUT_SPEED;

    m_fFadeOutTimer = -1.0f;

    m_fFadeOutDelay = -1.0f;

    m_fFadeOutDelayTimer = -1.0f;

    m_uOwnerGuid = uOwnerGuid;

    m_uFlags = 0u;
    m_bFadeOut = true;

}
// match: 0x00E5EDD0
Asura_Ragdoll_Wrapper::~Asura_Ragdoll_Wrapper()
{
    if (m_iPhysicsRagdollHandle != -1)
    {
        Asura_Physics_Ragdoll_System::DestroyRagdoll(m_iPhysicsRagdollHandle);
    }

    s_apxHandlers[m_iHandlerHandle] = NULL;
    s_aiHandlerIDs[m_iHandlerHandle] = -1;
    s_xHandlerHandleList.ReleaseHandle(m_iHandlerHandle);
    if (m_bDestroyServerEntity)
    {
        SetServerEntityAsDestroyed();
    }
    if (m_bDestroyClientEntity)
    {
        SetClientEntityAsDestroyed();
    }
}
// match: 0x00E5EEC0
// stop: relocation CRC 0x0E4238FB vs 0xB687037E (data CRC and all instructions/referents identical; internal $LN label numbering)
void Asura_Ragdoll_Wrapper::Update(Asura_Animation *pxAnimation) {

    Asura_Entity_Renderable *pxClient = GetClientEntity();

    Asura_Physics_Ragdoll *pxPhysicsRagdoll = GetPhysicsRagdollPointer();
    if (pxClient != NULL && pxPhysicsRagdoll != NULL)
    {
        Asura_Vector_3 xPos(pxClient->GetCurrentPosition());
        Asura_Matrix_3x3 xOri(pxClient->GetCurrentOrientation());
        pxPhysicsRagdoll->GetRenderingPosition(xPos);
        pxPhysicsRagdoll->GetRenderingOrientation(xOri);

        Asura_Quat xQuatOri;
        xQuatOri.FromMatrix(xOri);
        pxClient->ProcessNewPositionAndOrientationData(xPos, xQuatOri, Asura_Timers::GetServerAbsoluteTime());
    }


    if (m_bFadeOut)
    {
        if (m_fFadeOutDelay >= 0.0f)
        {
            if (!IsActive())
            {
                if (m_fFadeOutDelayTimer >= 0.0f)
                {
                    m_fFadeOutDelayTimer -= Asura_Timers::GetGameTimeSlice();
                    if (m_fFadeOutDelayTimer <= 0.0f)
                    {
                        m_fFadeOutDelayTimer = -1.0f;
                        SetAsFadingOut();
                    }
                }
            }
            else
            {
                m_fFadeOutDelayTimer = m_fFadeOutDelay;
            }
        }
        if (IsFadingOut())
        {
            m_fFadeOutTimer -= Asura_Timers::GetGameTimeSlice();

            if (m_fFadeOutTimer <= 0.0f)
            {
                m_fFadeOutTimer = -1.0f;
                Destroy(m_iHandlerID, true);

            }
            else
            {
                float fAlpha = m_fFadeOutTimer / m_fFadeOutDuration;
                if (pxAnimation != NULL)
                {
                    pxAnimation->SetAlpha(fAlpha, true);
                }
            }
        }
    }













}
// match: 0x00E5F240
void Asura_Ragdoll_Wrapper::SetAsFadingOut()
{

    if (!IsFadingOut())
    {
        m_fFadeOutTimer = m_fFadeOutDuration;
    }
}
// match: 0x00E5F2B0
bool Asura_Ragdoll_Wrapper::IsFadingOut() const
{
    return m_fFadeOutTimer >= 0.0f;
}
// match: 0x00E5F320
void Asura_Ragdoll_Wrapper::SetServerEntityAsDestroyed() const
{
    if (Asura_Entity_Server::FindEntity(m_uOwnerGuid, true))
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(2, 0u, 0, NULL);
        if (pxMessage != NULL)
        {
            pxMessage->SetToGuid(m_uOwnerGuid);
            pxMessage->SetFromGuid(Asura_Network::GetClientID());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
    }
}
// match: 0x00E5F3E0
void Asura_Ragdoll_Wrapper::SetClientEntityAsDestroyed() const
{
    Asura_Entity_Client *pxClient = GetClientEntity();
    if (pxClient != NULL)
    {
        pxClient->SetAsDestroyed();
    }
}
// match: 0x00E5F480
bool Asura_Ragdoll_Wrapper::IsClientEntityDestroyed() const
{
    const Asura_Entity_Client *pxClient = GetClientEntity();
    if (pxClient != NULL)
    {
        return pxClient->IsDestroyed();
    }
    return true;
}
// match: 0x00E5F500
Asura_Physics_Ragdoll *Asura_Ragdoll_Wrapper::GetPhysicsRagdollPointer() const
{
    if (m_iPhysicsRagdollHandle != -1)
    {
        Asura_Physics_Ragdoll *pxRagdoll = Asura_Physics_Ragdoll_System::GetRagdollPointer(m_iPhysicsRagdollHandle);

        ASURA_ASSERT(pxRagdoll, "No ragdoll pointer.");

        return pxRagdoll;
    }

    return NULL;
}
// match: 0x00E5F5D0
bool Asura_Ragdoll_Wrapper::IsBetterToRemoveThan(const Asura_Ragdoll_Wrapper *pxOther, bool bRemoveImmediately)
{

    if (pxOther == NULL) return true;













    if (!m_bIsLinkedInToVisibleModule && pxOther->m_bIsLinkedInToVisibleModule)
    {
        return true;
    }

    else if (m_bIsLinkedInToVisibleModule && !pxOther->m_bIsLinkedInToVisibleModule)
    {
        return false;
    }




    if (!m_bIsLinkedInAndInFrustum && pxOther->m_bIsLinkedInAndInFrustum)
    {
        return true;
    }
    else if (m_bIsLinkedInAndInFrustum && !pxOther->m_bIsLinkedInAndInFrustum)
    {
        return false;
    }



    if (bRemoveImmediately)
    {
        if (IsFadingOut() && !pxOther->IsFadingOut())
        {
            return true;
        }
        else if (!IsFadingOut() && pxOther->IsFadingOut())
        {
            return false;
        }
    }

    else
    {
        if (IsFadingOut() && !pxOther->IsFadingOut())
        {
            return false;
        }
        else if (!IsFadingOut() && pxOther->IsFadingOut())
        {
            return true;
        }
    }


    if (m_iPriority < pxOther->m_iPriority)
    {
        return true;
    }
    else if (m_iPriority > pxOther->m_iPriority)
    {
        return false;
    }


    float fMyAge = GetPhysicsRagdollPointer() ? GetPhysicsRagdollPointer()->GetTimeSinceCreation() : LargeFloat;
    float fOtherAge = pxOther->GetPhysicsRagdollPointer() ? pxOther->GetPhysicsRagdollPointer()->GetTimeSinceCreation() : LargeFloat;

    return fMyAge > fOtherAge;
}
// match: 0x00E5F8E0
unsigned int Asura_Ragdoll_Wrapper::GetNumberOfFadingRagdolls()
{
    unsigned int uNumFading = 0u;

    Asura_Tracking_Handle_List_Iterator xIt = s_xHandlerHandleList.GetIterator();

    xIt.Begin();
    while (!xIt.End())
    {
        int iHandle = xIt.GetCurrentHandle();
        xIt.Next();
        if (s_apxHandlers[iHandle]->IsFadingOut())
        {
            uNumFading++;
        }
    }

    return uNumFading;
}
// match: 0x00E5F9D0
void Asura_Ragdoll_Wrapper::Activate()
{
    Asura_Physics_Ragdoll *pxRagdoll = GetPhysicsRagdollPointer();

    if (pxRagdoll != NULL)
        pxRagdoll->WakeUp();
}
// match: 0x00E5FA40
void Asura_Ragdoll_Wrapper::Deactivate()
{
    Asura_Physics_Ragdoll *pxRagdoll = GetPhysicsRagdollPointer();

    if (pxRagdoll != NULL)
    {


        pxRagdoll->Sleep();
    }
}

// match: 0x00E5FAB0
bool Asura_Ragdoll_Wrapper::IsActive() const
{
    const Asura_Physics_Ragdoll *pxRagdoll = GetPhysicsRagdollPointer();

    if (pxRagdoll != NULL)
    {
        return !pxRagdoll->IsAsleep();
    }
    else
    {
        return false;
    }
}
// match: 0x00E5FB70
const Asura_Bounding_Box &Asura_Ragdoll_Wrapper::GetBB() const
{
    const Asura_Physics_Ragdoll *pxRagdoll = GetPhysicsRagdollPointer();



    return pxRagdoll->GetBoundingBox();
}
// match: 0x00E5FBD0
Asura_Ragdoll_Wrapper *Asura_Ragdoll_Wrapper::GetRagdollWrapper(int iRagdollWrapperID)
{
    Asura_Tracking_Handle_List_Iterator xIt = s_xHandlerHandleList.GetIterator();

    xIt.Begin();
    while (!xIt.End())
    {
        int iHandle = xIt.GetCurrentHandle();
        xIt.Next();
        if (s_aiHandlerIDs[iHandle] == iRagdollWrapperID)
        {
            return s_apxHandlers[iHandle];
        }
    }

    return NULL;
}
// match: 0x00E5FCC0
bool Asura_Ragdoll_Wrapper::RemoveMostObsoleteRagdoll(const bool bRemoveImmediately, const bool bOnlyConsiderActiveRagdolls, unsigned int uParentGuid)
{
    Asura_Tracking_Handle_List_Iterator xIt = s_xHandlerHandleList.GetIterator();

    Asura_Ragdoll_Wrapper *pxMostFavourableCandidate = NULL;

    xIt.Begin();
    while (!xIt.End())
    {
        Asura_Ragdoll_Wrapper *pxRagdollEntity = s_apxHandlers[xIt.GetCurrentHandle()];
        xIt.Next();


        if (pxRagdollEntity != NULL && pxRagdollEntity->IsClientEntityDestroyed()) continue;


        if (bOnlyConsiderActiveRagdolls && !pxRagdollEntity->IsActive()) continue;
        {

            const unsigned int uNumberOfCameras = Asura_Camera::GetNumberOfCameras();

            pxRagdollEntity->m_bIsLinkedInToVisibleModule = false;
            pxRagdollEntity->m_bIsLinkedInAndInFrustum = false;

            for (unsigned int uCam = 0; uCam < uNumberOfCameras; uCam++)
            {
                Asura_Camera::SetCameraIndex(uCam);

                if (!Asura_Camera::IsCameraActive()) continue;

                if (pxRagdollEntity->IsVisibleFromCurrentCamera())
                {
                    pxRagdollEntity->m_bIsLinkedInToVisibleModule = true;

                    if (Asura_Camera::IsAABBInFrustum(pxRagdollEntity->GetBB()))
                    {
                        pxRagdollEntity->m_bIsLinkedInAndInFrustum = true;
                        break;
                    }
                }

            }

        }

        if (pxRagdollEntity->IsBetterToRemoveThan(pxMostFavourableCandidate, bRemoveImmediately) && (pxRagdollEntity->GetOwnerGuid() == 999u || pxRagdollEntity->GetOwnerGuid() != uParentGuid))
        {
            pxMostFavourableCandidate = pxRagdollEntity;
        }
    }

    if (pxMostFavourableCandidate != NULL)
    {
        if (bRemoveImmediately)
        {
            Destroy(pxMostFavourableCandidate->GetWrapperID(), true);
        }
        else
        {
            pxMostFavourableCandidate->SetAsFadingOut();
        }
        return true;
    }
    else
    {
        return false;
    }
}






// match: 0x00E602F0
int Asura_Ragdoll_Wrapper::Create(unsigned int uOwnerGuid, unsigned int uParentGuid, int iPriority, const Asura_Physics_Ragdoll_Description &xRagdollDesc, Asura_Animation *pxAnimation, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity, const Asura_Vector_3 &xImpactStrength, const Asura_Vector_3 &xImpactPosition, float fTweenDuration)
{
    bool bDoIt = true;
    unsigned int uNumberOfActiveRagdolls = Asura_Physics_Ragdoll_System::GetNumberOfActiveRagdolls();



    while (uNumberOfActiveRagdolls >= 5u)
    {
        bDoIt = RemoveMostObsoleteRagdoll(true, true, uParentGuid);
        if (bDoIt)
        {
            uNumberOfActiveRagdolls--;
        }
        else
        {
            break;
        }
    }


    unsigned int uNumRagdolls = s_xHandlerHandleList.GetNumberOfActiveHandles();

    while (uNumRagdolls >= 15u)
    {
        bDoIt = RemoveMostObsoleteRagdoll(true, false, uParentGuid);
        if (bDoIt)
        {
            uNumRagdolls--;
        }
        else
        {
            break;
        }
    }

    unsigned int uNumFading = GetNumberOfFadingRagdolls();
    ASURA_ASSERT(uNumFading <= uNumRagdolls, "more ragdolls fading than are in existence");

    while (uNumRagdolls - uNumFading >= 10u)
    {
        bDoIt = RemoveMostObsoleteRagdoll(false, false, uParentGuid);
        if (bDoIt)
        {
            uNumRagdolls--;
        }
        else
        {
            break;
        }
    }


    if (bDoIt)
    {

        Asura_Ragdoll_Wrapper *pxRagdollWrapper = new
            Asura_Ragdoll_Wrapper(uOwnerGuid, iPriority, xRagdollDesc, pxAnimation, xPosition, xOrientation, fTweenDuration);


        Asura_Physics_Ragdoll *pxRagdoll = pxRagdollWrapper->GetPhysicsRagdollPointer();
        if (pxRagdoll != NULL)
        {

            if (xVelocity != Asura_Maths::ZeroVector3)
                pxRagdoll->ApplyImpulseToAll(xVelocity, false);


            if (xImpactStrength != Asura_Maths::ZeroVector3 && xImpactPosition != Asura_Maths::ZeroVector3)
                pxRagdoll->ApplyImpulseToNearbyNodes(xImpactPosition, xImpactStrength);

            return pxRagdollWrapper->GetWrapperID();
        }
        else
        {
            ASURA_ASSERT(false, "Couldn't create ragdoll, bad things might happen!");
            delete pxRagdollWrapper;
            return -1;
        }
    }
    return -1;
}
// match: 0x00E60890
void Asura_Ragdoll_Wrapper::Destroy(int iRagdollWrapperID, bool bDestroyEntity)
{
    Asura_Ragdoll_Wrapper *pxWrapper = GetRagdollWrapper(iRagdollWrapperID);
    if (pxWrapper != NULL)
    {
        pxWrapper->m_bDestroyClientEntity &= bDestroyEntity;
        pxWrapper->m_bDestroyServerEntity &= bDestroyEntity;
        delete pxWrapper;
    }
}
// match: 0x00E609C0
Asura_Entity_Renderable *Asura_Ragdoll_Wrapper::GetClientEntity() const
{
    Asura_Entity_Renderable *pxEntity = Asura_Entity_Renderable::FindEntity(m_uOwnerGuid);

    return pxEntity;
}

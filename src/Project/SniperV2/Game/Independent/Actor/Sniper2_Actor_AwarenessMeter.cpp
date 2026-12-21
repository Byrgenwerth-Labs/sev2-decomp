#include "Actor/Sniper2_Actor_AwarenessMeter.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Timers.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Network/Sniper2_Player.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"

// data: 0x01E67B10
Sniper2_Actor_AwarenessMeter *Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter;
// data: 0x01E67B14
float Sniper2_Actor_AwarenessMeter::s_fVisionTimer;
// data: 0x01E67B18
float Sniper2_Actor_AwarenessMeter::s_fDistance;
// data: 0x01E67B1C
float Sniper2_Actor_AwarenessMeter::s_fFadeInTimer;
// data: 0x01E67B20
float Sniper2_Actor_AwarenessMeter::s_fFadeOutTimer;











// data: 0x01E67B38
Asura_Hashed_List<Sniper2_AwarenessPointer> Sniper2_AwarenessPointer::s_xList(5, false);











// match: 0x016EB4A0
// Sniper2_AwarenessPointer::Sniper2_AwarenessPointer
Sniper2_AwarenessPointer::Sniper2_AwarenessPointer()
    : m_fGlobalRotation(0.0f), m_fFadeInTimer(0.0f), m_fFadeOutTimer(0.0f), m_fVisionTimer(0.0f), m_fDistance(0.0f),
      m_uActorGuid(999u), m_eCurrentState(AS_CANT_SEE), m_eRequestedState(AS_INVALID), m_uColour(0u)
{
    InitialiseFromBlueprint();
    s_xList.AddToList(this, true);
}





// match: 0x016EB690
// Sniper2_AwarenessPointer::Sniper2_AwarenessPointer
Sniper2_AwarenessPointer::Sniper2_AwarenessPointer(unsigned int uActorGuid)
    : m_fGlobalRotation(0.0f), m_fFadeInTimer(0.0f), m_fFadeOutTimer(0.0f), m_fVisionTimer(0.0f), m_fDistance(0.0f),
      m_uActorGuid(uActorGuid), m_eCurrentState(AS_CANT_SEE), m_eRequestedState(AS_INVALID), m_uColour(0u)
{
    InitialiseFromBlueprint();
    s_xList.AddToList(this, true);
}
// match: 0x016EB7A0
void Sniper2_AwarenessPointer::InitialiseFromBlueprint()
{

}
// match: 0x016EB7E0
void Sniper2_AwarenessPointer::Update(const Sniper2_ClientEntity_PhysicalObject *pxAttacker)
{
    if (pxAttacker == NULL) {

        return;
    }

    if (m_eCurrentState != m_eRequestedState) {

        OnStateChange();
    }

    if (m_eCurrentState == AS_INVALID) return;


    switch (m_eCurrentState) {
    case AS_ABOUT_TO_SEE:
    case AS_SEEN: {



        float fMaxAIVisionTimer = Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(*pxAttacker);
        float fCurrentVisionTimer = pxAttacker->GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid());

        m_fFadeOutTimer = 0.0f;
        m_fFadeInTimer = Asura_Timers::GetGameTimeSlice() + m_fFadeInTimer;
        if (m_fFadeInTimer > 1.0f) {

            m_fFadeInTimer = 1.0f;
        }


        if (fCurrentVisionTimer > fMaxAIVisionTimer && m_fFadeInTimer == 1.0f) {

            RequestState(AS_CANT_SEE); return;
        } else {

            if (fCurrentVisionTimer == 0.0f && m_eCurrentState == AS_ABOUT_TO_SEE) {

                RequestState(AS_SEEN);
            }
        }
        if (fMaxAIVisionTimer > fCurrentVisionTimer) {

            float fWeight = fCurrentVisionTimer / fMaxAIVisionTimer;
            m_fVisionTimer = Asura_Maths::Lerp(0.800000012f, 0.0f, fWeight);
        }


        if (Sniper2_Game_Core::GetPlayer()) {

            Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
            if (pxPlayer != NULL) {

                Asura_Vector_3 xLineOfSight = pxPlayer->GetCurrentPosition() - pxAttacker->GetCurrentPosition();
                m_fDistance = 1.0f - Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange(xLineOfSight.Magnitude()) / Sniper2_Actor_AwarenessMeter::GetDistanceScaleThreshold();

                if (m_fDistance > 1.0f) { m_fDistance = 1.0f; }

                xLineOfSight.Normalise();
                Asura_Vector_2 xSight(xLineOfSight.z, -xLineOfSight.x);
                xSight.Normalise();
                m_fGlobalRotation = Asura_Maths::ArcTangent(xSight.x, xSight.y);
            }
        }

        break; }
    case AS_CANT_SEE:


        m_fFadeOutTimer = Asura_Timers::GetGameTimeSlice() + m_fFadeOutTimer;
        if (m_fFadeOutTimer >= 1.0f) {

            RequestState(AS_INVALID);
        }

        m_fVisionTimer = 1.0f;
        m_fFadeInTimer = 1.0f;
        break;
    default: break;
    }






}
// match: 0x016EBF40
void Sniper2_AwarenessPointer::Render3D()
{

    const Asura_GUIMenu_Menu_Page *pxHUD = Asura_GUIMenu_System::GetMenuPageByID(Sniper2_FrontEnd_InGame::GetMenuPageHash(GUIMENU_ID_HUDTOTEXTURE));

    if (pxHUD != NULL) {

        Asura_GUIMenu_Root *pxAwarenessMeter_CustomRender = Sniper2_FrontEnd_InGame::GetGUIMenuElement(AWARENESS_CUSTOMELEMENT, 1u, false, true);
        if (pxAwarenessMeter_CustomRender != NULL) {

            Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(AWARENESS_ARROW, 1u, false, true);
            if (pxRootObject != NULL && pxRootObject->GetType() == 1001) {

                Asura_GUIMenu_Element_Image *pxArkArrow = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);

                Sniper2_Actor_AwarenessMeter::UpdateConsoleVars(m_fVisionTimer, m_fFadeInTimer, m_fFadeOutTimer, m_fDistance, m_eCurrentState);

                pxArkArrow->SetRotation(m_fGlobalRotation);
                pxArkArrow->Render(0u, pxArkArrow->GetScaledWorldBounds());
            }
        }
    }
}
// match: 0x016EC0C0
void Sniper2_AwarenessPointer_Actor::Update(const Sniper2_ClientEntity_PhysicalObject *pxAttacker)
{
    if (pxAttacker != NULL) {

        const Sniper2_ClientEntity_Actor *pxActor = static_cast<const Sniper2_ClientEntity_Actor *>(pxAttacker);
        if (pxActor->IsDead() || pxActor->IsIncapacitated()) {

            RequestState(AS_INVALID);
        }

        Sniper2_AwarenessPointer::Update(pxAttacker);
    }
}
// match: 0x016EC180
void Sniper2_AwarenessPointer_Actor::Render2D()
{
    const Sniper2_ClientEntity_Actor *pxAI = Sniper2_ClientEntity_Actor::FindEntity(GetGuid());
    const Sniper2_ClientEntity_Actor *pxOwner = Sniper2_Game_Core::GetPlayerActor();
    if (pxOwner != NULL && pxOwner->GetActorCamera() && pxAI != NULL && pxAI->IsAIActor() && !pxAI->IsDead()) {

        float fMaxAIVisionTimer = Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(*pxAI);


        if (fMaxAIVisionTimer >= pxAI->GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid())) {

            Asura_GUIMenu_Element_Image *pxAwarenessMeter = NULL;
            Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(AWARENESS_ARROW_2D, 2u, false, true);
            if (pxRootObject != NULL && pxRootObject->GetType() == 1001) {

                pxAwarenessMeter = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
            }

                if (pxAwarenessMeter != NULL) {

                    Sniper2_Actor_AwarenessMeter::UpdateConsoleVars(m_fVisionTimer, m_fFadeInTimer, m_fFadeOutTimer, m_fDistance, m_eCurrentState);



                    Asura_Matrix_3x3 xOri;
                    Asura_AVector3 xTemp;
                    pxOwner->GetAimDirection(xTemp);
                    Asura_Vector_3 xDirection(xTemp.GetX(), xTemp.GetY(), xTemp.GetZ());
                    Asura_Maths::OrientationFromDirection(xOri, xDirection);
                    Asura_Vector_3 xLineOfSight = pxAI->GetCurrentPosition() - pxOwner->GetCurrentPosition();
                    xLineOfSight.y = 0.0f;
                    xLineOfSight.Normalise();
                    xLineOfSight = xOri.ApplyTranspose(xLineOfSight);


                    Asura_Vector_2 xSight(-xLineOfSight.z, xLineOfSight.x);
                    xSight.Normalise();

                    float fAwarenessMeterAngle = Asura_Maths::ArcTangent(xSight.x, xSight.y);
                    pxAwarenessMeter->SetRotation(fAwarenessMeterAngle);



                    pxAwarenessMeter->Render(0u, pxAwarenessMeter->GetScaledWorldBounds());
                }
        }
    }
}
// match: 0x016EC680
void Sniper2_AwarenessPointer_Vehicle::Update(const Sniper2_ClientEntity_PhysicalObject *pxAttacker)
{
    if (pxAttacker != NULL) {

        const Sniper2_ClientEntity_Vehicle *pxVehicle = static_cast<const Sniper2_ClientEntity_Vehicle *>(pxAttacker);
        if (pxVehicle->IsVehicleDestroyed()) {

            RequestState(AS_INVALID);
        }

        Sniper2_AwarenessPointer::Update(pxAttacker);
    }
}
// match: 0x016EC710
void Sniper2_AwarenessPointer_Vehicle::Render2D()
{
    const Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(GetGuid());
    const Sniper2_ClientEntity_Actor *pxOwner = Sniper2_Game_Core::GetPlayerActor();
    if (pxOwner != NULL && pxOwner->GetActorCamera() && pxVehicle != NULL && !pxVehicle->IsVehicleDestroyed()) {

        float fMaxAIVisionTimer = Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(*pxVehicle);


        if (fMaxAIVisionTimer >= pxVehicle->GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid())) {

            Asura_GUIMenu_Element_Image *pxAwarenessMeter = NULL;
            Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(AWARENESS_ARROW_2D, 2u, false, true);
            if (pxRootObject != NULL && pxRootObject->GetType() == 1001) {

                pxAwarenessMeter = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
            }

                if (pxAwarenessMeter != NULL) {

                    Sniper2_Actor_AwarenessMeter::UpdateConsoleVars(m_fVisionTimer, m_fFadeInTimer, m_fFadeOutTimer, m_fDistance, m_eCurrentState);



                    Asura_Matrix_3x3 xOri;
                    Asura_AVector3 xTemp;
                    pxOwner->GetAimDirection(xTemp);
                    Asura_Vector_3 xDirection(xTemp.GetX(), xTemp.GetY(), xTemp.GetZ());
                    Asura_Maths::OrientationFromDirection(xOri, xDirection);
                    Asura_Vector_3 xLineOfSight = pxVehicle->GetCurrentPosition() - pxOwner->GetCurrentPosition();
                    xLineOfSight.y = 0.0f;
                    xLineOfSight.Normalise();
                    xLineOfSight = xOri.ApplyTranspose(xLineOfSight);


                    Asura_Vector_2 xSight(-xLineOfSight.z, xLineOfSight.x);
                    xSight.Normalise();

                    float fAwarenessMeterAngle = Asura_Maths::ArcTangent(xSight.x, xSight.y);
                    pxAwarenessMeter->SetRotation(fAwarenessMeterAngle);



                    pxAwarenessMeter->Render(0u, pxAwarenessMeter->GetScaledWorldBounds());
                }
        }
    }
}
// match: 0x016ECB90
void Sniper2_AwarenessPointer::RequestState(AWARENESS_STATE eState)
{
    m_eRequestedState = eState;
}
// match: 0x016ECBE0
void Sniper2_AwarenessPointer::OnStateChange()
{
    switch (m_eRequestedState) {
    case AS_ABOUT_TO_SEE:


        Sniper2_Actor_AwarenessMeter::PlaySoundEventForNewVision();
        break;
    case AS_CANT_SEE:


        Sniper2_Actor_AwarenessMeter::PlaySoundEventForLostVision();
    }







    m_eCurrentState = m_eRequestedState;
}
// match: 0x016ECC70
// Sniper2_Actor_AwarenessMeter::Sniper2_Actor_AwarenessMeter
Sniper2_Actor_AwarenessMeter::Sniper2_Actor_AwarenessMeter()
    : m_uOwnerGuid(999u), m_uSoundType_NewVision(999u), m_uSoundType_LostVision(999u), m_fDistanceScaleThreshold(0.0f)

{
    InitialiseFromBlueprint();
}
// match: 0x016ECD00
// Sniper2_Actor_AwarenessMeter::Sniper2_Actor_AwarenessMeter
Sniper2_Actor_AwarenessMeter::Sniper2_Actor_AwarenessMeter(unsigned int uOwner)
    : m_uOwnerGuid(uOwner), m_uSoundType_NewVision(999u), m_uSoundType_LostVision(999u), m_fDistanceScaleThreshold(0.0f)

{
    InitialiseFromBlueprint();
}
// match: 0x016ECD90
Sniper2_Actor_AwarenessMeter::~Sniper2_Actor_AwarenessMeter()
{

    Asura_Collection_Vector<unsigned int> xPointersToRemove(Sniper2_AwarenessPointer::GetList().GetNumEntries(), NULL);

    Asura_Hashed_List_It<Sniper2_AwarenessPointer> xListItr(&Sniper2_AwarenessPointer::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {

        const Sniper2_AwarenessPointer *pxPointer = xListItr.GetCurrent();

        xPointersToRemove.PushBack(pxPointer->GetGuid());
    }

    Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = xPointersToRemove.BeginIteration();
    while (!xIter.IsDone()) {

        unsigned int &uPointerGuid = xIter.GetData();
        xIter.Next();

        Sniper2_AwarenessPointer *pxPointer = Sniper2_AwarenessPointer::FindEntity(uPointerGuid);
        if (pxPointer != NULL) {

            delete pxPointer;
            pxPointer = NULL;
        }
    }

    xPointersToRemove.Clear();
}
// match: 0x016ED050
void Sniper2_Actor_AwarenessMeter::InitialiseFromBlueprint()
{
    const Asura_Blueprint *pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
    if (pxHUDBP != NULL) {

        m_uSoundType_NewVision = pxHUDBP->GetParameterAsHash(0xA5D59B81, 0u);
        m_uSoundType_LostVision = pxHUDBP->GetParameterAsHash(0xF908C329, 0u);
        m_fDistanceScaleThreshold = pxHUDBP->GetParameterAsFloat(0x4BDEFEB6, 50.0f);
    }
}
// match: 0x016ED110
void Sniper2_Actor_AwarenessMeter::AddVariables()
{
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.AwarenessMeter.VisionTimer", &Sniper2_Actor_AwarenessMeter::s_fVisionTimer, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.AwarenessMeter.Distance", &Sniper2_Actor_AwarenessMeter::s_fDistance, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.AwarenessMeter.FadeIn", &Sniper2_Actor_AwarenessMeter::s_fFadeInTimer, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.AwarenessMeter.FadeOut", &Sniper2_Actor_AwarenessMeter::s_fFadeOutTimer, 0.0f, 1.0f);
}
// match: 0x016ED1F0
Sniper2_Actor_AwarenessMeter &Sniper2_Actor_AwarenessMeter::Create(unsigned int uOwner, unsigned int uSize)
{
    if (Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter == NULL) {

        Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter = new Sniper2_Actor_AwarenessMeter(uOwner);
    }

    return *Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter;
}
// match: 0x016ED2B0
bool Sniper2_Actor_AwarenessMeter::CanAddPointer(const unsigned int uGuid)
{
    return true;
}
// match: 0x016ED2E0
bool Sniper2_Actor_AwarenessMeter::IsPointerActive(const unsigned int uGuid)
{
    Asura_Hashed_List_It<Sniper2_AwarenessPointer> xListItr(&Sniper2_AwarenessPointer::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {

        Sniper2_AwarenessPointer *pxPointer = xListItr.GetCurrent();

        if (pxPointer->GetGuid() == uGuid) {

            return true;
        }
    }

    return false;
}
// match: 0x016ED3F0
void Sniper2_Actor_AwarenessMeter::AddPointer(unsigned int uAIGuid, AWARENESS_STATE eState, bool bIsVehicle)
{
    if (Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter != NULL) {

        if (bIsVehicle) {

            if (!Sniper2_Actor_AwarenessMeter::IsPointerActive(uAIGuid) && Sniper2_Actor_AwarenessMeter::CanAddPointer(uAIGuid)) {

                Sniper2_AwarenessPointer_Vehicle *pxNewPointer = new Sniper2_AwarenessPointer_Vehicle(uAIGuid);
                pxNewPointer->RequestState(eState);
            }

            return;
        }
        if (!Sniper2_Actor_AwarenessMeter::IsPointerActive(uAIGuid) && Sniper2_Actor_AwarenessMeter::CanAddPointer(uAIGuid)) {

            Sniper2_AwarenessPointer_Actor *pxNewPointer = new Sniper2_AwarenessPointer_Actor(uAIGuid);
            pxNewPointer->RequestState(eState);
        }
    }

}
// match: 0x016ED820
void Sniper2_Actor_AwarenessMeter::RemovePointer(const unsigned int uGuid)
{
    Sniper2_AwarenessPointer *pxPointer = Sniper2_AwarenessPointer::FindEntity(uGuid);
    if (pxPointer != NULL) {

        delete pxPointer;
    }
}

// match: 0x016ED8E0
void Sniper2_Actor_AwarenessMeter::UpdateConsoleVars(const float fVisionTimer, const float fFadeInTimer, const float fFadeOutTimer, const float fDistance, AWARENESS_STATE eState)
{
    Sniper2_Actor_AwarenessMeter::s_fFadeInTimer = fFadeInTimer;

    Sniper2_Actor_AwarenessMeter::s_fFadeOutTimer = fFadeOutTimer;

    Sniper2_Actor_AwarenessMeter::s_fDistance = fDistance;

    Sniper2_Actor_AwarenessMeter::s_fVisionTimer = fVisionTimer;








}
// match: 0x016ED950
void Sniper2_Actor_AwarenessMeter::Release()
{
    if (Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter != NULL) {

        delete Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter;
        Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter = NULL;
    }
}
// match: 0x016EDA70
void Sniper2_Actor_AwarenessMeter::Update()
{
    if (Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter != NULL) {

        if (Sniper2_Game_Core::GetPlayer()) {

            Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
            if (pxPlayer != NULL) {


                Asura_Hashed_List_It<Sniper2_ClientEntity_Actor> xActorIter(Sniper2_ClientEntity_Actor::GetList(), true);
                while (!xActorIter.Done()) {

                    const Sniper2_ClientEntity_Actor *pxAI = xActorIter.GetCurrent();
                    xActorIter.Next();

                    if (pxAI != NULL && pxAI->IsEntityActive() && pxAI->IsAIActor() && !pxAI->IsDead() && !pxAI->GetIsVehiclePassenger()) {

                        AWARENESS_STATE eAIAwareness = AS_INVALID;


                        float fMaxAIVisionTimer = Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(*pxAI);
                        float fCurrentVisionTimer = pxAI->GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid());

                        if (fMaxAIVisionTimer >= fCurrentVisionTimer) {

                            eAIAwareness = AS_ABOUT_TO_SEE;

                        }
                        if (eAIAwareness != AS_INVALID) {

                            Sniper2_Actor_AwarenessMeter::AddPointer(pxAI->GetGuid(), eAIAwareness, false);
                        }
                    }
                }

                Asura_Hashed_List_It<Sniper2_ClientEntity_Vehicle> xVehicleIter(Sniper2_ClientEntity_Vehicle::GetList(), true);
                while (!xVehicleIter.Done()) {

                    const Sniper2_ClientEntity_Vehicle *pxVehicle = xVehicleIter.GetCurrent();
                    xVehicleIter.Next();



                    if (pxVehicle != NULL && pxVehicle->IsEntityActive() && (pxVehicle->GetClassification() == SNIPER2_ENTITYCLASS_TANK || pxVehicle->GetClassification() == SNIPER2_ENTITYCLASS_ARMOUREDCAR) && !pxVehicle->IsVehicleDestroyed()) {

                        AWARENESS_STATE eAIAwareness = AS_INVALID;


                        float fMaxAIVisionTimer = Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(*pxVehicle);
                        float fCurrentVisionTimer = pxVehicle->GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid());

                        if (fMaxAIVisionTimer >= fCurrentVisionTimer) {

                            eAIAwareness = AS_ABOUT_TO_SEE;
                        }

                        if (eAIAwareness != AS_INVALID) {

                            Sniper2_Actor_AwarenessMeter::AddPointer(pxVehicle->GetGuid(), eAIAwareness, true);
                        }
                    }
                }
            }
        }


        Asura_Hashed_List_It<Sniper2_AwarenessPointer> xListItr(&Sniper2_AwarenessPointer::GetList(), true);
        for (; !xListItr.Done(); xListItr.Next()) {

            Sniper2_AwarenessPointer *pxPointer = xListItr.GetCurrent();

            const Sniper2_ClientEntity_PhysicalObject *pxAttacker = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxPointer->GetGuid(), true);
            if (pxAttacker != NULL && pxAttacker->IsEntityActive() && pxPointer->GetState()) {

                pxPointer->Update(pxAttacker);
            }
            else {

                Sniper2_Actor_AwarenessMeter::RemovePointer(pxPointer->GetGuid());
            }
        }
    }
}
// match: 0x016EDFE0
void Sniper2_Actor_AwarenessMeter::Render3D()
{
    Asura_Hashed_List_It<Sniper2_AwarenessPointer> xListItr(&Sniper2_AwarenessPointer::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {

        Sniper2_AwarenessPointer *pxPointer = xListItr.GetCurrent();

        pxPointer->Render3D();
    }
}
// match: 0x016EE0D0
void Sniper2_Actor_AwarenessMeter::Render2D()
{
    Asura_Hashed_List_It<Sniper2_AwarenessPointer> xListItr(&Sniper2_AwarenessPointer::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {

        Sniper2_AwarenessPointer *pxPointer = xListItr.GetCurrent();

        pxPointer->Render2D();
    }
}
// match: 0x016EE1C0
void Sniper2_Actor_AwarenessMeter::PlaySoundEventForNewVision()
{
    if (Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter != NULL) {


        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter->m_uSoundType_NewVision);

        if (pxEvent != NULL) {

            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
    }
}
// match: 0x016EE260
void Sniper2_Actor_AwarenessMeter::PlaySoundEventForLostVision()
{
    if (Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter != NULL) {


        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_AwarenessMeter::s_pxAwarenessMeter->m_uSoundType_LostVision);

        if (pxEvent != NULL) {

            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
    }
}

#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"





















// match: 0x015968E0
Sniper2_Actor_Movement_System::Sniper2_Actor_Movement_System(Sniper2_ClientEntity_Actor &xOwner)
    : PARENT(xOwner), m_xOwner(xOwner)
{
    SetSendChainCompleteMessages(Sniper2_Settings::GetIsServer());
}
// match: 0x01596AC0
bool Sniper2_Actor_Movement_System::IsControlledByLocalPlayer(const unsigned int uGUID) const
{
    return Sniper2_Game_Core::IsLocalPlayer(uGUID);
}
// match: 0x01596B20
bool Sniper2_Actor_Movement_System::IsControlledByAnyPlayer(const unsigned int uGUID) const
{
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xPlayerInfoIter(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
    while (!xPlayerInfoIter.Done()) {

        const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xPlayerInfoIter.GetCurrent();
        if (pxPlayerInfo && (pxPlayerInfo->GetGuid() == uGUID || pxPlayerInfo->GetPuppetGuid() == uGUID)) {


            if (pxPlayerInfo->GetPuppetGuid() == uGUID) {

                Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(uGUID);
                if (pxActor) {

                    return !pxActor->IsAIActor();

                } else {

                    return false;
                }

            } else {

                return true;
            }
        }
        xPlayerInfoIter.Next();
    }

    return false;
}
// match: 0x01596D00
bool Sniper2_Actor_Movement_System::GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const
{
    const Sniper2_Move *pxCurrentMove = static_cast<const Sniper2_Move *>(GetCurrentMove());
    if (pxCurrentMove) {

        return pxCurrentMove->GetForcedMovementInput(xDirection, eSpeed);

    } else {

        return false;
    }
}
// match: 0x01596D90
const Sniper2_Actor_AnimStateData *Sniper2_Actor_Movement_System::GetCurrentAnimStateOverride() const
{
    const Sniper2_Move *pxCurrentMove = static_cast<const Sniper2_Move *>(GetCurrentMove());
    if (pxCurrentMove) {

        return pxCurrentMove->GetCurrentAnimStateOverride();

    } else {

        return NULL;
    }
}
// match: 0x01596E10
bool Sniper2_Actor_Movement_System::ShouldResetBlendedMovementTimer() const
{
    const Sniper2_Move *pxCurrentMove = static_cast<const Sniper2_Move *>(GetCurrentMove());
    if (pxCurrentMove) {

        return pxCurrentMove->ShouldResetBlendedMovementTimer();

    } else {

        return false;
    }
}
// match: 0x01596ED0
void Sniper2_Actor_Movement_System::HandleAnimFlags(unsigned int uAllAnimsFlags)
{
    Sniper2_Move *pxCurrentMove = static_cast<Sniper2_Move *>(m_pxCurrentMove);
    if (pxCurrentMove) {

        pxCurrentMove->HandleAnimFlags(uAllAnimsFlags);
    }
}
// match: 0x01596F50
void Sniper2_Actor_Movement_System::RequestMoveFinish()
{
    Sniper2_Move *pxCurrentMove = static_cast<Sniper2_Move *>(m_pxCurrentMove);
    if (pxCurrentMove) {

        pxCurrentMove->RequestFinish();
    }
}
// match: 0x01597010
void Sniper2_Actor_Movement_System::ShutdownPrimeSearchMoves()
{
    Sniper2_Move_ShotReaction::ShutdownPrimeSearch();
    Sniper2_Move_LookAround::ShutdownPrimeSearch();
    Sniper2_Move_GrenadeReaction::ShutdownPrimeSearch();
    Sniper2_Move_ReturnToPassive::ShutdownPrimeSearch();
}

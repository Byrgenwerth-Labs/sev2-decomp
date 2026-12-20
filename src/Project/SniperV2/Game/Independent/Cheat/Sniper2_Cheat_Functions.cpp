#include "Cheat/Sniper2_Cheat_Functions.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Network/Sniper2_Player.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Container/Asura_ContainerState.h"

// data: 0x01A3A820
static float dbg_fOverLoadTimeout = 3.0f;

#include "Blueprint/Sniper2_Blueprint_HashIDs.h"

// data: 0x01A3A874
static float dbg_fLargeDamageAmount = 1000.0f;













// match: 0x017B7350
// Sniper2_Cheat_Functions::KillAll
void Sniper2_Cheat_Functions::KillAll()
{
    const Sniper2_Player *pxLocalPlayer = Sniper2_Game_Core::GetPlayer();
    const unsigned int uPlayerGuid = pxLocalPlayer ? pxLocalPlayer->GetPuppetGuid() : 999u;

    Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
    Asura_Vector_3 xUp(0.0f, -1.0f, 0.0f);

    for (Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> xIt(Sniper2_ServerEntity_Actor::GetList(), true); !xIt.Done(); xIt.Next()) {

        Sniper2_ServerEntity_Actor *pxActor = xIt.GetCurrent();
        if (pxActor->IsPlayer() || !pxActor->IsEntityActive() || pxActor->IsDead() || !pxActor->IsHostileToPlayer(true)) {

            continue;
        }














        Sniper2_EntityDamage_RequestVictim xDamage(0, 0, dbg_fLargeDamageAmount, uPlayerGuid, 0, Asura_Timers::GetServerAbsoluteTime(), pxActor->GetGuid(), Asura_Maths::ZeroVector3, xDown, xUp, 0, 0, false, 0.0f, -1, 999u, -1, false, -1, false, false, false, false, 0);

        pxActor->TakeDamageExtended(xDamage, true, true);
    }
}

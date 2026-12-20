#include "Entity/PhysicalObject/Sniper2_Dynamic_Extents.h"
#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ServerProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Network/Asura_Network.h"




















// match: 0x0153B140
const Asura_Collision_Object *Sniper2_Dynamic_Extents::GetCollisionObject(const int iBBIndex, const unsigned int uGuid)
{
    ASURA_ASSERT(iBBIndex == ASURA_DYNAMIC_BB_DEFAULT, "We don't support this feature");

    const Sniper2_ServerProjectile_GenericProjectile *pxProjectile = Sniper2_ServerProjectile_GenericProjectile::FindEntity(uGuid);
    if (pxProjectile != NULL) {
        if (pxProjectile->GetProjectileData() != NULL && pxProjectile->GetProjectileData()->GetCollisionBox() != NULL) {
            return pxProjectile->GetProjectileData()->GetCollisionBox();
        }
    }

    for (unsigned int u = 0; u < 2; ++u) {
        unsigned int uSkinHashID = 0;
        if (u != 0) {
            const Sniper2_ClientEntity_PhysicalObject *pxClientPO = Sniper2_ClientEntity_PhysicalObject::FindEntity(uGuid, true);
            if (pxClientPO != NULL && pxClientPO->GetAnimation() != NULL) {
                uSkinHashID = pxClientPO->GetAnimation()->GetSkinHashID(0);
            }
        } else if (Asura_Network::IsServer()) {
            const Sniper2_ServerEntity_PhysicalObject *pxServerPO = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuid);
            if (pxServerPO != NULL) {
                uSkinHashID = pxServerPO->GetSkinID(0);
            }
        }

        Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHashID);
        if (pxSkin != NULL) {
            const Asura_Collision_Object *pxCollObj = pxSkin->GetCollisionObject();
            if (pxCollObj != NULL) {
                return pxCollObj;
            }
        }
    }

    return NULL;
}

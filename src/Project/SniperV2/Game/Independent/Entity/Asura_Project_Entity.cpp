#include "Entity/Asura_Entity_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_Projectile_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_Message.h"






























// match: 0x0150DDD0
bool Asura_Entity_System::Project_ClientCreateEntity(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case ASURA_MSG_ACTIVATE:
    case ASURA_MSG_DEACTIVATE:
    case ASURA_MSG_CHANGE_ANIMATION:
    case ASURA_MSG_TEXTUREANIMATION:
    case ASURA_MSG_COLLISIONSON:
    case ASURA_MSG_COLLISIONSOFF:
    case ASURA_MSG_LINK_TO_PARENT:
    case ASURA_MSG_LINK_TO_PARENT_WITH_PHYSICS:
    case ASURA_MSG_UNLINK_FROM_PARENT:
    case ASURA_MSGID_TELEPORT:
    case ASURA_MSG_MOVE_START:
    case ASURA_MSG_MOVE_ABORT:
    case ASURA_MSG_PLAYSOUNDEVENT:
    case SNIPER2_MSGID_LAUNCH_PROJECTILE:
    case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM:
    case SNIPER2_MSGID_INVENTORY_CHANGE_ITEM_INSTANT:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY_COMPRESSED:
        return true;

    case ASURA_MSG_PLAY_DIALOGUE_EVENT:
        {
            unsigned int uGuid = pxMsg->GetToGuid();
            if (uGuid != ASURA_GUID_UNREGISTERED) {
                Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(uGuid);
                if (pxActor == NULL) {
                    return true;
                }
            }
            return false;
        }
        break;
    default:
        return false;
    }
}


















// match: 0x0150DFD0
bool Asura_Entity_System::Project_RegisterUpdateMessage(unsigned short usMsgID, unsigned short usEntityClassification)
{
    switch (usMsgID) {
    case ASURA_MSG_CLIENTUPDATE:
        switch (usEntityClassification) {
        case SNIPER2_ENTITYCLASS_GENERICPROJECTILE:
            Sniper2_Message_GenericProjectileClientUpdate::RegisterFields(usMsgID, usEntityClassification);
            return true;
        }
        break;
    }

    return false;
}



















// match: 0x0150E070
float Asura_Entity_System::Project_GetUpdateHeartbeat(unsigned short usMsgID, unsigned short usEntityClassification)
{
    return 1.0f;
}

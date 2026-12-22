#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Affectors/Sniper2_ClientEntity_Affector_Wind.h"
#include "Entity/Affectors/Sniper2_ServerEntity_Affector_Wind.h"
#include "Entity/Affectors/Sniper2_Wind_Messages.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Entity/CameraVolume/Sniper2_ClientEntity_CameraVolume.h"
#include "Entity/CameraVolume/Sniper2_ServerEntity_CameraVolume.h"
#include "Entity/GhostImage/Sniper2_ClientEntity_GhostImage.h"
#include "Entity/GhostImage/Sniper2_Message_GhostImage.h"
#include "Entity/GhostImage/Sniper2_ServerEntity_GhostImage.h"
#include "Entity/HUDMarkers/Sniper2_ClientEntity_Coop_AmmoMarker.h"
#include "Entity/HUDMarkers/Sniper2_ServerEntity_Coop_AmmoMarker.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Entity/Locations/GuardZone/Sniper2_ServerNode_GuardZone.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Sniper2_ServerNode_CoverpointNode.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/AttractorNode/Sniper2_ServerNode_GS2Attractor.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Sniper2_ServerNode_GS2Node.h"
#include "Entity/Locations/OrientedNode/Sniper2_ServerNode_OrientedNode.h"
#include "Entity/Locations/OrientedNode/SniperPoint/Sniper2_ServerNode_SniperPoint.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Sniper2_ServerNode_SpawnPoint.h"
#include "Entity/Locations/ShootAt/Sniper2_ServerEntity_ShootAt.h"
#include "Entity/Locations/Sniper2_ClientEntity_ViewPoint.h"
#include "Entity/Locations/Sniper2_ServerEntity_SoundMasker.h"
#include "Entity/Locations/Sniper2_ServerEntity_ViewPoint.h"
#include "Entity/Locations/SpawnController/Sniper2_ServerNode_SpawnController.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/MarkupVolume/Sniper2_ServerEntity_MarkupVolume.h"
#include "Entity/Objective/Sniper2_ClientEntity_ObjectiveMarker.h"
#include "Entity/Objective/Sniper2_ServerEntity_ObjectiveMarker.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Lift/Sniper2_ClientEntity_Lift.h"
#include "Entity/PhysicalObject/Lift/Sniper2_ServerEntity_Lift.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ClientEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_PhysicsObject_Messages.h"
#include "Entity/PhysicalObject/PhysicsObject/Sniper2_ServerEntity_PhysicsObject.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ClientEntity_Pickup.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_Pickup_Messages.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ServerEntity_Pickup.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_Trap.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_TripMine.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_Trap.h"
#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_TripMine.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ClientVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ServerVehicle_ArmouredCar.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ClientVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/PassengerCar/Sniper2_ServerVehicle_PassengerCar.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ClientVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ServerVehicle_Truck.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Messages.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Triggers/Sniper2_ClientEntity_Airlock.h"
#include "Entity/Triggers/Sniper2_ClientEntity_InteractionTrigger.h"
#include "Entity/Triggers/Sniper2_ClientEntity_SearchTrigger.h"
#include "Entity/Triggers/Sniper2_ClientEntity_VolumeTrigger.h"
#include "Entity/Triggers/Sniper2_ServerEntity_Airlock.h"
#include "Entity/Triggers/Sniper2_ServerEntity_InteractionTrigger.h"
#include "Entity/Triggers/Sniper2_ServerEntity_MultiDamageVolume.h"
#include "Entity/Triggers/Sniper2_ServerEntity_SearchTrigger.h"
#include "Entity/Triggers/Sniper2_ServerEntity_StateTrigger.h"
#include "Entity/Triggers/Sniper2_ServerEntity_VolumeTrigger.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Sniper2_SkinEffect.h"
















































// match: 0x0150E0A0
// Asura_EntityClass_Registry::Project_RegisterEntityClasses
void Asura_EntityClass_Registry::Project_RegisterEntityClasses()
{




    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_SHOOTAT, "SNIPER2_ENTITYCLASS_SHOOTAT", Sniper2_ServerEntity_ShootAt::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_MARKUPVOLUME, "SNIPER2_ENTITYCLASS_MARKUPVOLUME", Sniper2_ServerEntity_MarkupVolume::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_TANK, "SNIPER2_ENTITYCLASS_TANK", Sniper2_ServerVehicle_Tank::Create, Sniper2_Message_Tank_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_TRUCK, "SNIPER2_ENTITYCLASS_TRUCK", Sniper2_ServerVehicle_Truck::Create, Sniper2_Message_Truck_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_PASSENGERCAR, "SNIPER2_ENTITYCLASS_PASSENGERCAR", Sniper2_ServerVehicle_PassengerCar::Create, Sniper2_Message_PassengerCar_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_ARMOUREDCAR, "SNIPER2_ENTITYCLASS_ARMOUREDCAR", Sniper2_ServerVehicle_ArmouredCar::Create, Sniper2_Message_ArmouredCar_ClientUpdate::RegisterFields);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_ACTOR, "SNIPER2_ENTITYCLASS_ACTOR", Sniper2_ServerEntity_Actor::Create, Sniper2_Message_Actor_ClientUpdate::RegisterFields);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_SOUNDMASKER, "SNIPER2_ENTITYCLASS_SOUNDMASKER", Sniper2_ServerEntity_SoundMasker::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_ANCHORPOINT, "SNIPER2_ENTITYCLASS_ANCHORPOINT", Sniper2_ServerEntity_AnchorPoint::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_TACTICALNODE, "SNIPER2_ENTITYCLASS_TACTICALNODE", Sniper2_ServerEntity_TacticalNode::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_SQUAD_INFANTRY, "SNIPER2_ENTITYCLASS_SQUAD_INFANTRY", Sniper2_ServerEntity_Squad_Infantry::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_ACTOR, "SNIPER2_ENTITYCLASS_ACTOR", Sniper2_ServerEntity_Actor::Create, Sniper2_Message_Actor_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_PLAYER, "SNIPER2_ENTITYCLASS_PLAYER", Sniper2_ServerEntity_Actor::Create, Sniper2_Message_Actor_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(AsuraEntityClass_SpawnController, "AsuraEntityClass_SpawnController", Sniper2_ServerNode_SpawnController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_SpawnPoint, "AsuraEntityClass_SpawnPoint", Sniper2_ServerNode_SpawnPoint::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_PhysicsObject, "AsuraEntityClass_PhysicsObject", Sniper2_ServerEntity_PhysicsObject::Create, Sniper2_Message_PhysicsObject_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(AsuraEntityClass_PhysicalObject, "AsuraEntityClass_PhysicalObject", Sniper2_ServerEntity_PhysicalObject::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Lift, "AsuraEntityClass_Lift", Sniper2_ServerEntity_Lift::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_VolumeTrigger, "AsuraEntityClass_VolumeTrigger", Sniper2_ServerEntity_VolumeTrigger::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_INTERACTION_TRIGGER, "SNIPER2_ENTITYCLASS_INTERACTION_TRIGGER", Sniper2_ServerEntity_InteractionTrigger::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_SEARCH_TRIGGER, "SNIPER2_ENTITYCLASS_SEARCH_TRIGGER", Sniper2_ServerEntity_SearchTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_MultiDamageVolume, "AsuraEntityClass_MultiDamageVolume", Sniper2_ServerEntity_MultiDamageVolume::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_ORIENTEDNODE, "SNIPER2_ENTITYCLASS_ORIENTEDNODE", Sniper2_ServerNode_OrientedNode::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_GUARDZONE, "SNIPER2_ENTITYCLASS_GUARDZONE", Sniper2_ServerNode_GuardZone::Create, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_COVERPOINT, "SNIPER2_ENTITYCLASS_COVERPOINTNODE", Sniper2_ServerNode_Coverpoint::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_GS2Node, "SNIPER2_ENTITYCLASS_GS2NODE", Sniper2_ServerNode_GS2Node::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_GS2Attractor, "SNIPER2_ENTITYCLASS_GS2ATTRACTOR", Sniper2_ServerNode_GS2Attractor::Create, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_GHOSTIMAGE, "SNIPER2_ENTITYCLASS_GHOSTIMAGE", Sniper2_ServerEntity_GhostImage::Create, Sniper2_Message_GhostImage_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_SNIPERPOINT, "SNIPER2_ENTITYCLASS_SNIPERPOINT", Sniper2_ServerNode_SniperPoint::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_PickupObject, "AsuraEntityClass_PickupObject", Sniper2_ServerEntity_Pickup::Create, Sniper2_Message_Pickup_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_VIEWPOINT, "SNIPER2_ENTITYCLASS_VIEWPOINT", Sniper2_ServerEntity_ViewPoint::Create, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_AFFECTOR_WIND, "SNIPER2_ENTITYCLASS_AFFECTOR_WIND", Sniper2_ServerEntity_Affector_Wind::Create, Sniper2_Message_Wind_ClientUpdate::RegisterFields);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_TURRET, "SNIPER2_ENTITYCLASS_TURRET", Sniper2_ServerEntity_Turret::Create, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_TRAP, "SNIPER2_ENTITYCLASS_TRAP", Sniper2_ServerEntity_Trap::CreateForChunkRead, NULL);
    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_TRIPMINE, "SNIPER2_ENTITYCLASS_TRIPMINE", Sniper2_ServerEntity_TripMine::CreateForChunkRead, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_STATE_TRIGGER, "SNIPER2_ENTITYCLASS_STATE_TRIGGER", Sniper2_ServerEntity_StateTrigger::Create, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_AMMOMARKER, "SNIPER2_ENTITYCLASS_AMMOMARKER", Sniper2_ServerEntity_AmmoMarker::Create, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_AIRLOCK, "SNIPER2_ENTITYCLASS_AIRLOCK", Sniper2_ServerEntity_Airlock::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_ObjectiveMarker, "AsuraEntityClass_ObjectiveMarker", Sniper2_ServerEntity_ObjectiveMarker::Create, NULL);


    RegisterEntityClass_Server(AsuraEntityClass_CameraVolume, "AsuraEntityClass_CameraVolume", Sniper2_ServerEntity_CameraVolume::Create, NULL);

    RegisterEntityClass_Server(SNIPER2_ENTITYCLASS_PLAYERINFO, "SNIPER2_ENTITYCLASS_PLAYERINFO", Sniper2_ServerEntity_PlayerInfo::Create, Sniper2_Message_PlayerInfo_ClientUpdate::RegisterFields);




























    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_PLAYERINFO, "SNIPER2_ENTITYCLASS_PLAYERINFO", NULL, Sniper2_ClientEntity_PlayerInfo::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_ACTOR, "SNIPER2_ENTITYCLASS_ACTOR", NULL, Sniper2_ClientEntity_Actor::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_TANK, "SNIPER2_ENTITYCLASS_TANK", NULL, Sniper2_ClientVehicle_Tank::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_TRUCK, "SNIPER2_ENTITYCLASS_TRUCK", NULL, Sniper2_ClientVehicle_Truck::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_PASSENGERCAR, "SNIPER2_ENTITYCLASS_PASSENGERCAR", NULL, Sniper2_ClientVehicle_PassengerCar::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_ARMOUREDCAR, "SNIPER2_ENTITYCLASS_ARMOUREDCAR", NULL, Sniper2_ClientVehicle_ArmouredCar::Create, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_PhysicsObject, "AsuraEntityClass_PhysicsObject", NULL, Sniper2_ClientEntity_PhysicsObject::Create, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_PickupObject, "AsuraEntityClass_PickupObject", NULL, Sniper2_ClientEntity_Pickup::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_AFFECTOR_WIND, "SNIPER2_ENTITYCLASS_AFFECTOR_WIND", NULL, Sniper2_ClientEntity_Affector_Wind::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_TRAP, "SNIPER2_ENTITYCLASS_TRAP", NULL, Sniper2_ClientEntity_Trap::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_TRIPMINE, "SNIPER2_ENTITYCLASS_TRIPMINE", NULL, Sniper2_ClientEntity_TripMine::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_AMMOMARKER, "SNIPER2_ENTITYCLASS_AMMO_MARKER", NULL, Sniper2_ClientEntity_AmmoMarker::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_INTERACTION_TRIGGER, "SNIPER2_ENTITYCLASS_INTERACTION_TRIGGER", NULL, Sniper2_ClientEntity_InteractionTrigger::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_SEARCH_TRIGGER, "SNIPER2_ENTITYCLASS_SEARCH_TRIGGER", NULL, Sniper2_ClientEntity_SearchTrigger::CreateFromCreateMessage, NULL);


    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_GENERICPROJECTILE, "SNIPER2_ENTITYCLASS_GENERICPROJECTILE", Sniper2_ClientProjectile_GenericProjectile::Create, NULL, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_Lift, "AsuraEntityClass_Lift", Sniper2_ClientEntity_Lift::Create, NULL, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_VIEWPOINT, "SNIPER2_ENTITYCLASS_VIEWPOINT", NULL, NULL, Sniper2_ClientEntity_ViewPoint::CreateFromChunkStream);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_GHOSTIMAGE, "SNIPER2_ENTITYCLASS_GHOSTIMAGE", Sniper2_ClientEntity_GhostImage::Create, NULL, NULL);

    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_TURRET, "SNIPER2_ENTITYCLASS_TURRET", NULL, Sniper2_ClientEntity_Turret::Create, NULL);
    RegisterEntityClass_Client(SNIPER2_ENTITYCLASS_AIRLOCK, "SNIPER2_ENTITYCLASS_AIRLOCK", NULL, Sniper2_ClientEntity_Airlock::CreateFromCreateMessage, NULL);

    RegisterEntityClass_Client(AsuraEntityClass_ObjectiveMarker, "AsuraEntityClass_ObjectiveMarker", NULL, Sniper2_ClientEntity_ObjectiveMarker::CreateFromCreateMessage, NULL);




    RegisterEntityClass_Client(AsuraEntityClass_CameraVolume, "AsuraEntityClass_CameraVolume", NULL, NULL, Sniper2_ClientEntity_CameraVolume::Create);


    RegisterEntityClass_Client(AsuraEntityClass_VolumeTrigger, "AsuraEntityClass_VolumeTrigger", NULL, Sniper2_ClientEntity_VolumeTrigger::CreateFromCreateMessage, NULL);





























































































}

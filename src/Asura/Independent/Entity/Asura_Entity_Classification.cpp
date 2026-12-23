#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/FMVController/Asura_ServerEntity_FMVController.h"
#include "Entity/Locations/Spline/GamesceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/Triggers/Asura_ServerEntity_ProxyVolume.h"
#include "Entity/Affector/Asura_ServerEntity_Affector.h"
#include "Entity/Affector/Asura_ServerEntity_Affector_Wind.h"
#include "Entity/Animation/Asura_ServerEntity_EnvTextureAnimControl.h"
#include "Entity/Attractors/Asura_ServerEntity_AttractorController.h"
#include "Entity/Cutscene/Asura_ServerEntity_CutsceneController.h"
#include "Entity/DynamicLight/Asura_ClientEntity_DynamicLight.h"
#include "Entity/DynamicLight/Asura_ServerEntity_DynamicLight.h"
#include "Entity/EntityTemplate/Asura_ServerEntity_Template.h"
#include "Entity/FMVController/Asura_ClientEntity_FMVController.h"
#include "Entity/FMVController/Asura_ClientEntity_FMVSpeaker.h"
#include "Entity/FMVController/Asura_ServerEntity_FMVSpeaker.h"
#include "Entity/Intangible/Asura_ClientEntity_AnimPreviewObject.h"
#include "Entity/Intangible/Asura_ClientEntity_ConsoleVar.h"
#include "Entity/Intangible/Asura_ServerEntity_Physics_Constraint.h"
#include "Entity/Intangible/Asura_ServerEntity_AnimPreviewObject.h"
#include "Entity/Intangible/Asura_ServerEntity_ConsoleVar.h"
#include "Entity/Intangible/Asura_ServerEntity_ForceField_Conveyor.h"
#include "Entity/Intangible/Asura_ServerEntity_Teleporter.h"
#include "Entity/Lightshaft/Asura_ClientEntity_Lightshaft.h"
#include "Entity/Lightshaft/Asura_ServerEntity_Lightshaft.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/GuardZone/Asura_ServerNode_GuardZone.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/AttractorNode/Asura_ServerNode_GS2Attractor.h"
#include "Entity/Locations/OrientedNode/LiftNode/Asura_ServerNode_LiftNode.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"
#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"
#include "Entity/Locations/Spline/Asura_ServerNode_Spline.h"
#include "Entity/Locations/Spline/LiftSpline/Asura_ServerNode_LiftSpline.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Entity/Objective/Asura_ClientEntity_ObjectiveMarker.h"
#include "Entity/Objective/Asura_ServerEntity_Objective.h"
#include "Entity/Objective/Asura_ServerEntity_ObjectiveMarker.h"
#include "Entity/ParticleGenerator/Asura_ClientEntity_PFX_Effect.h"
#include "Entity/ParticleGenerator/Asura_ServerEntity_PFX_Effect.h"
#include "Entity/Sound/Asura_ServerEntity_DialogueController.h"
#include "Entity/Sound/Asura_ServerEntity_DialogueGraph.h"
#include "Entity/Sound/Asura_ServerEntity_StreamingBackgroundSoundController.h"
#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h"
#include "Entity/Spawners/Asura_ServerEntity_StartPoint.h"
#include "Entity/Spawners/Asura_ServerEntity_TeleportDestination.h"
#include "Entity/Triggers/Asura_ClientEntity_DebugWaypointTrigger.h"
#include "Entity/Triggers/Asura_ClientEntity_LookAtTrigger.h"
#include "Entity/Triggers/Asura_ClientEntity_SoundController.h"
#include "Entity/Triggers/Asura_ClientEntity_VolumeTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_ClockTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_CountedTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_DynamicMusicTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_FMVTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_LogicTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_LookAtTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_ProxyTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_SoundController.h"
#include "Entity/Triggers/Asura_ServerEntity_SplitterBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_TimeTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_TimelineTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_WaypointBlockerVolume.h"
#include "Entity/Triggers/EffectVolume/Asura_ClientEntity_EffectVolume.h"
#include "Entity/Triggers/EffectVolume/Asura_ServerEntity_EffectVolume.h"
#include "Entity/Triggers/FlowGraphBlock/Asura_ServerEntity_FlowGraphBlock.h"
















































































































































// match: 0x00D784C0
void Asura_EntityClass_Registry::RegisterEntityClasses()
{
    Project_RegisterEntityClasses();








    s_bWarnIfAlreadyRegistered = false;


    RegisterEntityClass_Server(AsuraEntityClass_FlowGraphBlock, "AsuraEntityClass_FlowGraphBlock", Asura_ServerEntity_FlowGraphBlock::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_GS2Node, "AsuraEntityClass_GS2Node", Asura_ServerNode_GS2Node::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_GS2Spline, "AsuraEntityClass_GS2Spline", Asura_ServerNode_GS2Spline::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_GS2Attractor, "AsuraEntityClass_GS2Attractor", Asura_ServerNode_GS2Attractor::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_SpawnController, "AsuraEntityClass_SpawnController", Asura_ServerNode_SpawnController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_SpawnPoint, "AsuraEntityClass_SpawnPoint", Asura_ServerNode_SpawnPoint::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_TimelineTrigger, "AsuraEntityClass_TimelineTrigger", Asura_ServerEntity_TimelineTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_SplitterBlock, "AsuraEntityClass_SplitterBlock", Asura_ServerEntity_SplitterBlock::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_CountedTrigger, "AsuraEntityClass_CountedTrigger", Asura_ServerEntity_CountedTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_SoundController, "AsuraEntityClass_SoundController", Asura_ServerEntity_SoundController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Template, "AsuraEntityClass_Template", Asura_ServerEntity_Template::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_LookAtTrigger, "AsuraEntityClass_LookAtTrigger", Asura_ServerEntity_LookAtTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_PFX_Effect, "AsuraEntityClass_PFX_Effect", Asura_ServerEntity_PFX_Effect::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_LogicTrigger, "AsuraEntityClass_LogicTrigger", Asura_ServerEntity_LogicTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_StartPoint, "AsuraEntityClass_StartPoint", Asura_ServerEntity_StartPoint::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_ProxyTrigger, "AsuraEntityClass_ProxyTrigger", Asura_ServerEntity_ProxyTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_ProxyVolume, "AsuraEntityClass_ProxyVolume", Asura_ServerEntity_ProxyVolume::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Node, "AsuraEntityClass_Node", Asura_ServerEntity_Node::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_OrientedNode, "AsuraEntityClass_OrientedNode", Asura_ServerNode_OrientedNode::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Spline, "AsuraEntityClass_Spline", Asura_ServerNode_Spline::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_LiftNode, "AsuraEntityClass_LiftNode", Asura_ServerNode_LiftNode::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_LiftSpline, "AsuraEntityClass_LiftSpline", Asura_ServerNode_LiftSpline::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_CoverpointNode, "AsuraEntityClass_CoverpointNode", Asura_ServerNode_Coverpoint::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_GuardZone, "AsuraEntityClass_GuardZone", Asura_ServerNode_GuardZone::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_ForceField_Conveyor, "AsuraEntityClass_ForceField_Conveyor", Asura_ServerEntity_ForceField_Conveyor::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_StreamingBackgroundSoundController, "AsuraEntityClass_StreamingBackgroundSoundController", Asura_ServerEntity_StreamingBackgroundSoundController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_WaypointBlockerVolume, "AsuraEntityClass_WaypointBlockerVolume", Asura_ServerEntity_WaypointBlockerVolume::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Objective, "AsuraEntityClass_Objective", Asura_ServerEntity_Objective::Create, Asura_Message_Objective_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(AsuraEntityClass_ObjectiveMarker, "AsuraEntityClass_ObjectiveMarker", Asura_ServerEntity_ObjectiveMarker::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_EffectVolume, "AsuraEntityClass_EffectVolume", Asura_ServerEntity_EffectVolume::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_TimeTrigger, "AsuraEntityClass_TimeTrigger", Asura_ServerEntity_TimeTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_CutsceneController, "AsuraEntityClass_CutsceneController", Asura_ServerEntity_CutsceneController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_FMVTrigger, "AsuraEntityClass_FMVTrigger", Asura_ServerEntity_FMVTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_ClockTrigger, "AsuraEntityClass_ClockTrigger", Asura_ServerEntity_ClockTrigger::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_EnvTextureAnimControl, "AsuraEntityClass_EnvTextureAnimControl", Asura_ServerEntity_EnvTextureAnimControl::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_PhysicalObject, "AsuraEntityClass_PhysicalObject", Asura_ServerEntity_PhysicalObject::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Physics_OneBodyConstraint, "AsuraEntityClass_OneBodyPhysicsConstraint", Asura_ServerEntity_Physics_Constraint_OneBody::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Physics_TwoBodyConstraint, "AsuraEntityClass_TwoBodyPhysicsConstraint", Asura_ServerEntity_Physics_Constraint_TwoBody::Create, NULL);


    RegisterEntityClass_Server(AsuraEntityClass_DebugWaypointTrigger, "AsuraEntityClass_DebugWaypointTrigger", Asura_ServerEntity_DebugWaypointTrigger::Create, NULL);



    RegisterEntityClass_Server(AsuraEntityClass_DialogueController, "AsuraEntityClass_DialogueController", Asura_ServerEntity_DialogueController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_DialogueGraph, "AsuraEntityClass_DialogueGraph", Asura_ServerEntity_DialogueGraph::Create, NULL);



    RegisterEntityClass_Server(AsuraEntityClass_Affector, "AsuraEntityClass_Affector", Asura_ServerEntity_Affector::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_Affector_Wind, "AsuraEntityClass_Affector_Wind", Asura_ServerEntity_Affector_Wind::Create, NULL);


    RegisterEntityClass_Server(AsuraEntityClass_DynamicLight, "AsuraEntityClass_DynamicLight", Asura_ServerEntity_DynamicLight::Create, Asura_Message_DynamicLight_ClientUpdate::RegisterFields);
    RegisterEntityClass_Server(AsuraEntityClass_LightShaft, "AsuraEntityClass_LightShaft", Asura_ServerEntity_LightShaft::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_AnimPreviewObject, "AsuraEntityClass_AnimPreviewObject", Asura_ServerEntity_AnimPreviewObject::Create, NULL);


    RegisterEntityClass_Server(AsuraEntityClass_Teleporter, "AsuraEntityClass_Teleporter", Asura_ServerEntity_Teleporter::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_TeleportDestination, "AsuraEntityClass_TeleportDestination", Asura_ServerEntity_TeleportDestination::Create, NULL);



    RegisterEntityClass_Server(AsuraEntityClass_AttractorController, "AsuraEntityClass_AttractorController", Asura_ServerEntity_AttractorController::Create, NULL);



    RegisterEntityClass_Server(AsuraEntityClass_ConsoleVar, "AsuraEntityClass_ConsoleVar", Asura_ServerEntity_ConsoleVar::Create, NULL);



    RegisterEntityClass_Server(AsuraEntityClass_Container, "AsuraEntityClass_Container", Asura_ServerEntity_Container::Create, NULL);


    RegisterEntityClass_Server(AsuraEntityClass_DynamicMusicTrigger, "AsuraEntityClass_DynamicMusicTrigger", Asura_ServerEntity_DynamicMusicTrigger::Create, NULL);

    RegisterEntityClass_Server(AsuraEntityClass_FMVController, "AsuraEntityClass_FMVController", Asura_ServerEntity_FMVController::Create, NULL);
    RegisterEntityClass_Server(AsuraEntityClass_FMVSpeaker, "AsuraEntityClass_FMVSpeaker", Asura_ServerEntity_FMVSpeaker::Create, NULL);

    RegisterEntityClass_Server(AsuraEntityClass_ActionTrigger, "AsuraEntityClass_ActionTrigger", Asura_ServerEntity_ActionTrigger::Create, NULL);













    RegisterEntityClass_Client(AsuraEntityClass_SoundController, "AsuraEntityClass_SoundController", NULL, NULL, Asura_ClientEntity_SoundController::CreateFromChunkStream);
    RegisterEntityClass_Client(AsuraEntityClass_PFX_Effect, "AsuraEntityClass_PFX_Effect", NULL, Asura_ClientEntity_PFX_Effect::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_EffectVolume, "AsuraEntityClass_EffectVolume", NULL, Asura_ClientEntity_EffectVolume::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_StartPoint, "AsuraEntityClass_StartPoint", NULL, NULL, Asura_ClientEntity_StartPoint::CreateFromChunkStream);
    RegisterEntityClass_Client(AsuraEntityClass_VolumeTrigger, "AsuraEntityClass_VolumeTrigger", NULL, Asura_ClientEntity_VolumeTrigger::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_LookAtTrigger, "AsuraEntityClass_LookAtTrigger", NULL, Asura_ClientEntity_LookAtTrigger::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_Objective, "AsuraEntityClass_Objective", NULL, Asura_ClientEntity_Objective::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_ObjectiveMarker, "AsuraEntityClass_ObjectiveMarker", NULL, Asura_ClientEntity_ObjectiveMarker::CreateFromCreateMessage, NULL);

    RegisterEntityClass_Client(AsuraEntityClass_DynamicLight, "AsuraEntityClass_DynamicLight", NULL, Asura_ClientEntity_DynamicLight::CreateFromCreateMessage, NULL);
    RegisterEntityClass_Client(AsuraEntityClass_LightShaft, "AsuraEntityClass_LightShaft", NULL, Asura_ClientEntity_LightShaft::CreateFromCreateMessage, NULL);


    RegisterEntityClass_Client(AsuraEntityClass_ConsoleVar, "AsuraEntityClass_ConsoleVar", NULL, NULL, Asura_ClientEntity_ConsoleVar::CreateFromChunkStream);


    RegisterEntityClass_Client(AsuraEntityClass_FMVController, "AsuraEntityClass_FMVController", NULL, NULL, Asura_ClientEntity_FMVController::CreateFromChunkStream);
    RegisterEntityClass_Client(AsuraEntityClass_FMVSpeaker, "AsuraEntityClass_FMVSpeaker", NULL, NULL, Asura_ClientEntity_FMVSpeaker::CreateFromChunkStream);


    RegisterEntityClass_Client(AsuraEntityClass_DebugWaypointTrigger, "AsuraEntityClass_DebugWaypointTrigger", NULL, Asura_ClientEntity_DebugWaypointTrigger::CreateFromCreateMessage, NULL);



    RegisterEntityClass_Client(AsuraEntityClass_Container, "AsuraEntityClass_Container", NULL, Asura_ClientEntity_Container::CreateFromCreateMessage, NULL);


    RegisterEntityClass_Client(AsuraEntityClass_AnimPreviewObject, "AsuraEntityClass_AnimPreviewObject", NULL, NULL, Asura_ClientEntity_AnimPreviewObject::CreateFromChunkStream);
    s_bWarnIfAlreadyRegistered = true;
}

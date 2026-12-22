#include "Entity/Asura_StaticMessage_System.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Debugging/Asura_Assert.h"
#include "Core/Memory/Asura_Mem.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/Asura_Entity_System.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Core/Asura_Maths.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Core/Asura_LOS.h"
#include "Animation/Asura_Animation_System.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
#include "Core/Asura_Any_Expression.h"
#include "Entity/Asura_Entity_PeriodicClientUpdateList.h"
#include "Input/Asura_Input.h"
#include "Core/Asura_ClassifiedList_System.h"
#include "Core/Asura_TextureManagement.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Container_ChangeState.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Create.h"
#include "Entity/StaticMessages/BehaviourTrees/Axon_Msg_BT_Set_Behaviour_Tree.h"
#include "Entity/StaticMessages/CameraShake/Asura_Message_CameraShake.h"
#include "Entity/StaticMessages/ConsoleVars/Asura_Message_Change_ConsoleVar.h"
#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeState.h"
#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeStateExtended.h"
#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeStateMultipleInputs.h"
#include "Entity/StaticMessages/Cutscene/Asura_Message_ActivateCutsceneWithTime.h"
#include "Entity/StaticMessages/Cutscene/Asura_Message_CutsceneEventID.h"
#include "Entity/StaticMessages/Cutscene/Asura_Message_Cutscene_SetCamera.h"
#include "Entity/StaticMessages/Expression/Asura_Message_Expression.h"
#include "Entity/StaticMessages/FSFX/Asura_Message_SetFSFX.h"
#include "Entity/StaticMessages/FSFX/Asura_Message_SetNewFSFX.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Anim_Change.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Dont_Stop_At_Node.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_ExitGamescene.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Pathfind_To_Node.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Set_Link_Weight.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Set_Node_Params.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Take_Link.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Use_Node.h"
#include "Entity/StaticMessages/GUI/Asura_Message_GUIMenu_Activate.h"
#include "Entity/StaticMessages/Lift/Asura_Message_LiftCall.h"
#include "Entity/StaticMessages/Lift/Asura_Message_Lift_Goto_Node.h"
#include "Entity/StaticMessages/Lift/Asura_Message_Lift_Node_SetFlags.h"
#include "Entity/StaticMessages/Lift/Asura_Message_Lift_SetFlags.h"
#include "Entity/StaticMessages/Lights/Asura_Message_DynamicLight_Fade.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AdjustTimeLimit.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AdjustTimer.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_AttachMarkerToEntity.h"
#include "Entity/StaticMessages/Objective/Asura_Message_Objective_SetTimerSpeed.h"
#include "Entity/StaticMessages/PFX/Asura_Message_PlayPFXOnEntity.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Linear.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Radial.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_PhysicalObject_ChangeAnimation.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_SetDestructible.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TeleportEntity.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TriggerEvent.h"
#include "Entity/StaticMessages/Rewards/Asura_Message_TriggerRewardEvent.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_Interrupt.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_PlayLine.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_ToggleLine.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_TriggerFromInstance.h"
#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_TriggerLine.h"
#include "Entity/StaticMessages/Sound/Asura_Message_SoundMixerPreset.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxInPlay.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxToSpawn.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_Spawn.h"
#include "Entity/StaticMessages/TextureAnimation/Asura_Message_TextureAnimation.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_AddCounter.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_MessageHash.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_SetCounter.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_CountedTrigger_SetTriggerCount.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_LogicTrigger_Input.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_ProxyTrigger_Target.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_SetTimer.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_SplitterBlock_Output.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TemplateProxyTrigger_Target.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_Template_Trigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_AddTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_AddToTriggerTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimelineTrigger_SetTriggerTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_AddTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_AddToTriggerTime.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TimeTrigger_SetTriggerTime.h"






































// match: 0x00F3F740
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_StaticMessage_System::RegisterStaticMessages()
{

    if (!s_xStaticMessageNodes.IsEmpty())
    {
        ASURA_ASSERT(0, "Static messages already registered");
        return;
    }






    s_xStaticMessageNodes.Insert(2, new Asura_StaticMessageDesc_NoData(2, "Destroy"));
    s_xStaticMessageNodes.Insert(3, new Asura_StaticMessageDesc_NoData(3, "Activate"));
    s_xStaticMessageNodes.Insert(4, new Asura_StaticMessageDesc_NoData(4, "Deactivate"));
    s_xStaticMessageNodes.Insert(141, new Asura_StaticMessageDesc_NoData(141, "Freeze"));
    s_xStaticMessageNodes.Insert(142, new Asura_StaticMessageDesc_NoData(142, "Unfreeze"));
    s_xStaticMessageNodes.Insert(5, new Asura_StaticMessageDesc_NoData(5, "Trigger"));
    s_xStaticMessageNodes.Insert(10, new Asura_StaticMessageDesc_NoData(10, "Untrigger"));
    s_xStaticMessageNodes.Insert(9, new Asura_StaticMessageDesc_NoData(9, "Smash Glass"));
    s_xStaticMessageNodes.Insert(11, new Asura_StaticMessageDesc_NoData(11, "Lock"));
    s_xStaticMessageNodes.Insert(12, new Asura_StaticMessageDesc_NoData(12, "Unlock"));
    s_xStaticMessageNodes.Insert(14, new Asura_StaticMessageDesc_NoData(14, "Reset"));
    s_xStaticMessageNodes.Insert(15, new Asura_StaticMessageDesc_NoData(15, "Switch On"));
    s_xStaticMessageNodes.Insert(16, new Asura_StaticMessageDesc_NoData(16, "Switch Off"));
    s_xStaticMessageNodes.Insert(27, new Asura_StaticMessageDesc_NoData(27, "Hide"));
    s_xStaticMessageNodes.Insert(28, new Asura_StaticMessageDesc_NoData(28, "Unhide"));
    s_xStaticMessageNodes.Insert(29, new Asura_StaticMessageDesc_NoData(29, "Collisions On"));
    s_xStaticMessageNodes.Insert(30, new Asura_StaticMessageDesc_NoData(30, "Collisions Off"));
    s_xStaticMessageNodes.Insert(92, new Asura_StaticMessageDesc_NoData(92, "Set Reverb"));
    s_xStaticMessageNodes.Insert(46, new Asura_StaticMessageDesc_NoData(46, "Pause Timer"));
    s_xStaticMessageNodes.Insert(47, new Asura_StaticMessageDesc_NoData(47, "Unpause Timer"));
    s_xStaticMessageNodes.Insert(52, new Asura_StaticMessageDesc_NoData(52, "Proxy Activate"));
    s_xStaticMessageNodes.Insert(53, new Asura_StaticMessageDesc_NoData(53, "Proxy Deactivate"));
    s_xStaticMessageNodes.Insert(100, new Asura_StaticMessageDesc_NoData(100, "Axon GS2 - Leave Node"));
    s_xStaticMessageNodes.Insert(68, new Asura_StaticMessageDesc_NoData(68, "Start Lift"));
    s_xStaticMessageNodes.Insert(69, new Asura_StaticMessageDesc_NoData(69, "Stop Lift"));
    s_xStaticMessageNodes.Insert(70, new Asura_StaticMessageDesc_NoData(70, "Reverse Lift"));
    s_xStaticMessageNodes.Insert(80, new Asura_StaticMessageDesc_NoData(80, "Cancel dialogue subtitle"));
    s_xStaticMessageNodes.Insert(95, new Asura_StaticMessageDesc_NoData(95, "Objective - Ready Objective"));
    s_xStaticMessageNodes.Insert(96, new Asura_StaticMessageDesc_NoData(96, "Objective - Complete Objective"));
    s_xStaticMessageNodes.Insert(97, new Asura_StaticMessageDesc_NoData(97, "Objective - Fail Objective"));
    s_xStaticMessageNodes.Insert(98, new Asura_StaticMessageDesc_NoData(98, "Objective - Skip Objective"));
    s_xStaticMessageNodes.Insert(138, new Asura_StaticMessageDesc_NoData(138, "Objective - Increment Counter"));
    s_xStaticMessageNodes.Insert(139, new Asura_StaticMessageDesc_NoData(139, "Objective - Begin Timer"));
    s_xStaticMessageNodes.Insert(104, new Asura_StaticMessageDesc_NoData(104, "Restore Health"));
    s_xStaticMessageNodes.Insert(112, new Asura_StaticMessageDesc_NoData(112, "FMV Stop"));
    s_xStaticMessageNodes.Insert(111, new Asura_StaticMessageDesc_NoData(111, "FMV Play"));
    s_xStaticMessageNodes.Insert(129, new Asura_StaticMessageDesc_NoData(129, "Spawner - Destroy Spawned"));
    s_xStaticMessageNodes.Insert(137, new Asura_StaticMessageDesc_NoData(137, "Spawner - Reset Spawn Count"));

    s_xStaticMessageNodes.Insert(131, new Asura_StaticMessageDesc_NoData(131, "Pause Flowgraph"));




    s_xStaticMessageNodes.Insert(150, new Asura_StaticMessageDesc<Asura_Message_Expression>(150, NULL));




    s_xStaticMessageNodes.Insert(114, new Asura_StaticMessageDesc<Asura_Message_SplitterBlock_TriggerOutput>(114, NULL));
    s_xStaticMessageNodes.Insert(6, new Asura_StaticMessageDesc<Asura_Message_SplitterBlock_ActivateOutput>(6, NULL));
    s_xStaticMessageNodes.Insert(7, new Asura_StaticMessageDesc<Asura_Message_SplitterBlock_DeactivateOutput>(7, NULL));
    s_xStaticMessageNodes.Insert(20, new Asura_StaticMessageDesc<Asura_Message_Set_Input_State>(20, "Set Input On"));
    s_xStaticMessageNodes.Insert(21, new Asura_StaticMessageDesc<Asura_Message_Set_Input_State>(21, "Set Input Off"));
    s_xStaticMessageNodes.Insert(43, new Asura_StaticMessageDesc<Asura_Message_SetTimer>(43, NULL));
    s_xStaticMessageNodes.Insert(24, new Asura_StaticMessageDesc<Asura_Message_TimelineTrigger>(24, "Enable"));
    s_xStaticMessageNodes.Insert(25, new Asura_StaticMessageDesc<Asura_Message_TimelineTrigger>(25, "Disable"));
    s_xStaticMessageNodes.Insert(44, new Asura_StaticMessageDesc<Asura_Message_TimeTrigger_SetTriggerTime>(44, NULL));
    s_xStaticMessageNodes.Insert(113, new Asura_StaticMessageDesc<Asura_Message_TimeTrigger_AddToTriggerTime>(113, NULL));
    s_xStaticMessageNodes.Insert(45, new Asura_StaticMessageDesc<Asura_Message_TimelineTrigger_SetTriggerTime>(45, NULL));
    s_xStaticMessageNodes.Insert(49, new Asura_StaticMessageDesc<Asura_Message_CountedTrigger_MessageHash>(49, "Enable"));
    s_xStaticMessageNodes.Insert(50, new Asura_StaticMessageDesc<Asura_Message_CountedTrigger_MessageHash>(50, "Disable"));
    s_xStaticMessageNodes.Insert(86, new Asura_StaticMessageDesc<Asura_Message_CountedTrigger_AddCounter>(86, NULL));
    s_xStaticMessageNodes.Insert(48, new Asura_StaticMessageDesc<Asura_Message_CountedTrigger_SetCounter>(48, NULL));
    s_xStaticMessageNodes.Insert(51, new Asura_StaticMessageDesc<Asura_Message_CountedTrigger_SetTriggerCount>(51, NULL));
    s_xStaticMessageNodes.Insert(17, new Asura_StaticMessageDesc<Asura_Message_Template_Trigger>(17, "Trigger Input"));
    s_xStaticMessageNodes.Insert(18, new Asura_StaticMessageDesc<Asura_Message_Template_Trigger>(18, "Trigger Output"));
    s_xStaticMessageNodes.Insert(54, new Asura_StaticMessageDesc<Asura_Message_ProxyTrigger_Target>(54, "Proxy Add Target"));
    s_xStaticMessageNodes.Insert(55, new Asura_StaticMessageDesc<Asura_Message_ProxyTrigger_Target>(55, "Proxy Remove Target"));
    s_xStaticMessageNodes.Insert(56, new Asura_StaticMessageDesc<Asura_Message_ProxyTrigger_Target>(56, "Proxy Set Target"));
    s_xStaticMessageNodes.Insert(87, new Asura_StaticMessageDesc<Asura_Message_TimeTrigger_AddTime>(87, NULL));
    s_xStaticMessageNodes.Insert(132, new Asura_StaticMessageDesc<Asura_Message_TimelineTrigger_AddTime>(132, NULL));
    s_xStaticMessageNodes.Insert(133, new Asura_StaticMessageDesc<Asura_Message_TimelineTrigger_AddToTriggerTime>(133, NULL));

    s_xStaticMessageNodes.Insert(143, new Asura_StaticMessageDesc<Asura_Message_TemplateProxyTrigger_Target>(143, "Proxy Add Target"));
    s_xStaticMessageNodes.Insert(144, new Asura_StaticMessageDesc<Asura_Message_TemplateProxyTrigger_Target>(144, "Proxy Remove Target"));
    s_xStaticMessageNodes.Insert(145, new Asura_StaticMessageDesc<Asura_Message_TemplateProxyTrigger_Target>(145, "Proxy Set Target"));




    s_xStaticMessageNodes.Insert(66, new Asura_StaticMessageDesc<Axon_Msg_GS2_Dont_Stop_At_Node>(66, NULL));
    s_xStaticMessageNodes.Insert(67, new Asura_StaticMessageDesc<Axon_Msg_GS2_Set_Node_Params>(67, NULL));
    s_xStaticMessageNodes.Insert(99, new Asura_StaticMessageDesc<Axon_Msg_GS2_Take_Link>(99, NULL));
    s_xStaticMessageNodes.Insert(102, new Asura_StaticMessageDesc<Axon_Msg_GS2_Set_Link_Weight>(102, NULL));
    s_xStaticMessageNodes.Insert(103, new Asura_StaticMessageDesc<Axon_Msg_GS2_Anim_Change>(103, NULL));
    s_xStaticMessageNodes.Insert(105, new Asura_StaticMessageDesc<Axon_Msg_GS2_Use_Node>(105, NULL));
    s_xStaticMessageNodes.Insert(58, new Asura_StaticMessageDesc<Axon_Msg_GS2_Pathfind_To_Node>(58, NULL));
    s_xStaticMessageNodes.Insert(101, new Asura_StaticMessageDesc<Axon_Msg_GS2_ExitGamescene>(101, NULL));




    s_xStaticMessageNodes.Insert(122, new Asura_StaticMessageDesc<Axon_Msg_BT_Set_Behaviour_Tree>(122, NULL));




    s_xStaticMessageNodes.Insert(124, new Asura_StaticMessageDesc<Asura_Msg_Attachment_Destroy>(124, NULL));
    s_xStaticMessageNodes.Insert(125, new Asura_StaticMessageDesc<Asura_Msg_Attachment_Detach>(125, NULL));
    s_xStaticMessageNodes.Insert(126, new Asura_StaticMessageDesc<Asura_Msg_Attachment_Hide>(126, NULL));
    s_xStaticMessageNodes.Insert(127, new Asura_StaticMessageDesc<Asura_Msg_Attachment_Unhide>(127, NULL));
    s_xStaticMessageNodes.Insert(123, new Asura_StaticMessageDesc<Asura_Msg_Attachment_Create>(123, NULL));
    s_xStaticMessageNodes.Insert(128, new Asura_StaticMessageDesc<Asura_Msg_Attachment_Container_ChangeState>(128, NULL));




    s_xStaticMessageNodes.Insert(19, new Asura_StaticMessageDesc<Asura_Message_ActivateCutsceneWithTime>(19, NULL));
    s_xStaticMessageNodes.Insert(22, new Asura_StaticMessageDesc<Asura_Message_CutsceneEventID>(22, "Enable Event"));
    s_xStaticMessageNodes.Insert(23, new Asura_StaticMessageDesc<Asura_Message_CutsceneEventID>(23, "Disable Event"));
    s_xStaticMessageNodes.Insert(84, new Asura_StaticMessageDesc<Asura_Message_Cutscene_SetCamera>(84, NULL));





    s_xStaticMessageNodes.Insert(33, new Asura_StaticMessageDesc<Asura_Message_SetFSFX>(33, NULL));
    s_xStaticMessageNodes.Insert(39, new Asura_StaticMessageDesc<Asura_Message_SetNewFSFX>(39, NULL));





    s_xStaticMessageNodes.Insert(40, new Asura_StaticMessageDesc<Asura_Message_SoundMixerPreset>(40, NULL));
    s_xStaticMessageNodes.Insert(90, new Asura_StaticMessageDesc<Asura_Message_SoundMixerPreset>(90, "Sound Mixer Preset Queue"));
    s_xStaticMessageNodes.Insert(91, new Asura_StaticMessageDesc<Asura_Message_SoundMixerPreset>(91, "Sound Mixer Preset Unqueue"));


    s_xStaticMessageNodes.Insert(73, new Asura_StaticMessageDesc<Asura_Message_Dialogue_TriggerFromInstance>(73, NULL));
    s_xStaticMessageNodes.Insert(74, new Asura_StaticMessageDesc<Asura_Message_Dialogue_PlayLine>(74, NULL));
    s_xStaticMessageNodes.Insert(75, new Asura_StaticMessageDesc<Asura_Message_Dialogue_PlayLine>(75, NULL));
    s_xStaticMessageNodes.Insert(109, new Asura_StaticMessageDesc<Asura_Message_Dialogue_Interrupt>(109, NULL));
    s_xStaticMessageNodes.Insert(108, new Asura_StaticMessageDesc<Asura_Message_Dialogue_ToggleLine>(108, NULL));
    s_xStaticMessageNodes.Insert(115, new Asura_StaticMessageDesc<Asura_Message_Dialogue_TriggerLine>(115, NULL));





    s_xStaticMessageNodes.Insert(13, new Asura_StaticMessageDesc<Asura_Message_LiftCall>(13, NULL));
    s_xStaticMessageNodes.Insert(71, new Asura_StaticMessageDesc<Asura_Message_Lift_SetFlags>(71, NULL));
    s_xStaticMessageNodes.Insert(72, new Asura_StaticMessageDesc<Asura_Message_Lift_Node_SetFlags>(72, NULL));
    s_xStaticMessageNodes.Insert(82, new Asura_StaticMessageDesc<Asura_Message_Lift_Goto_Node>(82, NULL));




    s_xStaticMessageNodes.Insert(8, new Asura_StaticMessageDesc<Asura_Message_PhysicalObject_ChangeAnimation>(8, NULL));
    s_xStaticMessageNodes.Insert(116, new Asura_StaticMessageDesc<Asura_Message_ApplyForce_Linear>(116, NULL));
    s_xStaticMessageNodes.Insert(117, new Asura_StaticMessageDesc<Asura_Message_ApplyForce_Radial>(117, NULL));
    s_xStaticMessageNodes.Insert(38, new Asura_StaticMessageDesc<Asura_Message_SetDestructible>(38, NULL));

    s_xStaticMessageNodes.Insert(83, new Asura_StaticMessageDesc<Asura_Message_TeleportEntity>(83, NULL));

    s_xStaticMessageNodes.Insert(130, new Asura_StaticMessageDesc<Asura_Message_TriggerEvent>(130, NULL));





    s_xStaticMessageNodes.Insert(106, new Asura_StaticMessageDesc<Asura_Message_Container_ChangeState>(106, NULL));
    s_xStaticMessageNodes.Insert(110, new Asura_StaticMessageDesc<Asura_Message_Container_ChangeStateExtended>(110, NULL));
    s_xStaticMessageNodes.Insert(120, new Asura_StaticMessageDesc<Asura_Message_Container_ChangeStateMultipleInputs>(120, NULL));





    s_xStaticMessageNodes.Insert(85, new Asura_StaticMessageDesc<Asura_Message_DynamicLight_Fade>(85, NULL));





    s_xStaticMessageNodes.Insert(88, new Asura_StaticMessageDesc<Asura_Message_Change_ConsoleVar>(88, NULL));





    s_xStaticMessageNodes.Insert(94, new Asura_StaticMessageDesc<Asura_Message_PlayPFXOnEntity>(94, NULL));





    s_xStaticMessageNodes.Insert(118, new Asura_StaticMessageDesc<Asura_Message_CameraShake>(118, "Start Camera Shake"));
    s_xStaticMessageNodes.Insert(119, new Asura_StaticMessageDesc<Asura_Message_CameraShake>(119, "Stop Camera Shake"));





    s_xStaticMessageNodes.Insert(121, new Asura_StaticMessageDesc<Asura_Message_Spawn>(121, NULL));
    s_xStaticMessageNodes.Insert(135, new Asura_StaticMessageDesc<Asura_Message_SetMaxInPlay>(135, "Spawner - Set Max In Play"));
    s_xStaticMessageNodes.Insert(136, new Asura_StaticMessageDesc<Asura_Message_SetMaxToSpawn>(136, "Spawner - Set Max To Spawn"));




    s_xStaticMessageNodes.Insert(26, new Asura_StaticMessageDesc<Asura_Message_TextureAnimation>(26, NULL));




    s_xStaticMessageNodes.Insert(140, new Asura_StaticMessageDesc<Asura_Message_TriggerRewardEvent>(140, NULL));




    s_xStaticMessageNodes.Insert(148, new Asura_StaticMessageDesc<Asura_Message_Objective_AdjustTimeLimit>(148, NULL));
    s_xStaticMessageNodes.Insert(146, new Asura_StaticMessageDesc<Asura_Message_Objective_AdjustTimer>(146, NULL));
    s_xStaticMessageNodes.Insert(147, new Asura_StaticMessageDesc<Asura_Message_Objective_SetTimerSpeed>(147, NULL));
    s_xStaticMessageNodes.Insert(149, new Asura_StaticMessageDesc<Asura_Message_Objective_AttachMarkerToEntity>(149, NULL));



    Project_RegisterStaticMessages();
}



// match: 0x00F435D0
Asura_StaticMessageNode *Asura_StaticMessage_System::GetMessageNode(int iMessageID)
{
    Asura_StaticMessageNode **ppxNode = s_xStaticMessageNodes.Find(iMessageID);
    return ppxNode ? *ppxNode : NULL;
}

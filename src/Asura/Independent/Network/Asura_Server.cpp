#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Timers.h"






























// match: 0x01086AA0
void Asura_Network::ServerMessageHandler(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {



















    case ASURA_MSG_SKIP_CUTSCENES: {
        Asura_Network::Forward(pxMessage, 10u, 999u, false, true);
        return;

    }
    case ASURA_MSG_APPLY_RADIAL_FORCE:
    case ASURA_MSG_APPLY_RADIAL_FORCE_EXTENDED: {
        Asura_Entity_System::HandleRadialForceMessage(pxMessage);
        return;











    }
    case ASURA_MSG_DYNAMIC_MUSIC_AUTOMATION: {
        Asura_Dynamic_Music_System::HandleMessage(pxMessage);
        return;



    }
    case ASURA_MSG_TRIGGER_REWARD_EVENT: {
        Asura_Network::Forward(pxMessage, 8u, 999u, false, true);
        return;


    }
    case ASURA_MSG_TRIGGER_ACTION: {
        if (pxMessage->GetData()) {

            Asura_ServerEntity_ActionTrigger::TriggerAction(*static_cast<const unsigned int *>(pxMessage->GetData()));
        }
        return;



    }
    default:
        if (Asura_Network::Platform_ServerMessageHandler(pxMessage)) {

            return;
        }


        ASURA_ASSERT(s_pfnProject_ServerMessageHandler, "This machine has been set to be server, but no server message handler has been provided for this project.");
        if (Asura_Network::s_pfnProject_ServerMessageHandler != NULL) {

            Asura_Network::s_pfnProject_ServerMessageHandler(pxMessage);
        }

    }

}






// data: 0x01BCED30
Asura_Callback_Wrapper_4Arg<bool,unsigned int const ,unsigned int const ,Asura_Any_Type &,Asura_Any_Type const &> Asura_Property_Interface::s_xGetCallback;
// data: 0x01BCED34
Asura_Callback_Wrapper_4Arg<bool,unsigned int const ,unsigned int const ,Asura_Any_Type const &,Asura_Any_Type const &> Asura_Property_Interface::s_xSetCallback;
// data: 0x01BCED38
Asura_Callback_Wrapper_2Arg<void,unsigned int const ,Asura_Ent_Prop_Enumerator &> Asura_Property_Interface::s_xEnumerateCallback;




// match: 0x01086D10
bool Asura_Property_Interface::GetProperty(const unsigned int uGuid, const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData)
{
    if (Asura_Property_Interface::s_xGetCallback.IsValid()) {

        if (Asura_Property_Interface::s_xGetCallback.Execute(uGuid, uProperty, xOutputValue, xAdditionalData)) {

            return true;
        }
    }

    const bool bIsPlayerGuid = ((uGuid >= 1000u) && (uGuid <= 0x1869Fu)) || (uGuid == 3u);
    if (bIsPlayerGuid) {


        const unsigned int uPlayerGuid = (uGuid == 3u) ? 0x3E8u : uGuid;
        Asura_Entity_Server *pxServerEntity;
        pxServerEntity = Asura_Entity_Server::FindEntity(uPlayerGuid, true);
        if (pxServerEntity == NULL) {


            pxServerEntity = Asura_ServerEntity_ActorController::FindControllerForPuppet(uPlayerGuid);
        }
        if (pxServerEntity != NULL) {

            return pxServerEntity->GetProperty(uProperty, xOutputValue, xAdditionalData);
        }
        else {

            return false;
        }
    }
    else if (uGuid == 0u) {

        switch (uProperty) {


        case 0xE6D744AE:
            xOutputValue = Asura_Timers::GetGameTimeScale();
            return true;



        case 0x3AD9F98E:
            xOutputValue = Asura_Timers::GetServerAbsoluteTime();
            return true;
        }
    }





    return false;
}



// match: 0x01086F50
bool Asura_Property_Interface::SetProperty(const unsigned int uGuid, const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    if (Asura_Property_Interface::s_xSetCallback.IsValid()) {

        if (Asura_Property_Interface::s_xSetCallback.Execute(uGuid, uProperty, xValueToSet, xAdditionalData)) {

            return true;
        }
    }

    const bool bIsPlayerGuid = ((uGuid >= 1000u) && (uGuid <= 0x1869Fu)) || (uGuid == 3u);
    if (bIsPlayerGuid) {


        Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(uGuid, true);
        if (pxServerEntity == NULL) {


            pxServerEntity = Asura_ServerEntity_ActorController::FindControllerForPuppet(uGuid);
        }
        if (pxServerEntity != NULL) {

            return pxServerEntity->SetProperty(uProperty, xValueToSet, xAdditionalData);
        }
        else {

            return false;
        }
    }


    return false;
}

// match: 0x01087090
void Asura_Property_Interface::EnumerateProperties(const unsigned int uGuid, Asura_Ent_Prop_Enumerator &xEnumerator)
{
    if (Asura_Property_Interface::s_xEnumerateCallback.IsValid()) {

        Asura_Property_Interface::s_xEnumerateCallback.Execute(uGuid, xEnumerator);
    }

    const bool bIsPlayerGuid = ((uGuid >= 1000u) && (uGuid <= 0x1869Fu)) || (uGuid == 3u);
    if (bIsPlayerGuid) return;

















        if (uGuid == 0u) {







            xEnumerator.Enumerate(0xE6D744AE, Asura_Timers::GetGameTimeScale(), 3u, 1u, "Time Scale", "The current game time scale.");







            xEnumerator.Enumerate(0x3AD9F98E, Asura_Timers::GetServerAbsoluteTime(), 3u, 1u, "Game Time", "The current game time.");
        }
}
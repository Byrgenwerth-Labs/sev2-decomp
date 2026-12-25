#include "Network/Asura_Network.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Core/Asura_Timers.h"
#include "Animation/Asura_TextureAnimation.h"
#include "Entity/StaticMessages/FSFX/Asura_Message_SetNewFSFX.h"
#include "Entity/StaticMessages/Sound/Asura_Message_SoundMixerPreset.h"
#include "FSFX/Asura_FSFX_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Teleport/Asura_Teleport_System.h"
#include "Attractors/Asura_Attractor_System.h"
#include "Sound/Asura_StreamingBackgroundSound_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "SpecialFX/Asura_CollisionFX_System.h"
#include "Shakes/Asura_Shake_System.h"
#include "FMV/Asura_FMV.h"

















































// match: 0x010329B0
void Asura_Network::ClientMessageHandler(const Asura_Message *pxMessage)
{
    if (!ShouldMessageBeHandledOnClient(pxMessage)) return;

    switch (pxMessage->GetMsgID()) {




    case ASURA_MSG_NETMSGUPDATE:
        {
            Asura_NetMsg_System::ProcessSlaveUpdatePackage(static_cast<const unsigned char *>(pxMessage->GetData()), static_cast<unsigned short>(pxMessage->GetDataSize()), pxMessage->GetSentTime());
            return;
        }



    case ASURA_MSG_VALIDCLIENTGUID:
        {
            const Asura_MsgData_ValidClientGuid *data = static_cast<const Asura_MsgData_ValidClientGuid *>(pxMessage->GetData());
            s_uNextClientGuid = data->Guid;
            s_uInitialClientGuid = data->Guid;
            s_bReceivedValidClientGuids = true;




            Asura_Timers::UpdateServerAbsoluteTime(pxMessage->GetSentTime(), GetLatency(), true);
            return;
        }
    case ASURA_MSG_ENVTEXTUREANIMATION:
        {
            Asura_TextureAnimation_System::HandleMessage(pxMessage);
            return;
        }
    case ASURA_MSG_EXPLOSION_CREATE:
        {
            ASURA_ASSERT(false, "Explosion system deprecated");
            return;
        }














    case ASURA_MSG_PLAYERDISCONNECTED:
        {
            const Asura_MsgData_PlayerDisconnected *pxData = static_cast<const Asura_MsgData_PlayerDisconnected *>(pxMessage->GetData());
            if (pxData != NULL) {

                SetReasonForDisconnection(pxData->m_eReason);
            }

            SetConnectionOkay(false);
            return;
        }




    case ASURA_MSG_SET_FSFX_NEW:
        {
            const Asura_Message_SetNewFSFX *const pxFSFXMessage = static_cast<const Asura_Message_SetNewFSFX *>(pxMessage->GetData());

            if (pxFSFXMessage->GetFSFXHashID()) {

                const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(pxFSFXMessage->GetFSFXHashID());

                if (pxTemplate != NULL) {

                    Asura_FSFX_System::SetValueInDefaultHandler(pxFSFXMessage->GetFSFXHashID(), pxFSFXMessage->GetValue(), pxFSFXMessage->GetTime());


                } else {

                    ASURA_ASSERT(false, "Message is attempting to set FSFX Template 0x%X, which could not be found.");
                }
            }

            return;
        }



    case ASURA_MSG_SOUND_MIXER_PRESET_QUEUE:
        {
            const Asura_Message_SoundMixerPreset *pxMsg = static_cast<const Asura_Message_SoundMixerPreset *>(pxMessage->GetData());
            ASURA_ASSERT(pxMsg, "no mixer preset data");
            Asura_Sound_Mixer_System::QueuePreset(pxMsg->GetHashID(), pxMsg->GetFadeTime());
            return;
        }

    case ASURA_MSG_SOUND_MIXER_PRESET_UNQUEUE:
        {
            const Asura_Message_SoundMixerPreset *pxMsg = static_cast<const Asura_Message_SoundMixerPreset *>(pxMessage->GetData());
            ASURA_ASSERT(pxMsg, "no mixer preset data");
            Asura_Sound_Mixer_System::UnqueuePreset(pxMsg->GetHashID(), pxMsg->GetFadeTime());
            return;
        }


    case ASURA_MSG_SKIP_CUTSCENES:
        {
            Asura_Cutscene_System::RequestSkipCutscenes();
            return;
        }


    case ASURA_MSG_DIALOGUE_PLAYLINE:
    case ASURA_MSG_DIALOGUE_PLAYLINEONENTITY:
    case ASURA_MSG_DIALOGUE_CANCELSUBTITLE:
    case ASURA_MSG_DIALOGUE_PLAYLINE_CONTROLLER:
    case ASURA_MSG_DIALOGUE_STOPLINE_CONTROLLER:
    case ASURA_MSG_DIALOGUE_GRAPH_PLAY_LINE:
    case ASURA_MSG_DIALOGUE_GRAPH_STOP_LINE:
        {
            Asura_Dialogue_System::HandleMessage(pxMessage);
            return;
        }



    case ASURA_MSGID_BEGIN_PLAYER_TELEPORT:
        {
            Asura_Teleport_System::HandleClientMessages(pxMessage);
            return;
        }



    case ASURA_MSG_ATTRACTOR_FLAGS:
    case ASURA_MSG_SET_ATTRACTOR_LINKS:
        {
            Asura_Attractor_System::GetInstance()->HandleMessage(pxMessage);
            return;
        }


    case ASURA_MSG_STREAMINGBACKGROUNDSOUND_FLAGS:
        {
            Asura_StreamingBackgroundSound_System::HandleMessage(pxMessage);
            return;
        }

    case ASURA_MSG_DYNAMIC_MUSIC_TRIGGER:
    case ASURA_MSG_DYNAMIC_MUSIC_AUTOMATION:
        {
            Asura_Dynamic_Music_System::HandleMessage(pxMessage);
            return;
        }


    case ASURA_MSG_COLLISIONFX_CLIENTUPDATE:
        {
            Asura_CollisionFX_System::HandleClientUpdateMessage(pxMessage);
            return;
        }

    case ASURA_MSG_COLLISIONFX_CLIENTCREATEDECAL:
        {
            Asura_CollisionFX_System::HandleClientCreateDecalMessage(pxMessage);
            return;
        }



    case ASURA_MSG_START_SHAKE_EVENT:
    case ASURA_MSG_STOP_SHAKE_EVENT:
        {
            Asura_Shake_System::HandleMessage(pxMessage);
            return;
        }










    case ASURA_MSG_TRIGGER_REWARD_EVENT:
        {
            return;
        }













    case ASURA_MSG_PLAY_FULLSCREEN_FMV:
        {
            Asura_FMV::HandleMessage(pxMessage);
            return;
        }

    default:
        {

            if (Platform_ClientMessageHandler(pxMessage)) {

                return;
            }


            if (s_pfnProject_ClientMessageHandler != NULL) {

                s_pfnProject_ClientMessageHandler(pxMessage);

            } else {

                ASURA_ASSERT(0, "Unhandled message");
            }

            break;
        }
    }
}

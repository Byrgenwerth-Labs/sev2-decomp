#include "Entity/PhysicalObject/Asura_ClientEntity_Lift.h"
#include "Network/Asura_Message.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"




























// match: 0x00E10B60
// Asura_ClientEntity_Lift::Asura_ClientEntity_Lift
Asura_ClientEntity_Lift::Asura_ClientEntity_Lift(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(usClassification), m_iTravellingSoundHandle(-1)
{
    Asura_Entity_Client::AddToUpdateableClientList(this);
}
// match: 0x00E11060
// Asura_ClientEntity_Lift::~Asura_ClientEntity_Lift
Asura_ClientEntity_Lift::~Asura_ClientEntity_Lift() {
    if (m_iTravellingSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(m_iTravellingSoundHandle, -1.0f, true);
    }
}
// match: 0x00E11130
// Asura_ClientEntity_Lift::Update
void Asura_ClientEntity_Lift::Update() {



    if (m_iTravellingSoundHandle != -1)
    {
        Asura_Sound_Event_System::UpdatePosition(m_iTravellingSoundHandle, GetCurrentPosition());
    }


}
// match: 0x00E111D0
// Asura_ClientEntity_Lift::HandleMessage
bool Asura_ClientEntity_Lift::HandleMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message");
    switch (pxMessage->GetMsgID())
    {

    case ASURA_MSG_CLIENTUPDATE:
        {
            const Asura_Message_PhysicalObject_ClientUpdate *pxData = static_cast<const Asura_Message_PhysicalObject_ClientUpdate *>(pxMessage->GetData());
            ProcessClientUpdate(pxData, pxMessage->GetSentTime(), true, ASURA_MSG_CLIENTUPDATE);
            return true;
        }


    case ASURA_MSG_PLAYSOUNDEVENT:
        {
            const Asura_MsgData_PlaySoundEvent *pxData = static_cast<const Asura_MsgData_PlaySoundEvent *>(pxMessage->GetData());


            if (m_iTravellingSoundHandle != -1)
            {
                Asura_Sound_Event_System::Stop(m_iTravellingSoundHandle, -1.0f, true);
                m_iTravellingSoundHandle = -1;
            }

            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(pxData->m_uSoundEventHash);
            if (pxEvent && pxEvent->IsEndlessPlayback())
            {
                Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iTravellingSoundHandle, &GetCurrentPosition(), 1.0f, GetGuid(), 1.0f);
            }
            else
            {
                if (pxEvent) Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &GetCurrentPosition(), 1.0f, GetGuid(), 1.0f);
            }
            return true;
        }
    default:
        break;
    }
    return false;


}

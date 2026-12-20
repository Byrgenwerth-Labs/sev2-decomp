#include "Network/Asura_Player.h"
#include "Core/Asura_HashedList.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"














// data: 0x01BCE7C0
Asura_Hashed_List<Asura_Entity_Player> Asura_Entity_Player::s_xList(2);

// match: 0x0107F6E0
Asura_Entity_Player::Asura_Entity_Player(unsigned short usClassification, unsigned int uForcedGUID, bool bShouldSendPlayerConnectedMsg)
    : Asura_Entity(usClassification, uForcedGUID)
{
    SetGuid(uForcedGUID == 999u ? Asura_Network::GetNewClientGuid(false) : uForcedGUID);
    s_xList.AddToList(this, true);
    if (bShouldSendPlayerConnectedMsg) {
        SendPlayerConnectedMsg();
    }
}

// match: 0x0107F940
void Asura_Entity_Player::SendPlayerConnectedMsg()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(158, sizeof(Asura_MsgData_PlayerConnected), 0, NULL);
    if (pxMessage != NULL) {
        Asura_MsgData_PlayerConnected *pxData = static_cast<Asura_MsgData_PlayerConnected *>(pxMessage->GetData());
        pxData->PlayerGuid = GetGuid();
        pxMessage->To = 0u;
        pxMessage->UseGuaranteedDelivery();
        Asura_Network::Send(pxMessage, true, true);
    }
}

// match: 0x0107FA00
Asura_Entity_Player::~Asura_Entity_Player()
{
    s_xList.RemoveFromList(this);
}

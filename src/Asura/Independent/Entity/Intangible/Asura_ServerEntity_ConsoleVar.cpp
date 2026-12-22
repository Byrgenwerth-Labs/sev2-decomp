#include "Entity/Intangible/Asura_ServerEntity_ConsoleVar.h"
#include "Entity/Intangible/Asura_ClientEntity_ConsoleVar.h"
#include "Entity/StaticMessages/ConsoleVars/Asura_Message_Change_ConsoleVar.h"
#include "Entity/Triggers/Asura_ServerEntity_TimeTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_CountedTrigger.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"

// data: 0x01A2D758
float dbg_fCONSOLE_VAR_UPDATE_TIME = 0.1f;






















// data: 0x01BA2B84
Asura_Hashed_List<Asura_ServerEntity_ConsoleVar> Asura_ServerEntity_ConsoleVar::s_xList(4);




// match: 0x00DC7ED0
Asura_ServerEntity_ConsoleVar::Asura_ServerEntity_ConsoleVar(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_eType(Asura_ClientEntity_ConsoleVar::TYPE_INVALID)
    , m_uEntityToTrackGuid(999u)
    , m_uFlags(0u)
{
    m_fTimeOfLastChangeMessage = 0.0f;
    s_xList.AddToList(this, true);
    SetNeverUpdateClient();
}
// match: 0x00DC8050
Asura_ServerEntity_ConsoleVar::~Asura_ServerEntity_ConsoleVar()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00DC80C0
Asura_Entity *Asura_ServerEntity_ConsoleVar::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_ConsoleVar(74, uGuid);
}



// match: 0x00DC8170
void Asura_ServerEntity_ConsoleVar::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    Asura_Entity_Server::WriteToChunkStream(xStream);
    int iType = static_cast<int>(m_eType);
    xStream << iType;
    const Asura_ClientEntity_ConsoleVar *pxClient = Asura_ClientEntity_ConsoleVar::FindEntity(GetGuid());






    ASURA_ASSERT(pxClient, "Couldn't find client entity");
    if (pxClient != NULL && pxClient->GetVarName()) {
        const char *szVarName = pxClient->GetVarName();
        unsigned int uLength = Asura_StringUtil::GetLength(szVarName) + 1;
        xStream << uLength;
        for (unsigned int u = 0u; u < uLength; u++) {
            xStream << szVarName[u];
        }
        xStream.Write4BytePadding();
    } else {
        unsigned int uLength = 0u;
        xStream << uLength;
    }
    xStream << m_uEntityToTrackGuid;
    xStream << m_uFlags;
}














// match: 0x00DC83D0
void Asura_ServerEntity_ConsoleVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    Asura_Entity_Server::ReadFromChunkStream(xStream);





    ASURA_ASSERT(iVersion>=0 && iVersion<=CURRENT_CHUNK_VERSION, "Asura_ServerEntity_ConsoleVar: Invalid chunk version");

    if (iVersion >= 0) {
        int iType = -1;
        xStream >> iType;
        m_eType = static_cast<Asura_ClientEntity_ConsoleVar::TYPE>(iType);

        unsigned int uLength = 0u;
        xStream >> uLength;





        ASURA_ASSERT(uLength<256, "Asura_ClientEntity_ConsoleVar: Error: String too long!");

        if (uLength > 0u) {
            xStream.Skip(uLength);
            xStream.Skip4BytePadding();
        }
    }

    if (iVersion >= 1) {
        xStream >> m_uEntityToTrackGuid;
        xStream >> m_uFlags;
    }
}









// match: 0x00DC8610
bool Asura_ServerEntity_ConsoleVar::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
        if (pxMessage->GetMsgID() == 88) {
            Asura_Network::Forward(pxMessage, 2u, GetGuid(), true, true);
            m_fTimeOfLastChangeMessage = Asura_Timers::GetServerAbsoluteTime();
            return true;
        }
    }
    return Asura_Entity_Server::HandleMessage(pxMessage);
}




// match: 0x00DC86C0
void Asura_ServerEntity_ConsoleVar::Update()
{
    Asura_Entity::Update();

    if (m_uEntityToTrackGuid != 999u) {

        UpdateFromTrackedEntity();
    }


    const Asura_CommandConsole_VarRepository::Var *pxVar = GetVar();
    if (pxVar != NULL) {

        if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN) {
            const bool bPrevious = (m_uFlags & FLAG_PREVIOUS_BOOLEAN_VALUE) != 0;
            const bool bCurrent = *(pxVar->m_xData.pbData);

            if (bPrevious != bCurrent) {

                if (bCurrent) {
                    SendMessagesForEvent(2);

                    m_uFlags |= FLAG_PREVIOUS_BOOLEAN_VALUE;
                } else {
                    SendMessagesForEvent(4);
                    m_uFlags &= ~FLAG_PREVIOUS_BOOLEAN_VALUE;
                }
            }
        }
    }
}




// match: 0x00DC87D0
void Asura_ServerEntity_ConsoleVar::UpdateFromTrackedEntity()
{
    const Asura_Entity_Server *pxServer = Asura_Entity_Server::FindEntity(m_uEntityToTrackGuid, true);
    ASURA_ASSERT(pxServer, "Couldn't find entity to track");
    if (pxServer == NULL) {

        return;
    }

    const unsigned int uClass = pxServer->GetClassification();
    switch (uClass) {
    default:

        ASURA_ASSERT(0, "Asura_ServerEntity_ConsoleVar: Unexpected classification for entity to track!");
        break;
    case 1:
        {

            const Asura_ServerEntity_TimeTrigger *pxTime = static_cast<const Asura_ServerEntity_TimeTrigger *>(pxServer);

            if (IsTimeCountUp()) {


                const float fElapsedTime = pxTime->GetElapsedTime();
                SetData(fElapsedTime, true);
            } else {
                const float fTimeRemaining = pxTime->GetRemainingTime();


                SetData(fTimeRemaining, true);
            }
            break;
        }
    case 13:
        {
            const Asura_ServerEntity_CountedTrigger *pxCounted = static_cast<const Asura_ServerEntity_CountedTrigger *>(pxServer);

            const int iCount = pxCounted->GetCount();

            SetData(iCount);
            break;
        }
    }

}




// match: 0x00DC8AE0
const Asura_CommandConsole_VarRepository::Var *Asura_ServerEntity_ConsoleVar::GetVar() const
{
    const Asura_ClientEntity_ConsoleVar *pxClient = Asura_ClientEntity_ConsoleVar::FindEntity(GetGuid());
    ASURA_ASSERT(pxClient, "Asura_ServerEntity_ConsoleVar: Couldn't find client entity");

    return (pxClient != NULL) ? pxClient->GetVar() : NULL;
}


// match: 0x00DC8C30
// stop: byte-exact (342/342 bytes); relocation CRC differs (ours 0x7F9BFE58 vs 0x88A14C72)
void Asura_ServerEntity_ConsoleVar::SetData(int iData)
{
    const Asura_CommandConsole_VarRepository::Var *pxVar = GetVar();
    if (pxVar == NULL) {
        return;
    }
    const Asura_CommandConsole_VarRepository::Var::Data &xData = pxVar->m_xData;
    bool bChanged = false;
    switch (pxVar->GetType()) {
    case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
        if (xData.pbData != NULL) {
            if (*xData.pbData != (iData != 0)) {
                bChanged = true;
            }
        }
        break;
    case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
        if (xData.piData != NULL) {
            if (*xData.piData != iData) {
                bChanged = true;
            }
        }
        break;
    case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
        if (xData.pfData != NULL) {
            if (*xData.pfData != static_cast<float>(iData)) {
                bChanged = true;
            }
        }
        break;
    default:


        ASURA_ASSERT(0, "Unexpected console variable type.");
        break;
    }
    if (bChanged) {
        SendChangeMessage(static_cast<float>(iData), true);
    }
}








// match: 0x00DC8DE0
// stop: byte-exact (399/399 bytes); relocation CRC differs (ours 0x050E429D vs 0x66AE22EE)
void Asura_ServerEntity_ConsoleVar::SetData(float fData, bool bChangesEveryFrame)
{
    const Asura_CommandConsole_VarRepository::Var *pxVar = GetVar();
    if (pxVar == NULL) {
        return;
    }
    const Asura_CommandConsole_VarRepository::Var::Data &xData = pxVar->m_xData;
    bool bChanged = false;
    switch (pxVar->GetType()) {
    case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
        if (xData.pbData != NULL) {
            if (*xData.pbData != (fData != 0.0f)) {
                bChanged = true;
            }
        }
        break;
    case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
        if (xData.piData != NULL) {
            if (*xData.piData != Asura_Maths::FloatToInt_Near(fData)) {
                bChanged = true;
            }
        }
        break;
    case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
        if (xData.pfData != NULL) {
            if (*xData.pfData != fData) {
                bChanged = true;
            }
        }
        break;
    default:


        ASURA_ASSERT(0, "Unexpected console variable type.");
        break;
    }
    if (bChanged) {
        const bool bGuarantee = !bChangesEveryFrame;
        SendChangeMessage(fData, bGuarantee);
    }
}








// match: 0x00DC9060
// stop: byte-exact (229/229 bytes); relocation CRC differs (ours 0x0C68E79D vs 0xFB58927E)
void Asura_ServerEntity_ConsoleVar::SendChangeMessage(float fData, bool bGuarantee)
{
    if (!bGuarantee) {
        if (Asura_Network::IsExternalNetworkActive()) {
            const float fDelta = Asura_Timers::GetServerAbsoluteTime() - m_fTimeOfLastChangeMessage;
            if (fDelta >= 0.0f && fDelta < dbg_fCONSOLE_VAR_UPDATE_TIME) {
                return;
            }
        }
    }
    Asura_Message *pxMessage = Asura_Network::CreateMessage(88, sizeof(Asura_Message_Change_ConsoleVar), 0, NULL);
    if (pxMessage != NULL) {
        Asura_Message_Change_ConsoleVar *pxData = static_cast<Asura_Message_Change_ConsoleVar *>(pxMessage->GetData());
        if (pxData != NULL) {
            pxData->SetFlags(Asura_Message_Change_ConsoleVar::FLAG_OPERATION_SET);
            pxData->SetData(fData);
        }
        if (bGuarantee) {
            pxMessage->UseGuaranteedDelivery();
        }
        Send(pxMessage, 2u);
        m_fTimeOfLastChangeMessage = Asura_Timers::GetServerAbsoluteTime();
    }
}

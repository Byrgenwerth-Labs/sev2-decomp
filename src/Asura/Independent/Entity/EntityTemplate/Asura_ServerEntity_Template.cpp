#include "Entity/EntityTemplate/Asura_ServerEntity_Template.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_ProxyTrigger_Target.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_Template_Trigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_TemplateProxyTrigger_Target.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

// data: 0x01BA3504
Asura_Hashed_List<Asura_ServerEntity_Template> Asura_ServerEntity_Template::s_xList(5, false);

































// match: 0x00E69D10
Asura_ServerEntity_Template::Asura_ServerEntity_Template(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    Asura_ServerEntity_Template::s_xList.AddToList(this, true);















    m_bMaster = false;
    m_uFlags = 0u;
    SetNeverUpdateClient();

    m_iNumInputs = 0;
    m_pxInputs = NULL;

    m_iNumOutputs = 0;
    m_pxOutputs = NULL;
}
// match: 0x00E69F10
Asura_Entity *Asura_ServerEntity_Template::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_Template(34, uGuid);
}
// match: 0x00E69FC0
void Asura_ServerEntity_Template::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Template *pxEntity = new Asura_ServerEntity_Template(34, uGuid);
    pxEntity->ReadFromChunkStream(xStream);
}
// match: 0x00E6A090
void Asura_ServerEntity_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(15u)) {

        ASURA_ASSERT(false, "Unknown chunk version for template");
        return;
    }

    int iVersion = xReadHelper.GetVersion();
    int iMaster;
    xStream >> iMaster;
    m_bMaster = (iMaster != 0) ? true : false;


    xStream >> m_iNumInputs;
    m_pxInputs = (m_iNumInputs != 0) ? new Asura_TemplateEntityMessage[m_iNumInputs] : NULL;

    for (int i = 0; i < m_iNumInputs; i++) {

        xStream >> m_pxInputs[i].m_uNameHash;
        m_pxInputs[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 13);
        if (iVersion < 9) { xStream.Skip(2u); }
    }

    xStream >> m_iNumOutputs;
    m_pxOutputs = (m_iNumOutputs != 0) ? new Asura_TemplateEntityMessage[m_iNumOutputs] : NULL;

    for (int i = 0; i < m_iNumOutputs; i++) {

        xStream >> m_pxOutputs[i].m_uNameHash;
        m_pxOutputs[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 13);
        if (iVersion < 9) { xStream.Skip(2u); }
    }


    if (iVersion >= 8) {


        unsigned int uGuidListSize;
        xStream >> uGuidListSize;
        m_xChildGuids.SetSize(uGuidListSize);
        for (unsigned int u = 0u; u < uGuidListSize; u++) {

            xStream >> m_xChildGuids[u];
        }
    }

    if (iVersion >= 9) {

        xStream >> m_uFlags;
    }

    int iToolsDataSize;
    xStream >> iToolsDataSize;

    m_xPosition.Zero();
    m_xOrient.Identity();








































































































    xStream.Skip(iToolsDataSize);


    xReadHelper.Read<Asura_Vector_3>(14u, m_xPosition);
    xReadHelper.Read<Asura_Matrix_3x3>(14u, m_xOrient);


    if (iVersion >= 9) {

        unsigned int uNumInputsToTrigger;
        xStream >> uNumInputsToTrigger;
        m_xInitialInputsToTrigger.SetSize(uNumInputsToTrigger);
        for (unsigned int i = 0u; i < uNumInputsToTrigger; i++) {

            xStream >> m_xInitialInputsToTrigger[i];
        }
    }





    if (iVersion >= 6) {

        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }




    if (m_bSentInitialMessages || !m_xInitialInputsToTrigger.Size()) {

        SetNeverUpdates(true);
    }













}

// match: 0x00E6A770
Asura_ServerEntity_Template::~Asura_ServerEntity_Template()
{
    Asura_ServerEntity_Template::s_xList.RemoveFromList(this);

    delete[] m_pxInputs;
    delete[] m_pxOutputs;












}

































// match: 0x00E6A840
void Asura_ServerEntity_Template::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{









    int iVersion = 15;
    xStream << iVersion;

    int iMaster = (m_bMaster != 0);
    xStream << iMaster;


    xStream << m_iNumInputs;
    for (int i = 0; i < m_iNumInputs; i++) {

        xStream << m_pxInputs[i].m_uNameHash;
        m_pxInputs[i].m_xMessageBlock.WriteToChunkStream(xStream);
    }

    xStream << m_iNumOutputs;
    for (int i = 0; i < m_iNumOutputs; i++) {

        xStream << m_pxOutputs[i].m_uNameHash;
        m_pxOutputs[i].m_xMessageBlock.WriteToChunkStream(xStream);
    }


    unsigned int uGuidListSize = m_xChildGuids.Size();
    xStream << uGuidListSize;
    for (unsigned int u = 0u; u < uGuidListSize; u++) {

        xStream << m_xChildGuids[u];
    }

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bSentInitialMessages, 1u);
    xFlagsBitfield.Add(m_bMergeWithEnvironment, 1u);
    xStream << xFlagsBitfield;


























































    {
        int iToolsDataSize = 0;
        xStream << iToolsDataSize;
    }

    xStream << m_xPosition;
    xStream << m_xOrient;

    xStream << m_xInitialInputsToTrigger.Size();
    for (unsigned int i = 0u; i < m_xInitialInputsToTrigger.Size(); i++) {

        xStream << m_xInitialInputsToTrigger[i];
    }

    Asura_Entity_Server::WriteToChunkStream(xStream);

}




































// match: 0x00E6AB50
void Asura_ServerEntity_Template::OnStatusChanged(Asura_Entity::Status xOldStatus, Asura_Entity::Status xNewStatus)
{
    const bool bBecomingFrozen = xOldStatus.IsUnfrozen() && xNewStatus.IsFrozen();
    const bool bBecomingUnfrozen = xOldStatus.IsFrozen() && xNewStatus.IsUnfrozen();


    Asura_Entity::OnStatusChanged(xOldStatus, xNewStatus);

    if (bBecomingFrozen) {


        for (unsigned int u = 0u; u < m_xChildGuids.Size(); u++) {

            Asura_Entity_Server *pxChild = Asura_Entity_Server::FindEntity(m_xChildGuids[u], true);
            if (pxChild != NULL) {

                pxChild->SetTemplateInstanceFrozen(true);
            }
        }
    }
    else if (bBecomingUnfrozen) {


        for (unsigned int u = 0u; u < m_xChildGuids.Size(); u++) {

            Asura_Entity_Server *pxChild = Asura_Entity_Server::FindEntity(m_xChildGuids[u], true);
            if (pxChild != NULL) {

                pxChild->SetTemplateInstanceFrozen(false);
            }
        }
    }
    else {

        const bool bBecomingActive = xOldStatus.IsInactive() && xNewStatus.IsActive();
        const bool bBecomingInactive = xOldStatus.IsActive() && xNewStatus.IsInactive();

        if (bBecomingActive) {


            for (unsigned int u = 0u; u < m_xChildGuids.Size(); u++) {

                Asura_Entity_Server *pxChild = Asura_Entity_Server::FindEntity(m_xChildGuids[u], true);
                if (pxChild != NULL) {

                    pxChild->SetTemplateInstanceActive(true);
                }
            }

            SendMessagesForEvent(351);


        } else if (bBecomingInactive) {


            SendMessagesForEvent(352);


            for (unsigned int u = 0u; u < m_xChildGuids.Size(); u++) {

                Asura_Entity_Server *pxChild = Asura_Entity_Server::FindEntity(m_xChildGuids[u], true);
                if (pxChild != NULL) {

                    pxChild->SetTemplateInstanceActive(false);
                }
            }
        }
    }
}
// match: 0x00E6AF40
bool Asura_ServerEntity_Template::HandleMessage(const Asura_Message *pxMessage)
{
    if (IsDestroyed()) { return true; }

    switch (pxMessage->GetMsgID()) {



    case 17: {
        const Asura_Message_Template_Trigger *pxMessageData = static_cast<const Asura_Message_Template_Trigger *>(pxMessage->GetData());

        TriggerInput(pxMessageData->GetNameHash());

        return true;
    }



    case 18: {
        const Asura_Message_Template_Trigger *pxMessageData = static_cast<const Asura_Message_Template_Trigger *>(pxMessage->GetData());


        for (int i = 0; i < m_iNumOutputs; i++) {

            if (m_pxOutputs[i].m_uNameHash == pxMessageData->GetNameHash()) {


                m_pxOutputs[i].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
                break;
            }
        }

        return true;
    }


    case 2: {
        SetAsDestroyed();

        for (unsigned int u = 0u; u < m_xChildGuids.Size(); u++) {

            Asura_Network::Forward(pxMessage, m_xChildGuids[u], 999u, false, true);
        }
        return true;
    }


    case 143:
    case 144:
    case 145: {
        HandleProxyTriggerMessage(pxMessage);
        return true;
    }


    default:
        break;
    }
    return Asura_Entity_Server::HandleMessage(pxMessage);
}
// match: 0x00E6B260
void Asura_ServerEntity_Template::HandleProxyTriggerMessage(const Asura_Message *pxSourceMessage)
{
    ASURA_ASSERT(pxSourceMessage, "");


    unsigned short usMessageID;
    switch (pxSourceMessage->GetMsgID()) {

    case 143:
        usMessageID = 54;
        break;
    case 144:
        usMessageID = 55;
        break;
    case 145:
        usMessageID = 56;
        break;
    default:
        ASURA_ASSERT(0, "Unexpected message type in HandleProxyTriggerMessage()");
        return;
    }


    const Asura_Message_TemplateProxyTrigger_Target *pxSourceData = static_cast<const Asura_Message_TemplateProxyTrigger_Target *>(pxSourceMessage->GetData());
    ASURA_ASSERT(pxSourceData, "");




    unsigned int uProxyGuid = pxSourceData->GetProxyGuid();


    if (uProxyGuid == 999u) { return; }


    Asura_Message *pxDestMessage = Asura_Network::CreateMessage(usMessageID, 4u, GetClassification(), NULL);
    if (pxDestMessage == NULL) { return; }

    Asura_Message_ProxyTrigger_Target *pxDestData = static_cast<Asura_Message_ProxyTrigger_Target *>(pxDestMessage->GetData());
    pxDestData->Initialise(NULL);
    pxDestData->SetTargetGuid(pxSourceData->GetTargetGuid());


    Send(pxDestMessage, uProxyGuid);
}

// match: 0x00E6B5B0
void Asura_ServerEntity_Template::Update()
{
    if (!m_bSentInitialMessages) {


        for (unsigned int i = 0u; i < m_xInitialInputsToTrigger.Size(); i++) {

            TriggerInput(m_xInitialInputsToTrigger[i]);
        }
        m_bSentInitialMessages = 1;
    }

    SetNeverUpdates(true);
}


// match: 0x00E6B670
bool Asura_ServerEntity_Template::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {


    case 0x2A6AF24:
        xValue = m_xPosition;
        return true;
    }



    return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);


}
































































































































































































































































































// match: 0x00E6B710
unsigned int Asura_ServerEntity_Template::GeTemplateVersionNumber()
{
    return 15u;
}





















































































// match: 0x00E6B750
void Asura_ServerEntity_Template::TriggerInput(unsigned int uInput) const
{

    for (int i = 0; i < m_iNumInputs; i++) {

        if (m_pxInputs[i].m_uNameHash == uInput) {


            m_pxInputs[i].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
            break;
        }
    }
}

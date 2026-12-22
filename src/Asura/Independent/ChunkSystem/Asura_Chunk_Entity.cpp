#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_MemoryManagement.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Network/Asura_Network.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/DynamicLight/Asura_ServerEntity_DynamicLight.h"
#include "Entity/Triggers/Asura_ServerEntity_LookAtTrigger.h"
#define ASURA_CHUNK_STATICMESSAGES_VERSION 11
#define ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES 100

// data: 0x01A2C6D8
int Asura_Chunk_StaticMessages::s_iStaticMessageHeaderVersion = -1;

// data: 0x01A44CC0
static bool dbg_bCheckGuardBytesForEveryChunkEntity = false;












































































































































// match: 0x00C25400
bool Asura_Chunk_Entity::Process(const char *pcChunkBuffer) const
{
    const char *const pcChunkBufferStart = pcChunkBuffer;

    const unsigned int uGuid = Guid;

    bool bParseChunk = true;










    if (uGuid >= 10000000)
    {

        Asura_Entity_System::RegisterGameCreatedGuid(uGuid);
    }


    if (Asura_Network::IsServer() && !(Flags & ChunkFlag_ClientOnly))
    {
        {
            Asura_Entity_Server *pxExistingEntity = Asura_Entity_Server::FindEntity(uGuid, true);
            if (pxExistingEntity)
            {
                if (pxExistingEntity->AllowOverwriteOnLoad())
                {
                    if (Classification != pxExistingEntity->GetClassification())
                    {
                        ASURA_ASSERTF(false, "Server entity with uGuid %d already exists , and has a different classification- ignoring subsequent occurences of this entity. Old classification: %d; New Classification: %d", uGuid, pxExistingEntity->GetClassification(), Classification);
                        bParseChunk = false;
                    }
                }
                else
                {
                    ASURA_ASSERTF(false, "Server entity with uGuid %d already exists - ignoring subsequent occurences of this entity. Old classification: %d; New Classification: %d", uGuid, pxExistingEntity->GetClassification(), Classification);
                    bParseChunk = false;
                }
            }


            if (bParseChunk && !Project_Process(pcChunkBuffer))
            {
                Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
                bParseChunk = Asura_EntityClass_Registry::CreateServerEntityFromChunkStream(Classification, uGuid, xStream) != NULL;
                ASURA_ASSERTF(bParseChunk, "Unknown entity type %s while loading chunk data, guid: %u", Asura_Network::GetEntityClassificationDesc(Classification), Guid);
            }


            if (dbg_bCheckGuardBytesForEveryChunkEntity)
            {
                Asura_MemoryManagement_System::CheckMallocGuardBytes();
            }
        }
    }

    if (!bParseChunk)
    {
        return false;
    }






    pcChunkBuffer = pcChunkBufferStart;
    if (Asura_Network::IsClient() && !(Flags & ChunkFlag_ServerOnly))
    {
        bParseChunk = true;

        Asura_Entity_Client *pxExistingEntity = Asura_Entity_Client::FindEntity(uGuid, true);
        if (pxExistingEntity)
        {
            if (pxExistingEntity->AllowOverwriteOnLoad())
            {
                if (Classification != pxExistingEntity->GetClassification())
                {
                    ASURA_ASSERTF(false, "Client entity with uGuid %d already exists , and has a different classification- ignoring subsequent occurences of this entity. Old classification: %d; New Classification: %d", uGuid, pxExistingEntity->GetClassification(), Classification);
                    bParseChunk = false;
                }
            }
            else
            {
                ASURA_ASSERTF(false, "Client entity with uGuid %d already exists - ignoring subsequent occurences of this entity. Old classification: %d; New Classification: %d", uGuid, pxExistingEntity->GetClassification(), Classification);
                bParseChunk = false;
            }
        }

        if (bParseChunk)
        {
            if (!Project_ProcessClientEntities(pcChunkBuffer))
            {
                if (Classification == AsuraEntityClass_LookAtTrigger)
                {
                    Asura_Entity_System::SendRequestCreateMessage(uGuid, Classification);
                }
                else
                {


                    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
                    Asura_EntityClass_Registry::CreateClientEntityFromChunkStream(Classification, uGuid, xStream);
                }
            }


            if (dbg_bCheckGuardBytesForEveryChunkEntity)
            {
                Asura_MemoryManagement_System::CheckMallocGuardBytes();
            }
        }
    }


    return bParseChunk;
}



// match: 0x00C25BA0
bool Asura_Chunk_Entity::Process(Asura_Chunk_Stream &xStream) const
{
    const int iBytesRemaining = Size - sizeof(Asura_Chunk_Entity);
    char *pcTempChunkBfr = Asura_ChunkLoading_System::Platform_GetTempChunkMemory(iBytesRemaining);

    xStream.Read(iBytesRemaining, pcTempChunkBfr);
    const bool bSuccess = Process(pcTempChunkBfr);

    Asura_ChunkLoading_System::Platform_ReturnTempChunkMemory(pcTempChunkBfr);

    return bSuccess;
}
// match: 0x00C25C60
unsigned int Asura_Chunk_Entity::Create(Asura_Entity_Server *pxEntity, Asura_SaveBlock_Base &xSaveBlock)
{
















    if (!pxEntity->CanBeSavedToChunk())
    {


        bool bSave = false;








        if (!bSave) return 0;
    }


    Asura_Chunk_SaveBlock_Stream xStream(&xSaveBlock);

    unsigned int uChunkFlags = 0u;
    if (pxEntity->IsChunkBufferServerOnly())
    {
        uChunkFlags |= ChunkFlag_ServerOnly;
    }


    xStream.WriteChunk_Start(ASURA_CHUNK_ENTITY, CURRENT_CHUNK_VERSION, uChunkFlags);


    xStream << pxEntity->GetGuid();
    xStream << pxEntity->GetClassification();


    xStream.Write4BytePadding();


    const unsigned int uStartPos = xStream.GetPosition();
    pxEntity->WriteToChunkStream(xStream);
    const unsigned int uSize = xStream.GetPosition() - uStartPos;

    xStream.Write4BytePadding();


    xStream.WriteChunk_End();

    return uSize;
}
// match: 0x00C25EF0
bool Asura_Chunk_Entity::Create(Asura_Entity_Server *pxEntity, Asura_Chunk_Stream &xStream)
{
















    if (!pxEntity->CanBeSavedToChunk())
    {


        bool bSave = false;








        if (!bSave) return false;
    }



    unsigned int uChunkFlags = 0u;
    if (pxEntity->IsChunkBufferServerOnly())
    {
        uChunkFlags |= ChunkFlag_ServerOnly;
    }


    xStream.WriteChunk_Start(ASURA_CHUNK_ENTITY, CURRENT_CHUNK_VERSION, uChunkFlags);


    xStream << pxEntity->GetGuid();
    xStream << pxEntity->GetClassification();


    xStream.Write4BytePadding();


    pxEntity->WriteToChunkStream(xStream);
    xStream.Write4BytePadding();


    xStream.WriteChunk_End();

    return true;
}






















// match: 0x00C26030
bool Asura_Chunk_Entity_ToolsData::Process(Asura_Chunk_Stream &xStream, Tools_Entity_Data *pxToolsData) const
{



















































































































    return false;

}












































































// match: 0x00C26070
int Asura_Chunk_StaticMessages::GetCurrentMaskedVersion()
{
    return ASURA_CHUNK_STATICMESSAGES_VERSION;
}









// match: 0x00C260B0
bool Asura_Chunk_StaticMessages::Process(Asura_Chunk_Stream &xStream)
{



    if (Version < 9)
    {
        ASURA_ASSERT(0, "Static message chunk is too old. You'll need to do a new export.");
        return false;
    }

    ASURA_ASSERT(Version<=ASURA_CHUNK_STATICMESSAGES_VERSION, "Unknown chunk version");

    s_iStaticMessageHeaderVersion = Version;


    Asura_StaticMessage_Handler &xHandler = Asura_StaticMessage_System::GetCurrentHandler();

    xHandler.SetupStorageSpace(NumberOfMessageBlocks);

    for (int i = 0; i < NumberOfMessageBlocks; i++)
    {
        xHandler.m_pxMessageBlocks[i].ReadFromChunkStream(xStream);
    }
    return true;
}


// match: 0x00C26280
void Asura_Chunk_StaticMessages::ReadSingleMessageFromChunkStream(int iVersion, Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxMessage, bool bHasToolsData)
{


    ASURA_ASSERTF(iVersion>=8 && iVersion<=ASURA_CHUNK_STATICMESSAGES_VERSION, "Unhandled chunk version %d for static message", iVersion);

    s_iStaticMessageHeaderVersion = iVersion;

    xStream >> pxMessage->m_usMsgID;
    xStream >> pxMessage->m_usDataSize;
    xStream >> pxMessage->m_uSendTo;
    xStream >> pxMessage->m_fDelay;
    xStream >> pxMessage->m_fProbability;

    if (iVersion >= 6)
    {
        xStream >> pxMessage->m_uFlags;
    }

    if (bHasToolsData)
    {














        const unsigned int uAmountToSkip = (iVersion >= 10) ? 8 : 4;
        xStream.Skip(uAmountToSkip);
    }

    unsigned int uChunkDataSize;

    if (iVersion >= 11)
    {
        if (pxMessage->m_usDataSize)
        {
            xStream >> uChunkDataSize;
        }
        else
        {
            uChunkDataSize = 0;
        }
    }
    else
    {
        uChunkDataSize = (pxMessage->m_usDataSize + 3) & ~3;
    }

    const unsigned int uDataStartPosition = xStream.GetPosition();

    pxMessage->m_pData = NULL;
    const Asura_StaticMessageNode *pxMessageNode = Asura_StaticMessage_System::GetMessageNode(pxMessage->m_usMsgID);

    if (!pxMessageNode)
    {



        pxMessage->m_pData = NULL;
        if (pxMessage->m_usDataSize)
        {
            ASURA_ASSERTF(pxMessageNode, "Failed to get static message node for message type %d , which has some message data associated with it.\nThis message will be skipped and replaced by an invalid message.", pxMessage->m_usMsgID);
            pxMessage->m_usMsgID = 0;
            pxMessage->m_usDataSize = 0;
        }
        else
        {
            ASURA_ASSERTF(pxMessageNode, "Failed to get static message node for message type %d", pxMessage->m_usMsgID);
        }
        if (uChunkDataSize)
        {
            xStream.Skip(uChunkDataSize);
        }
    }
    else
    {

        pxMessage->AllocateMessageData(pxMessageNode->GetDataSize(pxMessage), false);
        pxMessageNode->InitialiseMessageData(pxMessage);
        if (uChunkDataSize)
        {
            pxMessageNode->ReadMessageFromChunkStream(xStream, pxMessage);
        }

        const unsigned int uAmountRead = xStream.GetPosition() - uDataStartPosition;
        if (uAmountRead != uChunkDataSize)
        {
            ASURA_ASSERTF(uAmountRead == uChunkDataSize, "Error reading static message of type %d.\nWas expecting to read %d bytes , but instead read %d bytes.", pxMessage->m_usMsgID, uChunkDataSize, uAmountRead);
            if (uAmountRead < uChunkDataSize)
            {
                xStream.Skip(uChunkDataSize - uAmountRead);
            }
        }

    }


}


































































































































































































































// match: 0x00C267A0
bool Asura_Chunk_StaticMessages_InGame::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 2)
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for in game static message system", Version);
        return false;
    }
    if (Version < 2)
    {
        ASURA_ASSERT(0, "Old version of in game static message chunk not supported");
        return false;
    }

    ASURA_ASSERT(!Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages, "Delayed message queue should have been cleared out before loading");

    xStream >> Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages;
    ASURA_ASSERT(Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages <= ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES, "Too many messages in save block");

    Asura_DelayedStaticMessage *pxDelayedMessage = Asura_StaticMessage_System::GetCurrentHandler().m_xDelayedMessages;
    for (int i = 0; i < Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages; i++, pxDelayedMessage++)
    {
        pxDelayedMessage->ReadFromChunkStream(xStream);

    }

    return true;
}
// match: 0x00C26A20
bool Asura_Chunk_StaticMessages_InGame::Process(const char *pcChunkBuffer) const
{
    Asura_Chunk_Memory_Stream xStream(Size - 4, pcChunkBuffer);
    return Process(xStream);
}
// match: 0x00C26CC0
void Asura_Chunk_StaticMessages_InGame::Create(Asura_Chunk_Stream &xStream)
{

    if (Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages == 0 && Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessagesBeingSent == 0) return;

    xStream.WriteChunk_Start(ASURA_CHUNK_STATICMESSAGES_INGAME, 2, 0);

    xStream << Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages + Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessagesBeingSent;


    Asura_DelayedStaticMessage *pxDelayedMessage = Asura_StaticMessage_System::GetCurrentHandler().m_xDelayedMessages;
    for (int i = 0; i < Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessages; i++, pxDelayedMessage++)
    {
        pxDelayedMessage->WriteToChunkStream(xStream);
    }





    pxDelayedMessage = &Asura_StaticMessage_System::GetCurrentHandler().m_xDelayedMessages[ASURA_STATICMESSAGE_MAXDELAYEDMESSAGES - 1];
    for (int i = 0; i < Asura_StaticMessage_System::GetCurrentHandler().m_iNumDelayedMessagesBeingSent; i++, pxDelayedMessage--)
    {
        pxDelayedMessage->WriteToChunkStream(xStream);
    }


    xStream.WriteChunk_End();
}
// match: 0x00C26E10
void Asura_Chunk_StaticMessages_InGame::Create(Asura_SaveBlock_Base &xSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStream(&xSaveBlock);
    Create(xStream);
}

#include "Entity/Attractors/Asura_ServerEntity_AttractorController.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Attractors/Asura_Attractor_System.h"

























// match: 0x00DAC8C0
Asura_ServerEntity_AttractorController::Asura_ServerEntity_AttractorController(unsigned short usClassification, unsigned int uGuid)
    : PARENT(usClassification, uGuid), m_uNumCompiledAttractorIDs(0u), m_puCompiledAttractorIDs(NULL), m_uToolsAttractorID(0u)
{







    SetNeverUpdateClient();
    SetNeverUpdates(true);




}
// match: 0x00DACA60
Asura_ServerEntity_AttractorController::~Asura_ServerEntity_AttractorController()
{


    delete[] m_puCompiledAttractorIDs;
}


// match: 0x00DACAE0
Asura_Entity *Asura_ServerEntity_AttractorController::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_AttractorController(AsuraEntityClass_AttractorController, uGuid);
}
// match: 0x00DACB90
void Asura_ServerEntity_AttractorController::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_AttractorController *pxEntity = new Asura_ServerEntity_AttractorController(AsuraEntityClass_AttractorController, uGuid);
    pxEntity->ReadFromChunkStream(xStream);
}

// match: 0x00DACC60
void Asura_ServerEntity_AttractorController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;

    xStream >> iVersion;
    ASURA_ASSERTF(iVersion <= CHUNK_VERSION, "Unknown chunk version %d for attractor controller", iVersion);


    PARENT::ReadFromChunkStream(xStream);


    xStream >> m_uToolsAttractorID;

    xStream >> m_uNumCompiledAttractorIDs;
    if (m_uNumCompiledAttractorIDs != 0u) m_puCompiledAttractorIDs = new unsigned int[m_uNumCompiledAttractorIDs];
    for (unsigned int i = 0u; i < m_uNumCompiledAttractorIDs; ++i) {
        xStream >> m_puCompiledAttractorIDs[i];
    }
}

// match: 0x00DACE40
void Asura_ServerEntity_AttractorController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CHUNK_VERSION);
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uToolsAttractorID;
    xStream << m_uNumCompiledAttractorIDs;
    for (unsigned int i = 0u; i < m_uNumCompiledAttractorIDs; ++i) {
        xStream << m_puCompiledAttractorIDs[i];
    }
}






// match: 0x00DACF10
void Asura_ServerEntity_AttractorController::OnEntityActivateMessage()
{
    SendAttractorFlagMessage(1u, 1u);
    PARENT::OnEntityActivateMessage();
}

// match: 0x00DACF70
void Asura_ServerEntity_AttractorController::OnEntityDeactivateMessage()
{
    SendAttractorFlagMessage(1u, 0u);
    PARENT::OnEntityDeactivateMessage();
}

// match: 0x00DACFD0
void Asura_ServerEntity_AttractorController::SendAttractorFlagMessage(unsigned int uFlagsToSet, unsigned int uFlags)
{
    if (m_uNumCompiledAttractorIDs == 0u) {
        return;
    }

    unsigned int uMsgSize = sizeof(Asura_Message_AttractorFlags) + (m_uNumCompiledAttractorIDs * sizeof(unsigned int));

    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_ATTRACTOR_FLAGS, uMsgSize, 0, NULL);
    Asura_Message_AttractorFlags *pxMessageData = static_cast<Asura_Message_AttractorFlags *>(pxMsg->GetData());

    pxMessageData->m_uFlagsToSet = uFlagsToSet;
    pxMessageData->m_uFlags = uFlags;
    pxMessageData->m_uNumAttractorIDs = m_uNumCompiledAttractorIDs;




    unsigned int *puAttractorIDs = static_cast<unsigned int *>(static_cast<void *>(pxMessageData + 1));
    for (unsigned int u = 0u; u < m_uNumCompiledAttractorIDs; ++u) {

        puAttractorIDs[u] = m_puCompiledAttractorIDs[u];
    }

    pxMsg->To = 8u;
    pxMsg->From = GetGuid();

    Asura_Network::Send(pxMsg, true, true);
}

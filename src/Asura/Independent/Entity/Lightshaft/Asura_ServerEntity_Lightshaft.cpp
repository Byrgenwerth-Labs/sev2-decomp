#include "Entity/Lightshaft/Asura_ServerEntity_Lightshaft.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Any_Type.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"






























// data: 0x01BA2C8C
Asura_Hashed_List<Asura_ServerEntity_LightShaft> Asura_ServerEntity_LightShaft::s_xList(5);











// match: 0x00DD4110
Asura_ServerEntity_LightShaft::Asura_ServerEntity_LightShaft(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    SetAlwaysUpdateClient(false);

    s_xList.AddToList(this, true);
}
// match: 0x00DD42A0
Asura_ServerEntity_LightShaft::~Asura_ServerEntity_LightShaft()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00DD4320
Asura_Entity *Asura_ServerEntity_LightShaft::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_LightShaft(75, uGuid);
}
// match: 0x00DD43D0
void Asura_ServerEntity_LightShaft::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_LightShaft *pxNew = new Asura_ServerEntity_LightShaft(75, uGuid);
    pxNew->ReadFromChunkStream(xStream);
}
// match: 0x00DD44A0
void Asura_ServerEntity_LightShaft::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= LIGHTSHAFT_CHUNK_VERSION, "Unhandled Asura_ServerEntity_LightShaft chunk version");

    if (uVersion >= 3u) {

        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }

    ExtractParamsFromChunkStream(m_xParams, xStream, uVersion);

    SetNeverUpdates(true);








}
// match: 0x00DD45D0
void Asura_ServerEntity_LightShaft::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << LIGHTSHAFT_CHUNK_VERSION;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    WriteParamsToChunkStream(m_xParams, xStream);
}




// match: 0x00DD4650
void Asura_ServerEntity_LightShaft::ExtractParamsFromChunkStream(Asura_LightShaft_Parameters &xParams, Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    Asura_LightShaft_Parameters *pxParams = &xParams;
    xStream >> pxParams->m_xPosition;
    xStream >> pxParams->m_xOrientation;
    xStream >> pxParams->m_uFlags;

    for (unsigned int u = 0u; u < 2u; u++) {
        xStream >> pxParams->m_afRadii[u];
        xStream >> pxParams->m_afDistances[u];
        xStream >> pxParams->m_axColours[u];
    }
    for (unsigned int u = 0u; u < 2u; u++) {
        xStream >> pxParams->m_axTextureIDs[u];
        xStream >> pxParams->m_axTextureNames[u];
        xStream >> pxParams->m_afTextureUScales[u];
        xStream >> pxParams->m_afTextureScrollRates[u];
    }
    if (uVersion >= 1u) {
        xStream >> pxParams->m_fFadeoutStart;
        xStream >> pxParams->m_fFadeoutDist;
    }
    if (uVersion >= 4u) {
        xStream >> pxParams->m_fFadeCloseStart;
        xStream >> pxParams->m_fFadeCloseDist;
    }
    if (uVersion >= 2u) {
        xStream >> pxParams->m_xCoronaTextureID;
        xStream >> pxParams->m_xCoronaTextureName;
        xStream >> pxParams->m_fCoronaSize;
        xStream >> pxParams->m_fCoronaAngleRange;
        xStream >> pxParams->m_fCoronaDepth;
        xStream >> pxParams->m_xCoronaColour;
    }
}












// match: 0x00DD48B0
void Asura_ServerEntity_LightShaft::WriteParamsToChunkStream(const Asura_LightShaft_Parameters &xParams, Asura_Chunk_Stream &xStream)
{
    xStream << xParams.m_xPosition;
    xStream << xParams.m_xOrientation;
    xStream << xParams.m_uFlags;
    for (unsigned int u = 0u; u < 2u; u++) {
        xStream << xParams.m_afRadii[u];
        xStream << xParams.m_afDistances[u];
        xStream << xParams.m_axColours[u];
    }
    for (unsigned int u = 0u; u < 2u; u++) {
        xStream << xParams.m_axTextureIDs[u];
        xStream << xParams.m_axTextureNames[u];
        xStream << xParams.m_afTextureUScales[u];
        xStream << xParams.m_afTextureScrollRates[u];
    }
    xStream << xParams.m_fFadeoutStart;
    xStream << xParams.m_fFadeoutDist;
    xStream << xParams.m_fFadeCloseStart;
    xStream << xParams.m_fFadeCloseDist;
    xStream << xParams.m_xCoronaTextureID;
    xStream << xParams.m_xCoronaTextureName;
    xStream << xParams.m_fCoronaSize;
    xStream << xParams.m_fCoronaAngleRange;
    xStream << xParams.m_fCoronaDepth;
    xStream << xParams.m_xCoronaColour;
}










































































































// match: 0x00DD4B30
void Asura_ServerEntity_LightShaft::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();





    WriteParamsToChunkStream(m_xParams, xStream);

    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMessage = Asura_Network::CreateMessage(153, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL) {

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {

            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}
// match: 0x00DD4C40
void Asura_ServerEntity_LightShaft::MakeClientUpdateMessage()
{
    Asura_Message *pxMsg = Asura_Network::CreateMessage(152, 0u, GetClassification(), NULL);
    if (pxMsg == NULL) {
        return;
    }
    Send(pxMsg, 2u);
}





// match: 0x00DD4CD0
bool Asura_ServerEntity_LightShaft::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0x2A6AF24:
        xValue = m_xParams.m_xPosition;
        return true;
    default:
        break;
    }
    return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);
}

#include "Entity/Lightshaft/Asura_ClientEntity_Lightshaft.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "SpecialFX/Asura_Lightshaft.h"
#include "SpecialFX/Asura_LightShaft_System.h"
#include "Core/Asura_TextureManagement.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"

























// data: 0x01BA2C68
Asura_Hashed_List<Asura_ClientEntity_LightShaft> Asura_ClientEntity_LightShaft::s_xList(5u, false);




// match: 0x00DD2350
Asura_ClientEntity_LightShaft::Asura_ClientEntity_LightShaft(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid), m_bAttachedToLight(false), m_pxLightShaft(NULL)
{
    s_xList.AddToList(this, true);
}


// match: 0x00DD2840
Asura_Entity *Asura_ClientEntity_LightShaft::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }

    Asura_ClientEntity_LightShaft *pxNew = new Asura_ClientEntity_LightShaft(75, pxMessage->GetFromGuid());
    pxNew->HandleMessage(pxMessage);

    return pxNew;
}


















// match: 0x00DD2A70
Asura_ClientEntity_LightShaft::~Asura_ClientEntity_LightShaft()
{
    s_xList.RemoveFromList(this);
    if (m_pxLightShaft != NULL) {
        Asura_LightShaft_System::DestroyLightShaft(m_pxLightShaft);
        m_pxLightShaft = NULL;
    }
}

// match: 0x00DD2BF0
void Asura_ClientEntity_LightShaft::OnEntityActivate()
{
    Asura_Entity_Client::AddToUpdateableClientList(this);
    Asura_Entity_Client::OnEntityActivate();
    SetParams(m_xParams);
    if (m_pxLightShaft != NULL && !m_bAttachedToLight) {
        m_pxLightShaft->SetEnable(true);
    }
}

// match: 0x00DD2CB0
void Asura_ClientEntity_LightShaft::OnEntityDeactivate()
{
    Asura_Entity_Client::RemoveFromUpdateableClientList(this);
    Asura_Entity_Client::OnEntityDeactivate();
    SetParams(m_xParams);
    if (m_pxLightShaft != NULL && !m_bAttachedToLight) {
        m_pxLightShaft->SetEnable(false);
    }
}

// match: 0x00DD2D70
void Asura_ClientEntity_LightShaft::Update()
{
    if (m_pxLightShaft == NULL || m_pxLightShaft->m_aiTextureIndices[0] < 0 || m_pxLightShaft->m_aiTextureIndices[1] < 0) {
        SetParams(m_xParams);
    }
}

// match: 0x00DD2E00
bool Asura_ClientEntity_LightShaft::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_CLIENTCREATE:
        {
            Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
            const unsigned int uVersion = Asura_ServerEntity_LightShaft::LIGHTSHAFT_CHUNK_VERSION;
            Asura_ServerEntity_LightShaft::ExtractParamsFromChunkStream(m_xParams, xStream, uVersion);
            SetParams(m_xParams);
            Update();
            return true;
        }
    case ASURA_MSG_CLIENTUPDATE:
        return true;
    default:
        break;
    }
    return Asura_Entity::HandleMessage(pxMessage);
}

// match: 0x00DD2FC0
void Asura_ClientEntity_LightShaft::SetParams(const Asura_LightShaft_Parameters &xNewParams)
{
    m_xParams = xNewParams;
    if (m_pxLightShaft == NULL) {
        m_pxLightShaft = Asura_LightShaft_System::CreateLightShaft();
        m_pxLightShaft->SetEnable(false);
    }
    if (m_pxLightShaft != NULL) {
        if (!m_bAttachedToLight) {
            m_pxLightShaft->m_xPos = m_xParams.m_xPosition;
            m_pxLightShaft->m_xOrient = m_xParams.m_xOrientation;
        }
        for (unsigned int u = 0u; u < 2u; u++) {
            m_pxLightShaft->m_afDistances[u] = m_xParams.m_afDistances[u];
            m_pxLightShaft->m_afRadii[u] = m_xParams.m_afRadii[u];
            m_pxLightShaft->m_axColours[u] = m_xParams.m_axColours[u];
        }
        for (unsigned int u = 0u; u < 2u; u++) {
            int iTex = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_axTextureIDs[u]);
            m_pxLightShaft->m_aiTextureIndices[u] = static_cast<ASURA_TEXTURE_ID>(iTex);
            m_pxLightShaft->m_afTextureScrollRates[u] = m_xParams.m_afTextureScrollRates[u];
            m_pxLightShaft->m_afTextureUScales[u] = m_xParams.m_afTextureUScales[u];
        }
        m_pxLightShaft->m_fDistFadeRange = m_xParams.m_fFadeoutDist;
        m_pxLightShaft->m_fDistFadeStart = m_xParams.m_fFadeoutStart;
        m_pxLightShaft->m_fCloseFadeRange = m_xParams.m_fFadeCloseDist;
        m_pxLightShaft->m_fCloseFadeStart = m_xParams.m_fFadeCloseStart;
        int iTex = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_xCoronaTextureID);
        m_pxLightShaft->m_iCoronaTextureIndex = static_cast<ASURA_TEXTURE_ID>(iTex);
        m_pxLightShaft->m_fCoronaAngleRange = m_xParams.m_fCoronaAngleRange;
        m_pxLightShaft->m_fCoronaSize = m_xParams.m_fCoronaSize;
        m_pxLightShaft->m_fCoronaDepth = m_xParams.m_fCoronaDepth;
        m_pxLightShaft->m_xCoronaColour = m_xParams.m_xCoronaColour;
        m_pxLightShaft->UpdateBoundingBox();
        if (!m_bAttachedToLight) {
            m_pxLightShaft->SetEnable(IsEntityActive());
        }
    }
}

// match: 0x00DD3630
void Asura_ClientEntity_LightShaft::AttachToLight()
{
    m_bAttachedToLight = true;
}

// match: 0x00DD3680
void Asura_ClientEntity_LightShaft::DetachFromLight()
{
    m_bAttachedToLight = false;
    SetParams(m_xParams);
    if (m_pxLightShaft != NULL) {
        m_pxLightShaft->m_bEnabled = IsEntityActive();
        m_pxLightShaft->m_xInheritedColour = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

#include "Entity/ParticleGenerator/Asura_ServerEntity_PFX_Effect.h"
#include "Entity/ParticleGenerator/Asura_ClientEntity_PFX_Effect.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Spline.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"


























// data: 0x01BA2FF8
Asura_Hashed_List<Asura_ServerEntity_PFX_Effect> Asura_ServerEntity_PFX_Effect::s_xList(8, false);
// match: 0x00E0EC20
Asura_ServerEntity_PFX_Effect::Asura_ServerEntity_PFX_Effect(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xOrientation(Asura_Maths::IdentityMatrix3x3)
{
    SetNeverUpdates(true);
    SetNeverUpdateClient();

    s_xList.AddToList(this, true);
}


// match: 0x00E0EDA0
Asura_ServerEntity_PFX_Effect::Asura_ServerEntity_PFX_Effect(unsigned short usClassification, unsigned int uGuid, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xDir)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_xPosition(xPos)
    , m_xOrientation(xDir)
{

    m_xPFXEffectData.m_xCollisionPosition = xPos;
    m_xPFXEffectData.m_xCollisionPosition.y += 1.0f;
    m_xPFXEffectData.m_xCollisionDirection.Zero();
    m_xPFXEffectData.m_xCollisionDirection.y = -1.0f;

    SetNeverUpdates(true);
    SetNeverUpdateClient();

    s_xList.AddToList(this, true);
}
// match: 0x00E0EEC0
Asura_ServerEntity_PFX_Effect::~Asura_ServerEntity_PFX_Effect()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00E0EF40
Asura_Entity *Asura_ServerEntity_PFX_Effect::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_PFX_Effect(AsuraEntityClass_PFX_Effect, uGuid);
}
// match: 0x00E0EFF0
void Asura_ServerEntity_PFX_Effect::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();





    WriteToClientCreateStream(xStream);

    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL)
    {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed)
        {
            pxMessage->UseGuaranteedDelivery();
        }

        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}
// match: 0x00E0F100
void Asura_ServerEntity_PFX_Effect::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_PFX_Effect *pxNewEffect = new Asura_ServerEntity_PFX_Effect(AsuraEntityClass_PFX_Effect, uGuid);
    pxNewEffect->ReadFromChunkStream(xStream);
}

// match: 0x00E0F1D0
void Asura_ServerEntity_PFX_Effect::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion;

    xStream >> iChunkVersion;

    ASURA_ASSERT(0 <= iChunkVersion && iChunkVersion <= ASURA_SERVERENTITY_PFX_EFFECT_VERSION, "Unrecognised chunk version");


    if (iChunkVersion >= 9)
    {
        PARENT::ReadFromChunkStream(xStream);
    }

    if (iChunkVersion >= 10)
    {
        m_xPFXEffectData.ReadFromChunkStream(xStream, m_xPosition, m_xOrientation);
        float fStartTime;
        xStream >> fStartTime;
    }
    else if (iChunkVersion == 8 || iChunkVersion == 9)
    {
        Asura_Entity_PFX_Effect_ChunkData xChunkData;
        xStream.Read(sizeof(Asura_Entity_PFX_Effect_ChunkData), &xChunkData);

        m_xPosition = xChunkData.m_xPosition;


        Asura_Quat xTempQuat;
        xChunkData.m_xOrientation.ToQuat(xTempQuat);
        xTempQuat.ToMatrix(m_xOrientation);

        m_xPFXEffectData.m_uEffectTemplateHash = xChunkData.m_uEffectTemplateHash;


        m_xPFXEffectData.m_xCollisionPosition = xChunkData.m_xCollisionPosition;
        m_xPFXEffectData.m_xCollisionDirection = xChunkData.m_xCollisionDirection;

        m_xPFXEffectData.m_fMinRetriggerTime = xChunkData.m_fMinRetriggerTime;
        m_xPFXEffectData.m_fMaxRetriggerTime = xChunkData.m_fMaxRetriggerTime;

        m_xPFXEffectData.m_uFlags = xChunkData.m_uFlags;


        m_xPFXEffectData.m_xSourceVolume.ReadFromChunkStream(xStream);




































































































    }
    else
    {
        ASURA_ASSERT(false, "Unsupported chunk version");
    }

    if (iChunkVersion < 11)
    {

        SetStatusFromLoad(Asura_Entity::Status(m_xPFXEffectData.m_bOldActiveFlag, false));
    }
}
// match: 0x00E0F640
void Asura_ServerEntity_PFX_Effect::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << ASURA_SERVERENTITY_PFX_EFFECT_VERSION;


    PARENT::WriteToChunkStream(xStream);










    m_xPFXEffectData.WriteToChunkStream(xStream, m_xPosition, m_xOrientation);




    if (!IsActive())
    {


        xStream << 0.0f;
    }
    else
    {
        xStream << GetAge();
    }
}
// match: 0x00E0F770
void Asura_ServerEntity_PFX_Effect::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    if (m_xPFXEffectData.m_pxSpline != NULL && m_xPFXEffectData.m_pxSpline->GetNumberOfPoints() > 50u)
    {
        ASURA_ASSERTF(false, "Too many spline points for PFX create message.  Should be no more than %u", 50);
    }

    xStream << static_cast<unsigned char>(GetStatus().GetState());
    xStream << static_cast<unsigned char>(GetTemplateStatus().GetState());
    m_xPFXEffectData.WriteToChunkStream(xStream, m_xPosition, m_xOrientation);




    if (!IsActive())
    {

        xStream << 0.0f;
    }
    else
    {
        xStream << GetAge();
    }
}














// match: 0x00E0F990
float Asura_ServerEntity_PFX_Effect::GetAge() const
{
    const unsigned int uGuid = GetGuid();
    Asura_ClientEntity_PFX_Effect *pxClient = Asura_ClientEntity_PFX_Effect::FindEntity(uGuid);
    const float fAge = (pxClient == NULL) ? 0.0f : pxClient->GetAge();

    return fAge;
}


// match: 0x00E0FA40
bool Asura_ServerEntity_PFX_Effect::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty)
    {
    case 0x02A6AF24u:

        xValue = GetPosition();
        return true;
    default:
        break;
    }

    return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);


}

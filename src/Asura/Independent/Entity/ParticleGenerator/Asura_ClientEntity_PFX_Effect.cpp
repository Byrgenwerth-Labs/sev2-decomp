#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Volume.h"
#include "Entity/ParticleGenerator/Asura_ClientEntity_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_Classification.h"














// vtable: 0x01950668
class Asura_PFX_Effect_PostCreateFunctor_ClientEntity : public Asura_PFX_Effect_PostCreateFunctor {
public:
    Asura_PFX_Effect_PostCreateFunctor_ClientEntity(Asura_ClientEntity_PFX_Effect *pxEntity);
    virtual void PostCreate(Asura_PFX_Effect *pxEffect);
private:
    Asura_ClientEntity_PFX_Effect *m_pxEntity;
};
// match: 0x00E0C790
Asura_PFX_Effect_PostCreateFunctor_ClientEntity::Asura_PFX_Effect_PostCreateFunctor_ClientEntity(Asura_ClientEntity_PFX_Effect *pxEntity)
    : m_pxEntity(pxEntity)
{
}




// data: 0x01BA2FC4
Asura_Hashed_List<Asura_ClientEntity_PFX_Effect> Asura_ClientEntity_PFX_Effect::s_xList(8, false);


























// match: 0x00E0B860
Asura_ClientEntity_PFX_Effect::Asura_ClientEntity_PFX_Effect(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid), m_uEffectID(0u), m_fInitialAge(0.0f), m_fTriggerTimer(0.0f)
{
    s_xList.AddToList(this, true);
}
// match: 0x00E0BA50
Asura_ClientEntity_PFX_Effect::~Asura_ClientEntity_PFX_Effect()
{
    StopEffect(true);
    s_xList.RemoveFromList(this);
}
// match: 0x00E0BB50
Asura_Entity *Asura_ClientEntity_PFX_Effect::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {

        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "Can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {

        return NULL;
    }

    Asura_ClientEntity_PFX_Effect *pxEffect = new Asura_ClientEntity_PFX_Effect(AsuraEntityClass_PFX_Effect, pxMessage->GetFromGuid());
    if (pxEffect != NULL) {

        pxEffect->HandleMessage(pxMessage);
    }

    return pxEffect;
}
// match: 0x00E0BD80
void Asura_ClientEntity_PFX_Effect::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    unsigned char ucStatus;
    unsigned char ucTemplateStatus;

    xStream >> ucStatus;
    xStream >> ucTemplateStatus;
    m_xPFXEffectData.ReadFromChunkStream(xStream, m_xCurrentPosition, m_xCurrentOrientation);
    xStream >> m_fInitialAge;

    Asura_Entity::Status xStatus(static_cast<Asura_Entity::Status::State>(ucStatus));
    Asura_Entity::Status xTemplateStatus(static_cast<Asura_Entity::Status::State>(ucTemplateStatus));
    xStatus.Merge(xTemplateStatus);

    SetStatusFromLoad(xStatus);

    const bool bStartsActive = xStatus.GetState() == Asura_Entity::Status::ACTIVE;





    if (IsRandomRetrigger() && bStartsActive && !IsUpdateable()) {


        Asura_Entity_Client::AddToUpdateableClientList(this);
    }
}
// match: 0x00E0C050
bool Asura_ClientEntity_PFX_Effect::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {

        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_CLIENTCREATE:
            {

                Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
                ReadFromClientCreateStream(xStream);


                const int iBytesRemaining = xStream.GetMemorySize() - xStream.GetPosition();
                ASURA_ASSERTF(!iBytesRemaining, "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), iBytesRemaining);


                return true;
            }


        case ASURA_MSG_ACTIVATE:
            Activate(true);
            return true;



        case ASURA_MSG_DEACTIVATE:
            Activate(false);
            return true;



        case ASURA_MSG_DESTRUCT:
            StopEffect(true);
            SetAsDestroyed();
            return true;
        default:
            break;
        }
    }





    return Asura_Entity::HandleMessage(pxMessage);
}
// match: 0x00E0C3F0
void Asura_ClientEntity_PFX_Effect::PostCreateInitialise()
{
    if (IsEntityActive())
    {
        StartEffect();
    }
}
// match: 0x00E0C470
void Asura_ClientEntity_PFX_Effect::Update()
{
    ASURA_ASSERT(IsRandomRetrigger() && IsEntityActive(), "Should only be updating active random re-trigger effects");

    if (m_uEffectID == 0u)
    {
        m_fTriggerTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fTriggerTimer <= 0.0f)
        {
            StartEffect();
        }
    }
    else
    {
        if (!Asura_PFX_System::DoesEffectExist(m_uEffectID))
        {
            m_uEffectID = 0u;

            m_fTriggerTimer = Asura_Random::GetFloat(m_xPFXEffectData.m_fMinRetriggerTime, m_xPFXEffectData.m_fMaxRetriggerTime);
        }
    }
}
// match: 0x00E0C600
unsigned int Asura_ClientEntity_PFX_Effect::CreateEffect(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride)
{
    Asura_PFX_Effect_PostCreateFunctor_ClientEntity xFunctor(this);
    const unsigned int uEffectID = Asura_PFX_Effect::Create(xPosition, xDirection, uTemplate, pxVolumeOverride, 15, GetGuid(), &xFunctor);


    ASURA_ASSERTF((uEffectID != ASURA_PFX_INVALID_EFFECT_ID), "Failed to create effect for PFX effect entity '%d'. Looking for PFX template with ID '%x'", GetGuid(), uTemplate);

    return uEffectID;
}
// match: 0x00E0C9C0
void Asura_ClientEntity_PFX_Effect::StartEffect()
{
    if (m_uEffectID != 0u)
    {
        StopEffect(true);
    }
    m_fTriggerTimer = 0.0f;





    ASURA_ASSERT(m_xPFXEffectData.m_uEffectTemplateHash, "No template");


















    const Asura_PFX_Effect_Template *pxEffectTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template,9>::GetTemplateByHash(m_xPFXEffectData.m_uEffectTemplateHash, true);
    if (m_fInitialAge > 0.0f && !IsRandomRetrigger())
    {
        if (pxEffectTemplate != NULL)
        {
            if (pxEffectTemplate->m_bLooping)
            {

                m_fInitialAge = Asura_Maths::FloatMod(m_fInitialAge, 1.0f);
            }
            else if (m_fInitialAge >= 1.0f)
            {

                SetEntityActive(false);
                return;
            }
        }
    }


    Asura_PFX_Volume *pxVolume = NULL;
    if (m_xPFXEffectData.m_xSourceVolume.m_eType != ASURA_PFX_VOLUME_POINT)
    {
        pxVolume = &m_xPFXEffectData.m_xSourceVolume;
    }
    m_uEffectID = CreateEffect(m_xCurrentPosition, m_xCurrentOrientation, m_xPFXEffectData.m_uEffectTemplateHash, pxVolume);
    SetEntityActive(true);
}
// match: 0x00E0CD10
void Asura_PFX_Effect_PostCreateFunctor_ClientEntity::PostCreate(Asura_PFX_Effect *pxEffect)
{
    if (pxEffect != NULL)
    {











        pxEffect->SetCollisionPlane(m_pxEntity->m_xPFXEffectData.m_xCollisionPosition, m_pxEntity->m_xPFXEffectData.m_xCollisionDirection);
        if (m_pxEntity->m_xPFXEffectData.m_bSkyboxEffect)
        {
            pxEffect->SetRenderType(ASURA_PFX_RENDER_SKYBOX);
        }
        else if (m_pxEntity->m_xPFXEffectData.m_bWaterDistorterEffect)
        {
            pxEffect->SetRenderType(ASURA_PFX_RENDER_WATER_DISTORTER);
        }
        if (m_pxEntity->m_xPFXEffectData.m_bUsesSpline)
        {
            pxEffect->SetSpline(m_pxEntity->m_xPFXEffectData.m_pxSpline, false);
        }


        if (m_pxEntity->m_fInitialAge > 0.0f)
        {
            if (m_pxEntity->IsRandomRetrigger())
            {
                m_pxEntity->m_fInitialAge = Asura_Random::GetFloat(0.0f, 1.0f);
            }

            pxEffect->SetAge(m_pxEntity->m_fInitialAge);
        }
    }
}
// match: 0x00E0CEE0
void Asura_ClientEntity_PFX_Effect::StopEffect(bool bImmediate)
{
    m_fTriggerTimer = 0.0f;
    SetEntityActive(false);

    if (m_uEffectID != 0u)
    {

        Asura_PFX_System::StopEffect(m_uEffectID, bImmediate);
        if (bImmediate)
        {
            m_uEffectID = 0u;
        }
    }
}
// match: 0x00E0CFA0
void Asura_ClientEntity_PFX_Effect::SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, bool bTeleport)
{
    m_xCurrentPosition = xPosition;
    m_xCurrentOrientation = xOrient;

    Asura_PFX_System::SetEffectPosition(m_uEffectID, xPosition, xOrient, bTeleport);
}
// match: 0x00E0D030
void Asura_ClientEntity_PFX_Effect::Activate(bool bActive)
{
    if (bActive)
    {

        if (Asura_PFX_System::DoesEffectExist(m_uEffectID))
        {
            Asura_PFX_System::StartEffect(m_uEffectID);
        }
        else
        {

            StartEffect();
        }

        SetEntityActive(true);
        if (IsRandomRetrigger() && !IsUpdateable())
        {
            AddToUpdateableClientList(this);
        }
    }
    else
    {
        if (Asura_PFX_System::DoesEffectExist(m_uEffectID))
        {
            StopEffect(false);
        }
        SetEntityActive(false);
    }
}

















































































































// match: 0x00E0D160
float Asura_ClientEntity_PFX_Effect::GetAge() const
{
    if (IsEntityActive())
    {
        if (m_uEffectID == 0u)
        {

            return 0.0f;
        }
        return Asura_PFX_System::GetEffectAge(m_uEffectID);
    }
    else
    {
        return 1.0f;
    }
}

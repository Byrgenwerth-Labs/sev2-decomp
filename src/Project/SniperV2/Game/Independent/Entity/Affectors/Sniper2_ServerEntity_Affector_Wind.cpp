#include "Entity/Affectors/Sniper2_ServerEntity_Affector_Wind.h"
#include "Entity/Affectors/Sniper2_Wind_Messages.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Core/Sniper2_Settings.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
// data: 0x01E65FDC
Sniper2_ServerEntity_Affector_Wind *Sniper2_ServerEntity_Affector_Wind::s_pxWindInstance = NULL;
// data: 0x01E65FE0
static float g_fBaseWindSpeed = 0.0f;
// data: 0x01E65FE4
static float g_fMaxWindSpeed = 0.0f;
// data: 0x01E65FE8
static float g_fMinWindSpeed = 0.0f;
// data: 0x01E65FEC
static float g_fMaxGustSpeed = 0.0f;
// data: 0x01E65FF0
static float g_fGustInteraval = 0.0f;
// data: 0x01E65FF4
static float g_fGustProbability = 0.0f;
// data: 0x01E65FF8
static float g_fMaxGustDuration = 0.0f;
// data: 0x01E65FFC
static float g_fMinGustDuration = 0.0f;
// data: 0x01E66000
static bool dvs_RenderDebuginfo = false;







// data: 0x01E66008
Asura_Hashed_List<Sniper2_ServerEntity_Affector_Wind> Sniper2_ServerEntity_Affector_Wind::s_xList(2, false);
















// match: 0x0162BD10
Sniper2_ServerEntity_Affector_Wind::Sniper2_ServerEntity_Affector_Wind(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_fCurrentWindSpeed(0.0f)
    , m_fLastGustAttempt(0.0f)
    , m_fWindSpeedToMoveTo(0.0f)
    , m_fBeginDriftWindSpeed(0.0f)
    , m_fDriftRateTime(0.0f)
    , m_fDriftRateTimer(0.0f)
    , m_fDriftPauseTimer(0.0f)
    , m_bGusting(false)
    , m_xVelocity(0.0f, 0.0f, 0.0f)
    , m_xDirection(0.0f, 0.0f, 0.0f)
{
    ASURA_ASSERT(!s_pxWindInstance, "Only allowed one instance wind affector instance");
    s_pxWindInstance = this;
    SetNeverUpdates(false);
    s_xList.AddToList(this, true);
}

// match: 0x0162BFE0
Sniper2_ServerEntity_Affector_Wind::~Sniper2_ServerEntity_Affector_Wind()
{
    s_pxWindInstance = NULL;
    s_xList.RemoveFromList(this);
}

// match: 0x0162C060
void Sniper2_ServerEntity_Affector_Wind::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    g_fBaseWindSpeed = xBlueprint.GetParameterAsFloat(0x6F74298E, 0.0f);
    g_fMaxGustDuration = xBlueprint.GetParameterAsFloat(0x3F2455C7, 0.0f);
    g_fMaxGustSpeed = xBlueprint.GetParameterAsFloat(0xE5121CF4, 0.0f);
    float fVariation = xBlueprint.GetParameterAsFloat(0x04429818, 0.0f);
    g_fMaxWindSpeed = g_fBaseWindSpeed + fVariation;
    g_fMinWindSpeed = g_fBaseWindSpeed - fVariation;
    g_fGustInteraval = xBlueprint.GetParameterAsFloat(0x32FF3D94, 0.0f);
    g_fGustProbability = xBlueprint.GetParameterAsFloat(0xB6135906, 0.0f);
    g_fMinGustDuration = xBlueprint.GetParameterAsFloat(0xFCF461B5, 0.0f);
}

// match: 0x0162C1C0
void Sniper2_ServerEntity_Affector_Wind::PostLoadInitialise()
{
    m_xVelocity = m_xDirection;
    m_fCurrentWindSpeed = Asura_Random::GetFloat(g_fMinWindSpeed, g_fMaxWindSpeed);
    if (m_fCurrentWindSpeed > 0.0f) {
        m_xVelocity.Normalise();
        m_xVelocity *= m_fCurrentWindSpeed;
    }
}









// match: 0x0162C330
void Sniper2_ServerEntity_Affector_Wind::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uCURRENT_CHUNK_VERSION, "Invalid SE2 wind affector chunk version.");
    Asura_Entity_Server::ReadFromChunkStream(xStream);
    if (uVersion == 2u) {
        xStream >> m_xDirection;
    }
}

// match: 0x0162C450
void Sniper2_ServerEntity_Affector_Wind::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    unsigned int uVersion = uCURRENT_CHUNK_VERSION;
    xStream << uVersion;
    Asura_Entity_Server::WriteToChunkStream(xStream);
    xStream << m_xDirection;
}

// match: 0x0162C4D0
void Sniper2_ServerEntity_Affector_Wind::Update()
{
    float fTimeSlice = Asura_Timers::GetGameTimeSlice();
    if (m_fDriftRateTimer > 0.0f) {
        m_fDriftRateTimer -= fTimeSlice;
        if (m_fDriftRateTimer < 0.0f) {
            m_fDriftRateTimer = 0.0f;
        }
        float fPercentageOfDriftRateTime = m_fDriftRateTimer / m_fDriftRateTime;
        m_fCurrentWindSpeed = Asura_Maths::Lerp(m_fBeginDriftWindSpeed, m_fWindSpeedToMoveTo, 1.0f - fPercentageOfDriftRateTime);
        if (m_fDriftRateTimer <= 0.0f) {
            if (m_bGusting) {
                m_fDriftPauseTimer = Asura_Random::GetFloat(g_fMinGustDuration, g_fMaxGustDuration);
                m_bGusting = false;
            } else {
                m_fDriftPauseTimer = Asura_Random::GetFloat(1.0f, 10.0f);
            }
        }
    } else if (m_fDriftPauseTimer > 0.0f) {
        m_fDriftPauseTimer -= fTimeSlice;
    } else {
        if (Asura_Timers::GetLocalScaledTime() > m_fLastGustAttempt + g_fGustInteraval) {
            float fRandom = Asura_Random::GetFloat(0.0f, 1.0f);
            if (fRandom <= g_fGustProbability) {
                m_fWindSpeedToMoveTo = Asura_Random::GetFloat(g_fMaxWindSpeed, g_fMaxGustSpeed);
                m_fDriftRateTime = 0.5f;
                m_fDriftRateTimer = m_fDriftRateTime - 0.1f;
                m_bGusting = true;
            }

            m_fLastGustAttempt = Asura_Timers::GetLocalScaledTime();
        }

        if (!m_bGusting) {
            m_fWindSpeedToMoveTo = Asura_Random::GetFloat(g_fMinWindSpeed, g_fMaxWindSpeed);
            m_fDriftRateTime = Asura_Random::GetFloat(2.0f, 5.0f);
            m_fDriftRateTimer = m_fDriftRateTime - 0.1f;
        }

        m_fBeginDriftWindSpeed = m_fCurrentWindSpeed;
    }

    if (m_xVelocity.Magnitude() > 0.0f) {
        m_xVelocity.Normalise();
        m_xVelocity *= m_fCurrentWindSpeed;
    }

    Asura_Entity::Update();
}

// match: 0x0162C9E0
const Asura_Vector_3 &Sniper2_ServerEntity_Affector_Wind::GetVelocity() const
{
    return m_xVelocity;
}

// match: 0x0162CA20
float Sniper2_ServerEntity_Affector_Wind::GetSpeed()
{
    return m_xVelocity.Magnitude();
}

// match: 0x0162CA80
void Sniper2_ServerEntity_Affector_Wind::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(153, sizeof(Sniper2_Message_Wind_ClientCreate), GetClassification(), NULL);
    if (pxMessage != NULL) {
        Sniper2_Message_Wind_ClientCreate *pxData = static_cast<Sniper2_Message_Wind_ClientCreate *>(pxMessage->GetData());
        pxData->SetVelocity(GetVelocity());
        pxData->SetMaxSpeed(g_fMaxWindSpeed + g_fMaxGustSpeed);
        pxData->SetBlueprintHashID(GetBlueprintHashID());
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}

// match: 0x0162CCC0
void Sniper2_ServerEntity_Affector_Wind::MakeClientUpdateMessage()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(152, sizeof(Sniper2_Message_Wind_ClientUpdate), GetClassification(), NULL);
    if (pxMessage != NULL) {
        Sniper2_Message_Wind_ClientUpdate *pxData = static_cast<Sniper2_Message_Wind_ClientUpdate *>(pxMessage->GetData());
        if (pxData != NULL) {
            pxData->SetVelocity(GetVelocity());
        }
        Send(pxMessage, 2u);
    }
}







































// match: 0x0162CDE0
Asura_Entity *Sniper2_ServerEntity_Affector_Wind::Create(unsigned int uGuid)
{
    if (s_pxWindInstance == NULL)
    {
        new Sniper2_ServerEntity_Affector_Wind(0x8012, uGuid);
    }
    return s_pxWindInstance;
}

#include "Entity/Affectors/Sniper2_ClientEntity_Affector_Wind.h"
#include "Affectors/Asura_Affector.h"
#include "Affectors/Asura_Affector_Global_Directional.h"
#include "Affectors/Asura_Affector_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_DebugText.h"
#include "Entity/Affectors/Sniper2_Wind_Messages.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Affectors/Asura_Affector_Global.h"
#include "Core/Asura_Graph_Store.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
// data: 0x01E65FCC
Sniper2_ClientEntity_Affector_Wind *Sniper2_ClientEntity_Affector_Wind::s_pxWindInstance = NULL;
// data: 0x01A36728
int Sniper2_ClientEntity_Affector_Wind::s_iAffectorHandle = -1;
// data: 0x01E65FD0
static bool dvs_RenderDebuginfo = false;

















// match: 0x0162AAA0
Sniper2_ClientEntity_Affector_Wind::Sniper2_ClientEntity_Affector_Wind(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_Entity_Client(usClassification, ASURA_GUID_UNREGISTERED)
    , m_xVelocity(0.0f, 0.0f, 0.0f)
    , m_fLastServerTimestamp(0.0f)
    , m_fMaxWindSpeed(0.0f)
{
    s_pxWindInstance = this;
    SetBlueprintTypeHashID(0x37B008);

    if (s_iAffectorHandle == -1) {
        s_iAffectorHandle = Asura_Affector_System::CreateGlobalDirectionalAffector();
    } else {




        ASURA_ASSERT(false, "Making more than one wind affector, there should only be one. ");
    }
}
// match: 0x0162AC80
Sniper2_ClientEntity_Affector_Wind::~Sniper2_ClientEntity_Affector_Wind()
{
    s_pxWindInstance = NULL;
    Asura_Affector_System::DestroyGlobalDirectionalAffector(s_iAffectorHandle);
    s_iAffectorHandle = -1;
}

// match: 0x0162AD50
void Sniper2_ClientEntity_Affector_Wind::AddVars()
{
    Asura_CommandConsole::AddVar(L"Wind.RenderDebugInfo", &dvs_RenderDebuginfo);
}




// match: 0x0162ADB0
bool Sniper2_ClientEntity_Affector_Wind::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL)
        return false;

    if (pxMessage->GetSentTime() < m_fLastServerTimestamp) {
        return true;
    }
    m_fLastServerTimestamp = pxMessage->GetSentTime();

    switch (pxMessage->GetMsgID()) {
    case 153: {
        const Sniper2_Message_Wind_ClientCreate *pxData = static_cast<const Sniper2_Message_Wind_ClientCreate *>(pxMessage->GetData());
        if (pxData != NULL) {
            SetVelocity(pxData->GetVelocity());
            SetBlueprintHashID(pxData->GetBlueprintHashID());
            m_fMaxWindSpeed = pxData->GetMaxWindSpeed();
            SetAffectorParams();
        }
        return true;
    }
    case 152: {
        const Sniper2_Message_Wind_ClientUpdate *pxData = static_cast<const Sniper2_Message_Wind_ClientUpdate *>(pxMessage->GetData());
        if (pxData != NULL) {
            SetVelocity(pxData->GetVelocity());
        }
        return true;
    }
    default:





        ASURA_ASSERT(0, "Invalid MSGID passed to Sniper2_ClientEntity_Affector_Wind::HandleMessage");
        break;
    }
    return false;
}


// match: 0x0162B0E0
void Sniper2_ClientEntity_Affector_Wind::SetAffectorParams()
{
    Asura_Blueprint *pxBP = GetBlueprint();
    if (pxBP != NULL) {
        Asura_Affector_Global_Directional *pxAffector = Asura_Affector_System::GetGlobalDirectionalAffectorPointer(s_iAffectorHandle);
        if (pxAffector != NULL) {
            float fBaseWindSpeed = pxBP->GetParameterAsFloat(0x6F74298E, 0.0f);
            float fVariation = pxBP->GetParameterAsFloat(0x04429818, 0.0f);
            float fMaxWindSpeed = fBaseWindSpeed + fVariation;
            float fMinWindSpeed = fBaseWindSpeed - fVariation;
            float fMaxGustSpeed = pxBP->GetParameterAsFloat(0xE5121CF4, 0.0f);

            float fMax = Asura_Maths::Max(0.0f, fMaxWindSpeed);
            fMax = Asura_Maths::Max(fMax, fMaxGustSpeed);
            float fMin = Asura_Maths::Min(0.0f, fMinWindSpeed);
            fMin = Asura_Maths::Min(fMin, fMaxGustSpeed);

            Asura_Vector_3 xWindDir(GetVelocity());
            xWindDir.Normalise();
            Asura_Vector_3 xMinWind = xWindDir * fMin;
            Asura_Vector_3 xMaxWind = xWindDir * fMax;

            Asura_Bounding_Box xTempBB;
            xTempBB.MinX = Asura_Maths::Min(xMinWind.x, xMaxWind.x);
            xTempBB.MinY = Asura_Maths::Min(xMinWind.y, xMaxWind.y);
            xTempBB.MinZ = Asura_Maths::Min(xMinWind.z, xMaxWind.z);
            xTempBB.MaxX = Asura_Maths::Max(xMaxWind.x, xMinWind.x);
            xTempBB.MaxY = Asura_Maths::Max(xMaxWind.y, xMinWind.y);
            xTempBB.MaxZ = Asura_Maths::Max(xMaxWind.z, xMinWind.z);

            pxAffector->SetConstraints(xTempBB);
        }
    }
}











// match: 0x0162B660
void Sniper2_ClientEntity_Affector_Wind::SetVelocity(const Asura_Vector_3 &xVelocity)
{
    m_xVelocity = xVelocity;
    Asura_Affector_Global_Directional *pxAffector = Asura_Affector_System::GetGlobalDirectionalAffectorPointer(s_iAffectorHandle);
    if (pxAffector != NULL) {
        pxAffector->SetVelocity(xVelocity);
    }
}




// match: 0x0162B750
const Asura_Vector_3 &Sniper2_ClientEntity_Affector_Wind::GetVelocity()
{
    return (s_pxWindInstance != NULL) ? s_pxWindInstance->m_xVelocity : Asura_Maths::ZeroVector3;
}
// match: 0x0162B7C0
float Sniper2_ClientEntity_Affector_Wind::GetMaxWindSpeed()
{
    return (s_pxWindInstance != NULL) ? s_pxWindInstance->m_fMaxWindSpeed : 0.0f;
}
// match: 0x0162B830
Asura_Entity *Sniper2_ClientEntity_Affector_Wind::Create(const Asura_Message *pxMessage)
{
    Sniper2_ClientEntity_Affector_Wind *pxObject = NULL;
    if (pxMessage != NULL && pxMessage->GetMsgID() == 153) {


        ASURA_ASSERT(s_pxWindInstance == NULL, "Error tried to create wind twice");
        if (s_pxWindInstance != NULL)
            return NULL;
        pxObject = new Sniper2_ClientEntity_Affector_Wind(32786);
        if (pxObject != NULL) {
            pxObject->HandleMessage(pxMessage);
        }
    }
    return pxObject;
}


// match: 0x0162BA00
void Sniper2_ClientEntity_Affector_Wind::RenderDebugInfo()
{
    Asura_DebugText::AddTextBlock(4, 5, 0xFFFFFFFFu, 0, "Current Wind Speed: %3.1f", m_xVelocity.Magnitude());
    Asura_Vector_3 xDirection(m_xVelocity);
    xDirection.Normalise();
    Asura_DebugText::AddTextBlock(4, 6, 0xFFFFFFFFu, 0, "Current Direction: ( %3.1f, %3.1f, %3.1f )", xDirection.GetX(), xDirection.GetY(), xDirection.GetZ());
}

// match: 0x0162BB20
void Sniper2_ClientEntity_Affector_Wind::DoRenderDebugInfo()
{
    if (dvs_RenderDebuginfo && s_pxWindInstance != NULL) {
        s_pxWindInstance->RenderDebugInfo();
    }
}

#include "Entity/Triggers/Asura_ClientEntity_DebugWaypointTrigger.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Timers.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Colour.h"

// data: 0x01A2DC40
static float dbg_fLookAtMaxDistance = 40.0f;

// data: 0x01BA3554
bool Asura_ClientEntity_DebugWaypointTrigger::s_bRenderDebugWaypointTriggerShapes = false;














// data: 0x01BA3560
Asura_Hashed_List<Asura_ClientEntity_DebugWaypointTrigger> Asura_ClientEntity_DebugWaypointTrigger::s_xList(2);







// match: 0x00E6F9A0
Asura_ClientEntity_DebugWaypointTrigger::Asura_ClientEntity_DebugWaypointTrigger(unsigned short usClassification) : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_Entity_Renderable(usClassification)
{
    m_uFlags = 0;

    Asura_DebugWaypointTrigger_Messages::Reset();

    s_xList.AddToList(this, true);
    Asura_Entity_Client::AddToUpdateableClientList(this);
}
// match: 0x00E6FB70
Asura_ClientEntity_DebugWaypointTrigger::~Asura_ClientEntity_DebugWaypointTrigger()
{
    Asura_DebugWaypointTrigger_Messages::Reset();
    s_xList.RemoveFromList(this);


}

// match: 0x00E6FC60
void Asura_ClientEntity_DebugWaypointTrigger::Update()
{
    Asura_Entity::Update();
    m_bDebugTextBuffered = false;
    if (!m_xServerData.m_bUseLOSOcclusion && !m_xServerData.m_bUseLookAtTest && !m_xServerData.m_bUseRadiusTriggering) {

        BufferDebugText(true, true);
        m_bDebugTextBuffered = true;
    }
}
// match: 0x00E6FD40
void Asura_ClientEntity_DebugWaypointTrigger::Render()
{

    if (m_bReady && !m_xServerData.m_bHidden && Asura_ServerEntity_DebugWaypointTrigger::GetRenderTriggerShapes()) {

        m_xSkinInstance.Render(0xFFFFFFFFu);
    }

    if (m_bDebugTextBuffered) {

        return;
    }

    bool bShowTitle = false;
    bool bShowText = false;

    bool bPassedRadiusOrLookAtTest = true;
    bool bPassedLOSTest = true;


    if (m_xServerData.m_bUseLookAtTest) {

        bPassedRadiusOrLookAtTest = false;
        Asura_Vector_3 xRay1(*Asura_Camera::GetPosition());
        Asura_Vector_3 xRay2;
        Asura_Camera::GetForwardVector(xRay2, false);
        xRay2.Normalise();
        float fDistance;


        if (Asura_Maths::RayIntersectsSphere(xRay1, xRay2, m_xServerData.m_xPosition, m_xServerData.m_fTriggerRadius, &fDistance, false)) {

            if (dbg_fLookAtMaxDistance > fDistance) {

                bPassedRadiusOrLookAtTest = true;
            }
        }
    } else {

        if (m_xServerData.m_bUseRadiusTriggering) {

            Asura_Vector_3 xDistance = m_xServerData.m_xPosition - *Asura_Camera::GetPosition();
            bPassedRadiusOrLookAtTest = xDistance.MagnitudeSquared() < m_xServerData.m_fTriggerRadius * m_xServerData.m_fTriggerRadius;

        }
    }
    if (m_xServerData.m_bUseLOSOcclusion) {

        bPassedLOSTest = m_xVisibilityQuery.IsPositionVisibleFromCurrentCamera(m_xServerData.m_xPosition);

        if (bPassedLOSTest) {

            const Asura_Vector_3 &xCameraPosition = *Asura_Camera::GetPosition();
            Asura_Vector_3 xDirection = m_xServerData.m_xPosition - xCameraPosition;
            float fDistance;
            xDirection.y -= 0.5f;
            fDistance = xDirection.Normalise();
            Asura_LOS_InputData xInput(*Asura_Camera::GetPosition(), xDirection, 0u, fDistance, true, 10u);
            const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);

            bPassedLOSTest = pxOutput->m_bHitEnvironment == 0;
        }
    }


    const bool bAllTestsPassed = bPassedRadiusOrLookAtTest && bPassedLOSTest;
    if (bAllTestsPassed && !m_bTestsPassedLastFrame) {

        m_fTimer = 0.0f;
    }

    if (Asura_ServerEntity_DebugWaypointTrigger::GetRenderTriggerShapes()) {

        bool bTimerPassed = 0.0f >= m_xServerData.m_fTimeToDisplayString || m_xServerData.m_fTimeToDisplayString > m_fTimer;

        bShowTitle = m_xServerData.m_bAlwaysShowTitle || bAllTestsPassed && bTimerPassed;
        bShowText = bAllTestsPassed && bTimerPassed;

        if (bAllTestsPassed) {

            m_fTimer += Asura_Timers::GetGameTimeSlice();
        }
    }

    BufferDebugText(bShowTitle, bShowText);

    m_bTestsPassedLastFrame = bAllTestsPassed;
}
// match: 0x00E706E0
void Asura_ClientEntity_DebugWaypointTrigger::BufferDebugText(bool bShowTitle, bool bShowText)
{
    Asura_Vector_3 xScreenPos;
    unsigned int uColour = 0;

    if (bShowText || bShowTitle) {

        if (!m_xServerData.m_bDisplayOnHUD) {

            xScreenPos = m_xServerData.m_xPosition;
            xScreenPos.SetY(xScreenPos.GetY() - 0.5f);
            Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenPos, true);

        } else {

            xScreenPos.x = 100.0f;
            xScreenPos.y = 100.0f;

        }
        uColour = 0;
        Asura_RGBA xColour(m_xServerData.m_fR / 255.0f, m_xServerData.m_fG / 255.0f, m_xServerData.m_fB / 255.0f, 1.0f);
        uColour = xColour.ToUIntARGB(false);
    }

    if (bShowTitle && (xScreenPos.GetZ() >= 0.0f || m_xServerData.m_bDisplayOnHUD)) {

        Asura_DebugWaypointTrigger_Messages::BufferDebugMessage(xScreenPos, -2.0f, uColour, m_xServerData.m_szTitle);
    }

    if (bShowText && (xScreenPos.GetZ() >= 0.0f || m_xServerData.m_bDisplayOnHUD)) {

        for (int i = 0; i < 8; i++) {

            Asura_DebugWaypointTrigger_Messages::BufferDebugMessage(xScreenPos, static_cast<float>(i), uColour, m_xServerData.m_szText[i]);
        }
    }
}
// match: 0x00E70B00
void Asura_ClientEntity_DebugWaypointTrigger::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{
    Asura_Vector_3 xPosition(m_xServerData.m_xPosition);


    xPosition[1u] -= 1.0f;
    xAABB.SetToPoint(xPosition);
    xAABB.Grow(1.0f);
}
// match: 0x00E70BF0
void Asura_ClientEntity_DebugWaypointTrigger::SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_xServerData.m_xPosition = xPosition;
    m_xServerData.m_xOrientation = xOrientation;
    m_xSkinInstance.SetNewPosAndOri(xPosition, xOrientation);
}
// match: 0x00E70C80
void Asura_ClientEntity_DebugWaypointTrigger::SetSkinAndAnimID(unsigned int uShapeID, unsigned int uAnimID, int iAnimFlags, float fAnimTimer)
{
    m_xSkinInstance.SetSkinAndAnimID(uShapeID, uAnimID, iAnimFlags, fAnimTimer);
}

// match: 0x00E70CF0
bool Asura_ClientEntity_DebugWaypointTrigger::HandleMessage(const Asura_Message *pxMsg)
{
    switch (pxMsg->GetMsgID()) {
    case ASURA_MSG_CLIENTCREATE:

        ProcessCreateMessage(static_cast<const Asura_Message_DebugWaypoint_Create *>(pxMsg->GetData()), pxMsg->GetSentTime());
        return true;
    case ASURA_MSG_CLIENTUPDATE:
        ProcessClientUpdate(static_cast<const Asura_Message_DebugWaypoint_ClientUpdate *>(pxMsg->GetData()), pxMsg->GetSentTime());
        return true;
    }


    return Asura_Entity::HandleMessage(pxMsg);
}
// match: 0x00E70E00
Asura_Entity *Asura_ClientEntity_DebugWaypointTrigger::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) return NULL;

    Asura_ClientEntity_DebugWaypointTrigger *pxEntity = new Asura_ClientEntity_DebugWaypointTrigger(AsuraEntityClass_DebugWaypointTrigger);

    if (pxEntity != NULL) {

        pxEntity->HandleMessage(pxMessage);
    }
    return pxEntity;
}
// match: 0x00E70F40
void Asura_ClientEntity_DebugWaypointTrigger::ProcessCreateMessage(const Asura_Message_DebugWaypoint_Create *pxData, float fTime)
{

    Asura_Mem::Copy(&m_xServerData, pxData, sizeof(Asura_Message_DebugWaypoint_Create));

    SetSkinAndAnimID(m_xServerData.m_uShapeID, m_xServerData.m_uAnimID, 0x10000, Asura_Timers::GetLocalUnscaledTime());
    m_xSkinInstance.AddFlags(6);


    SetPositionAndOrientation(m_xServerData.m_xPosition, m_xServerData.m_xOrientation);

    Asura_Entity::SetEntityActive(m_xServerData.m_bActive);


    m_bReady = true;
}
// match: 0x00E71050
void Asura_ClientEntity_DebugWaypointTrigger::ProcessClientUpdate(const Asura_Message_DebugWaypoint_ClientUpdate *pxData, float fTime)
{
    if (pxData != NULL) {


        m_xServerData.m_uFlags = pxData->GetFlags();

    } else {

        ASURA_ASSERT(false, "received message with no data");
    }
}
// match: 0x00E71160
void Asura_ClientEntity_DebugWaypointTrigger::SendRequestCreateMessage(unsigned int uGuid)
{
    if (uGuid < 1000) {

        ASURA_ASSERTF(0, "Invalid guid for create request (%u)", uGuid);
        return;
    }

    Asura_Message *pxRequestMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENT_REQUESTCREATEMSG, 0, AsuraEntityClass_DebugWaypointTrigger, NULL);
    if (pxRequestMsg != NULL) {

        pxRequestMsg->SetToGuid(uGuid);
        pxRequestMsg->SetFromGuid(Asura_Network::GetClientID());
        Asura_Network::Send(pxRequestMsg, true, true);
    }
}

#include "Teleport/Asura_Teleport_System.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Entity/Intangible/Asura_ServerEntity_Teleporter.h"
#include "Entity/Spawners/Asura_ServerEntity_TeleportDestination.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Core/Asura_Timers.h"
#include "Animation/Asura_Hierarchy.h"
// data: 0x01BF1C30
Asura_Teleport_System::State Asura_Teleport_System::s_eCurrentState = Asura_Teleport_System::UNUSED;
// data: 0x01BF1C2C
Asura_Teleport_System::State Asura_Teleport_System::s_eNewState = Asura_Teleport_System::UNUSED;
// data: 0x01BF1C28
unsigned int Asura_Teleport_System::s_uCurrentFadeColour = 0;
// data: 0x01BF1C24
float Asura_Teleport_System::s_fTimeInState = 0.0f;
// data: 0x01BF1C20
float Asura_Teleport_System::s_fFadeInDuration = 0.0f;
// data: 0x01BF1C1C
float Asura_Teleport_System::s_fFadeOutDuration = 0.0f;
// data: 0x01BF1C18
unsigned int Asura_Teleport_System::s_uTargetFadeColour = 0;
// data: 0x01BF1C34
bool (*Asura_Teleport_System::s_pfnProjectTeleportServerEntity)(const unsigned int, const Asura_Vector_3 &, const Asura_Quat &) = NULL;





















// data: 0x01BF1C48
Asura_TeleportedPlayerData Asura_Teleport_System::s_axTeleportedPlayerData[ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS];












// match: 0x01220110
bool Asura_Teleport_System::ChangeState(Asura_Teleport_System::State eNewState)
{
    if (eNewState == s_eCurrentState) {
        return false;
    } else {
        s_eNewState = eNewState;
        return true;
    }
}















// match: 0x01220160
void Asura_Teleport_System::TeleportClientEntity(const unsigned int uGuidToTeleport, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation)
{
    Asura_ClientEntity_PhysicalObject *pxClient = Asura_ClientEntity_PhysicalObject::FindEntity(uGuidToTeleport);
    if (pxClient != NULL) {
        Asura_Matrix_3x3 xOrientationMatrix;
        xOrientation.ToMatrix(xOrientationMatrix);
        pxClient->TeleportTo(xPosition, xOrientationMatrix);
    }
}














// match: 0x01220240
void Asura_Teleport_System::TeleportServerEntity(const unsigned int uGuidToTeleport, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation)
{
    if (s_pfnProjectTeleportServerEntity != NULL) {
        if (s_pfnProjectTeleportServerEntity(uGuidToTeleport, xPosition, xOrientation)) {
            return;
        }
    }

    Asura_ServerEntity_PhysicalObject *pxServer = Asura_ServerEntity_PhysicalObject::FindEntity(uGuidToTeleport);
    if (pxServer == NULL) {




        ASURA_ASSERTF(false, "Cannot find server-entity %d to teleport.", uGuidToTeleport);
    } else {
        Asura_Matrix_3x3 xOrientationMatrix;
        xOrientation.ToMatrix(xOrientationMatrix);
        pxServer->TeleportTo(xPosition, xOrientationMatrix, true);
    }

}




// match: 0x012203F0
const Asura_TeleportedPlayerData *Asura_Teleport_System::GetPlayerTeleportData(const unsigned int uGuidTeleported)
{
    for (unsigned int u = 0; u < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS; ++u) {
        if (s_axTeleportedPlayerData[u].m_uPlayerGuid == uGuidTeleported) {
            return &s_axTeleportedPlayerData[u];
        }
    }

    return NULL;
}










// match: 0x01220470
void Asura_Teleport_System::BeginPlayerTeleport(const Asura_Message *pxMsg)
{
    const Asura_Message_BeginPlayerTeleport *pxData = static_cast<const Asura_Message_BeginPlayerTeleport *>(pxMsg->GetData());

    if (s_eCurrentState == UNUSED) {
        s_uTargetFadeColour = pxData->GetFadeColour();
        if (s_uTargetFadeColour == 0u) {
            s_fFadeInDuration = 0.0f;
            s_fFadeOutDuration = 0.0f;
        } else {
            s_fFadeInDuration = pxData->GetFadeInDuration();
            s_fFadeOutDuration = pxData->GetFadeOutDuration();
        }

        for (unsigned int u = 0; u < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS; ++u) {
            s_axTeleportedPlayerData[u].m_bValid = pxData->GetDestinationData(u, s_axTeleportedPlayerData[u].m_xPosition, s_axTeleportedPlayerData[u].m_xOrientation);
        }

        if (s_fFadeInDuration == 0.0f) {
            ChangeState(TELEPORTING);
        } else {
            ChangeState(FADE_OUT);
        }
    } else {
















        ASURA_ASSERTF(false, "Unexpected state (%i) to teleport from (msg sent by teleporter %u).", s_eCurrentState, pxMsg->GetFromGuid());
    }
}









// match: 0x012207E0
void Asura_Teleport_System::TeleportPlayers()
{
    if (Asura_Network::IsServer()) {
        for (unsigned int u = 0; u < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS; ++u) {
            if (s_axTeleportedPlayerData[u].m_bValid) {
                const unsigned int uGuidToTeleport = s_axTeleportedPlayerData[u].m_uPlayerGuid;
                const Asura_Vector_3 &xPosition = s_axTeleportedPlayerData[u].m_xPosition;
                const Asura_Quat &xOrientation = s_axTeleportedPlayerData[u].m_xOrientation;

                if (uGuidToTeleport != 999u) {
                    TeleportServerEntity(uGuidToTeleport, xPosition, xOrientation);
                }
            }
        }
    } else {
        for (unsigned int u = 0; u < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS; ++u) {
            if (s_axTeleportedPlayerData[u].m_bValid) {
                const unsigned int uGuidToTeleport = s_axTeleportedPlayerData[u].m_uPlayerGuid;
                const Asura_Vector_3 &xPosition = s_axTeleportedPlayerData[u].m_xPosition;
                const Asura_Quat &xOrientation = s_axTeleportedPlayerData[u].m_xOrientation;

                if (uGuidToTeleport != 999u) {
                    TeleportClientEntity(uGuidToTeleport, xPosition, xOrientation);
                }
            }
        }
    }

    ChangeState(s_fFadeInDuration > 0.0f ? FADE_IN : UNUSED);
}






























// match: 0x012209A0
void Asura_Teleport_System::Initialise()
{
    s_eCurrentState = UNUSED;
    s_eNewState = MAX_STATES;
    s_uCurrentFadeColour = 0xFF000000;
    s_fTimeInState = 0.0f;

    for (unsigned int u = 0; u < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS; ++u) {
        s_axTeleportedPlayerData[u].m_uPlayerGuid = 999u;
    }
}












// match: 0x01220A40
void Asura_Teleport_System::Reset()
{
    Shutdown();
    Initialise();
}












// match: 0x01220A90
void Asura_Teleport_System::Shutdown()
{
}









// match: 0x01220AC0
void Asura_Teleport_System::RegisterPlayerGuid(const unsigned int uIndex, const unsigned int uGuid)
{
    ASURA_ASSERT(uIndex < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS, "Index out of range, increase ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS?");
    if (uIndex < ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS) {
        s_axTeleportedPlayerData[uIndex].m_uPlayerGuid = uGuid;
    }
}













// match: 0x01220B80
void Asura_Teleport_System::TeleportEntity(const unsigned int uGuidToTeleport, const unsigned int uDestinationGuid)
{
    const Asura_ServerEntity_TeleportDestination *pxDestinationEntity = Asura_ServerEntity_TeleportDestination::FindEntity(uDestinationGuid);
    if (pxDestinationEntity == NULL) {


        ASURA_ASSERT(false, "Cannot find destination to teleport to.");
    } else {
        const Asura_Vector_3 &xPosition = pxDestinationEntity->GetPosition();
        Asura_Quat xOrientation = pxDestinationEntity->GetOrientation();
        TeleportServerEntity(uGuidToTeleport, xPosition, xOrientation);
    }

}













// match: 0x01220CD0
void Asura_Teleport_System::Update()
{
    Asura_RGBA xRGBA;

    if (s_eNewState == MAX_STATES) {
        s_fTimeInState += Asura_Timers::GetGameTimeSlice();
    } else {
        s_eCurrentState = s_eNewState;
        s_eNewState = MAX_STATES;
        s_fTimeInState = 0.0f;
    }

    xRGBA.FromUIntARGB(s_uTargetFadeColour);

    float fAlpha;
    switch (s_eCurrentState) {
    case UNUSED: {
        fAlpha = 0.0f;
        break;
    }

    case FADE_OUT: {
        if (s_fTimeInState < s_fFadeInDuration) {
            fAlpha = s_fTimeInState / s_fFadeInDuration;
        } else {
            ChangeState(TELEPORTING);
            fAlpha = 1.0f;
        }
        break;
    }

    case TELEPORTING: {
        TeleportPlayers();
        ChangeState(s_fFadeInDuration == 0.0f ? UNUSED : FADE_IN);
        fAlpha = 1.0f;
        break;
    }

    case FADE_IN: {
        if (s_fTimeInState < s_fFadeInDuration) {
            fAlpha = 1.0f - (s_fTimeInState / s_fFadeInDuration);
        } else {
            ChangeState(UNUSED);
            fAlpha = 0.0f;
        }
        break;
    }

    default: {



































        ASURA_ASSERT(false, "Asura_Teleport_System::Update(): Unexpected state.");
        return;
    }
    }

    xRGBA.m_fA = fAlpha;
    s_uCurrentFadeColour = xRGBA.ToUIntARGB(false);
}











// match: 0x01221110
void Asura_Teleport_System::Render()
{
    switch (s_eCurrentState) {
    case UNUSED: {
        break;
    }

    case FADE_OUT:
    case TELEPORTING:
    case FADE_IN: {
        const float fWidth = static_cast<float>(Asura_Viewport::GetWidth());
        const float fHeight = static_cast<float>(Asura_Viewport::GetHeight());

        Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
        Asura_Render::Overlay.TextureIndex = -1;
        Asura_Render::Overlay.Colour = s_uCurrentFadeColour;

        Asura_Render::Overlay.SetRectXY(0.0f, 0.0f, fWidth, fHeight);
        Asura_Render::Overlay.Render(true);
        break;
    }

    default: {







        ASURA_ASSERT(false, "Asura_Teleport_System::Render(): Unexpected state.");
        break;
    }
    }
}


















// match: 0x01221270
bool Asura_Teleport_System::HandleClientMessages(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case 185:
        BeginPlayerTeleport(pxMessage);
        return true;
    default:
        break;
    }

    return false;
}

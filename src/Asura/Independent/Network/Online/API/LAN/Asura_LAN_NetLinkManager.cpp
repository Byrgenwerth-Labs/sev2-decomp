#include "Network/Online/API/LAN/Asura_LAN_NetLinkManager.h"
#include "Core/Asura_ClassFactory.h"

// data: 0x01BCF5E4
Asura_LAN_NetLinkManager::ASURA_PC_NETLINK_PHASE Asura_LAN_NetLinkManager::s_eNetlinkPhase = ASURA_PC_NETLINK_PHASE_IDLE;

























// data: 0x01BCF5EC
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_NetLinkManager> g_xAsura_AbstractClassFactory_Registration31;





// match: 0x010C9EB0
void Asura_LAN_NetLinkManager::API_UpdateConnecting()
{
    if (GetLevel() == ASURA_NETLINK_BASIC) {

        FinishedPlatformConnecting(true, ASURA_NETLINK_ERROR_FAILED_GENERIC);
    } else {

        switch (s_eNetlinkPhase) {

        case ASURA_PC_NETLINK_PHASE_STARTING:
            {
                if (Platform_UpdateConnecting()) {

                    s_eNetlinkPhase = ASURA_PC_NETLINK_PHASE_IDLE;
                    FinishedPlatformConnecting(true, ASURA_NETLINK_ERROR_FAILED_GENERIC);
                }
            }
            break;

        default:
            {







                ASURA_ASSERT(false, "unexpected connection phase");
                s_eNetlinkPhase = ASURA_PC_NETLINK_PHASE_IDLE;
                FinishedPlatformConnecting(false, ASURA_NETLINK_ERROR_FAILED_GENERIC);
            }
            break;
        }
    }
}

// match: 0x010C9FF0
void Asura_LAN_NetLinkManager::API_UpdateDisconnecting()
{
    if (GetLevel() == ASURA_NETLINK_BASIC) {

        FinishedPlatformDisconnecting();
    } else {

        if (Platform_UpdateDisconnecting()) {

            FinishedPlatformDisconnecting();
        }
    }
}

// match: 0x010CA070
void Asura_LAN_NetLinkManager::API_UpdateConnected()
{
    if (GetLevel() != ASURA_NETLINK_BASIC) {

        Platform_UpdateConnected();
    }
}

// match: 0x010CA0D0
ASURA_NETLINK_ERROR Asura_LAN_NetLinkManager::API_InitiateConnection()
{
    if (GetLevel() == ASURA_NETLINK_BASIC) {

        return ASURA_NETLINK_ERROR_NONE;
    }

    s_eNetlinkPhase = ASURA_PC_NETLINK_PHASE_STARTING;

    if (Platform_InitiateConnection()) {

        return ASURA_NETLINK_ERROR_NONE;
    } else {

        return ASURA_NETLINK_ERROR_FAILED_GENERIC;
    }
}

// match: 0x010CA160
void Asura_LAN_NetLinkManager::API_InitiateDisconnection()
{
    if (GetLevel() == ASURA_NETLINK_BASIC) { // RULE-EXCEPTION: R17, target emits jne +2 / jmp over else for empty if (GetLevel() == ASURA_NETLINK_BASIC)

    } else {

        Platform_InitiateDisconnection();
    }
}

// match: 0x010CA1C0
bool Asura_LAN_NetLinkManager::API_ShouldShowPrompt()
{
    return false;
}

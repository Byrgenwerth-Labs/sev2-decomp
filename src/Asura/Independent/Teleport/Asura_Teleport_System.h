#pragma once

class Asura_Message;
class Asura_Quat;
struct Asura_TeleportedPlayerData;
class Asura_Vector_3;

// pdbx: 0x1093A, 1 bytes
class Asura_Teleport_System {
public:
    enum State {
        UNUSED = 0,
        FADE_OUT = 1,
        TELEPORTING = 2,
        FADE_IN = 3,
        MAX_STATES = 4,
    };
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void RegisterPlayerGuid(const unsigned int uIndex, const unsigned int uGuid);
    static void TeleportEntity(const unsigned int uGuidToTeleport, const unsigned int uDestinationGuid);
    static void Update();
    static void Render();
    static bool HandleClientMessages(const Asura_Message *pxMessage);


































































    // match: 0x014F4910
    static void SetProjectTeleportServerEntityFunction(bool (__cdecl *const pfnProjectTeleportServerEntity)(const unsigned int, const Asura_Vector_3 &, const Asura_Quat &)) { s_pfnProjectTeleportServerEntity = pfnProjectTeleportServerEntity; }

    static const Asura_TeleportedPlayerData *GetPlayerTeleportData(const unsigned int uGuidTeleported);
private:
    static Asura_Teleport_System::State s_eCurrentState;
    static Asura_Teleport_System::State s_eNewState;
    static unsigned int s_uCurrentFadeColour;
    static float s_fTimeInState;
    static float s_fFadeInDuration;
    static float s_fFadeOutDuration;
    static unsigned int s_uTargetFadeColour;
    static Asura_TeleportedPlayerData s_axTeleportedPlayerData[2];
    Asura_Teleport_System();
    Asura_Teleport_System(const Asura_Teleport_System &);
    ~Asura_Teleport_System();
    Asura_Teleport_System &operator=(const Asura_Teleport_System &);
    static bool ChangeState(Asura_Teleport_System::State eNewState);
    static void BeginPlayerTeleport(const Asura_Message *pxMsg);
    static void TeleportServerEntity(const unsigned int uGuidToTeleport, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation);
    static void TeleportClientEntity(const unsigned int uGuidToTeleport, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation);
    static void TeleportPlayers();
    static bool (__cdecl *s_pfnProjectTeleportServerEntity)(const unsigned int, const Asura_Vector_3 &, const Asura_Quat &);
};

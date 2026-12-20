#pragma once

class Asura_Physics_Island;
class Asura_Physics_Ragdoll;
class Asura_Physics_Ragdoll_CollisionObject;
class Asura_Physics_RigidBodyInstance;
class Asura_Physics_ContactCluster;
class Asura_Physics_Solver_Data;
class Asura_Physics_Solver_Body;
class Asura_Physics_Solver_SingleBodyContact;

static const float fHIGH_PENETRATION_THRESHOLD = 0.02f;


















const float fASURA_CONE_TWIST_CONSTRAINT_MIN_SWING_LIMIT = Pi / 128.0f;
const float fASURA_CONE_TWIST_CONSTRAINT_MIN_TWIST_LIMIT = Pi / 128.0f;

class Asura_Physics_Solver {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Begin();
    static void End();
    static void BeginFrame();
    static void EndFrame();
    static void SolveIsland(Asura_Physics_Island *);
    static void SolveRagdoll(Asura_Physics_Ragdoll *);
    static void AddEnvironmentContacts(Asura_Physics_Solver_Data *, Asura_Physics_Ragdoll_CollisionObject *, Asura_Physics_Solver_Body *);
    static void AddEnvironmentContacts(Asura_Physics_Solver_Data *, Asura_Physics_RigidBodyInstance *, Asura_Physics_Solver_Body *, const Asura_Physics_ContactCluster *);
    static void Reference_SolveAllContacts(Asura_Physics_Solver_Data *);
    static void AddContact(Asura_Physics_Solver_SingleBodyContact &, Asura_Physics_Solver_Body *, const Asura_AVector3 &, const Asura_AVector3 &, float);
private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Begin();
    static void Platform_End();
    static void Platform_BeginFrame();
    static void Platform_EndFrame();
    static unsigned char *Platform_GetSolverBuffer();
    static unsigned int Platform_GetSolverBufferSize();
    static bool Platform_SolveAllContacts(Asura_Physics_Solver_Data *);
};

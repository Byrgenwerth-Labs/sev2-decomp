#pragma once

#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_ClassifiedList_System.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "Entity/Asura_Entity_PeriodicClientUpdateList.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Network.h"
#include "Visibility/Asura_Visibility_System.h"

class Asura_Entity;
class Asura_Entity_Client;
class Asura_Entity_PeriodicClientUpdateList;
class Asura_Entity_ProfileData;
class Asura_Entity_Renderable;
class Asura_Entity_Server;
class Asura_FunctionSequencer;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Message;
class Asura_Vector_3;
class ApplyForceMsg_ImpulseData;
template <typename T> class Asura_Classified_List;
template <typename T> class Asura_DynamicBVH;
template <typename T> class Asura_Hashed_List;
template <typename T1, typename T2, typename T3> class Asura_Collection_HashTable;
template <typename T> struct Asura_Default_Hash;

// pdbx: 0x2452C, 1 bytes
class Asura_RecentlyDestroyedEntity;

// pdbx: 0x2AEE, 1 bytes
class Asura_RecentlyDestroyedEntity_System {
public:
    static void UpdateLists();
    static void Reset();
    static void Shutdown();
    static bool HasRecentlyBeenDestroyed(unsigned int uGuid);
    static void AddDestroyedEntity(unsigned int uGuid);
private:
    static void EmptyList(unsigned int uList);
    static Asura_Hashed_List<Asura_RecentlyDestroyedEntity> s_xList[2];
    static float s_fTimer;
    static unsigned int s_uCurList;
};

class Asura_Entity_System {
    friend class Asura_Entity;
public:
    static void Initialise();
    static void Reset();
    static void ResetRecentlyDestroyedSystem();
    static void Shutdown();
    static void InitialiseServerEntitiesFromBlueprints();
    static void PostLoadInitialise();
    static void PostCreateInitialise();
    static void UpdateInactiveClientEntitiesAtEndOfFrame();
    static void BeginUpdate();
    static void Update(const Asura_Classified_List<Asura_Entity_Client> &, const Asura_Classified_List<Asura_Entity_Server> &);
    static void Update();
    static void EndUpdate();
    static void BeginRender();
    static void Render(const Asura_Classified_List<Asura_Entity_Renderable> &);
    static void Render(const Asura_DynamicBVH<Asura_Entity_Renderable> &);
    static void Render();
    static void EndRender();
    static void PruneEntityLists();
    static void DebugRender();
    static const unsigned int uDEBUG_RENDER_AICONTROLLED;
    static const unsigned int uDEBUG_RENDER_ALL;
    static const unsigned int uDEBUG_RENDER_DAMAGEVOLUMES;
    static const unsigned int uDEBUG_RENDER_GS2;
    static const unsigned int uDEBUG_RENDER_RENDERABLES;
    static const unsigned int uDEBUG_RENDER_SPAWNERS;
    static const unsigned int uDEBUG_RENDER_VOLUMETRIGGERS;
    static const unsigned int uDEBUG_RENDER_CLIENT_CONTAINERS;
    static const unsigned int uDEBUG_RENDER_SERVER_CONTAINERS;
    static bool IsDebugRenderingCategory(const unsigned int);
    static void ToggleDebugRenderCategory(const unsigned int);
    static Asura_FunctionSequencer &GetDebugRenderSequence();
    static bool IsOnClientDebugRenderList(const Asura_Entity_Client &);
    static void AddToClientDebugRenderList(Asura_Entity_Client &);
    static void RemoveFromClientDebugRenderList(Asura_Entity_Client &);
    static bool IsOnServerDebugRenderList(const Asura_Entity_Server &);
    static void AddToServerDebugRenderList(Asura_Entity_Server &);
    static void RemoveFromServerDebugRenderList(Asura_Entity_Server &);
    static void GetClientUpdates(bool);
    static void RegisterClientEntity(Asura_Entity *);
    static void RegisterServerEntity(Asura_Entity *, bool);
    static unsigned int GetCreatedByGameGuid();
    static void SetAssignCutsceneFileGuids(bool);
    static bool GetAssignCutsceneFileGuids(bool);
    static void RegisterGameCreatedGuid(unsigned int);
    static bool RegisterUpdateMessage(unsigned short, unsigned short);
    static float GetUpdateHeartbeat(unsigned short, unsigned short);
    static bool DeliverMessageToClientEntity(const Asura_Message *);
    static bool DeliverMessageToServerEntity(const Asura_Message *);
    static bool DeliverMessageToPlayerEntity(const Asura_Message *);
    static bool DeliverMessageToOtherPlayers(const Asura_Message *);
    static bool DeliverMessageToAllPlayers(const Asura_Message *);
    static void SetProjectDeliverMessageToServerEntityFunction(bool (__cdecl *const)(const Asura_Message *));
    static void FindEntityInLOS(const Asura_LOS_InputData *, Asura_LOS_OutputData *);
    template<class TFunctor>
    static void TestEntitiesWithLOSFunctor(const Asura_LOS_InputData *pxInputData, TFunctor &xFunctor);
    static const Asura_DynamicBVH<Asura_Entity_Renderable> &GetLineOfSightBVH();



































































































































































































































































    // match: 0x00E73250
    static void SetNextClientGuid(unsigned int uGuid) { NextClientGuid = uGuid; }
    static Asura_Entity_PeriodicClientUpdateList *GetPeriodicClientUpdateList();
    // match: 0x00E19200
    static bool ShouldRenderClientPosOri() { return s_bRenderClientPosOri; }

    // match: 0x00D6FD30
    static Asura_Hashed_List<Asura_Entity_Server> *GetConstantClientUpdateList() { return &s_xConstantClientUpdateList; }
    static bool IsDestroyingAllEntities();
    static void BeginEntityDestruction();
    static void EndEntityDestruction();
    static int GetNumClientEntitiesUpdating();
    static int GetNumServerEntitiesUpdating();
    static int GetNumRenderableEntities();
    static void SendRequestCreateMessage(const unsigned int, const unsigned short);
    static bool ShouldRenderServerPosOri();

    static void SetRenderingUsesBVH(const bool);
    static bool IsRenderingUsesBVH();
    static bool IsDebugRenderEnabled();
    static void SetDebugRenderEnabled(bool);
    static unsigned int GetPrimitiveRenderCategoryHash();
    static void HandleRadialForceMessage(const Asura_Message *);
    static void ApplyRadialForceMessage(const ApplyForceMsg_ImpulseData &, const Asura_Vector_3 &, unsigned int, unsigned int);
    static void SetHandleRadialForceMessageFunction(void (__cdecl *const)(const Asura_Message *));
    static void SetApplyRadialForceMessageFunction(void (__cdecl *const)(const ApplyForceMsg_ImpulseData &, const Asura_Vector_3 &, unsigned int, unsigned int));
    // match: 0x00DA1490
    static bool HaveDonePostLoadInitialise() { return s_bHaveDonePostLoadInitialise; }
private:
    static bool ClientCreateEntity(const Asura_Message *);
    static bool Project_ClientCreateEntity(const Asura_Message *);
    static void UnhandledDestroyMessage(unsigned int);
    static bool Project_RegisterUpdateMessage(unsigned short, unsigned short);
    static float Project_GetUpdateHeartbeat(unsigned short, unsigned short);
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void AddToDestroyList(Asura_Entity *);
    static void RemoveFromDestroyList(Asura_Entity *);
    static void DestroyAllEntities();
    static void FlushDestroyList();
    static bool ShouldCreateInactiveClientEntity(const Asura_Entity *);
    static bool ConsoleCmd_DeactivateDistantEntities(bool);
    static void LogProfileData(const char *, const Asura_Entity_ProfileData &);
    static bool ConsoleCmd_LogEntityProfiling(bool);
    static bool ConsoleCmd_ToggleOnDebugRenderList(const char *, bool, bool);
    static bool ConsoleCmd_ToggleUnderXHairOnDebugRenderList(const char *, bool, bool);
    static bool s_bAssignGuidsFromCutsceneRange;
    static unsigned int NextGameCreatedGuid;
    static unsigned int NextClientGuid;
    static Asura_Entity_PeriodicClientUpdateList s_xPeriodicClientUpdateList;
    static Asura_Hashed_List<Asura_Entity_Server> s_xConstantClientUpdateList;
    static bool s_bRenderingUsesBVH;
    static Asura_Entity_ProfileData s_xProfileData_ClientEntityUpdate;
    static Asura_Entity_ProfileData s_xProfileData_ClientEntityRender;
    static Asura_Entity_ProfileData s_xProfileData_ServerEntityUpdate;
    static bool s_bUpdateInactiveClientEntitiesAtEndOfFrame;
    static bool s_bCurrentlyDestroyingAllEntities;
    static bool s_bHaveDonePostLoadInitialise;
    static bool s_bRenderServerPosOri;
    static bool s_bRenderClientPosOri;
    static bool s_bDebugRender;
    static unsigned int s_uPrimitiveRenderCategoryHash;
    static Asura_FunctionSequencer s_xDebugRenderFunctionSequencer;
    static Asura_Collection_HashTable<unsigned int,Asura_Entity_Client *,Asura_Default_Hash<unsigned int> > s_xClientDebugRenderableList;
    static Asura_Collection_HashTable<unsigned int,Asura_Entity_Server *,Asura_Default_Hash<unsigned int> > s_xServerDebugRenderableList;
    static bool (__cdecl *s_pfnProjectDeliverMessageToServerEntity)(const Asura_Message *);
    static void (__cdecl *s_pfnProjectHandleRadialForceMessage)(const Asura_Message *);
    static void (__cdecl *s_pfnProjectApplyRadialForceMessage)(const ApplyForceMsg_ImpulseData &, const Asura_Vector_3 &, unsigned int, unsigned int);
};
// match: 0x014F5720
inline Asura_FunctionSequencer &Asura_Entity_System::GetDebugRenderSequence() { return Asura_Entity_System::s_xDebugRenderFunctionSequencer; }
// match: 0x01687180
inline void Asura_Entity_System::SetProjectDeliverMessageToServerEntityFunction(bool (__cdecl *const pfnProjectDeliverMessageToServerEntity)(const Asura_Message *)) { Asura_Entity_System::s_pfnProjectDeliverMessageToServerEntity = pfnProjectDeliverMessageToServerEntity; }
// match: 0x00D6FCA0
inline Asura_Entity_PeriodicClientUpdateList *Asura_Entity_System::GetPeriodicClientUpdateList() { return &Asura_Entity_System::s_xPeriodicClientUpdateList; }
// match: 0x00B4B370
inline bool Asura_Entity_System::IsDestroyingAllEntities() { return Asura_Entity_System::s_bCurrentlyDestroyingAllEntities; }
// match: 0x00E34730
inline bool Asura_Entity_System::ShouldRenderServerPosOri() { return Asura_Entity_System::s_bRenderServerPosOri; }
// match: 0x00D84AB0
inline bool Asura_Entity_System::IsDebugRenderEnabled() { return Asura_Entity_System::s_bDebugRender; }
// match: 0x00D7BED0
inline unsigned int Asura_Entity_System::GetPrimitiveRenderCategoryHash() { return Asura_Entity_System::s_uPrimitiveRenderCategoryHash; }
// match: 0x014E6050
inline void Asura_Entity_System::SetApplyRadialForceMessageFunction(void (__cdecl *const pfnFunction)(const ApplyForceMsg_ImpulseData &, const Asura_Vector_3 &, unsigned int, unsigned int)) { Asura_Entity_System::s_pfnProjectApplyRadialForceMessage = pfnFunction; }



































































// match: 0x00BD6360
template<class TFunctor>
void Asura_Entity_System::TestEntitiesWithLOSFunctor(const Asura_LOS_InputData *pxInputData, TFunctor &xFunctor)
{
    if (pxInputData == NULL) {

        ASURA_ASSERT(false, "LOS, input data is null");
        return;
    }

    ASURA_ASSERT(Asura_Network::IsClient(), "Only valid to test LOS with Functor on clients");
    if (Asura_Network::IsClient()) {

        Asura_Entity_System::GetLineOfSightBVH().TestRay_Functor(*pxInputData, xFunctor);
    }
}

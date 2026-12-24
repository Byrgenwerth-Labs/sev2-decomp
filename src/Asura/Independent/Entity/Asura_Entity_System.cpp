#include "Entity/Asura_Entity_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_SortAndSearch.h"
#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Cutscene/Asura_ClientEntity_CutsceneController.h"
#include "Entity/DynamicLight/Asura_ClientEntity_DynamicLight.h"
#include "Entity/DynamicLight/Asura_ServerEntity_DynamicLight.h"
#include "Entity/Lightshaft/Asura_ServerEntity_Lightshaft.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"
#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"
#include "Entity/Locations/Spline/GamesceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/ParticleGenerator/Asura_ServerEntity_PFX_Effect.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PickupObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PickupObject.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Radial.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_MultiDamageVolume.h"
#include "Entity/Triggers/Asura_ServerEntity_VolumeTrigger.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Player.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Rendering/Asura_Primitive_Render.h"
#include <float.h>
// data: 0x01946DDC
static const wchar_t *const wszASURA_DEACTIVATE_DISTANT_ENTITIES = L"Entity.DeactivateDistantEntities";
// data: 0x01946DE0
static const wchar_t *const wszASURA_DEACTIVATE_ENTITY_DISTANCE = L"Entity.DeactivateDistance";
// data: 0x01946DE4
static const wchar_t *const wszASURA_RENDER_CLIENT_POS_ORI = L"Entity.ClientEntitiesPosOriRender";
// data: 0x01946DE8
static const wchar_t *const wszASURA_RENDER_SERVER_POS_ORI = L"Entity.ServerEntitiesPosOriRender";
// data: 0x01946DEC
static const wchar_t *const wszASURA_RENDER_RENDERING_USES_BVH = L"Entity.RenderingUsesBVH";
// data: 0x01946DF0
static const wchar_t *const wszASURA_LOG_ENTITY_PROFILING = L"Entity.LogEntityProfiling";
// data: 0x01946DF4
static const wchar_t *const wszASURA_TOGGLE_ON_DEBUG_RENDER_LIST = L"Entity.DebugRender.ToggleGuid";
// data: 0x01946DF8
static const wchar_t *const wszASURA_TOGGLE_UNDER_XHAIR_ON_DEBUG_RENDER_LIST = L"ToggleThisForDebugRendering";
// data: 0x01946DFC
static const wchar_t *const wszASURA_ENTITY_ENUMERATE_PROPERTIES = L"Entity.EnumerateProperties";
// data: 0x01946E00
static const wchar_t *const wszASURA_ENTITY_GET_PROPERTY = L"Entity.GetProperty";
// data: 0x01A2D594
static float dvs_fDistToDeactivateEntities = 50.0f;
// data: 0x01BA1140
static Asura_Entity *g_apxDestroyList[16];
// data: 0x01BA1188
static unsigned int g_uDestroyListLen = 0;
// data: 0x01BA118C
static bool g_bExceededMaxListLen = false;
// data: 0x01BA118D
static bool g_bFlushingDestroyList = false;
// data: 0x01BA1190
static unsigned int g_uMessageRecursionCount = 0;
// data: 0x01BA11B7
static bool dbg_bUpdateAllServerEntities = false;
// data: 0x01BA11B9
static bool dbg_bRenderAllEntities = false;
static bool ConsoleCmd_EntityEnumerateProperties(const char *szArg, bool bInterogate, bool bHelp);
static bool ConsoleCmd_EntityGetProperty(const char *szArg, bool bInterogate, bool bHelp);
// data: 0x01BA1130
unsigned int Asura_Entity_System::NextGameCreatedGuid = 0;
// data: 0x01BA1184
unsigned int Asura_Entity_System::NextClientGuid = 0;
// data: 0x01BA1138
bool Asura_Entity_System::s_bUpdateInactiveClientEntitiesAtEndOfFrame = false;
// data: 0x01BA1139
bool Asura_Entity_System::s_bAssignGuidsFromCutsceneRange = false;
// data: 0x01BA118E
bool Asura_Entity_System::s_bCurrentlyDestroyingAllEntities = false;
// data: 0x01BA118F
bool Asura_Entity_System::s_bHaveDonePostLoadInitialise = false;
// data: 0x01BA1194
bool Asura_Entity_System::s_bRenderServerPosOri = false;
// data: 0x01BA1195
bool Asura_Entity_System::s_bRenderClientPosOri = false;
// data: 0x01A2D598
bool Asura_Entity_System::s_bDebugRender = true;
// data: 0x01A2D599
bool Asura_Entity_System::s_bRenderingUsesBVH = true;
// data: 0x01BA1198
unsigned int Asura_Entity_System::s_uPrimitiveRenderCategoryHash = 0;
// data: 0x01BA119C
bool (__cdecl *Asura_Entity_System::s_pfnProjectDeliverMessageToServerEntity)(const Asura_Message *) = NULL;
// data: 0x01BA11A0
void (__cdecl *Asura_Entity_System::s_pfnProjectHandleRadialForceMessage)(const Asura_Message *) = NULL;
// data: 0x01BA11A4
void (__cdecl *Asura_Entity_System::s_pfnProjectApplyRadialForceMessage)(const ApplyForceMsg_ImpulseData &, const Asura_Vector_3 &, unsigned int, unsigned int) = NULL;
// data: 0x01BA1200




































Asura_Entity_ProfileData Asura_Entity_System::s_xProfileData_ClientEntityUpdate("ClientEntityUpdate");
Asura_Entity_ProfileData Asura_Entity_System::s_xProfileData_ClientEntityRender("ClientEntityRender"); // data: 0x01BA1538
Asura_Entity_ProfileData Asura_Entity_System::s_xProfileData_ServerEntityUpdate("ServerEntityUpdate"); // data: 0x01BA1870








// data: 0x01BA11DC
Asura_FunctionSequencer Asura_Entity_System::s_xDebugRenderFunctionSequencer;
Asura_Collection_HashTable<unsigned int, Asura_Entity_Client *, Asura_Default_Hash<unsigned int> > Asura_Entity_System::s_xClientDebugRenderableList(32); // data: 0x01BA1BA8
Asura_Collection_HashTable<unsigned int, Asura_Entity_Server *, Asura_Default_Hash<unsigned int> > Asura_Entity_System::s_xServerDebugRenderableList(32); // data: 0x01BA1BBC









struct Asura_Entity_System_UpdatePolicy {
    // match: 0x00D95A90
    // Asura_Entity_System_UpdatePolicy::CanHandle
    template <class TEntity>

    bool CanHandle(const TEntity &xEntity) const
    {
        return !xEntity.IsDestroyed() && xEntity.IsEntityActive();
    }
    // match: 0x00D95B20
    template <class TEntity> void Handle(TEntity &xEntity)
    {
        xEntity.Update();
    }
};
struct Asura_Entity_System_RenderPolicy {
    // match: 0x00D8DE00
    template <class TEntity>
    bool CanHandle(const TEntity &xEntity) const
    {
        return !xEntity.IsDestroyed() && !xEntity.IsInvisible();
    }
    // match: 0x00D8DEA0
    template <class TEntity> void Handle(TEntity &xEntity)
    {
        xEntity.Render();
    }
};

// match: 0x00D80EF0




static void RenderAIControlledDebugInfo()
{
    Asura_ServerEntity_PhysicalObject::DoRenderAIControlledDebugInfo();

    Asura_ServerEntity_Container::DoRenderAIControlledDebugInfo();

}
// match: 0x00D80F40
static void RenderGS2DebugInfo()
{
    Asura_ServerNode_GS2Node::DoRenderDebugInfo();
    Asura_ServerNode_GS2Spline::DoRenderDebugInfo();
}
// match: 0x00D80F90
static void RenderSpawnersDebugInfo()
{
    Asura_ServerNode_SpawnController::DoRenderDebugInfo();
    Asura_ServerNode_SpawnPoint::DoRenderDebugInfo();
}















template <class TEntity, class THandlePolicy>
class Asura_Entity_System_ProfileDataHandleFunctor {
public:

    // match: 0x00D91C90
    Asura_Entity_System_ProfileDataHandleFunctor(Asura_Entity_ProfileData &xProfileData, THandlePolicy &xHandlePolicy)
        : m_xProfileData(xProfileData), m_xHandlePolicy(xHandlePolicy)
    {
    }
    // match: 0x00D97200
    void operator()(TEntity &xEntity)
    {
        if (m_xHandlePolicy.CanHandle(xEntity))
        {
            m_xProfileData.HandleEntity(xEntity, m_xHandlePolicy);
        }
    }
private:
    Asura_Entity_System_ProfileDataHandleFunctor &operator=(const Asura_Entity_System_ProfileDataHandleFunctor &);
    /* 0x0000 */ Asura_Entity_ProfileData &m_xProfileData;
    /* 0x0004 */ THandlePolicy &m_xHandlePolicy;
};





class Asura_Entity_System_RenderFunctor {
public:
    // match: 0x00D8F590

    void operator()(Asura_Entity_Renderable &xEntity)
    {
        Asura_Entity_System_RenderPolicy xRenderPolicy;

        if (xRenderPolicy.CanHandle(xEntity))
        {
            xRenderPolicy.Handle(xEntity);
        }
    }
};

// data: 0x01BA1BD0

Asura_Hashed_List<Asura_RecentlyDestroyedEntity> Asura_RecentlyDestroyedEntity_System::s_xList[2] =
{
    Asura_Hashed_List<Asura_RecentlyDestroyedEntity>(5),

    Asura_Hashed_List<Asura_RecentlyDestroyedEntity>(5)
};
float Asura_RecentlyDestroyedEntity_System::s_fTimer = 0.0f; // data: 0x01BA1134
unsigned int Asura_RecentlyDestroyedEntity_System::s_uCurList = 0; // data: 0x01BA1180
// match: 0x00D80590
// Asura_RecentlyDestroyedEntity_System::UpdateLists
void Asura_RecentlyDestroyedEntity_System::UpdateLists()
{
    s_fTimer += Asura_Timers::GetFrameTime();
    if (s_fTimer > 5.0f)
    {
        s_fTimer = 0.0f;
        s_uCurList = 1 - s_uCurList;
        EmptyList(s_uCurList);
    }
}
// match: 0x00D80640
void Asura_RecentlyDestroyedEntity_System::Reset()
{
    s_fTimer = 0.0f;
    s_uCurList = 0;
    EmptyList(0);
    s_uCurList = 1;
    EmptyList(1);
    s_uCurList = 0;
}
// match: 0x00D806E0
bool Asura_RecentlyDestroyedEntity_System::HasRecentlyBeenDestroyed(unsigned int uGuid)
{
    if (s_xList[0].FindObject(uGuid, true)) return true;
    if (s_xList[1].FindObject(uGuid, true)) return true;
    return false;
}
// match: 0x00D80760
void Asura_RecentlyDestroyedEntity_System::AddDestroyedEntity(unsigned int uGuid)
{

    if (!s_xList[s_uCurList].FindEntity(uGuid))
    {
        new Asura_RecentlyDestroyedEntity(uGuid);
    }
}
// match: 0x00D808A0
void Asura_RecentlyDestroyedEntity_System::EmptyList(unsigned int uListID)
{
    Asura_Hashed_List_It<Asura_RecentlyDestroyedEntity> xIt(&s_xList[uListID]);
    while (!xIt.Done())
    {
        Asura_RecentlyDestroyedEntity *pxEntry = xIt.GetCurrent();
        xIt.Next();
        delete pxEntry;
    }
}









// data: 0x01BA1BF8
Asura_Entity_PeriodicClientUpdateList Asura_Entity_System::s_xPeriodicClientUpdateList;
Asura_Hashed_List<Asura_Entity_Server> Asura_Entity_System::s_xConstantClientUpdateList(6); // data: 0x01BA1C88


// match: 0x00D80AA0
// Asura_Entity_System::Initialise
void Asura_Entity_System::Initialise()
{
    NextGameCreatedGuid = ASURA_GUID_GAMECREATEDENTITY_START;
    NextClientGuid = ASURA_GUID_UNREGISTERED;




    s_bAssignGuidsFromCutsceneRange = false;




    s_uPrimitiveRenderCategoryHash = Asura_Primitive_Render::RegisterCategory("Entities", true);



    s_xProfileData_ClientEntityUpdate.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
    s_xProfileData_ClientEntityUpdate.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED);
    s_xProfileData_ClientEntityUpdate.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);

    s_xProfileData_ClientEntityRender.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
    s_xProfileData_ClientEntityRender.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED);
    s_xProfileData_ClientEntityRender.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);

    s_xProfileData_ServerEntityUpdate.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
    s_xProfileData_ServerEntityUpdate.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED);
    s_xProfileData_ServerEntityUpdate.AddDVSVariable(Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);

    Asura_CommandConsole::AddCmd(wszASURA_LOG_ENTITY_PROFILING, ConsoleCmd_LogEntityProfiling);



    Asura_CommandConsole::AddVar(wszASURA_RENDER_CLIENT_POS_ORI, &s_bRenderClientPosOri);
    Asura_CommandConsole::AddVar(wszASURA_RENDER_SERVER_POS_ORI, &s_bRenderServerPosOri);


    Asura_CommandConsole::AddVar(wszASURA_RENDER_RENDERING_USES_BVH, &s_bRenderingUsesBVH);

    Asura_CommandConsole::AddCmd(wszASURA_DEACTIVATE_DISTANT_ENTITIES, ConsoleCmd_DeactivateDistantEntities);
    Asura_CommandConsole::AddVar(wszASURA_DEACTIVATE_ENTITY_DISTANCE, &dvs_fDistToDeactivateEntities, 5.0f, 999.9f);









    Asura_CommandConsole::AddCmd(wszASURA_TOGGLE_ON_DEBUG_RENDER_LIST, ConsoleCmd_ToggleOnDebugRenderList);
    Asura_CommandConsole::AddCmd(wszASURA_TOGGLE_UNDER_XHAIR_ON_DEBUG_RENDER_LIST, ConsoleCmd_ToggleUnderXHairOnDebugRenderList);
    Asura_CommandConsole::AddCmd(wszASURA_ENTITY_ENUMERATE_PROPERTIES, ConsoleCmd_EntityEnumerateProperties);
    Asura_CommandConsole::AddCmd(wszASURA_ENTITY_GET_PROPERTY, ConsoleCmd_EntityGetProperty);


    s_bHaveDonePostLoadInitialise = false;

    s_xDebugRenderFunctionSequencer.SetDVSPrefix(L"Entity.DebugRender");

    s_xDebugRenderFunctionSequencer.AddHead(uDEBUG_RENDER_AICONTROLLED, RenderAIControlledDebugInfo, "&RenderAIControlledDebugInfo", "AI Controlled", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_AICONTROLLED, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_ALL, Asura_Entity::DoRenderDebugInfo, "&Asura_Entity::DoRenderDebugInfo", "All", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_ALL, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_DAMAGEVOLUMES, Asura_ServerEntity_MultiDamageVolume::DoRenderDebugInfo, "&Asura_ServerEntity_MultiDamageVolume::DoRenderDebugInfo", "Damage Volumes", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_DAMAGEVOLUMES, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_GS2, RenderGS2DebugInfo, "&RenderGS2DebugInfo", "GS2", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_GS2, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_RENDERABLES, Asura_Entity_Renderable::DoRenderDebugInfo, "&Asura_Entity_Renderable::DoRenderDebugInfo", "Renderables", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_RENDERABLES, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_SPAWNERS, RenderSpawnersDebugInfo, "&RenderSpawnersDebugInfo", "Spawners", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_SPAWNERS, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_VOLUMETRIGGERS, Asura_ServerEntity_VolumeTrigger::DoRenderDebugInfo, "&Asura_ServerEntity_VolumeTrigger::DoRenderDebugInfo", "Volume Triggers", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_VOLUMETRIGGERS, false);


    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_CLIENT_CONTAINERS, Asura_ClientEntity_Container::DoRenderDebugInfo, "&Asura_ClientEntity_Container::DoRenderDebugInfo", "Client Containers", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_CLIENT_CONTAINERS, false);

    s_xDebugRenderFunctionSequencer.AddTail(uDEBUG_RENDER_SERVER_CONTAINERS, Asura_ServerEntity_Container::DoRenderDebugInfo, "&Asura_ServerEntity_Container::DoRenderDebugInfo", "Server Containers", ASURA_CPU_PROFILE__ENGINE_PURPLE);
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uDEBUG_RENDER_SERVER_CONTAINERS, false);


}
// match: 0x00D80FE0
void Asura_Entity_System::Reset()
{
    DestroyAllEntities();

    s_bHaveDonePostLoadInitialise = false;


    Asura_Entity_Renderable::Reset();
    Asura_ServerEntity_PickupObject::Reset();
    Asura_ClientEntity_PickupObject::Reset();
    Asura_ServerEntity_Node::ResetKDTree();

    NextGameCreatedGuid = ASURA_GUID_GAMECREATEDENTITY_START;
    NextClientGuid = ASURA_GUID_UNREGISTERED;







    if (Asura_Network::IsExternalNetworkActive())
    {
        Asura_RecentlyDestroyedEntity_System::Reset();
    }



    s_xPeriodicClientUpdateList.Reset();


    Asura_EntityClass_Registry::ResetRecentGuidLists();

    for (Asura_Hashed_List_Deleter_It<Asura_Entity_Server> xIt(&s_xConstantClientUpdateList); !xIt.Done();)
    {
        xIt.DeleteCurrent();



        Asura_Thread_System::CheckForMainThreadForcedShutDown();
    }






    s_xProfileData_ClientEntityUpdate.Reset();
    s_xProfileData_ClientEntityRender.Reset();
    s_xProfileData_ServerEntityUpdate.Reset();

}
// match: 0x00D81190









void Asura_Entity_System::ResetRecentlyDestroyedSystem()
{

    if (Asura_Network::IsExternalNetworkActive())
    {
        Asura_RecentlyDestroyedEntity_System::Reset();
    }

}
// match: 0x00D811F0
void Asura_Entity_System::Shutdown()
{
    DestroyAllEntities();

    Asura_RecentlyDestroyedEntity_System::Shutdown();


    s_xPeriodicClientUpdateList.Reset();





    s_bHaveDonePostLoadInitialise = false;


    s_xDebugRenderFunctionSequencer.Reset();

}
// match: 0x00D812B0
void Asura_Entity_System::InitialiseServerEntitiesFromBlueprints()
{
    for (Asura_Classified_List_It<Asura_Entity_Server> xServerIter(Asura_Entity_Server::GetList(), true); !xServerIter.Done(); xServerIter.Next())
    {
        xServerIter.GetCurrent()->InitFromBlueprint();



        Asura_Thread_System::CheckForMainThreadForcedShutDown();
    }
}
// match: 0x00D81390
void Asura_Entity_System::PostLoadInitialise()
{
    for (Asura_Classified_List_It<Asura_Entity_Server> xServerIter(Asura_Entity_Server::GetList(), true); !xServerIter.Done(); xServerIter.Next())
    {
        xServerIter.GetCurrent()->PostLoadInitialise();



        Asura_Thread_System::CheckForMainThreadForcedShutDown();
    }
}
// match: 0x00D81490
void Asura_Entity_System::PostCreateInitialise()
{



    ASURA_ASSERT(!s_bHaveDonePostLoadInitialise, "Should only call Asura_Entity_System::PostCreateInitialise once between resets.\nThe registry system will handle anything created after that.");

    for (Asura_Classified_List_It<Asura_Entity_Client> xClientIter(Asura_Entity_Client::GetList(), true); !xClientIter.Done(); xClientIter.Next())
    {
        xClientIter.GetCurrent()->PostCreateInitialise();



        Asura_Thread_System::CheckForMainThreadForcedShutDown();
    }

    s_bHaveDonePostLoadInitialise = true;
}
// match: 0x00D81620

void Asura_Entity_System::UpdateInactiveClientEntitiesAtEndOfFrame()
{
    ASURA_ASSERT(!Asura_Network::IsExternalNetworkActive(), "shouldn't be called for multplayer games");
    s_bUpdateInactiveClientEntitiesAtEndOfFrame = true;
}
// match: 0x00D816D0


void Asura_Entity_System::RegisterClientEntity(Asura_Entity *entity)
{
    ASURA_ASSERT(entity, "Invalid pointer");




    if (entity->m_uGuid == ASURA_GUID_UNREGISTERED)
    {
        entity->m_uGuid = NextClientGuid;
        NextClientGuid = ASURA_GUID_UNREGISTERED;
    }


}
// match: 0x00D817A0
unsigned int Asura_Entity_System::GetCreatedByGameGuid()
{
    return NextGameCreatedGuid++;
}
// match: 0x00D81800
void Asura_Entity_System::RegisterServerEntity(Asura_Entity *entity, bool createdByTools)
{
    ASURA_ASSERT(entity, "Invalid pointer");
    ASURA_ASSERT(entity->m_uGuid==ASURA_GUID_UNREGISTERED, "Already Registered?");
    UNREFERENCED_PARAMETER(createdByTools);








    entity->m_uGuid = GetCreatedByGameGuid();

}
// match: 0x00D81910
void Asura_Entity_System::RegisterGameCreatedGuid(unsigned int guid)
{
    ASURA_ASSERT(guid>=ASURA_GUID_GAMECREATEDENTITY_START, "");
    if (guid >= NextGameCreatedGuid)
    {
        NextGameCreatedGuid = guid + 1;
    }
}








































// match: 0x00D819D0
// stop: relocation CRC: ucIgnore scope 13, ours 12; one more scope before the assert, no PDB block or line entry shows whose (else if gives 484 bytes vs 482)
// Asura_Entity_System::DeliverMessageToClientEntity
bool Asura_Entity_System::DeliverMessageToClientEntity(const Asura_Message *pxMessage)
{
    if (!Asura_Network::ShouldMessageBeHandledOnClient(pxMessage)) { return true; }

    if (Asura_Entity_Client::HasRecentlyBeenDestroyed(pxMessage->From))
    {

        __Asura_OutputToDebugger("not delivering message %s for recently-destroyed %d.\n", Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID()), pxMessage->From);
        return false;
    }
    if (g_uMessageRecursionCount > 20)
    {
        ASURA_ASSERTF(false, "Probable infinite loop in messages sent from GUID %u to GUID %u", pxMessage->From, pxMessage->To);
        return false;
    }
    ++g_uMessageRecursionCount;

    Asura_Entity_Client *pxEntity = Asura_Entity_Client::FindObject(pxMessage->From, false);

    bool bDealtWithMessage = false;
    if (pxEntity)
    {
        if (!pxEntity->IsDestroyed())
        {
            pxEntity->HandleMessage(pxMessage);
        }
        bDealtWithMessage = true;
    }
    else
    {
        const bool bCreationAllowed = !s_bCurrentlyDestroyingAllEntities;

        if (bCreationAllowed)
        {
            NextClientGuid = pxMessage->From;

            if (ClientCreateEntity(pxMessage))
            {
                bDealtWithMessage = true;
            }













            NextClientGuid = ASURA_GUID_UNREGISTERED;
        }
    }

    --g_uMessageRecursionCount;

    return bDealtWithMessage;
}
// match: 0x00D81CE0
bool Asura_Entity_System::DeliverMessageToServerEntity(const Asura_Message *pxMessage)
{
    if (!Asura_Network::IsServer())
    {
        ASURA_ASSERT(0, "hey, we're not server");
        return false;
    }

    if (s_pfnProjectDeliverMessageToServerEntity)
    {
        if (s_pfnProjectDeliverMessageToServerEntity(pxMessage))
        {
            return true;
        }
    }

    Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(pxMessage->To, true);

    if (pxEntity)
    {
        if (g_uMessageRecursionCount > 20)
        {
            ASURA_ASSERTF(false, "Probable infinite loop in messages sent from GUID %u to GUID %u", pxMessage->From, pxMessage->To);
            return false;
        }
        ++g_uMessageRecursionCount;


        const bool bExpectingEventMessage = pxEntity->ExpectingBaseEventMessage(pxMessage->GetMsgID());




        pxEntity->HandleMessage(pxMessage);


        if (bExpectingEventMessage)
        {



            ASURA_ASSERTF(pxEntity->SentBaseEventMessage(), "entity with Guid %d of type %s should have sent message on Activation/Deactivation but didn't", pxEntity->GetGuid(), Asura_Network::GetEntityClassificationDesc(pxEntity->GetClassification()));
        }

        --g_uMessageRecursionCount;

        return true;
    }











    return false;
}
// match: 0x00D82000
bool Asura_Entity_System::DeliverMessageToPlayerEntity(const Asura_Message *pxMessage)
{
    Asura_Entity_Player *pxEntity = Asura_Entity_Player::FindEntity(pxMessage->To);

    if (pxEntity)
    {
        if (g_uMessageRecursionCount > 20)
        {
            ASURA_ASSERTF(false, "Probable infinite loop in messages sent from GUID %u to GUID %u", pxMessage->From, pxMessage->To);
            return false;
        }
        ++g_uMessageRecursionCount;

        pxEntity->HandleMessage(pxMessage);

        --g_uMessageRecursionCount;
        return true;
    }
    else
    {
        ASURA_ASSERT(0, "No player with that ID");
        return false;
    }


}
// match: 0x00D82230
bool Asura_Entity_System::DeliverMessageToOtherPlayers(const Asura_Message *pxMessage)
{

    Asura_Hashed_List_It<Asura_Entity_Player> xIterator(Asura_Entity_Player::GetList());
    while (!xIterator.Done())
    {
        Asura_Entity_Player *pxPlayer = xIterator.GetCurrent();
        xIterator.Next();

        if (pxPlayer->GetGuid() != pxMessage->From)
        {
            if (g_uMessageRecursionCount > 20)
            {
                ASURA_ASSERTF(false, "Probable infinite loop in messages sent from GUID %u to GUID %u", pxMessage->From, pxMessage->To);
                return false;
            }
            ++g_uMessageRecursionCount;

            pxPlayer->HandleMessage(pxMessage);
            --g_uMessageRecursionCount;
        }
    }

    return true;
}
// match: 0x00D82450
bool Asura_Entity_System::DeliverMessageToAllPlayers(const Asura_Message *pxMessage)
{

    Asura_Hashed_List_It<Asura_Entity_Player> xIterator(Asura_Entity_Player::GetList());
    while (!xIterator.Done())
    {
        Asura_Entity_Player *pxPlayer = xIterator.GetCurrent();
        xIterator.Next();

        if (pxPlayer)
        {
            if (g_uMessageRecursionCount > 20)
            {
                ASURA_ASSERTF(false, "Probable infinite loop in messages sent from GUID %u to GUID %u", pxMessage->From, pxMessage->To);
                return false;
            }
            ++g_uMessageRecursionCount;

            pxPlayer->HandleMessage(pxMessage);
            --g_uMessageRecursionCount;
        }
    }

    return true;
}
// match: 0x00D8E8B0
template <class TEntity> void Asura_Entity_System::UpdateEntities(const Asura_Classified_List<TEntity> &xEntityList)
{
    Asura_Entity_System_UpdatePolicy xUpdatePolicy;

    for (Asura_Classified_List_It<TEntity> xIterator(&xEntityList, true); !xIterator.Done(); xIterator.Next())
    {
        TEntity *pxEntity = xIterator.GetCurrent();






        if (xUpdatePolicy.CanHandle(*pxEntity))
        {
            xUpdatePolicy.Handle(*pxEntity);
        }
    }
}

// match: 0x00D82650
// Asura_Entity_ProfileData_GUID::Asura_Entity_ProfileData_GUID












Asura_Entity_ProfileData_GUID::Asura_Entity_ProfileData_GUID(const unsigned int uGuid)
    : m_uGuid(uGuid), m_xStartTicks(0), m_fTimeTaken(0.0f)
{
}


// match: 0x00D826C0
Asura_Entity_ProfileData_GUID::Asura_Entity_ProfileData_GUID(const Asura_Entity_ProfileData_GUID &xOther)
    : m_uGuid(xOther.m_uGuid), m_xStartTicks(xOther.m_xStartTicks), m_fTimeTaken(xOther.m_fTimeTaken)
{
}



// match: 0x00D82730
void Asura_Entity_ProfileData_GUID::BeginTiming()
{
    m_xStartTicks = Asura_Timers::GetCurTicks();
}
// match: 0x00D82790
void Asura_Entity_ProfileData_GUID::EndTiming()
{
    const __int64 xElapsedTicks = Asura_Timers::GetElapsedTicks(m_xStartTicks);

    m_fTimeTaken += Asura_Timers::TicksToSeconds(xElapsedTicks) * 1000.0f;
    m_xStartTicks = 0;
}




// match: 0x00D988F0
template <class TEntity, class THandlePolicy>
bool Asura_Entity_ProfileData_GUID::Handle(TEntity &xEntity, THandlePolicy &xHandlePolicy)
{

    if (xHandlePolicy.CanHandle(xEntity))
    {

        xHandlePolicy.Handle(xEntity);
        return true;
    }
    else
    {
        return false;
    }
}




// match: 0x00D82840
bool Asura_Entity_ProfileData_GUID::UpdateDVS(const char *szDVSVar)
{
    wchar_t wszConsoleVar[256];

    Asura_PrintfToBfr(wszConsoleVar, L"%S", 256, true, szDVSVar);
    Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(wszConsoleVar);

    if (pxVar == NULL)
    {



        Asura_CommandConsole::AddVar(wszConsoleVar, &m_fTimeTaken, FLT_MIN, FLT_MAX).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET).MakeReadOnly();

        return true;
    }
    else
    {

        pxVar->SetData(&m_fTimeTaken);
        return true;
    }
}



// match: 0x00D829A0
void Asura_Entity_ProfileData_GUID::Log() const
{
    __Asura_OutputToDebugger("- GUID %d handling takes %.3fms\n", m_uGuid, m_fTimeTaken);
}














// match: 0x00D82A10
Asura_Entity_ProfileData_Classification::Asura_Entity_ProfileData_Classification(const unsigned short usClassification)
    : m_usClassification(usClassification), m_uNumEntities(0), m_uNumHandled(0), m_xStartTicks(0), m_fTimeTaken(0.0f)
{
}




// match: 0x00D82AC0
Asura_Entity_ProfileData_Classification::Asura_Entity_ProfileData_Classification(const Asura_Entity_ProfileData_Classification &xOther)
    : m_usClassification(xOther.m_usClassification), m_uNumEntities(xOther.m_uNumEntities), m_uNumHandled(xOther.m_uNumHandled), m_xStartTicks(xOther.m_xStartTicks), m_fTimeTaken(xOther.m_fTimeTaken)
{
}



// match: 0x00D82B70
void Asura_Entity_ProfileData_Classification::BeginTiming()
{
    m_xStartTicks = Asura_Timers::GetCurTicks();
}
// match: 0x00D82BD0
void Asura_Entity_ProfileData_Classification::EndTiming()
{
    const __int64 xElapsedTicks = Asura_Timers::GetElapsedTicks(m_xStartTicks);

    m_fTimeTaken += Asura_Timers::TicksToSeconds(xElapsedTicks) * 1000.0f;
    m_xStartTicks = 0;
}




// match: 0x00D95920
template <class TEntity, class THandlePolicy>
bool Asura_Entity_ProfileData_Classification::Handle(TEntity &xEntity, THandlePolicy &xHandlePolicy)
{
    Asura_Entity_ProfileData_GUID xTempGuid(xEntity.GetGuid());
    GuidCollection::Iterator xIterator = m_xGUIDs.InsertReturningIterator(xTempGuid);
    Asura_Entity_ProfileData_GUID &xGuid = xIterator.IsValid() ? xIterator.GetData() : xTempGuid;



    xGuid.BeginTiming();

    bool bSuccess = xGuid.Handle(xEntity, xHandlePolicy);

    if (bSuccess)
    {

        ++m_uNumHandled;
    }

    xGuid.EndTiming();
    return bSuccess;
}







// match: 0x00D82C80
bool Asura_Entity_ProfileData_Classification::UpdateDVS(const char *szSelectedDVSPath, const char *szDVSVar, const DVSType eType)
{
    wchar_t wszConsoleVar[256];

    Asura_PrintfToBfr(wszConsoleVar, L"%S", 256, true, szDVSVar);
    Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(wszConsoleVar);

    if (pxVar == NULL)
    {

        switch (eType)
        {
        case DVS_NUM_ENTITIES:
        {


            Asura_CommandConsole::AddVar(wszConsoleVar, &m_uNumEntities, 0, 0x7FFFFFFF).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET).MakeReadOnly();
            break;
        }

        case DVS_NUM_HANDLED:
        {


            Asura_CommandConsole::AddVar(wszConsoleVar, &m_uNumHandled, 0, 0x7FFFFFFF).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET).MakeReadOnly();
            break;
        }

        case DVS_TIME_TAKEN:
        {


            Asura_CommandConsole::AddVar(wszConsoleVar, &m_fTimeTaken, 0.0f, FLT_MAX).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET).MakeReadOnly();
            break;
        }
        default:
        {

            ASURA_ASSERTF(false, "Unexpected DVS type found %d", eType);
            return false;
        }
        }
    }
    else
    {

        switch (eType)
        {
        case DVS_NUM_ENTITIES:
        {
            pxVar->SetData(&m_uNumEntities);
            break;
        }

        case DVS_NUM_HANDLED:
        {
            pxVar->SetData(&m_uNumHandled);
            break;
        }

        case DVS_TIME_TAKEN:
        {
            pxVar->SetData(&m_fTimeTaken);
            break;
        }

        default:
        {
            ASURA_ASSERTF(false, "Unexpected DVS type found %d", eType);
            return false;
        }
        }
    }


    if (eType == DVS_TIME_TAKEN && Asura_StringUtil::StartsWith(szSelectedDVSPath, szDVSVar, true))
    {

        for (GuidCollection::Iterator xIterator = m_xGUIDs.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
        {
            Asura_Entity_ProfileData_GUID &xGuid = xIterator.GetData();


            char szVarName[256];
            Asura_PrintfToBfr(szVarName, "%s.%d", 256, true, szDVSVar, xGuid.GetGuid());
            xGuid.UpdateDVS(szVarName);
        }
    }
    return true;
}



// match: 0x00D83160
void Asura_Entity_ProfileData_Classification::Log() const
{
    const char *szEntityName = Asura_Network::GetEntityClassificationDesc(m_usClassification);

    __Asura_OutputToDebugger("- \"%s\" => %d/%d handling takes %.3fms\n", szEntityName, m_uNumHandled, m_uNumEntities, m_fTimeTaken);
}








// match: 0x00D83200
// Asura_Entity_ProfileData::Asura_Entity_ProfileData
Asura_Entity_ProfileData::Asura_Entity_ProfileData(const char *szName)
    : m_xClassificationProfiles(), m_xGuidProfiles()
{
    Asura_PrintfToBfr(m_axAsciiDVSStrings[Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES].GetString(), "Entity.%s_NumEntities", 256, true, szName);
    Asura_PrintfToBfr(m_axAsciiDVSStrings[Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED].GetString(), "Entity.%s_NumHandled", 256, true, szName);
    Asura_PrintfToBfr(m_axAsciiDVSStrings[Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN].GetString(), "Entity.%s_TimeTaken", 256, true, szName);
}



// match: 0x00D83320
void Asura_Entity_ProfileData::BeginTiming()
{
    m_xStartTicks = Asura_Timers::GetCurTicks();
}
// match: 0x00D83380
void Asura_Entity_ProfileData::EndTiming()
{
    const __int64 xElapsedTicks = Asura_Timers::GetElapsedTicks(m_xStartTicks);

    m_fTimeTaken = Asura_Timers::TicksToSeconds(xElapsedTicks) * 1000.0f;
}




// match: 0x00D8E1B0
template <class TEntity>
void Asura_Entity_ProfileData::CountEntities(const Asura_Classified_List<TEntity> &xEntityList)
{
    Asura_Entity_ProfileData_Classification *pxClassification = NULL;
    unsigned short usPreviousClassification = 0;
    unsigned int uClassifciationIndex = 0;


    m_xClassificationProfiles.Clear();
    m_uNumEntities = 0;
    m_uNumHandled = 0;


    for (Asura_Classified_List_Const_It<TEntity> xEntityIterator(&xEntityList, true); !xEntityIterator.Done(); xEntityIterator.Next())
    {
        const TEntity *pxEntity = xEntityIterator.GetCurrent();

        if (pxEntity)
        {
            const unsigned short usClassification = pxEntity->GetClassification();


            if (usClassification != usPreviousClassification)
            {
                Asura_Entity_ProfileData_Classification xClassification(usClassification);
                ClassificationProfileCollection::Iterator xClassificationIterator = m_xClassificationProfiles.InsertReturningIterator(usClassification, xClassification);


                if (xClassificationIterator.IsValid())
                {
                    pxClassification = xClassificationIterator.GetDataPointer();
                    ++uClassifciationIndex;
                }
                usPreviousClassification = usClassification;
            }


            if (pxClassification)
            {
                pxClassification->IncreaseCount();
            }
            ++m_uNumEntities;
        }
    }
}






// match: 0x00D8E690
template <class TEntity, class THandlePolicy>
void Asura_Entity_ProfileData::HandleEntities(const Asura_Classified_List<TEntity> &xEntityList, THandlePolicy &xHandlePolicy)
{
    Asura_Entity_ProfileData_Classification *pxClassification = NULL;
    unsigned short usPreviousClassification = 0;

    BeginTiming();

    {
    for (Asura_Classified_List_It<TEntity> xEntityIterator(&xEntityList, true); !xEntityIterator.Done(); xEntityIterator.Next())
    {
        TEntity *pxEntity = xEntityIterator.GetCurrent();

        if (pxEntity)
        {
            const unsigned short usClassification = pxEntity->GetClassification();


            if (usClassification != usPreviousClassification)
            {
                ClassificationProfileCollection::Iterator xClassificationIterator = m_xClassificationProfiles.FindIterator(usClassification);


                if (pxClassification)
                {
                    pxClassification->EndTiming();
                }


                if (xClassificationIterator.IsValid())
                {
                    pxClassification = xClassificationIterator.GetDataPointer();
                    pxClassification->BeginTiming();
                }
                else
                {
                    pxClassification = NULL;
                }


                usPreviousClassification = usClassification;
            }


            if (pxClassification && pxClassification->Handle(*pxEntity, xHandlePolicy))
            {
                ++m_uNumHandled;
            }
        }
    }


    if (pxClassification)
    {
        pxClassification->EndTiming();
    }
    }
    EndTiming();
}






// match: 0x00D8F650
template <class TEntity, class THandlePolicy>
void Asura_Entity_ProfileData::HandleEntities(const Asura_DynamicBVH<TEntity> &xEntityBVH, THandlePolicy &xHandlePolicy)
{
    BeginTiming();
    {
        Asura_Entity_System_ProfileDataHandleFunctor<TEntity, THandlePolicy> xFunctor(*this, xHandlePolicy);

        xEntityBVH.TestVisibility(xFunctor);
    }
    EndTiming();
}



// match: 0x00D99770
// stop: relocation CRC: the CRC is exact with one more scope before the asserts; no PDB block or line entry shows whose
template <class TEntity, class THandlePolicy>
bool Asura_Entity_ProfileData::HandleEntity(TEntity &xEntity, THandlePolicy &xHandlePolicy)
{
    const unsigned short usClassification = xEntity.GetClassification();


    for (ClassificationProfileCollection::Iterator xIterator = m_xClassificationProfiles.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        Asura_Entity_ProfileData_Classification &xClassification = xIterator.GetData();


        if (xClassification.GetClassification() == usClassification)
        {



            xClassification.BeginTiming();

            bool bSuccess = xClassification.Handle(xEntity, xHandlePolicy);

            if (bSuccess)
            {
                ++m_uNumHandled;
            }

            xClassification.EndTiming();


            return bSuccess;
        }
    }


    ASURA_ASSERTF(false, "Failed to find classification %d when handling entity %d", usClassification, xEntity.GetGuid());
    return false;
}



// match: 0x00D83410
bool Asura_Entity_ProfileData::AddDVSVariable(const Asura_Entity_ProfileData_Classification::DVSType eType)
{
    const char *szDVSPrefix = m_axAsciiDVSStrings[eType].GetString();

    wchar_t wszConsoleVar[256];
    Asura_PrintfToBfr(wszConsoleVar, L"%S", 256, true, szDVSPrefix);


    switch (eType)
    {
    case Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES:
    {
        Asura_CommandConsole::AddVar(wszConsoleVar, &m_uNumEntities, 0, 0x7FFFFFFF).MakeReadOnly();
        break;
    }

    case Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED:
    {
        Asura_CommandConsole::AddVar(wszConsoleVar, &m_uNumHandled, 0, 0x7FFFFFFF).MakeReadOnly();
        break;
    }

    case Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN:
    {
        Asura_CommandConsole::AddVar(wszConsoleVar, &m_fTimeTaken, 0.0f, FLT_MAX).MakeReadOnly();
        break;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected DVS type found %d", eType);
        return false;
    }
    }

    return true;
}




// match: 0x00D83650
bool Asura_Entity_ProfileData::UpdateDVS(const char *szSelectedDVSPath, const Asura_Entity_ProfileData_Classification::DVSType eType)
{
    const char *szDVSPrefix = m_axAsciiDVSStrings[eType].GetString();

    if (Asura_StringUtil::StartsWith(szSelectedDVSPath, szDVSPrefix, true))
    {

        for (ClassificationProfileCollection::Iterator xIterator = m_xClassificationProfiles.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
        {
            Asura_Entity_ProfileData_Classification &xClassification = xIterator.GetData();
            const unsigned short usClassification = xClassification.GetClassification();
            const char *szClassificationName = Asura_Network::GetEntityClassificationDesc(usClassification);


            char szVarName[256];
            Asura_PrintfToBfr(szVarName, "%s.%s", 256, true, szDVSPrefix, szClassificationName);


            xClassification.UpdateDVS(szSelectedDVSPath, szVarName, eType);
        }
        return true;
    }
    else
    {

        return false;
    }
}



// match: 0x00D83870
void Asura_Entity_ProfileData::Log(const char *szTitle) const
{
    const unsigned int uNumClassifications = m_xClassificationProfiles.GetSize();

    __Asura_OutputToDebugger("%s - %d classifications %d/%d updating...\n\n", szTitle, uNumClassifications, m_uNumHandled, m_uNumEntities);


    for (ClassificationProfileCollection::ConstIterator xIterator = m_xClassificationProfiles.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        const Asura_Entity_ProfileData_Classification &xClassification = xIterator.GetData();

        xClassification.Log(); }

}
// match: 0x00D839A0
void Asura_Entity_ProfileData::Reset()
{
    m_xClassificationProfiles.Clear();
    m_xGuidProfiles.Clear();
}
// match: 0x00D83A00


void Asura_Entity_System::BeginUpdate()
{

    Asura_StaticMessage_System::Update();


    if (Asura_DebugVariableSystem::IsOpen())
    {
        const Asura_Classified_List<Asura_Entity_Client> *pxClientList = Asura_Entity_Client::GetList();
        const Asura_Classified_List<Asura_Entity_Server> *pxServerList = Asura_Entity_Server::GetList();

        s_xProfileData_ClientEntityUpdate.CountEntities(*pxClientList);
        s_xProfileData_ServerEntityUpdate.CountEntities(*pxServerList);
    }

}
// match: 0x00D83AD0

void Asura_Entity_System::Update(const Asura_Classified_List<Asura_Entity_Client> &xClientList, const Asura_Classified_List<Asura_Entity_Server> &xServerList)
{

    if (Asura_Network::IsServer())
    {

        if (Asura_DebugVariableSystem::IsOpen())
        {
            Asura_Entity_System_UpdatePolicy xUpdatePolicy;

            s_xProfileData_ServerEntityUpdate.HandleEntities(xServerList, xUpdatePolicy);
        }
        else
        {

            UpdateEntities(xServerList);
        }
    }




    if (Asura_DebugVariableSystem::IsOpen())
    {
        Asura_Entity_System_UpdatePolicy xUpdatePolicy;

        s_xProfileData_ClientEntityUpdate.HandleEntities(xClientList, xUpdatePolicy);
    }
    else
    {

        UpdateEntities(xClientList);
    }










    if (Asura_DebugVariableSystem::IsOpen())
    {
        const wchar_t *wszDVSCommand = Asura_DebugVariableSystem::GetSelectedPath();


        char szDVSCommand[256];
        Asura_PrintfToBfr(szDVSCommand, "%S", 256, true, wszDVSCommand);


        s_xProfileData_ClientEntityUpdate.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
        s_xProfileData_ClientEntityUpdate.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED);
        s_xProfileData_ClientEntityUpdate.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);

        s_xProfileData_ServerEntityUpdate.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
        s_xProfileData_ServerEntityUpdate.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED);
        s_xProfileData_ServerEntityUpdate.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);
    }

}
// match: 0x00D83D40
void Asura_Entity_System::EndUpdate()
{

    PruneEntityLists();




    if (Asura_Network::IsExternalNetworkActive())
    {
        Asura_RecentlyDestroyedEntity_System::UpdateLists();
    }










    for (Asura_Hashed_List_It<Asura_ClientEntity_DynamicLight> xIt(Asura_ClientEntity_DynamicLight::GetList()); !xIt.Done(); xIt.Next())
    {
        xIt.GetCurrent()->UpdatePositionAfterEntityUpdate();
    }
}
// match: 0x00D83E70

void Asura_Entity_System::Update()
{
    Asura_CPUProfile_Renderer::SetName(ASURA_CPU_PROFILE__ENGINE_BLUE, "Entity Updates"); Asura_CPUProfile_Renderer::StartProfile(ASURA_CPU_PROFILE__ENGINE_BLUE);
    Asura_Classified_List<Asura_Entity_Client> &xClientList = Asura_Entity_Client::s_xUpdateableList;


    const Asura_Classified_List<Asura_Entity_Server> *pxServerList = dbg_bUpdateAllServerEntities ? Asura_Entity_Server::GetList() : &Asura_Entity_Server::s_xUpdateableList;


    BeginUpdate();
    Update(xClientList, *pxServerList);
    EndUpdate();
    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_BLUE);
}
// match: 0x00D83F40









void Asura_Entity_System::PruneEntityLists()
{
    FlushDestroyList();
}
// match: 0x00D83F90


void Asura_Entity_System::GetClientUpdates(bool bSendingThisFrame)
{
    if (bSendingThisFrame)
    {
        s_xPeriodicClientUpdateList.FinishClientUpdates();
    }
    else
    {
        s_xPeriodicClientUpdateList.DoSomeClientUpdates();
    }

    for (Asura_Hashed_List_It<Asura_Entity_Server> xIt(&s_xConstantClientUpdateList); !xIt.Done(); xIt.Next())
    {
        if (!xIt()->IsDestroyed())
        {
            xIt()->MakeClientUpdateMessage();
        }
    }


    if (s_bUpdateInactiveClientEntitiesAtEndOfFrame)
    {
        s_bUpdateInactiveClientEntitiesAtEndOfFrame = false;
        for (Asura_Classified_List_It<Asura_Entity_Server> xServerIter(Asura_Entity_Server::GetList(), false);
             !xServerIter.Done();
             xServerIter.Next())
        {
            Asura_Entity_Server *pxEntity = xServerIter.GetCurrent();



            if (pxEntity->HasClientEntities() && !pxEntity->IsEntityActive() && pxEntity->m_bShouldAddToClientUpdateListWhenActivated && ShouldCreateInactiveClientEntity(pxEntity))
            {

                Asura_Entity_Client *pxClientEntity = Asura_Entity_Client::FindEntity(pxEntity->GetGuid(), true);
                if (pxClientEntity == NULL)
                {
                    pxEntity->MakeClientUpdateMessage();
                    pxClientEntity = Asura_Entity_Client::FindEntity(pxEntity->GetGuid(), true);
                    ASURA_ASSERT(pxClientEntity, "client update message didn't result in entity being created"); }


                if (pxClientEntity)
                {
                    pxClientEntity->SetEntityActive(false);
                }
            }
        }
    }






}
// match: 0x00D842A0



bool Asura_Entity_System::ShouldCreateInactiveClientEntity(const Asura_Entity *pxEntity)
{
    if (pxEntity->GetClassification() == AsuraEntityClass_Objective)
    {




        return false;
    }
    return true;
}
// match: 0x00D84300


void Asura_Entity_System::BeginRender()
{
    Asura_CPUProfile_Renderer::SetName(ASURA_CPU_PROFILE__ENGINE_MAGENTA, "Entity Render"); Asura_CPUProfile_Renderer::StartProfile(ASURA_CPU_PROFILE__ENGINE_MAGENTA);

    Platform_BeginRender();


    if (Asura_DebugVariableSystem::IsOpen())
    {
        const Asura_Classified_List<Asura_Entity_Renderable> *pxList = Asura_Entity_Renderable::GetList();

        s_xProfileData_ClientEntityRender.CountEntities(*pxList);
    }


}
// match: 0x00D843D0
void Asura_Entity_System::Render(const Asura_DynamicBVH<Asura_Entity_Renderable> &xBVH)
{
    Asura_Entity_System_RenderFunctor xFunctor;


    xBVH.TestVisibility(xFunctor);
}
// match: 0x00D84460
void Asura_Entity_System::Render(const Asura_Classified_List<Asura_Entity_Renderable> &xList)
{
    Asura_Entity_System_RenderPolicy xRenderPolicy;
    Asura_Classified_List_It<Asura_Entity_Renderable> xIt(&xList, true);


    while (!xIt.Done())
    {
        Asura_Entity_Renderable *pxEntity = xIt.GetCurrent();
        xIt.Next();

        if (xRenderPolicy.CanHandle(*pxEntity))
        {
            xRenderPolicy.Handle(*pxEntity);
        }
    }
}
// match: 0x00D84570
void Asura_Entity_System::EndRender()
{
    Platform_EndRender();

    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_MAGENTA);
}
// match: 0x00D845D0

void Asura_Entity_System::Render()
{


    const Asura_Classified_List<Asura_Entity_Renderable> *pxList = dbg_bRenderAllEntities ? Asura_Entity_Renderable::GetList() : (s_bRenderingUsesBVH ? NULL : Asura_Entity_Renderable::GetRenderableList());


    BeginRender();




    if (Asura_DebugVariableSystem::IsOpen())
    {
        Asura_Entity_System_RenderPolicy xRenderPolicy;
        const wchar_t *wszDVSCommand = Asura_DebugVariableSystem::GetSelectedPath();

        char szDVSCommand[256];

        if (pxList == NULL)
        {
            const Asura_DynamicBVH<Asura_Entity_Renderable> &xBVH = Asura_Entity_Renderable::GetRenderableBVH();

            s_xProfileData_ClientEntityRender.HandleEntities(xBVH, xRenderPolicy);
        }
        else
        {
            s_xProfileData_ClientEntityRender.HandleEntities(*pxList, xRenderPolicy);
        }


        Asura_PrintfToBfr(szDVSCommand, "%S", 256, true, wszDVSCommand);


        s_xProfileData_ClientEntityRender.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
        s_xProfileData_ClientEntityRender.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_HANDLED);
        s_xProfileData_ClientEntityRender.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);
    }
    else
    {



        if (pxList == NULL)
        {
            const Asura_DynamicBVH<Asura_Entity_Renderable> &xBVH = Asura_Entity_Renderable::GetRenderableBVH();

            Render(xBVH);
        }
        else
        {
            Render(*pxList);
        }
    }



    if (Asura_DebugVariableSystem::IsOpen())
    {
        const wchar_t *wszDVSCommand = Asura_DebugVariableSystem::GetSelectedPath();


        char szDVSCommand[256];
        Asura_PrintfToBfr(szDVSCommand, "%S", 256, true, wszDVSCommand);


        s_xProfileData_ClientEntityRender.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_TIME_TAKEN);
        s_xProfileData_ClientEntityRender.UpdateDVS(szDVSCommand, Asura_Entity_ProfileData_Classification::DVS_NUM_ENTITIES);
    }


    EndRender();
}

// match: 0x00D848A0
void Asura_Entity_System::DebugRender()
{
    if (!IsDebugRenderEnabled()) return;

    Asura_CPUProfile_Renderer::SetName(ASURA_CPU_PROFILE__ENGINE_ORANGE, "Debug"); Asura_CPUProfile_Renderer::StartProfile(ASURA_CPU_PROFILE__ENGINE_ORANGE);

    Asura_Primitive_Render::SetRenderParams(0.0f, GetPrimitiveRenderCategoryHash(), true);


    for (Asura_Collection_HashTable<unsigned int, Asura_Entity_Client *, Asura_Default_Hash<unsigned int> >::Iterator xIt = s_xClientDebugRenderableList.BeginIteration();
         xIt.IsIterating();
         xIt.Next())
    {
        Asura_Entity_Client *pxEntity = xIt.GetData();
        if (!pxEntity->IsDestroyed())
        {
            pxEntity->RenderDebugInfo();
        }
    }


    for (Asura_Collection_HashTable<unsigned int, Asura_Entity_Server *, Asura_Default_Hash<unsigned int> >::Iterator xIt = s_xServerDebugRenderableList.BeginIteration();
         xIt.IsIterating();
         xIt.Next())
    {
        Asura_Entity_Server *pxEntity = xIt.GetData();
        if (!pxEntity->IsDestroyed())
        {
            pxEntity->RenderDebugInfo();
        }
    }

    s_xDebugRenderFunctionSequencer.Execute();

    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_ORANGE);
}
// match: 0x00D84AF0
bool Asura_Entity_System::IsDebugRenderingCategory(const unsigned int uCategoryHashID)
{
    return s_xDebugRenderFunctionSequencer.IsFunctionEnabled(uCategoryHashID);
}
// match: 0x00D84B40
void Asura_Entity_System::ToggleDebugRenderCategory(const unsigned int uCategoryHashID)
{
    s_xDebugRenderFunctionSequencer.SetFunctionEnabled(uCategoryHashID, !IsDebugRenderingCategory(uCategoryHashID));
}
// match: 0x00D84BB0
bool Asura_Entity_System::IsOnClientDebugRenderList(const Asura_Entity_Client &xEntity)
{
    return s_xClientDebugRenderableList.Contains(xEntity.GetGuid());
}
// match: 0x00D84C20
void Asura_Entity_System::AddToClientDebugRenderList(Asura_Entity_Client &xEntity)
{
    s_xClientDebugRenderableList.Insert(xEntity.GetGuid(), &xEntity);
}
// match: 0x00D84C90
void Asura_Entity_System::RemoveFromClientDebugRenderList(Asura_Entity_Client &xEntity)
{
    s_xClientDebugRenderableList.Erase(xEntity.GetGuid());
}
// match: 0x00D84D00
bool Asura_Entity_System::IsOnServerDebugRenderList(const Asura_Entity_Server &xEntity)
{
    return s_xServerDebugRenderableList.Contains(xEntity.GetGuid());
}
// match: 0x00D84D60
void Asura_Entity_System::AddToServerDebugRenderList(Asura_Entity_Server &xEntity)
{
    s_xServerDebugRenderableList.Insert(xEntity.GetGuid(), &xEntity);
}
// match: 0x00D84DC0
void Asura_Entity_System::RemoveFromServerDebugRenderList(Asura_Entity_Server &xEntity)
{
    s_xServerDebugRenderableList.Erase(xEntity.GetGuid());
}
// match: 0x00D84E20


void Asura_Entity_System::FindEntityInLOS(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData)
{


    if (!pxInputData || !pxOutputData)
    {
        ASURA_ASSERT(0, "LOS, input or output data is null");
        return;
    }

    const unsigned int uIgnore = pxInputData->m_uEntityToIgnore;

    if (Asura_Network::IsClient())
    {








        Asura_LOS_OutputData xNewOutput(*pxOutputData);

        Asura_Entity_Renderable::GetLineOfSightBVH().TestRay(*pxInputData, xNewOutput);

        *pxOutputData = xNewOutput;
    }
    else
    {
    for (Asura_Hashed_List_It<Asura_ServerEntity_PhysicalObject> xIt(Asura_ServerEntity_PhysicalObject::GetList()); !xIt.Done(); xIt.Next())
    {
        const Asura_ServerEntity_PhysicalObject *pxPO = xIt.GetCurrent();

        if (pxPO->IsDestroyed()) continue;


        if (!pxPO->IsEntityActive()) continue;

        if (uIgnore != 0 && (pxPO->GetGuid() == uIgnore || pxPO->GetParentGuid() == uIgnore)) continue;

        pxPO->LOSTest(pxInputData, pxOutputData);
    }
    }
}
// match: 0x00D851A0
const Asura_DynamicBVH<Asura_Entity_Renderable> &Asura_Entity_System::GetLineOfSightBVH()
{
    return Asura_Entity_Renderable::GetLineOfSightBVH();
}
// match: 0x00D851F0
// stop: relocation CRC: ucIgnore scopes 46 and 68, ours 45 and 65; some case bodies are braced, no PDB block or line entry shows which
bool Asura_Entity_System::ClientCreateEntity(const Asura_Message *pxMessage) {

    if (Asura_Network::IsServer() && !Asura_Network::IsExternalNetworkActive())
    {


        if (pxMessage->GetMsgID() == ASURA_MSG_DEACTIVATE)
        {






            if (pxMessage->GetEntityClassification() != AsuraEntityClass_LookAtTrigger && pxMessage->GetEntityClassification() != AsuraEntityClass_CutsceneController)
            {

                ASURA_ASSERTF(false, "client entity of type %s with Guid %d received deactivate message when it doesn't exist", Asura_Network::GetEntityClassificationDesc(pxMessage->GetEntityClassification()), pxMessage->GetToGuid());
            }
        }
    }



    if (Asura_EntityClass_Registry::CreateClientEntityFromMessage(pxMessage))
    {
        return true;
    }




    if (!Project_ClientCreateEntity(pxMessage))
    {


        switch (pxMessage->GetMsgID())
        {
        case ASURA_MSG_CLIENTUPDATE: case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED1: case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED:
        {


            const unsigned short usClassification = pxMessage->GetEntityClassification();
            switch (usClassification)
            {
            default:
                break;




            case AsuraEntityClass_LookAtTrigger:
            case AsuraEntityClass_DebugWaypointTrigger:
            case AsuraEntityClass_Container:


                SendRequestCreateMessage(pxMessage->GetFromGuid(), usClassification);
                return true;

            }
            break;
        }
        default:
            break;
        }



        switch (pxMessage->GetMsgID())
        {
        case ASURA_MSG_ACTIVATE:
        case ASURA_MSG_DEACTIVATE:

            if (pxMessage->GetEntityClassification() == AsuraEntityClass_PFX_Effect || pxMessage->GetEntityClassification() == AsuraEntityClass_ParticleGenerator)
            {


                break;
            }







        default:
        {
            char acGuidFrom[32]; char acGuidTo[32]; const char *szGuidTo = NULL;
            const char *szGuidFrom = NULL;
            const char *szMsgID = NULL;
            Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID(), &szMsgID);
            Asura_Network::GetGuidDesc(pxMessage->GetToGuid(), &szGuidTo);
            Asura_Network::GetGuidDesc(pxMessage->GetFromGuid(), &szGuidFrom);
            if (szGuidFrom == NULL)
            {
                Asura_PrintfToBfr(acGuidFrom, "%u", 32, true, pxMessage->GetFromGuid());
                szGuidFrom = acGuidFrom;
            }
            if (szGuidTo == NULL)
            {
                Asura_PrintfToBfr(acGuidTo, "%u", 32, true, pxMessage->GetToGuid());
                szGuidTo = acGuidTo;
            }
            ASURA_ASSERTF(false, "Cannot create client-entity with this message, Try sending an Activate message to the entity first? (To: %s From: %s ID:%s)", szGuidTo, szGuidFrom, szMsgID);



            return false;
        }

        case ASURA_MSG_CLIENTUPDATE:
        case ASURA_MSG_CLIENTCREATE:
        {
            bool bSuccess = Asura_EntityClass_Registry::CreateClientEntityFromMessage(pxMessage);

            if (!bSuccess)
            {
                return false;
            }

        }
            break;
        case ASURA_MSG_DESTRUCT:

            UnhandledDestroyMessage(pxMessage->From);

            break;




        case ASURA_MSG_HIDE:
        case ASURA_MSG_UNHIDE:

            break;

        case ASURA_MSG_CUTSCENECONTROLLER_PROFILE_CUTSCENE:
        case ASURA_MSG_CUTSCENECONTROLLER_ACTIVATE:
        {
            Asura_ClientEntity_CutsceneController *pxCutscene = new Asura_ClientEntity_CutsceneController(AsuraEntityClass_CutsceneController);
            if (pxCutscene)
            {
                pxCutscene->HandleMessage(pxMessage);
            }
            break;
        }
        case ASURA_MSG_CUTSCENECONTROLLER_UPDATEEVENTSTATE:
            break;
        }
    }


    else
    {
        ASURA_ASSERT(pxMessage->GetMsgID() != ASURA_MSG_DESTRUCT, "Asura destruct message shouldn't be handled by project code"); }

    return true;
}















// match: 0x00D85960
bool Asura_Entity_System::RegisterUpdateMessage(unsigned short usMsgID, unsigned short usEntityClassification)
{

    if (Asura_EntityClass_Registry::RegisterFieldsForUpdateMessage(usMsgID, usEntityClassification))
    {
        return true;
    }

    if (!Project_RegisterUpdateMessage(usMsgID, usEntityClassification))
    {

        if (usEntityClassification == AsuraEntityClass_Container)
        {
            switch (usMsgID)
            {
            case ASURA_MSG_CLIENTUPDATE:
                Asura_Message_Container_ClientUpdate::RegisterFields(usMsgID, usEntityClassification);
                return true;

            case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED1:
                Asura_Message_Container_ClientUpdate_Extended1::RegisterFields(usMsgID, usEntityClassification);
                return true;

            case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED:
                Asura_Message_Container_ClientUpdate_Extended::RegisterFields(usMsgID, usEntityClassification);
                return true;
            }
        }






        switch (usMsgID)
        {
        case ASURA_MSG_CLIENTUPDATE:
        {

            switch (usEntityClassification)
            {
            case AsuraEntityClass_Lift:
            {
                Asura_Message_PhysicalObject_ClientUpdate::RegisterFields(usMsgID, usEntityClassification);
                break;
            }

            case AsuraEntityClass_PhysicsObject:
            {
                Asura_Message_PhysicalObject_ClientUpdate::RegisterFields(usMsgID, usEntityClassification);
                break;
            }


            case AsuraEntityClass_DebugWaypointTrigger:
            {
                Asura_Message_DebugWaypoint_ClientUpdate::RegisterFields(usMsgID, usEntityClassification);
                break;
            }


            default:
            {

                return false;
            }
            }

            break;
        }





        default:
        {
            return false;
        }
        }
    }
    return true;
}
// match: 0x00D85B40














float Asura_Entity_System::GetUpdateHeartbeat(unsigned short usMsgID, unsigned short usEntityClassification)
{
    float fHeartbeat = Project_GetUpdateHeartbeat(usMsgID, usEntityClassification);
    if (fHeartbeat == 0.0f)
    {

        fHeartbeat = 5.0f;
    }
    return fHeartbeat;
}
// match: 0x00D85BD0



void Asura_Entity_System::AddToDestroyList(Asura_Entity *pxEntity)
{
    if (g_uDestroyListLen >= 16)
    {
        g_bExceededMaxListLen = true;

        return;
    }
    g_apxDestroyList[g_uDestroyListLen++] = pxEntity;

}
// match: 0x00D85C40
void Asura_Entity_System::RemoveFromDestroyList(Asura_Entity *pxEntity)
{
    if (!g_bFlushingDestroyList && !g_bExceededMaxListLen)
    {
        for (unsigned int u = 0; u < g_uDestroyListLen; u++)
        {
            if (pxEntity == g_apxDestroyList[u])
            {
                g_apxDestroyList[u] = g_apxDestroyList[--g_uDestroyListLen];
                return;
            }
        }
    }
}
// match: 0x00D85D00
void Asura_Entity_System::FlushDestroyList()
{
    g_bFlushingDestroyList = true;

    if (g_bExceededMaxListLen)
    {
        g_bExceededMaxListLen = false;




        for (Asura_Classified_List_It<Asura_Entity_Server> xIt(Asura_Entity_Server::GetList(), false); !xIt.Done(); xIt.Next())
        {
            Asura_Entity_Server *pxCur = xIt.GetCurrent();
            if (pxCur->IsDestroyed())
            {
                pxCur->PreDestructionShutdown();
            }
        }
        for (Asura_Classified_List_It<Asura_Entity_Client> xIt(Asura_Entity_Client::GetList(), false); !xIt.Done(); xIt.Next())
        {
            Asura_Entity_Client *pxCur = xIt.GetCurrent();
            if (pxCur->IsDestroyed())
            {
                pxCur->PreDestructionShutdown();
            }
        }


        Asura_Classified_List_It<Asura_Entity_Server> xServerIt(Asura_Entity_Server::GetList(), false);
        while (!xServerIt.Done())
        {
            Asura_Entity_Server *pxCur = xServerIt.GetCurrent();
            xServerIt.Next();
            if (pxCur->IsDestroyed())
            {
                if (!pxCur->HasBeenShutdown())
                {
                    pxCur->PreDestructionShutdown();
                }
                delete pxCur;
            }
        }
        Asura_Classified_List_It<Asura_Entity_Client> xClientIt(Asura_Entity_Client::GetList(), false);
        while (!xClientIt.Done())
        {
            Asura_Entity_Client *pxCur = xClientIt.GetCurrent();
            xClientIt.Next();
            if (pxCur->IsDestroyed())
            {
                if (!pxCur->HasBeenShutdown())
                {
                    pxCur->PreDestructionShutdown();
                }
                delete pxCur;
            }
        }

    }
    else
    {

        unsigned int uDestroyListLen = g_uDestroyListLen;
        while (uDestroyListLen != 0)
        {
            --uDestroyListLen;
            g_apxDestroyList[uDestroyListLen]->PreDestructionShutdown();
        }





        while (g_uDestroyListLen != 0)
        {
            --g_uDestroyListLen;
            if (!g_apxDestroyList[g_uDestroyListLen]->HasBeenShutdown())
            {
                g_apxDestroyList[g_uDestroyListLen]->PreDestructionShutdown();
            }
            delete g_apxDestroyList[g_uDestroyListLen];
        }
    }

    g_uDestroyListLen = 0;
    g_bFlushingDestroyList = false;
}
// match: 0x00D86320
void Asura_Entity_System::BeginEntityDestruction()
{
    s_bCurrentlyDestroyingAllEntities = true;
}
// match: 0x00D86360
void Asura_Entity_System::EndEntityDestruction()
{
    s_bCurrentlyDestroyingAllEntities = false;
}
// match: 0x00D863A0
void Asura_Entity_System::DestroyAllEntities()
{
    BeginEntityDestruction();

    Asura_Physics_Broadphase_System::Reset();

    FlushDestroyList();






























    Asura_Entity_Client::DestroyAllEntities();
    Asura_Entity_Server::DestroyAllEntities();



    if (Asura_Network::IsServer())
    {
        ASURA_ASSERT(Asura_Entity_Server::GetUpdateableList()->GetNumEntries() == 0, "Server entities remain in updateable list after DestroyAllEntities"); }

    if (Asura_Network::IsClient())
    {
        ASURA_ASSERT(Asura_Entity_Client::GetUpdateableList()->GetNumEntries() == 0, "Client entities remain in updateable list after DestroyAllEntities"); }


    {
        Asura_Classified_List_It<Asura_Entity_Renderable> xRenderIt(Asura_Entity_Renderable::GetRenderableList(), false);

        ASURA_ASSERT(xRenderIt.Done(), "Entities remain in renderable list after DestroyAllEntities");



















    }



    Asura_Network::ResetPlayerStatus();








    EndEntityDestruction();
}
// match: 0x00D867E0
void Asura_Entity_System::UnhandledDestroyMessage(unsigned int uGuid)
{



    if (Asura_Network::IsExternalNetworkActive())
    {
        Asura_RecentlyDestroyedEntity_System::AddDestroyedEntity(uGuid);
    }

}




















































































































































































































































































































// match: 0x00D86840
void Asura_Entity_System::SendRequestCreateMessage(const unsigned int uEntityGuid, const unsigned short usEntityClassification)
{
    if (uEntityGuid < ASURA_GUID_CLIENT_START)
    {
        ASURA_ASSERTF(false, "Invalid guid for create request (%u)", uEntityGuid);
        return;
    }

    Asura_Message *pxRequestMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENT_REQUESTCREATEMSG, 0, usEntityClassification, NULL);
    if (pxRequestMsg)
    {
        pxRequestMsg->SetToGuid(uEntityGuid);
        pxRequestMsg->SetFromGuid(Asura_Network::GetClientID());
        Asura_Network::Send(pxRequestMsg, true, true); }

}





























// match: 0x00D8FAE0
template <class TEntity>
unsigned int Asura_Entity_System::DeactivateDistantEntities(const Asura_Vector_3 &xCameraPos, const float fDistSquared, const Asura_Hashed_List<TEntity> *pxList)
{
    unsigned int uNumDeactivated = 0;

    for (Asura_Hashed_List_It<TEntity> xIterator(pxList); !xIterator.Done(); xIterator.Next())
    {
        TEntity *pxEntity = xIterator.GetCurrent();

        if (pxEntity && pxEntity->IsEntityActive())
        {
            const float fEntityDistanceSquared = pxEntity->CalculateSquaredDistanceTo(xCameraPos);

            if (fEntityDistanceSquared > fDistSquared)
            {
                pxEntity->SetEntityActive(false);
                ++uNumDeactivated;
            }
        }
    }

    return uNumDeactivated;
}
// match: 0x00D86970
bool Asura_Entity_System::ConsoleCmd_DeactivateDistantEntities(bool bHelp)
{
    if (bHelp)
    {

        Asura_CommandConsole::Printf("deactivates entities which are further than a set dist from the camera (currently %.0fm)", Asura_Maths::FtoD(dvs_fDistToDeactivateEntities));
        return true;
    }
    else
    {
        const Asura_Vector_3 *pxCameraPos = Asura_Camera::GetPosition();
        const float fDistSquared = dvs_fDistToDeactivateEntities * dvs_fDistToDeactivateEntities;

        Asura_CommandConsole::Printf("Deactivated...");

        Asura_CommandConsole::Printf("- %u containers", DeactivateDistantEntities(*pxCameraPos, fDistSquared, Asura_ServerEntity_Container::GetList()));

        Asura_CommandConsole::Printf("- %u dynamic-lights", DeactivateDistantEntities(*pxCameraPos, fDistSquared, Asura_ServerEntity_DynamicLight::GetList()));
        Asura_CommandConsole::Printf("- %u light-shafts", DeactivateDistantEntities(*pxCameraPos, fDistSquared, Asura_ServerEntity_LightShaft::GetList()));
        Asura_CommandConsole::Printf("- %u physical-objects", DeactivateDistantEntities(*pxCameraPos, fDistSquared, Asura_ServerEntity_PhysicalObject::GetList()));
        Asura_CommandConsole::Printf("- %u PFX-effects", DeactivateDistantEntities(*pxCameraPos, fDistSquared, Asura_ServerEntity_PFX_Effect::GetList()));
        Asura_CommandConsole::Printf("- %u volume-trigger", DeactivateDistantEntities(*pxCameraPos, fDistSquared, Asura_ServerEntity_VolumeTrigger::GetList()));

        Asura_CommandConsole::Printf("...%u entities now active.", GetNumServerEntitiesUpdating());
        return true;
    }
}


// match: 0x00D86CF0
void Asura_Entity_System::LogProfileData(const char *szTitle, const Asura_Entity_ProfileData &xProfileData)
{
    __Asura_OutputToDebugger("\n********************************************************************************\n");

    xProfileData.Log(szTitle);

    __Asura_OutputToDebugger("********************************************************************************\n\n");
}
// match: 0x00D86D60
bool Asura_Entity_System::ConsoleCmd_LogEntityProfiling(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Logs the current state of entity profiling");
        return true;
    }
    else
    {
        LogProfileData("Client-entities", s_xProfileData_ClientEntityUpdate);
        LogProfileData("Server-entities", s_xProfileData_ServerEntityUpdate);
        return true;
    }
}





// match: 0x00D86DF0
bool Asura_Entity_System::ConsoleCmd_ToggleOnDebugRenderList(const char *szArg, bool bInterogate, bool bHelp)
{
    if (bHelp || bInterogate)
    {
        Asura_CommandConsole::Printf("Toggles the entity with the specified guid for debug rendering.");
        Asura_CommandConsole::Printf("Toggles only on the server list by default.");
        Asura_CommandConsole::Printf("Usage: Entity.DebugRender.ToggleGuid <GUID> <client/server/both/all>");
        return true;
    }
    else
    {
        Asura_String xArg(szArg);


        Asura_String xGuidString;
        unsigned int uPosition = 0;
        while (isdigit(xArg[uPosition]))
        {
            xGuidString += xArg[uPosition];
            ++uPosition;
        }
        xArg = xArg.SubString(uPosition, xArg.GetLength() - uPosition);
        xArg.StripWhitespace(3u);

        unsigned int uGuid = ASURA_GUID_UNREGISTERED;
        if (!Asura_StringUtil::GetIntegralValue(xGuidString.GetString(), &uGuid))
        {
            return false;
        }

        const bool bToggleOnServer = xArg.IsBlank() || xArg.Contains("server") || xArg.Contains("both") || xArg.Contains("all");
        const bool bToggleOnClient = xArg.Contains("client") || xArg.Contains("both") || xArg.Contains("all");

        Asura_Entity_Server *pxServer = Asura_Entity_Server::FindEntity(uGuid, true);
        if (pxServer && bToggleOnServer)
        {
            if (IsOnServerDebugRenderList(*pxServer))
            {
                RemoveFromServerDebugRenderList(*pxServer);
            }
            else
            {
                AddToServerDebugRenderList(*pxServer);
            }
        }



        const bool bDefaultToClient = xArg.IsBlank() && pxServer == NULL;
        Asura_Entity_Client *pxClient = Asura_Entity_Client::FindEntity(uGuid, true);
        if (pxClient && (bToggleOnClient || bDefaultToClient))
        {
            if (IsOnClientDebugRenderList(*pxClient))
            {
                RemoveFromClientDebugRenderList(*pxClient);
            }
            else
            {
                AddToClientDebugRenderList(*pxClient);
            }
        }
    }
    return true;
}
// match: 0x00D87310
bool Asura_Entity_System::ConsoleCmd_ToggleUnderXHairOnDebugRenderList(const char *szArg, bool bInterogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Toggles the entity in the centre of the screen for debug rendering.");
        Asura_CommandConsole::Printf("Adds only to server list by default. Use client/server/both/all to specify.");
    }
    else
    {
        Asura_String xArg(szArg);
        const bool bToggleOnServer = xArg.IsBlank() || xArg.Contains("server") || xArg.Contains("both") || xArg.Contains("all");
        const bool bToggleOnClient = xArg.Contains("client") || xArg.Contains("both") || xArg.Contains("all");

        Asura_Vector_3 xCameraForward = Asura_Camera::GetOrientation()->GetColumn2();
        const Asura_ServerEntity_ActorController *pxActorController = Asura_ServerEntity_ActorController::FindEntity(ASURA_GUID_FIRSTPLAYER);
        const unsigned int uGuidToIgnore = pxActorController ? pxActorController->GetPuppetGuid() : ASURA_GUID_FIRSTPLAYER;

        const Asura_LOS_OutputData *pxOutput;
        if (uGuidToIgnore != 0)
        {
            Asura_LOS_InputData xInput(*Asura_Camera::GetPosition(), xCameraForward, uGuidToIgnore);
            pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
        }
        else
        {

            Asura_LOS_InputData xInput(*Asura_Camera::GetPosition() + xCameraForward, xCameraForward, 0);
            pxOutput = Asura_LOS::TestAgainstEverything(&xInput);
        }

        if (pxOutput->m_uHitEntity != 0)
        {
            Asura_Entity_Server *pxServer = Asura_Entity_Server::FindEntity(pxOutput->m_uHitEntity, true);
            if (pxServer && bToggleOnServer)
            {
                if (IsOnServerDebugRenderList(*pxServer))
                {
                    RemoveFromServerDebugRenderList(*pxServer);
                }
                else
                {
                    AddToServerDebugRenderList(*pxServer);
                }
            }



            const bool bDefaultToClient = xArg.IsBlank() && pxServer == NULL;
            Asura_Entity_Client *pxClient = Asura_Entity_Client::FindEntity(pxOutput->m_uHitEntity, true);
            if (pxClient && (bToggleOnClient || bDefaultToClient))
            {
                if (IsOnClientDebugRenderList(*pxClient))
                {
                    RemoveFromClientDebugRenderList(*pxClient);
                }
                else
                {
                    AddToClientDebugRenderList(*pxClient);
                }
            }
        }
    }

    return true;
}
// match: 0x00D87750



int Asura_Entity_System::GetNumClientEntitiesUpdating()
{
    return s_xProfileData_ClientEntityUpdate.m_uNumHandled;
}
// match: 0x00D87790
int Asura_Entity_System::GetNumServerEntitiesUpdating()
{
    return s_xProfileData_ServerEntityUpdate.m_uNumHandled;
}
// match: 0x00D877D0
int Asura_Entity_System::GetNumRenderableEntities()
{
    return s_xProfileData_ClientEntityRender.m_uNumHandled;
}




// vtable: 0x01948088
class Asura_Ent_Prop_Store : public Asura_Ent_Prop_Enumerator {
public:
    struct PropertyData {
        /* 0x0000 */ unsigned int m_uPropertyHashID;
        /* 0x0004 */ Asura_Any_Type m_xValue;
        /* 0x0014 */ unsigned int m_uVisFlags;
        /* 0x0018 */ unsigned int m_uAccessFlags;
        /* 0x001C */ Asura_String m_xName;
        /* 0x0028 */ Asura_String m_xDescription;
        /* 0x0034 */ Asura_String m_xADName;
        /* 0x0040 */ Asura_String m_xADDescription;
    };















    class PropertyDataIsLessThan {
    public:
        // match: 0x00D99060
        // Asura_Ent_Prop_Store::PropertyDataIsLessThan::operator()

        bool operator()(const PropertyData &xLHS, const PropertyData &xRHS) const
        {
            return xLHS.m_xName.Compare(xRHS.m_xName, true) < 0;
        }
    };
    // match: 0x00D87F40
    Asura_Ent_Prop_Store() : m_xPropertyData(200u) {}

    // match: 0x00D88140

    virtual void Enumerate(const unsigned int uPropertyHashID, const Asura_Any_Type &xValue, const unsigned int uVisFlags, const unsigned int uAccessFlags, const Asura_String &xName, const Asura_String &xDescription)
    {
        PropertyData xPropertyData;
        xPropertyData.m_uPropertyHashID = uPropertyHashID;
        xPropertyData.m_xValue = xValue;
        xPropertyData.m_uVisFlags = uVisFlags;
        xPropertyData.m_uAccessFlags = uAccessFlags;
        xPropertyData.m_xName = xName;
        xPropertyData.m_xDescription = xDescription;
        if (!m_xPropertyData.Contains(xPropertyData))
        {
            m_xPropertyData.Insert(xPropertyData, xPropertyData);
        }
    }
    // match: 0x00D88260



    virtual void Enumerate(const unsigned int uPropertyHashID, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData, const unsigned int uVisFlags, const unsigned int uAccessFlags, const Asura_String &xName, const Asura_String &xDescription, const Asura_String &xADName, const Asura_String &xADDescription)
    {
        PropertyData xPropertyData;
        xPropertyData.m_uPropertyHashID = uPropertyHashID;
        xPropertyData.m_xValue = xValue;
        xPropertyData.m_uVisFlags = uVisFlags;
        xPropertyData.m_uAccessFlags = uAccessFlags;
        xPropertyData.m_xName = xName;
        xPropertyData.m_xDescription = xDescription;
        xPropertyData.m_xADName = xADName;
        xPropertyData.m_xADDescription = xADDescription;
        if (!m_xPropertyData.Contains(xPropertyData))
        {
            m_xPropertyData.Insert(xPropertyData, xPropertyData);
        }
    }
    typedef Asura_Collection_SortedVector<PropertyData, PropertyData, PropertyDataIsLessThan> PropertyCollection;
    // match: 0x00D883A0
    PropertyCollection::ConstIterator BeginIteration() const { return m_xPropertyData.BeginIteration(); }
private:
    /* 0x0004 */ PropertyCollection m_xPropertyData;
};
// match: 0x00D87810

static bool ConsoleCmd_EntityEnumerateProperties(const char *szArg, bool bInterogate, bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf("Enumerates entity properties available.");
        Asura_CommandConsole::Printf("Usage: Entity.EnumerateProperties <optional guid>");
    }

    unsigned int uGuid = ASURA_GUID_UNREGISTERED;


    if (!bInterogate)
    {

        Asura_String xArg(szArg);


        Asura_String xGuidString;
        unsigned int uPosition = 0;
        while (isdigit(xArg[uPosition]))
        {
            xGuidString += xArg[uPosition];
            ++uPosition;
        }
        xArg = xArg.SubString(uPosition, xArg.GetLength() - uPosition);
        xArg.StripWhitespace(3u);
        xArg.MakeLowercase();

        if (!Asura_StringUtil::GetIntegralValue(xGuidString.GetString(), &uGuid))
        {
            Asura_CommandConsole::Printf("Could not resolve the command arguments to a guid.");
        }
    }

    Asura_Entity *pxEntity = NULL;

    if (uGuid != ASURA_GUID_UNREGISTERED)
    {

        pxEntity = Asura_Entity_Server::FindEntity(uGuid, true);
        if (pxEntity == NULL)
        {
            pxEntity = Asura_Entity_Client::FindEntity(uGuid, true);
        }
        if (pxEntity == NULL)
        {
            Asura_CommandConsole::Printf("Could not find an entity with guid %u.", uGuid);
        }
    }


    Asura_Ent_Prop_Store xPropertyEnumerator;
    xPropertyEnumerator.BeginEnumeration();
    if (pxEntity)
    {
        pxEntity->EnumerateProperties(xPropertyEnumerator);
        Asura_CommandConsole::Printf("Properties for entity with guid %u:", uGuid);
    }
    else
    {

        Asura_Collection_SortedVector<unsigned short, unsigned short, Asura_GeneralPurposeFunctors::LessThan<unsigned short> > xClassifications(200u);
        for (Asura_Classified_List_Const_It<Asura_Entity_Server> xIter(Asura_Entity_Server::GetList(), true);
             !xIter.Done();
             xIter.Next())
        {
            const Asura_Entity_Server *pxServer = xIter.GetCurrent();
            if (xClassifications.Contains(pxServer->GetClassification()))
            {
                continue;
            }


            xClassifications.Insert(pxServer->GetClassification());


            pxServer->EnumerateProperties(xPropertyEnumerator);
        }

        xClassifications.Clear();
        for (Asura_Classified_List_Const_It<Asura_Entity_Client> xIter(Asura_Entity_Client::GetList(), true);
             !xIter.Done();
             xIter.Next())
        {
            const Asura_Entity_Client *pxClient = xIter.GetCurrent();
            if (xClassifications.Contains(pxClient->GetClassification()))
            {
                continue;
            }


            xClassifications.Insert(pxClient->GetClassification());


            pxClient->EnumerateProperties(xPropertyEnumerator);
        }
        Asura_CommandConsole::Printf("Properties for all entities:", uGuid);
    }
    xPropertyEnumerator.EndEnumeration();


    for (Asura_Ent_Prop_Store::PropertyCollection::ConstIterator xIter = xPropertyEnumerator.BeginIteration();
         xIter.IsIterating();
         xIter.Next())
    {
        Asura_CommandConsole::Printf("%s: %s", xIter.GetData().m_xName.GetString(), xIter.GetData().m_xDescription.GetString());
    }

    return true;
}
// match: 0x00D88700
static bool ConsoleCmd_EntityGetProperty(const char *szArg, bool bInterogate, bool bHelp)
{
    if (bHelp || bInterogate)
    {
        Asura_CommandConsole::Printf("Fetches a property from the specified entity.");
        Asura_CommandConsole::Printf("Usage: Entity.GetProperty <guid> <property 0> <property 1> ...");
        return true;
    }
    else
    {

        Asura_String xArg(szArg);


        Asura_String xGuidString;
        unsigned int uPosition = 0;
        while (isdigit(xArg[uPosition]))
        {
            xGuidString += xArg[uPosition];
            ++uPosition;
        }
        xArg = xArg.SubString(uPosition, xArg.GetLength() - uPosition);
        xArg.StripWhitespace(3u);
        xArg.MakeLowercase();

        unsigned int uGuid = ASURA_GUID_UNREGISTERED;
        if (!Asura_StringUtil::GetIntegralValue(xGuidString.GetString(), &uGuid))
        {
            Asura_CommandConsole::Printf("Could not find a guid in the command arguments.");
            return false;
        }


        Asura_Entity *pxEntity = Asura_Entity_Server::FindEntity(uGuid, true);
        if (pxEntity == NULL)
        {
            pxEntity = Asura_Entity_Client::FindEntity(uGuid, true); }

        if (pxEntity == NULL)
        {
            Asura_CommandConsole::Printf("Could not find an entity with guid %u.", uGuid);
            return false;
        }


        Asura_Ent_Prop_Store xPropertyEnumerator;
        xPropertyEnumerator.BeginEnumeration();
        pxEntity->EnumerateProperties(xPropertyEnumerator);
        xPropertyEnumerator.EndEnumeration();


        for (Asura_Ent_Prop_Store::PropertyCollection::ConstIterator xIter = xPropertyEnumerator.BeginIteration();
             xIter.IsIterating();
             xIter.Next())
        {

            Asura_String xLowercaseProperty(xIter.GetData().m_xName);
            xLowercaseProperty.MakeLowercase();
            if (!xArg.Contains(xLowercaseProperty.GetString()))
            {
                continue;
            }


            Asura_Any_Type xAnyType;
            if (pxEntity->GetProperty(xIter.GetData().m_uPropertyHashID, xAnyType, Asura_Any_Type::s_xEmpty))
            {
                Asura_String xOutput;
                xAnyType.AppendToString(xOutput);
                Asura_CommandConsole::Printf("%s: %s", xIter.GetData().m_xName.GetString(), xOutput.GetString());
            }
            else
            {
                Asura_CommandConsole::Printf("%s: property not found", xIter.GetData().m_xName.GetString());
            }
        }

        return true;
    }
}






// pdbx: Asura_PhysicsQueryResultEntry
class Asura_PhysicsQueryResultEntry {
    friend class Asura_PhysicsQueryResultStorage;
public:
    // match: 0x00D89AA0


    Asura_PhysicsQueryResultEntry() : m_uEntityGuid(ASURA_GUID_UNREGISTERED) {}
    // match: 0x00D89CD0
    void Set(const Asura_Physics_RigidBodyInstance *const pxBody)
    {
        if (pxBody)
        {
            m_uEntityGuid = pxBody->GetAssociatedEntityGuid();
        }
    }
    // match: 0x00D89F10
    void Reset() { m_uEntityGuid = ASURA_GUID_UNREGISTERED; }
    // match: 0x00D89F50
    bool operator==(const Asura_PhysicsQueryResultEntry &xOther) const
    {
        return m_uEntityGuid == xOther.m_uEntityGuid;
    }
    unsigned int m_uEntityGuid;
};





class Asura_PhysicsQueryResultStorage {
    static const unsigned int uMAX_NUM_PHYSICS_RESULTS = 128;
public:


    // match: 0x00D89A30

    Asura_PhysicsQueryResultStorage() { Reset(); }
    // match: 0x00D89AF0
    void Reset()
    {
        m_uNumResults = 0;
    }
    // match: 0x00D89B40
    void AddResult(const Asura_Physics_RigidBodyInstance *const pxBody)
    {
        const unsigned int uEntityGuid = pxBody->GetAssociatedEntityGuid();
        if (uEntityGuid == ASURA_GUID_UNREGISTERED)
        {
            return;
        }



        if (m_uNumResults > 0 && uEntityGuid == m_axResult[m_uNumResults - 1].m_uEntityGuid)
        {

            return;
        }

        ASURA_ASSERT(m_uNumResults < uMAX_NUM_PHYSICS_RESULTS, "Too many physics results returned by query. Ignoring the rest.");
        if (m_uNumResults < uMAX_NUM_PHYSICS_RESULTS)
        {
            m_axResult[m_uNumResults].Set(pxBody);
            ++m_uNumResults;
        }
    }
    // match: 0x00D89D30
    unsigned int GetNumResults() const { return m_uNumResults; }
    // match: 0x00D89D70
    const Asura_PhysicsQueryResultEntry &GetResult(unsigned int uIndex)
    {
        ASURA_ASSERT(uIndex < m_uNumResults, "Invalid array index");
        return m_axResult[uIndex];
    }

    // match: 0x00D89E30
    void RemoveDuplicates()
    {
        if (m_uNumResults > 1)
        {
            Asura_SortAndSearch::Quicksort<Asura_PhysicsQueryResultEntry>(m_axResult, m_uNumResults, CompareElements);

            for (unsigned int u = 1; u < m_uNumResults; u++)
            {
                if (m_axResult[u] == m_axResult[u - 1])
                {
                    m_axResult[u - 1].Reset();
                }
            }
        }
    }
    // match: 0x00D89FA0
    static int __cdecl CompareElements(const void *pData1, const void *pData2)
    {
        const Asura_PhysicsQueryResultEntry *pxEntry1 = static_cast<const Asura_PhysicsQueryResultEntry *>(pData1);
        const Asura_PhysicsQueryResultEntry *pxEntry2 = static_cast<const Asura_PhysicsQueryResultEntry *>(pData2);
        return pxEntry1->m_uEntityGuid - pxEntry2->m_uEntityGuid;
    }
private:
    /* 0x0000 */ Asura_PhysicsQueryResultEntry m_axResult[uMAX_NUM_PHYSICS_RESULTS];
    /* 0x0200 */ unsigned int m_uNumResults;
};
// match: 0x00D88C90





void Asura_Entity_System::HandleRadialForceMessage(const Asura_Message *pxMessage)
{



    if (s_pfnProjectHandleRadialForceMessage)
    {
        s_pfnProjectHandleRadialForceMessage(pxMessage);
        return;
    }

    ASURA_ASSERT(pxMessage, "Null message");
    if (!pxMessage) return;

    unsigned int uExtraInfoBPHash = 0;
    Asura_Vector_3 xSourcePosition(0.0f, 0.0f, 0.0f);
    unsigned int uTargetGuid = ASURA_GUID_UNREGISTERED;
    unsigned int uIgnoreGuid = ASURA_GUID_UNREGISTERED;
    unsigned int uSourceGuid = pxMessage->GetFromGuid();

    if (pxMessage->GetMsgID() == ASURA_MSG_APPLY_RADIAL_FORCE)
    {
        const Asura_Message_ApplyForce_Radial *pxData = static_cast<const Asura_Message_ApplyForce_Radial *>(pxMessage->GetData());
        if (!pxData) return;


        bool bFound = Asura_ServerEntity_PhysicalObject::GetEntityPositionFromPhysics(pxData->GetSourceGuid(), xSourcePosition);
        if (!bFound)
        {
            ASURA_ASSERTF(false, "Can't find Source pos object in Apply Radial Impulse message! (Guid %d). Set it in Message Editor.", pxData->GetSourceGuid());

            bFound = Asura_ServerEntity_PhysicalObject::GetEntityPositionFromPhysics(pxMessage->GetFromGuid(), xSourcePosition);
            if (!bFound)
            {
                ASURA_ASSERTF(false, "Can't even find the sender of Apply Radial Impulse message! (Guid %d). Apply Radial Impulse will have no effect!", pxMessage->GetFromGuid());
                return;
            }
        }

        uExtraInfoBPHash = pxData->GetExtraInfoBPHash();
    }
    else if (pxMessage->GetMsgID() == ASURA_MSG_APPLY_RADIAL_FORCE_EXTENDED)
    {
        const Asura_Msg_ApplyForce_Radial_Extended *pxData = static_cast<const Asura_Msg_ApplyForce_Radial_Extended *>(pxMessage->GetData());
        if (!pxData) return;

        xSourcePosition = pxData->m_xSourcePosition;
        uExtraInfoBPHash = pxData->m_uExtraInfoBPHash;
        uTargetGuid = pxData->m_uTargetGuid;
        uIgnoreGuid = pxData->m_uIgnoreGuid;
    }
    else
    {
        ASURA_ASSERTF(false, "Unknown message ID.");
        return;
    }

    ApplyForceMsg_ImpulseData xImpulseData;
    if (!xImpulseData.FillFromBlueprint(uExtraInfoBPHash))
    {

        return;
    }

    if (uTargetGuid == ASURA_GUID_UNREGISTERED)
    {

        ApplyRadialForceMessage(xImpulseData, xSourcePosition, uSourceGuid, uIgnoreGuid);
    }
    else
    {
        ASURA_ASSERTF((uTargetGuid != uIgnoreGuid), "Target (%u) for ApplyRadialForce is also set to be ignored.", uTargetGuid);


        Asura_ServerEntity_Container *pxServerContainer = Asura_ServerEntity_Container::FindEntity(uTargetGuid, true);
        if (pxServerContainer)
        {







            pxServerContainer->OnApplyLinearImpulseFromMsg(xSourcePosition, Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, xImpulseData, uSourceGuid, -1);
        }
        else
        {

            Asura_ServerEntity_PhysicalObject *pxDestEntity = Asura_ServerEntity_PhysicalObject::FindEntity(uTargetGuid);
            if (pxDestEntity)
            {

                Asura_Vector_3 xDirection = pxDestEntity->GetPosition() - xSourcePosition;
                const float fDistance = xDirection.Magnitude();

                if (xImpulseData.GetFarRange() >= fDistance)
                {



                    pxDestEntity->OnApplyLinearImpulseFromMsg(xSourcePosition, Asura_Maths::ZeroVector3, xImpulseData, uSourceGuid);
                }
            }
        }
    }
}
// match: 0x00D895A0








void Asura_Entity_System::ApplyRadialForceMessage(const ApplyForceMsg_ImpulseData &xImpulseData, const Asura_Vector_3 &xSourcePosition, unsigned int uSourceGuid, unsigned int uIgnoreGuid)
{

    if (s_pfnProjectApplyRadialForceMessage)
    {
        s_pfnProjectApplyRadialForceMessage(xImpulseData, xSourcePosition, uSourceGuid, uIgnoreGuid);
        return;
    }

    if (!Asura_Network::IsServer())
    {
        ASURA_ASSERT(0, "ApplyRadialForce can only be done on the server!");
        return;
    }







    Asura_PhysicsQueryResultStorage xResultStorage;


    Asura_Physics_Broadphase_Query xQuery;
    Asura_Bounding_Box xBox;
    xBox.SetToPoint(xSourcePosition);
    xBox.Grow(xImpulseData.GetFarRange());
    xQuery.MakeQuery(xBox, true, true, true, true);


    const Asura_Physics_Broadphase_Entry *pxCurrentEntry = xQuery.GetFirstEntry();
    while (pxCurrentEntry)
    {
        const Asura_Physics_RigidBodyInstance *pxBody = pxCurrentEntry->GetInstance();
        if (pxBody)
        {
            xResultStorage.AddResult(pxBody);
        }
        pxCurrentEntry = pxCurrentEntry->GetNextEntry();
    }


    xResultStorage.RemoveDuplicates();


    for (unsigned int u = 0; u < xResultStorage.GetNumResults(); u++)
    {
        const Asura_PhysicsQueryResultEntry &xResult = xResultStorage.GetResult(u);
        const unsigned int uEntityGuid = xResult.m_uEntityGuid;
        if (uEntityGuid == ASURA_GUID_UNREGISTERED) continue;
        if (uEntityGuid == uIgnoreGuid) continue;

        Asura_ServerEntity_PhysicalObject *pxDestEntity = Asura_ServerEntity_PhysicalObject::FindEntity(uEntityGuid);
        if (pxDestEntity)
        {
            pxDestEntity->OnApplyLinearImpulseFromMsg(xSourcePosition, Asura_Maths::ZeroVector3, xImpulseData, uSourceGuid);
            continue;
        }


        Asura_ServerEntity_Container *pxServerContainer = Asura_ServerEntity_Container::FindEntity(uEntityGuid, true);
        if (pxServerContainer)
        {


            pxServerContainer->OnApplyLinearImpulseFromMsg(xSourcePosition, Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, xImpulseData, uSourceGuid, -1);
            continue;
        }

    }
}

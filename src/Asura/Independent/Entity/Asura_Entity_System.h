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
class Asura_RecentlyDestroyedEntity;



















// pdbx: 0x28EA, 24 bytes
class Asura_Entity_ProfileData_GUID {
public:
    Asura_Entity_ProfileData_GUID(const unsigned int uGuid);
    Asura_Entity_ProfileData_GUID(const Asura_Entity_ProfileData_GUID &xOther);
private:
    Asura_Entity_ProfileData_GUID();
    Asura_Entity_ProfileData_GUID &operator=(const Asura_Entity_ProfileData_GUID &);
public:
    void BeginTiming();
    void EndTiming();
    template <class TEntity, class THandlePolicy>
    bool Handle(TEntity &xEntity, THandlePolicy &xHandlePolicy);
    bool UpdateDVS(const char *szDVSVar);
    void Log() const;










    // match: 0x00D83120
    unsigned int GetGuid() const { return m_uGuid; }
    bool IsTimingInProgess() const;
    bool IsTimingComplete() const;
private:
    /* 0x0000 */ unsigned int m_uGuid;
    /* 0x0008 */ __int64 m_xStartTicks;
    /* 0x0010 */ float m_fTimeTaken;
};














// pdbx: 0x2902, 64 bytes
class Asura_Entity_ProfileData_Classification {
public:
    enum DVSType {
        DVS_NUM_ENTITIES = 0,
        DVS_NUM_HANDLED = 1,
        DVS_TIME_TAKEN = 2,
        DVS_MAX_TYPES = 3,
    };
    Asura_Entity_ProfileData_Classification(const unsigned short usClassification);
    Asura_Entity_ProfileData_Classification(const Asura_Entity_ProfileData_Classification &xOther);
private:
    Asura_Entity_ProfileData_Classification();
    Asura_Entity_ProfileData_Classification &operator=(const Asura_Entity_ProfileData_Classification &);
public:
    void BeginTiming();
    void EndTiming();
    template <class TEntity, class THandlePolicy>
    bool Handle(TEntity &xEntity, THandlePolicy &xHandlePolicy);










    // match: 0x00D8E400
    unsigned int IncreaseCount() { return ++m_uNumEntities; }
    bool UpdateDVS(const char *szSelectedDVSPath, const char *szDVSVar, const DVSType eType);
    void Log() const;








    // match: 0x00D83830
    unsigned short GetClassification() const { return m_usClassification; }
    bool IsTimingInProgess() const;
    bool IsTimingComplete() const;
    typedef Asura_Collection_LinkedList<Asura_Entity_ProfileData_GUID> GuidCollection;
private:
    /* 0x0000 */ unsigned short m_usClassification;
    /* 0x0004 */ unsigned int m_uNumEntities;
    /* 0x0008 */ unsigned int m_uNumHandled;
    /* 0x0010 */ __int64 m_xStartTicks;
    /* 0x0018 */ float m_fTimeTaken;
    /* 0x001C */ GuidCollection m_xGUIDs;
};











// pdbx: 0x295E, 824 bytes
class Asura_Entity_ProfileData {
    friend class Asura_Entity_System; // guess: it reads m_uNumHandled
public:
    Asura_Entity_ProfileData(const char *szName);
private:
    Asura_Entity_ProfileData(const Asura_Entity_ProfileData &);
    Asura_Entity_ProfileData &operator=(const Asura_Entity_ProfileData &);
public:
    template <class TEntity>
    void CountEntities(const Asura_Classified_List<TEntity> &xEntityList);
    template <class TEntity, class THandlePolicy>
    void HandleEntities(const Asura_Classified_List<TEntity> &xEntityList, THandlePolicy &xHandlePolicy);
    template <class TEntity, class THandlePolicy>
    void HandleEntities(const Asura_DynamicBVH<TEntity> &xEntityBVH, THandlePolicy &xHandlePolicy);
    template <class TEntity, class THandlePolicy>
    bool HandleEntity(TEntity &xEntity, THandlePolicy &xHandlePolicy);
    bool AddDVSVariable(const Asura_Entity_ProfileData_Classification::DVSType eType);
    bool UpdateDVS(const char *szSelectedDVSPath, const Asura_Entity_ProfileData_Classification::DVSType eType);
    void Log(const char *szTitle) const;
    bool IsTimingInProgess() const;
    bool IsTimingComplete() const;
    void Reset();
    typedef Asura_Collection_BinaryTree<unsigned short, Asura_Entity_ProfileData_Classification> ClassificationProfileCollection;
    typedef Asura_Collection_BinaryTree<unsigned int, Asura_Entity_ProfileData_GUID> GuidProfileCollection;
private:
    void BeginTiming();
    void EndTiming();
    /* 0x0000 */ unsigned int m_uNumEntities;
    /* 0x0004 */ unsigned int m_uNumHandled;
    /* 0x0008 */ __int64 m_xStartTicks;
    /* 0x0010 */ float m_fTimeTaken;
    /* 0x0014 */ ClassificationProfileCollection m_xClassificationProfiles;
    /* 0x0024 */ GuidProfileCollection m_xGuidProfiles;
    /* 0x0034 */ Asura_StringBuffer<256> m_axAsciiDVSStrings[Asura_Entity_ProfileData_Classification::DVS_MAX_TYPES];
};







































// pdbx: 0x2452C, 1 bytes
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


    // match: 0x00DA1490
    static bool HaveDonePostLoadInitialise() { return s_bHaveDonePostLoadInitialise; }
    static void UpdateInactiveClientEntitiesAtEndOfFrame();
    static void BeginUpdate();
    static void Update();
    static void Update(const Asura_Classified_List<Asura_Entity_Client> &xClientList, const Asura_Classified_List<Asura_Entity_Server> &xServerList);
    static void EndUpdate();
    static void BeginRender();
    static void Render();
    static void Render(const Asura_DynamicBVH<Asura_Entity_Renderable> &xBVH);
    static void Render(const Asura_Classified_List<Asura_Entity_Renderable> &xList);
    static void EndRender();
    static void PruneEntityLists();
    static void DebugRender();
    static const unsigned int uDEBUG_RENDER_AICONTROLLED = 0x4A170686;
    static const unsigned int uDEBUG_RENDER_ALL = 0x179A1;
    static const unsigned int uDEBUG_RENDER_DAMAGEVOLUMES = 0x35F744E8;
    static const unsigned int uDEBUG_RENDER_GS2 = 0x190C6;
    static const unsigned int uDEBUG_RENDER_RENDERABLES = 0x9F116283;
    static const unsigned int uDEBUG_RENDER_SPAWNERS = 0x7B27A00B;
    static const unsigned int uDEBUG_RENDER_VOLUMETRIGGERS = 0x2643B801;
    static const unsigned int uDEBUG_RENDER_CLIENT_CONTAINERS = 0xF0C3EB87;
    static const unsigned int uDEBUG_RENDER_SERVER_CONTAINERS = 0x86D7550F;
    static bool IsDebugRenderingCategory(const unsigned int uCategoryHashID);
    static void ToggleDebugRenderCategory(const unsigned int uCategoryHashID);












    // match: 0x014F5720
    static Asura_FunctionSequencer &GetDebugRenderSequence() { return s_xDebugRenderFunctionSequencer; }
    static bool IsOnClientDebugRenderList(const Asura_Entity_Client &xEntity);
    static void AddToClientDebugRenderList(Asura_Entity_Client &xEntity);
    static void RemoveFromClientDebugRenderList(Asura_Entity_Client &xEntity);
    static bool IsOnServerDebugRenderList(const Asura_Entity_Server &xEntity);
    static void AddToServerDebugRenderList(Asura_Entity_Server &xEntity);
    static void RemoveFromServerDebugRenderList(Asura_Entity_Server &xEntity);
    static void GetClientUpdates(bool bSendingThisFrame);
    static void RegisterClientEntity(Asura_Entity *entity);
    static void RegisterServerEntity(Asura_Entity *entity, bool createdByTools);
    static unsigned int GetCreatedByGameGuid();
    static void SetAssignCutsceneFileGuids(bool);
    static bool GetAssignCutsceneFileGuids(bool);
    static void RegisterGameCreatedGuid(unsigned int guid);
    static bool RegisterUpdateMessage(unsigned short usMsgID, unsigned short usEntityClassification);
    static float GetUpdateHeartbeat(unsigned short usMsgID, unsigned short usEntityClassification);
    static bool DeliverMessageToClientEntity(const Asura_Message *pxMessage);
    static bool DeliverMessageToServerEntity(const Asura_Message *pxMessage);
    static bool DeliverMessageToPlayerEntity(const Asura_Message *pxMessage);
    static bool DeliverMessageToOtherPlayers(const Asura_Message *pxMessage);
    static bool DeliverMessageToAllPlayers(const Asura_Message *pxMessage);











































    // match: 0x01687180
    static void SetProjectDeliverMessageToServerEntityFunction(bool (__cdecl *const pfnProjectDeliverMessageToServerEntity)(const Asura_Message *)) { s_pfnProjectDeliverMessageToServerEntity = pfnProjectDeliverMessageToServerEntity; }
    static void FindEntityInLOS(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData);
    template<class TFunctor>
    static void TestEntitiesWithLOSFunctor(const Asura_LOS_InputData *pxInputData, TFunctor &xFunctor);
    static const Asura_DynamicBVH<Asura_Entity_Renderable> &GetLineOfSightBVH();








    // match: 0x00E73250
    static void SetNextClientGuid(unsigned int uGuid) { NextClientGuid = uGuid; }

    // match: 0x00D6FCA0
    static Asura_Entity_PeriodicClientUpdateList *GetPeriodicClientUpdateList() { return &s_xPeriodicClientUpdateList; }

    // match: 0x00D6FD30
    static Asura_Hashed_List<Asura_Entity_Server> *GetConstantClientUpdateList() { return &s_xConstantClientUpdateList; }


    // match: 0x00B4B370
    static bool IsDestroyingAllEntities() { return s_bCurrentlyDestroyingAllEntities; }
    static void BeginEntityDestruction();
    static void EndEntityDestruction();
    static int GetNumClientEntitiesUpdating();
    static int GetNumServerEntitiesUpdating();
    static int GetNumRenderableEntities();
    static void SendRequestCreateMessage(const unsigned int uEntityGuid, const unsigned short usEntityClassification);










    // match: 0x00E34730
    static bool ShouldRenderServerPosOri() { return s_bRenderServerPosOri; }

    // match: 0x00E19200
    static bool ShouldRenderClientPosOri() { return s_bRenderClientPosOri; }
    static void SetRenderingUsesBVH(const bool);
    static bool IsRenderingUsesBVH();




    // match: 0x00D84AB0
    static bool IsDebugRenderEnabled() { return s_bDebugRender; }

    // match: 0x014E9AB0
    static void SetDebugRenderEnabled(bool bEnable) { s_bDebugRender = bEnable; }
    // match: 0x00D7BED0
    static unsigned int GetPrimitiveRenderCategoryHash() { return s_uPrimitiveRenderCategoryHash; }
    static void HandleRadialForceMessage(const Asura_Message *pxMessage);
    static void ApplyRadialForceMessage(const ApplyForceMsg_ImpulseData &xImpulseData, const Asura_Vector_3 &xSourcePosition, unsigned int uSourceGuid, unsigned int uIgnoreGuid);
    static void SetHandleRadialForceMessageFunction(void (__cdecl *const)(const Asura_Message *));


    // match: 0x014E6050
    static void SetApplyRadialForceMessageFunction(void (__cdecl *const pfnFunction)(const ApplyForceMsg_ImpulseData &, const Asura_Vector_3 &, unsigned int, unsigned int)) { s_pfnProjectApplyRadialForceMessage = pfnFunction; }
private:
    static bool ClientCreateEntity(const Asura_Message *pxMessage);
    static bool Project_ClientCreateEntity(const Asura_Message *);
    static void UnhandledDestroyMessage(unsigned int uGuid);
    static bool Project_RegisterUpdateMessage(unsigned short, unsigned short);
    static float Project_GetUpdateHeartbeat(unsigned short, unsigned short);
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void AddToDestroyList(Asura_Entity *pxEntity);
    static void RemoveFromDestroyList(Asura_Entity *pxEntity);
    static void DestroyAllEntities();
    static void FlushDestroyList();
    template <class TEntity>
    static void UpdateEntities(const Asura_Classified_List<TEntity> &xEntityList);
    static bool ShouldCreateInactiveClientEntity(const Asura_Entity *pxEntity);
    template <class TEntity>
    static unsigned int DeactivateDistantEntities(const Asura_Vector_3 &xCameraPos, const float fDistSquared, const Asura_Hashed_List<TEntity> *pxList);
    static bool ConsoleCmd_DeactivateDistantEntities(bool bHelp);
    static void LogProfileData(const char *szTitle, const Asura_Entity_ProfileData &xProfileData);
    static bool ConsoleCmd_LogEntityProfiling(bool bHelp);
    static bool ConsoleCmd_ToggleOnDebugRenderList(const char *szArg, bool bInterogate, bool bHelp);
    static bool ConsoleCmd_ToggleUnderXHairOnDebugRenderList(const char *szArg, bool bInterogate, bool bHelp);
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












// pdbx: 0x2AEE, 1 bytes
class Asura_RecentlyDestroyedEntity_System {
    friend class Asura_RecentlyDestroyedEntity; // guess: its constructor and destructor use s_xList
public:
    static void UpdateLists();
    static void Reset();
    // match: 0x00D81260
    static void Shutdown() { Reset(); }
    static bool HasRecentlyBeenDestroyed(unsigned int uGuid);
    static void AddDestroyedEntity(unsigned int uGuid);
private:
    static void EmptyList(unsigned int uListID);
    static Asura_Hashed_List<Asura_RecentlyDestroyedEntity> s_xList[2];
    static float s_fTimer;
    static unsigned int s_uCurList;
};







// pdbx: 0x2AF9, 4 bytes
class Asura_RecentlyDestroyedEntity {
public:
    // match: 0x00D80820
    Asura_RecentlyDestroyedEntity(unsigned int uGuid) : m_uGuid(uGuid) {
        Asura_RecentlyDestroyedEntity_System::s_xList[Asura_RecentlyDestroyedEntity_System::s_uCurList].AddToList(this, true);
    }

    // match: 0x00D80A30
    ~Asura_RecentlyDestroyedEntity() {
        Asura_RecentlyDestroyedEntity_System::s_xList[Asura_RecentlyDestroyedEntity_System::s_uCurList].RemoveFromList(this);
    }
    // match: 0x00D8A2E0
    unsigned int GetGuid() const { return m_uGuid; }
    // match: 0x00D8A4D0
    bool IsDestroyed() const { return false; }
private:
    /* 0x0000 */ unsigned int m_uGuid;
};

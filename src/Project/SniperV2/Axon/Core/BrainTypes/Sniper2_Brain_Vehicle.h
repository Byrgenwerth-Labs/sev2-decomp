#pragma once

#include "AI/Sniper2_Nav_Types.h"
#include "Core/Axon_Brain.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
#include "Entity/Sniper2_Entity_Classification.h"
class Asura_Any_Type;
class Asura_Blackboard;
struct Asura_Blackboard_Var_Ref;
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Message;
namespace Asura_Navigation { class NavigationFunctor; }
namespace Asura_Navigation { class TestParams; }
class Asura_String;
class Axon_Behaviour;
class Axon_Brain_OwnerInterface;
class Sniper2_ClientEntity_Actor;
class Sniper2_Knowledge;
class Sniper2_Knowledge_System_Vehicle;
class Sniper2_ServerEntity_Vehicle;
// vtable: 0x019C9D90
class Sniper2_Brain_Vehicle : public Axon_Brain {
public:
    typedef Axon_Brain PARENT;
    Sniper2_Brain_Vehicle(Axon_Brain_OwnerInterface &xOwnerInterface);
    virtual ~Sniper2_Brain_Vehicle();
    virtual void DoPerFrameUpdate(const float fTimeslice);
    virtual void Shutdown();
    virtual void Initialise();
    virtual void PostLoadInitialise();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual bool IsInRangeOfFinalDestination(float fRange); // vtable +0x124
    virtual Asura_Blackboard *GetBlackboard(const unsigned int uBlackboardTemplateHashID) const;
    virtual bool GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const;
    virtual bool SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType);
    virtual bool GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const;
    virtual Asura_Navigation::NavigationFunctor *CreateNavigationFunctor(const int iNavigationFunctorType);
    virtual const Asura_Navigation::TestParams &GetTestParams() const { return m_xTestParams; } // match: 0x01462F70
    Sniper2_ServerEntity_Vehicle *GetOwnerVehicle();
    virtual Sniper2_Knowledge_System_Vehicle *CreateKnowledgeSystem(); // vtable +0x128
    // match: 0x01476C70
    Sniper2_Knowledge_System_Vehicle *GetKnowledgeSystem() const { return m_pxKnowledgeSystem; }
    const Sniper2_Knowledge *GetBestMGKnowledge() const;
    const Sniper2_Knowledge *GetBestTurretKnowledge() const;
    Sniper2_Knowledge *GetBestTruckKnowledge() const;
    virtual void DoRenderDebugInfo();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    // match: 0x01472FC0
    unsigned int GetVehicleStartGS2Guid() const { return m_uVehicleStartGS2Guid; }
    // match: 0x01477FA0
    void SetVehicleStartGS2Guid(unsigned int uGS2Guid) { m_uVehicleStartGS2Guid = uGS2Guid; }
    // match: 0x01476CB0
    void SetAngVelocity(float fAngVelocity) { m_fAngVelocity = fAngVelocity; }
    // match: 0x0147A310
    float GetAngVelocity() const { return m_fAngVelocity; }
    unsigned int GetTurretShootAtGuid() const;
    unsigned int GetMGBodyShootAtGuid() const;
    // match: 0x014A02A0
    float GetBurstFireMinPause() const { return m_fBurstFireMinPause; }
    // match: 0x014A02E0
    float GetBurstFireMaxPause() const { return m_fBurstFireMaxPause; }
protected:
    virtual void RegisterCallbacks();
    virtual void UnregisterCallbacks();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void UpdateKnowledge(float fTimeslice); // vtable +0x12C
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual unsigned int GetBehaviourSize(const unsigned int uBehaviourType) const;
    virtual Asura_String GetBehaviourName(const unsigned int uBehaviourType) const;
    virtual Axon_Behaviour *CreateBehaviourHere(const unsigned int uBehaviourType, void *pMemory);
    Axon_Behaviour *GetBehaviour(unsigned int uBehaviourID);
    virtual void InitialiseTestParams(const Asura_Blueprint &xBlueprint);
    void DoKnowledgeUpdate(const float fTimeslice) { UpdateKnowledge(fTimeslice); } // match: 0x01463DB0
    void DoKnowledgePerFrameUpdate(float fTimeslice);
    bool UpdateClientActorPointer();
    /* 0x0138 */ Sniper2_Knowledge_System_Vehicle *m_pxKnowledgeSystem;
    /* 0x013C */ Sniper2_CollisionAvoider_Vehicle m_xCollisionAvoider;
    /* 0x019C */ int m_iCollisionUpdateHandle;
private:
    /* 0x01A0 */ Asura_Blackboard *m_pxBlackboard;
    /* 0x01A4 */ Sniper2_ClientEntity_Actor *m_pxClientOwnerActor;
    /* 0x01A8 */ Asura_Navigation::Sniper2_TestParams m_xTestParams;
    /* 0x01EC */ int m_iKnowledgeUpdateHandle;
    /* 0x01F0 */ unsigned int m_uVehicleStartGS2Guid;
    /* 0x01F4 */ float m_fAngVelocity;
    /* 0x01F8 */ unsigned int m_uTurretShootAtGuid;
    /* 0x01FC */ unsigned int m_uMGBodyShootAtGuid;
    /* 0x0200 */ float m_fBurstFireMinPause;
    /* 0x0204 */ float m_fBurstFireMaxPause;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

#pragma once

#include "AI/Asura_Nav_Types.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_Handle.h"

class Asura_Any_Type;
class Asura_Blackboard;
struct Asura_Blackboard_Var_Ref;
class Asura_Blueprint;
struct Asura_Blueprint_Param_Reference;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_Collection_HashTable;
template <typename T> struct Asura_Default_Hash;
class Asura_Ent_Prop_Enumerator;
class Asura_Matrix_3x3;
class Asura_Message;
namespace Asura_Navigation { class NavigationFunctor; }
class Asura_Parameter;
class Asura_Quat;
class Asura_ResizingMempool;
class Asura_String;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Behaviour;
class Axon_BehaviourParams;
class Axon_BehaviourParams_BTD_ModifyPathFind;
class Axon_Brain_OwnerInterface;
class Axon_Gamescene_AnimTemplate;

enum Axon_PosAndOri_Context_IDs {
    AXON_POSANDORI_CONTEXT_UNSET = 0,
    AXON_POSANDORI_CONTEXT_MOVEMENT = 1,
    AXON_POSANDORI_CONTEXT_GS2 = 2,
    AXON_POSANDORI_CONTEXT_TURN_TO = 3,
    AXON_POSANDORI_CONTEXT_LOOK_AT = 4,
    AXON_POSANDORI_CONTEXT_USE_COVERPOINT = 5,
    AXON_POSANDORI_CONTEXT_FOLLOW_ACTOR = 6,
    AXON_POSANDORI_CONTEXT_FIRST_PROJECT_SPECIFIC = 1000,
};





































class Axon_PhysicsObjectData {
public:

    // match: 0x01440190
    Axon_PhysicsObjectData() : m_iCollisionProxyType(0), m_xPhysicsObjectHandle(ASURA_INVALID_HANDLE) {}
    /* 0x0000 */ int m_iCollisionProxyType;
    /* 0x0004 */ int m_xPhysicsObjectHandle;
};




















// vtable: 0x01A22390
// pdbx: 0x24525, 312 bytes
class Axon_Brain {
public:
    Axon_Brain(Axon_Brain_OwnerInterface &xOwnerInterface);
    virtual ~Axon_Brain(); // vtable +0x00


    // match: 0x0144A470
    virtual void Initialise() {} // vtable +0x04
    virtual void PostLoadInitialise(); // vtable +0x08
    virtual void Shutdown(); // vtable +0x0C
    void DoHandleMessage(const Asura_Message *pxMessage);
    virtual void DoPerFrameUpdate(const float fTimeslice); // vtable +0x10
    virtual void DoOnEndUpdate(); // vtable +0x14
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint); // vtable +0x18
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x1C
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x20
    virtual void CreateInitialBehaviours(); // vtable +0x24
    Axon_Behaviour *CreateBehaviour(const unsigned int uBehaviourType);
    void DestroyBehaviour(Axon_Behaviour *&pxBehaviour);
    Axon_Behaviour *CreateAndInitialiseBehaviourTree(const Axon_BehaviourParams *pxParams, const unsigned int uBTHashID, bool &bOk);













    // match: 0x01463630
    virtual Asura_Blackboard *GetBlackboard(const unsigned int uBlackboardTemplateHashID) const { return NULL; } // vtable +0x28
    // match: 0x014636D0
    virtual bool GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const { return false; } // vtable +0x2C
    // match: 0x01463770
    virtual bool SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType) { return false; } // vtable +0x30
    // match: 0x01463810
    virtual bool GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const { return false; } // vtable +0x34
    Asura_Blackboard *GetBlackboardDown(const unsigned int uBlackboardTemplateHashID) const;
    bool GetBlueprintParam(const Asura_Blueprint_Param_Reference &xBlueprintParamRef, Asura_Parameter &xBPParam) const;
    bool GetBlueprintParamValue(const Asura_Blueprint_Param_Reference &xBlueprintParamRef, Asura_Any_Type &xAnyType) const;

    // match: 0x0145A380
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const { return false; } // vtable +0x38
    // match: 0x0145B220
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData) { return false; } // vtable +0x3C
    // match: 0x0145DD40
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const {} // vtable +0x40


    // match: 0x014542D0
    virtual bool CanSee(const unsigned int uTargetGuid, const float fMaxKnowledgeAge) const { return false; } // vtable +0x44
    // match: 0x01449E70
    virtual bool CanHear(const unsigned int uTargetGuid, const float fMaxKnowledgeAge) const { return false; } // vtable +0x48
    // match: 0x01449EB0
    virtual bool CanFeel(const unsigned int uTargetGuid, const float fMaxKnowledgeAge) const { return false; } // vtable +0x4C


    struct SetParams {

        // match: 0x0144E080
        SetParams(bool bForce, unsigned int uContext) : m_bForce(bForce), m_uContext(uContext) {
        }
        /* 0x0000 */ bool m_bForce;
        /* 0x0004 */ unsigned int m_uContext;
    };
    static const Axon_Brain::SetParams s_xStandardSetParams;
    virtual void GetPosition(Asura_Vector_3 &xPosition, const unsigned int uMarkerHashID) const; // vtable +0x50
    virtual bool SetPosition(const Asura_Vector_3 &xPosition, bool bShouldIgnoreCollisions); // vtable +0x54





    // match: 0x01462E60
    virtual void GetLookDirection(Asura_Vector_3 &xDirection) const {} // vtable +0x58
    // match: 0x01462EA0
    virtual void SetLookDirection(const Asura_Vector_3 &xDirection, const Axon_Brain::SetParams &xSetParams) {} // vtable +0x5C
    // match: 0x01462EE0
    virtual void SetLookPosition(const Asura_Vector_3 &xPosition, const Axon_Brain::SetParams &xSetParams) {} // vtable +0x60
    virtual void GetVelocity(Asura_Vector_3 &xLinVelocity) const; // vtable +0x64
    virtual void SetVelocity(const Asura_Vector_3 &xLinVelocity, const Axon_Brain::SetParams &xSetParams); // vtable +0x68
    virtual void GetOrientation(Asura_Matrix_3x3 &xOrientation) const; // vtable +0x6C
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation, const Axon_Brain::SetParams &xSetParams); // vtable +0x74
    virtual void SetOrientation(const Asura_Vector_3 &xForwardDirection, const Axon_Brain::SetParams &xSetParams); // vtable +0x70
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients); // vtable +0x78
    virtual void PushOwnerPhysicsObjectType(const int iType); // vtable +0x7C
    virtual void PopOwnerPhysicsObjectType(); // vtable +0x80
    virtual void EnableOwnerPhysicsCollisions(const bool bEnable); // vtable +0x84
    virtual bool ShouldReactToEnvironmentCollisions() const; // vtable +0x88
    virtual void SetShouldReactToEnvironmentCollisions(bool bIgnore); // vtable +0x8C
    virtual bool ShouldReactToObjectCollisions() const; // vtable +0x90
    virtual void SetShouldReactToObjectCollisions(bool bIgnore); // vtable +0x94
    virtual bool GetAnimVelocity(Asura_Vector_3 &xLinVelocity) const; // vtable +0x98
    virtual bool GetAnimAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const; // vtable +0x9C
    virtual bool GetAnimMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const; // vtable +0xA0
    virtual bool GetBoundingBox(Asura_Bounding_Box &xBB) const; // vtable +0xA4
    virtual bool GetPhysicsObjectData(Axon_PhysicsObjectData &xData) const; // vtable +0xA8
    virtual float GetLookAheadDistance() const; // vtable +0xAC
    float GetAnimTemplateDuration(const unsigned int uTemplateUniqueID) const;
    void PlayAnimTemplate(const unsigned int uTemplateUniqueID, const bool bNeedsMovementTranslation, const Asura_Vector_3 &xEndPos, const Asura_Matrix_3x3 &xEndOrientM);
    bool AnimTemplateIsFinished(const unsigned int uTemplateUniqueID);
    float GetCurrentAnimTemplateRemainingTime() const;
    bool GetCurrentAnimTemplateMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const;
    void StopCurrentAnimTemplate();
    void PlayDialogueEvent(const unsigned int uEventHashID) const;
    bool IsPlayingDialogueEvent(const unsigned int uEventHashID) const;
    void PlaySoundEvent(const unsigned int uEventHashID) const;
    bool IsPlayingSoundEvent(const unsigned int uEventHashID) const;
    unsigned int GetOwnerGuid() const;
    void GetOwnerName(Asura_String &xName) const;


















    // match: 0x01887AB0
    bool IsPaused() const { return m_bPaused; }
    // match: 0x00E37470
    bool IsActive() const { return m_bActive; }
    // match: 0x01889090
    bool ShouldCallEndUpdate() const { return m_bShouldCallEndUpdate; }
    void RequestBehaviourUpdate();
    // match: 0x018794E0
    unsigned int GetInitialGS2NodeGuid() const { return m_uInitialGS2NodeGuid; }
    virtual unsigned int GetInitialBTHashID() const; // vtable +0xB0
    virtual bool IsOnGamescene() const; // vtable +0xB4
    virtual bool IsOnThisGS2Object(const unsigned int uGS2ObjectGuid) const; // vtable +0xB8
    // match: 0x0145A3C0
    const Axon_Behaviour *GetFirstBehaviour() const { return m_pxFirstBehaviour; }
    // match: 0x00DEDF20
    void SetInitialGS2NodeGuid(unsigned int uGuid) { m_uInitialGS2NodeGuid = uGuid; }
    // match: 0x00DEDF70
    void SetTeleportToInitialGS2Node(bool bVal) { m_bTeleportToInitialGS2Node = bVal; }
    // match: 0x00DEDFD0
    void SetInitialBTHashID(const unsigned int uBTHashID) { m_uInitialBTHashID = uBTHashID; }
    // match: 0x01449EF0
    virtual const Asura_Navigation::APParams &GetAPParams() const { return Asura_Navigation::s_xDefaultAPParams; } // vtable +0xBC
    // match: 0x01876040
    virtual const Asura_Navigation::TestParams &GetTestParams() const { return Asura_Navigation::s_xDefaultTestParams; } // vtable +0xC0
    virtual Asura_Navigation::NavigationFunctor *CreateNavigationFunctor(const int iNavigationFunctorType); // vtable +0xC4
    virtual void DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxFunctor); // vtable +0xC8
    virtual const Axon_BehaviourParams_BTD_ModifyPathFind *GetModifyPathFindParams(const Axon_Behaviour &xThisBehaviour) const; // vtable +0xCC
    virtual float GetDesiredMovementSpeedFraction(const Axon_Behaviour &xThisBehaviour) const; // vtable +0xD0
    void RegisterGS2ActorBehaviour();
    void DeregisterGS2ActorBehaviour();
    virtual void DoRenderDebugInfo(); // vtable +0xD4
    Asura_Vector_2 &GetDebugTextPos();
    void IncrementDebugTextPos();
    bool DebugTextPosOnScreen() const;
    void AddHeadDebugText(const Asura_String &xText, const float fLifetime, const float fRange, unsigned int uColour, unsigned int uID);




    // match: 0x01887830
    void SetBreakpointsDisabled(const bool bDisabled) { m_bBreakpointsDisabled = bDisabled; }
    // match: 0x01815660
    bool GetBreakpointsDisabled() const { return m_bBreakpointsDisabled; }
    static void PrintAllocationData();
    static void PrintBehaviourSizes();












    // match: 0x017F4010
    static unsigned int GetNextBehaviourID() { return ++s_uCurrentBehaviourID; }
    static void InitialiseStatic();
    static void ShutdownStatic();
protected:
    virtual void OnActivate(); // vtable +0xD8
    virtual void OnDeactivate(); // vtable +0xDC
    virtual void OnPause(); // vtable +0xE0
    virtual void OnUnpause(); // vtable +0xE4
    virtual void RegisterCallbacks(); // vtable +0xE8
    virtual void UnregisterCallbacks(); // vtable +0xEC
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0xF0
    void ActivateBehavioursIfNecessary();




    // match: 0x0187DAB0
    void DoBehaviourUpdate(const float fTimeslice) { UpdateBehaviours(fTimeslice); }
    virtual void UpdateBehaviours(const float fTimeslice); // vtable +0xF4
    void UpdateAnimTmplState();
    void StartAnimTemplate(const Axon_Gamescene_AnimTemplate *pxAnimTemplate, const Asura_Vector_3 &xEndPos, const Asura_Quat &xEndOrientQ, const bool bUseClientMovement);
    void StopAnimTemplate();
    void RestartAnimTemplate();
    void SendAnimationSequenceData(const Axon_Gamescene_AnimSequenceData &xSequenceData) const;
    virtual unsigned int GetBehaviourSize(const unsigned int uBehaviourType) const; // vtable +0xF8
    virtual Asura_String GetBehaviourName(const unsigned int uBehaviourType) const; // vtable +0xFC
    virtual Axon_Behaviour *CreateBehaviourHere(const unsigned int uBehaviourType, void *pMemory); // vtable +0x100
    void DestroyAllBehaviours();
    Axon_Behaviour *CreateAndPushBehaviour(const unsigned int uBehaviourType, const bool bIncludeActivation);
    Axon_Behaviour *CreateAndPushBehaviourTree(const unsigned int uBTHashID, const bool bIncludeActivation);
    void SetShouldBufferMessages(const bool bBuffer);
    virtual void SetOwnerPhysicsObjectType(const int iType); // vtable +0x104
















    // match: 0x01449F30
    virtual void *GetAnimMappingData() const { return NULL; } // vtable +0x108
    virtual bool SetOwnerDebugTextStartPos(); // vtable +0x10C
    virtual void RenderHeadDebugText(); // vtable +0x110
    virtual void RenderFootDebugText(); // vtable +0x114




    // match: 0x01449F70
    virtual void InitialiseAtPositionParams(const Asura_Blueprint &xBlueprint) {} // vtable +0x118
    // match: 0x01464A20
    virtual void InitialiseTestParams(const Asura_Blueprint &xBlueprint) {} // vtable +0x11C
    virtual bool IsPosAndOriContextHigherPriority(unsigned int uCurrentContext, unsigned int uRequestedContext); // vtable +0x120
private:
    void PopDeactivateAndDestroyTopBehaviour();
    void AddToBottomOfStack(Axon_Behaviour *pxBehaviour);
    void FlushMessages();
    void EnsurePhyObjTypeStackHasCapacity(const unsigned int uRequiredCapacity, const bool bPreserveValues);
    static void OutputBehaviourMempoolContents(const Asura_ResizingMempool &xMempool);
    void UpdateHeadDebugText(const float fTimeslice);
protected:
    /* 0x0004 */ Axon_Brain_OwnerInterface &m_xOwnerInterface;
    /* 0x0008 */ int m_iBehaviourUpdateHandle;
    /* 0x000C */ Axon_Behaviour *m_pxFirstBehaviour;
    union {
        /* 0x0010 */ unsigned int m_uBrainFlags;
        struct {
            /* 0x0010:0 */ unsigned int m_bUpdatingBehaviours : 1;
            /* 0x0010:1 */ unsigned int m_bPaused : 1;
            /* 0x0010:2 */ unsigned int m_bActive : 1;
            /* 0x0010:3 */ unsigned int m_bCallbacksRegistered : 1;
            /* 0x0010:4 */ unsigned int m_bTeleportToInitialGS2Node : 1;
            /* 0x0010:5 */ unsigned int m_bShouldCallEndUpdate : 1;
            /* 0x0010:6 */ unsigned int m_bShouldSaveBehaviours : 1;
            /* 0x0010:7 */ unsigned int m_bPadding1 : 1;
            /* 0x0010:8 */ unsigned int m_ucGS2ActorCount : 8;
        };
    };
    /* 0x0014 */ Asura_List<Asura_Message> m_xMessageQueue;
    /* 0x0020 */ unsigned int m_uInitialGS2NodeGuid;
    /* 0x0024 */ unsigned int m_uInitialBTHashID;
    /* 0x0028 */ Asura_Collection_Vector<int> m_xOwnerPhyObjTypeStack;
    /* 0x0038 */ unsigned int m_uCurrentLookContext;
    /* 0x003C */ unsigned int m_uCurrentVelocityContext;
    /* 0x0040 */ unsigned int m_uCurrentOrientationContext;
    /* 0x0044 */ Axon_Gamescene_AnimSequenceData m_xCurrentAnimTmplData;
public:
    enum PendingAnimTmplCmd {
        NO_TMPL_CMD_PENDING = 0,
        PLAY_ANIM_TMPL = 1,
        STOP_ANIM_TMPL = 2,
        NUM_ANIM_TMPL_CMDS = 3,
    };
protected:
    /* 0x006C */ int m_iPendingAnimTmplCmd;
    /* 0x0070 */ Axon_Gamescene_AnimSequenceData m_xPendingAnimTmplData;
    /* 0x0098 */ Asura_Vector_2 m_xDebugTextPos;
    /* 0x00A0 */ bool m_bDebugTextPosOnScreen;
    /* 0x00A1 */ bool m_bBreakpointsDisabled;
    static const unsigned int uMAX_HEAD_DEBUG_TEXT_ENTRIES = 5;
public:
    struct DebugText {
        /* 0x0000 */ float m_fLifetime;
        /* 0x0004 */ float m_fRangeSq;
        /* 0x0008 */ unsigned int m_uColour;
        /* 0x000C */ unsigned int m_uID;
        /* 0x0010 */ Asura_String m_xText;
    };
protected:
    /* 0x00A4 */ Axon_Brain::DebugText m_axHeadDebugText[uMAX_HEAD_DEBUG_TEXT_ENTRIES];
    /* 0x0130 */ unsigned int m_uNumHeadDebugTextEntries;
private:
    /* 0x0134 */ unsigned int m_uMessageBufferCount;
    static const unsigned int uCURRENT_CHUNK_VERSION = 16;
    static unsigned int s_uCurrentBehaviourID;
    static Asura_ResizingMempool *s_pxSmallBehaviourMempool;
    static Asura_ResizingMempool *s_pxMediumBehaviourMempool;
    static Asura_ResizingMempool *s_pxLargeBehaviourMempool;
    static unsigned int s_uSmallAllocationCount;
    static unsigned int s_uMediumAllocationCount;
    static unsigned int s_uLargeAllocationCount;
    static Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > s_xBehaviourSizeTable;
    static Asura_Collection_HashTable<unsigned int,Asura_String,Asura_Default_Hash<unsigned int> > s_xBehaviourNameTable;
};

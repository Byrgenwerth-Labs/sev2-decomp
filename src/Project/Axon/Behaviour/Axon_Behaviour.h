#pragma once

#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"

class Asura_Chunk_Stream;
class Axon_Brain;
class Asura_Message;
class Asura_Blackboard;
struct Asura_Blackboard_Var_Ref;
class Asura_Any_Type;
class Asura_Vector_2;
class Axon_BehaviourParams;
// vtable: 0x01A12468
class Axon_Behaviour {
public:
    enum CanRunResult {
        CANNOT_RUN = 0,
        KEEP_EVALUATING = 1,
        CAN_RUN = 2,
    };

    Axon_Behaviour(const unsigned int, Axon_Brain &);
    virtual ~Axon_Behaviour() = 0;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    bool DoHandleMessage(const Asura_Message *);
    bool DoActivate();
    void DoDeactivate();
    virtual void DoPause();
    void DoUnpause();
    void DoPostLoadInitialise();
    void DoPerFrameUpdate(const float);
    virtual void DoUpdate(const float);
    Asura_Blackboard *DoGetBlackboardUp(const unsigned int) const;
    Asura_Blackboard *DoGetBlackboardDown(const unsigned int) const;
    bool DoGetBlackboardVar(const Asura_Blackboard_Var_Ref &, Asura_Any_Type &) const;
    bool DoSetBlackboardVar(const Asura_Blackboard_Var_Ref &, const Asura_Any_Type &);
    bool DoCanBeTerminated() const;
    void DoRequestTerminate();
    bool DoGetBlackboardVarName(const Asura_Blackboard_Var_Ref &, Asura_String &) const;
    static unsigned int DoGetNumActiveBehaviours(const Axon_Behaviour &);
    static void DoGetMinTextXOffset(const Axon_Behaviour &, float &, float &, unsigned int &, const unsigned int);
    void DoRenderDebugInfo(Asura_Vector_2 &, unsigned int &, const unsigned int);
    virtual const char *GetName() const;
    Axon_Behaviour *CreateChildWithType(const unsigned int, const Asura_Message *, const bool);
    void DestroyChildWithType(const unsigned int, const bool, const bool);
    void DestroyChildWithID(const unsigned int, const bool);
    void DestroyAllChildren();
    void LinkChild(Axon_Behaviour *);
    void LinkSibling(Axon_Behaviour *);
    void LinkParent(Axon_Behaviour *);
    void SetStackChild(Axon_Behaviour *);
    unsigned int GetNumChildren(const bool) const;
    Axon_Behaviour *GetSibling() const;
    Axon_Behaviour *GetChild() const;
    Axon_Behaviour *GetStackChild() const;
    Axon_Behaviour *GetParent() const;
    Axon_Behaviour *GetSiblingWithID(const unsigned int) const;
    Axon_Behaviour *GetChildWithID(const unsigned int) const;
    Axon_Behaviour *GetSiblingWithType(const unsigned int) const;
    Axon_Behaviour *GetParentWithType(const unsigned int) const;
    static Axon_Behaviour *GetChildWithType(const Axon_Behaviour *, const unsigned int, const bool);
    Axon_Behaviour *GetSiblingWithParamsUniqueID(const unsigned int) const;
    Axon_Behaviour *GetChildWithParamsUniqueID(const unsigned int) const;
    bool UnlinkSibling(Axon_Behaviour *);
    bool UnlinkChild(Axon_Behaviour *);
    Axon_Behaviour *UnlinkSiblingWithID(const unsigned int);
    Axon_Behaviour *UnlinkChildWithID(const unsigned int);
    Axon_Behaviour *UnlinkSiblingWithType(const unsigned int);
    Axon_Behaviour *UnlinkChildWithType(Axon_Behaviour *, const unsigned int, const bool);
    Axon_Brain &GetBrain() const;
    unsigned int GetID() const;
    unsigned int GetType() const;
    // match: 0x014AB780
    bool IsPaused() const { return m_bIsPaused; }
    bool IsFinished() const;
    bool IsInError() const;
    bool HasActivateBeenCalled() const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int) const;
    void SetFinished(const bool);
    void SetInError(const bool);
    // match: 0x01497080
    void SetRequestUpdateOnFinish(const bool bRequestUpdate) { m_bRequestUpdateOnFinish = bRequestUpdate; }
    static Axon_Behaviour *ReadTreeFromChunkStream(Axon_Brain *, Asura_Chunk_Stream &, bool &);
    static void WriteTreeToChunkStream(const Axon_Behaviour *, Asura_Chunk_Stream &);
    virtual void HandleParams(const Axon_BehaviourParams *);
    virtual void SetBTHashID(const unsigned int);
    virtual unsigned int GetBTHashID() const;
    virtual unsigned int GetParamsUniqueID() const;
    virtual const Axon_BehaviourParams &GetParams() const;
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual bool Activate();
    virtual void Deactivate();
    static const unsigned int uINVALID_ID;

protected:
    virtual bool HandleMessage(const Asura_Message *);
    virtual void Pause();
    virtual void Unpause();
    virtual void PostLoadInitialise();
    virtual void PerFrameUpdate(const float);
    virtual void Update(const float);
    virtual Asura_Blackboard *GetBlackboard(const unsigned int) const;
    virtual bool GetBlackboardVar(const Asura_Blackboard_Var_Ref &, Asura_Any_Type &) const;
    virtual bool SetBlackboardVar(const Asura_Blackboard_Var_Ref &, const Asura_Any_Type &);
    virtual bool CanTerminate() const;
    virtual void RequestTerminate();
    virtual bool GetBlackboardVarName(const Asura_Blackboard_Var_Ref &, Asura_String &) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &);
    virtual unsigned int GetDebugTextColour() const;

private:
    void DoDestroyChildren();
    const unsigned int m_uID;
    Axon_Brain &m_xBrain;
    union {
        unsigned int m_uBehaviourFlags;
        struct {
            unsigned int m_bActivateCalled : 1;
            unsigned int m_bIsPaused : 1;
            unsigned int m_bIsFinished : 1;
            unsigned int m_bIsInError : 1;
            unsigned int m_bRequestUpdateOnFinish : 1;
        };
    };
    const unsigned int m_uType;
    Axon_Behaviour *m_pxSibling;
    Axon_Behaviour *m_pxChild;
    Axon_Behaviour *m_pxStackChild;
    Axon_Behaviour *m_pxParent;
    static const unsigned int uCURRENT_TREE_CHUNK_VERSION = 0;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
// match: 0x01472F40
inline const char *Axon_Behaviour::GetName() const { return "Behaviour"; }


// match: 0x01880F60
inline void Axon_Behaviour::SetStackChild(Axon_Behaviour *pxBehaviour) { m_pxStackChild = pxBehaviour; }






// match: 0x0145DE60
inline Axon_Behaviour *Axon_Behaviour::GetSibling() const { return m_pxSibling; }
// match: 0x0145DEA0
inline Axon_Behaviour *Axon_Behaviour::GetChild() const { return m_pxChild; }
// match: 0x0144C180
inline Axon_Behaviour *Axon_Behaviour::GetStackChild() const { return m_pxStackChild; }
// match: 0x014581E0
inline Axon_Behaviour *Axon_Behaviour::GetParent() const { return m_pxParent; }













// match: 0x01467890
inline Axon_Brain &Axon_Behaviour::GetBrain() const { return m_xBrain; }
// match: 0x017F5F80
inline unsigned int Axon_Behaviour::GetID() const { return m_uID; }
// match: 0x0144F430
inline unsigned int Axon_Behaviour::GetType() const { return m_uType; }
// match: 0x01480790
inline bool Axon_Behaviour::IsFinished() const { return m_bIsFinished; }
// match: 0x01481B90
inline bool Axon_Behaviour::IsInError() const { return m_bIsInError; }
// match: 0x0145DEE0
inline bool Axon_Behaviour::HasActivateBeenCalled() const { return m_bActivateCalled; }
// match: 0x01472F80
inline bool Axon_Behaviour::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const { return false; }
// match: 0x0146EC70
inline void Axon_Behaviour::SetInError(const bool bInError) { m_bIsInError = bInError; }


// match: 0x014672E0
inline void Axon_Behaviour::HandleParams(const Axon_BehaviourParams *pxParams) {}
// match: 0x01467320
inline void Axon_Behaviour::SetBTHashID(const unsigned int uBTHashID) {}
// match: 0x01467360
inline unsigned int Axon_Behaviour::GetBTHashID() const { return 0; }








// match: 0x014673A0
inline Axon_Behaviour::CanRunResult Axon_Behaviour::CanRun() { return KEEP_EVALUATING; }












// match: 0x0146A720
inline bool Axon_Behaviour::HandleMessage(const Asura_Message *pxMessage) { return false; }
// match: 0x014673E0
inline void Axon_Behaviour::Pause() { m_bIsPaused = true; }
// match: 0x01467430
inline void Axon_Behaviour::Unpause() { m_bIsPaused = false; }
// match: 0x01467480
inline void Axon_Behaviour::PostLoadInitialise() {}



// match: 0x014674C0
inline Asura_Blackboard *Axon_Behaviour::GetBlackboard(const unsigned int uBlackboardTemplateHashID) const { return NULL; }
// match: 0x01467500
inline bool Axon_Behaviour::GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const { return false; }
// match: 0x01467540
inline bool Axon_Behaviour::SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType) { return false; }
// match: 0x01467580
inline bool Axon_Behaviour::CanTerminate() const { return true; }
// match: 0x014675C0
inline void Axon_Behaviour::RequestTerminate() {}

// match: 0x01467600
inline bool Axon_Behaviour::GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const { return false; }

// match: 0x0147A2D0
inline void Axon_Behaviour::RenderDebugInfo(Asura_Vector_2 &xTextPos) {}
// match: 0x01467640
inline unsigned int Axon_Behaviour::GetDebugTextColour() const { return 0xFFFFFFFF; }

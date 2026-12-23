#pragma once
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_Animation.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
class Asura_AVector3;
class Asura_Message;
class Asura_MoveData;
class Asura_MoveData_Animation;
class Asura_MoveData_OrientationInterpolation;
class Asura_MoveData_PositionInterpolation;
class Asura_Movement_System;
class Asura_Msg_Move;
class Asura_Quat;
// vtable: 0x01954FD0
class Asura_Move {
    friend class Asura_Movement_System;
public:
    enum OrientationUsage {
        ORIENTATION_NOT_USED = 0,
        ORIENTATION_SET_DIRECTLY = 1,
        NUM_ORIENTATION_USAGES = 2,
    };
    enum PositionUsage {
        POSITION_NOT_USED = 0,
        POSITION_SET_FROM_VELOCITY = 1,
        POSITION_SET_DIRECTLY = 2,
        NUM_POSITION_USAGES = 3,
    };
    Asura_Move(Asura_Movement_System &xParentSystem, const unsigned int uHash);
    // match: 0x00E5DA10
    virtual ~Asura_Move() {} // vtable +0x00
    void AddNextMove(Asura_Move *pxNext);
    void AddNextMove(const unsigned int uHash);
    void __cdecl SetNextMoves(unsigned int uCount, ...);
    void __cdecl SetNextMovesByHash(unsigned int uCount, ...);
    void ResetNextMoves();
    bool IsNextMove(unsigned int uHash) const;
    virtual bool HasFinished() const; // vtable +0x04
    // match: 0x00E5D830
    virtual bool CanBeAborted(const Asura_Msg_Move *pxStartMsg) const { return true; } // vtable +0x08
    // match: 0x00E5D870
    virtual bool CanBeStarted(const Asura_Msg_Move *pxStartMsg) const { return true; } // vtable +0x0C
    // match: 0x00E5D8B0
    virtual const char *GetName() const { return "<UNKNOWN MOVE>"; } // vtable +0x10




    // match: 0x00E49680
    const Asura_Movement_System &GetParentSystem() const { return m_xParentSystem; }
    // match: 0x015A9AF0
    void SetGravityIgnored(const bool bSet) { m_bGravityIgnored = bSet; }
    // match: 0x015AEBF0
    void SetAlwaysCheckNextMoves(const bool bSet) { m_bAlwaysCheckNextMoves = bSet; }
    // match: 0x015AD100
    void SetLoopAtEnd(const bool bSet) { m_bLoopAtEnd = bSet; }
    void SetSuppressStartMessage(const bool);
    // match: 0x00E52290
    void SetSuppressAbortMessage(const bool bSet) { m_bSuppressAbortMessage = bSet; }
    void SetSuppressFinishMessage(const bool);
    void SetSuppressAllMessages(const bool);
    // match: 0x0155D3E0
    bool IsGravityIgnored() const { return m_bGravityIgnored; }
    bool IsPlayingAnimation() const;
    float GetAnimationParametricTimer() const;
    // match: 0x00E59D40
    bool ShouldNextMoveIgnoreMovePos() const { return !GetPositionInterpolationData(); }
    // match: 0x00E59DA0
    bool ShouldNextMoveIgnoreMoveOri() const { return !GetOrientationInterpolationData(); }
    // match: 0x00E18EA0
    Asura_Move::OrientationUsage GetOrientationUsage() const { return static_cast<OrientationUsage>(m_eOrientationUsage); }
    // match: 0x00E18CB0
    Asura_Move::PositionUsage GetPositionUsage() const { return static_cast<PositionUsage>(m_ePositionUsage); }
    Asura_MoveData_Animation *GetAnimationData();
    // match: 0x017515D0
    const Asura_MoveData_Animation *GetAnimationData() const { return m_pxAnimationData; }
    // match: 0x00E496C0
    unsigned int GetHash() const { return m_uHash; }
    unsigned int GetAnimFlagsForLastFrame() const;
    bool GetSuppressStartMessage() const;
    // match: 0x00E522F0
    bool GetSuppressAbortMessage() const { return m_bSuppressAbortMessage; }
    bool GetSuppressFinishMessage() const;
    // match: 0x00E5DFC0
    Asura_Movement_System &GetParentSystem() { return m_xParentSystem; }
    // match: 0x00E59E00
    void UpdateFrameStamp() { m_uFrameStamp = Asura_Timers::GetFrameNumber(); }

    // match: 0x00E51C20
    bool StartedThisFrame() const { return m_uFrameStamp >= Asura_Timers::GetFrameNumber(); }
    static void SetDebugRenderGuid(unsigned int uGuid, int iIndex);
    typedef Asura_TemplateHashTree<Asura_Move *> NextMoveList;
protected:
    /* 0x0004 */ Asura_Movement_System &m_xParentSystem;
    /* 0x0008 */ unsigned int m_uHash;
    Asura_Move *GetNextMove();
    Asura_Move *GetInterruptingInitialMove();
    void InitialiseAnimation(Asura_MoveData_Animation &xAnimationData, Asura_AVector3 *pxSingularityAxis);
    void InitialiseOrientationInterpolation(Asura_MoveData_OrientationInterpolation &xOrientationInterpolationData);
    void InitialisePositionInterpolation(Asura_MoveData_PositionInterpolation &xPositionInterpolationData);
    virtual void Reset(); // vtable +0x14
    // match: 0x00E5D8F0
    virtual bool ShouldStart() const { return CanBeStarted(NULL); } // vtable +0x18
    virtual bool Start(const Asura_Msg_Move *pxStartMsg); // vtable +0x1C
    virtual Asura_Move *Update(); // vtable +0x20
    virtual void Render() const; // vtable +0x24
    virtual void Abort(); // vtable +0x28
    virtual void Finish(); // vtable +0x2C
    virtual void SendStartMsg(); // vtable +0x30
    virtual Asura_Message *CreateStartMsg() const; // vtable +0x34
    virtual void WriteToStartMsg(Asura_Message *pxMessage) const; // vtable +0x38
    virtual void CheckStatesToStart(); // vtable +0x3C
    virtual void UpdateStates(const float fTimeStep); // vtable +0x40
    virtual bool CalculatePosition(const float fTimeStep, Asura_AVector3 &xPosition) const; // vtable +0x44
    virtual bool CalculateOrientation(const float fTimeStep, Asura_Quat &xOrientation) const; // vtable +0x48
    virtual bool CalculateVelocity(const float fTimeStep, Asura_AVector3 &xVelocity) const; // vtable +0x4C
    // match: 0x00E5D960
    virtual bool ShouldCheckInitialMovesForInterrupt() const { return false; } // vtable +0x50
    // match: 0x00E589F0
    void SetOrientationUsage(Asura_Move::OrientationUsage eMethod) { m_eOrientationUsage = eMethod; }
    // match: 0x00E59140
    void SetPositionUsage(Asura_Move::PositionUsage eMethod) { m_ePositionUsage = eMethod; }
    bool IsReadyToStart(const Asura_MoveData &xMoveData) const;
    // match: 0x0159D5F0
    Asura_MoveData_PositionInterpolation *GetPositionInterpolationData() { return m_pxPositionInterpolationData; }
    // match: 0x00E59E60
    const Asura_MoveData_PositionInterpolation *GetPositionInterpolationData() const { return m_pxPositionInterpolationData; }
    // match: 0x0159D630
    Asura_MoveData_OrientationInterpolation *GetOrientationInterpolationData() { return m_pxOrientationInterpolationData; }
    // match: 0x00E59EA0
    const Asura_MoveData_OrientationInterpolation *GetOrientationInterpolationData() const { return m_pxOrientationInterpolationData; }
    virtual bool StartAnimation(); // vtable +0x54
    virtual bool UpdateAnimation(const float fTimeStep); // vtable +0x58
    virtual void FinishAnimation(); // vtable +0x5C
    void ResetAnimation();
    bool StartOrientationInterpolation();
    bool UpdateOrientationInterpolation(const float fTimeStep);
    virtual void FinishOrientationInterpolation(); // vtable +0x60
    void ResetOrientationInterpolation();
    bool StartPositionInterpolation();
    bool UpdatePositionInterpolation(const float fTimeStep);
    virtual void FinishPositionInterpolation(); // vtable +0x64
    void ResetPositionInterpolation();
    void SetParentSystemLSMOFinalOrientation(const Asura_Quat &xLSMOFinalOri);
    void SetParentSystemLSMOFinalPosition(const Asura_AVector3 &xLSMOFinalPos);
    void ClearFlags();
    static bool Traverse_GetNextMove(unsigned int uMoveHashID, Asura_Move **ppxMove, void *pUserData);
private:
    /* 0x000C */ Asura_TemplateHashTree<Asura_Move *> m_xNextMoveTree;
    /* 0x002C */ const Asura_Move *m_pxPrevMove;
    /* 0x0030 */ Asura_MoveData_Animation *m_pxAnimationData;
    /* 0x0034 */ Asura_MoveData_PositionInterpolation *m_pxPositionInterpolationData;
    /* 0x0038 */ Asura_MoveData_OrientationInterpolation *m_pxOrientationInterpolationData;
    /* 0x003C */ float m_fStationaryTimer;
    /* 0x0040 */ float m_fStationaryEpsilon;
    /* 0x0044 */ unsigned int m_uFrameStamp;
    union {
        /* 0x0048 */ unsigned int m_uFlags;
        struct {
            /* 0x0048:0 */ unsigned int m_bFinished : 1;
            /* 0x0048:1 */ unsigned int m_bGravityIgnored : 1;
            /* 0x0048:2 */ unsigned int m_bAlwaysCheckNextMoves : 1;
            /* 0x0048:3 */ unsigned int m_bLoopAtEnd : 1;
            /* 0x0048:4 */ unsigned int m_bSnapToPosAndOri : 1;
            /* 0x0048:5 */ unsigned int m_bClampVelocityY : 1;
            /* 0x0048:6 */ unsigned int m_bSuppressStartMessage : 1;
            /* 0x0048:7 */ unsigned int m_bSuppressAbortMessage : 1;
            /* 0x0048:8 */ unsigned int m_bSuppressFinishMessage : 1;
            /* 0x0048:9 */ unsigned int m_eOrientationUsage : 4;
            /* 0x0048:13 */ unsigned int m_ePositionUsage : 4;
        };
    };
};

#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Message_Lift_SetFlags;
class Asura_Physics_RigidBodyInstance;
class Asura_ServerNode_LiftNode;
class Asura_ServerNode_LiftSpline;
class Asura_Vector_3;
// vtable: 0x01952160
// vtable: 0x019521F8
// pdbx: 0x16081, 180 bytes, vtable 0x0195228C
// vtable: 0x0195228C
class Asura_ServerEntity_Lift : virtual public Asura_ServerEntity_PhysicalObject {
public:
    static Asura_ServerEntity_Lift *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_Lift> *GetList();
    virtual void PostLoadInitialise();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    static bool UpdateLift(unsigned int &uSpline, float &fProgress, bool &bReverse, const bool bAutoReverse, Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri, const unsigned int uGotoNodeGuid, Asura_ServerNode_LiftNode *&pxNodeArrivedAt, const bool bJustStarted);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsRunning() const;
    // match: 0x00E2C1E0
    bool GetReversing() const { return m_bReversing; }
    void SetRunning(const bool bRunning);
    void SetReversing(bool bReversing);
    void GotoNode(unsigned int uGuid);
    void TeleportToNode(unsigned int uGuid);
    bool GetAutoReverse() const;
    // match: 0x00E2FF30
    float GetProgress() const { return m_fProgress; }
    // match: 0x00E2FF70
    unsigned int GetSplineGuid() const { return m_uSplineGuid; }
    unsigned int *GetSplineGuidPtr();
    bool GetPauseOnCollide() const;
    bool GetCollideEnv() const;
    bool GetCollideStatic() const;
    bool GetCollideDynamic() const;
    // match: 0x00E2C440
    void SetAutoReverse(bool bAutoReverse) { m_bAutoReverse = bAutoReverse; }
    void SetProgress(float);
    // match: 0x00E2C4A0
    void SetPauseOnCollide(bool bPauseOnCollide) { m_bPauseOnCollide = bPauseOnCollide; }
    // match: 0x00E2C500
    void SetCollideEnv(bool bCollideEnv) { m_bCollideEnv = bCollideEnv; }
    // match: 0x00E2C560
    void SetCollideStatic(bool bCollideStatic) { m_bCollideStatic = bCollideStatic; }
    // match: 0x00E2C5C0
    void SetCollideDynamic(bool bCollideDynamic) { m_bCollideDynamic = bCollideDynamic; }
    unsigned int GetStartSoundEventHash() const;
    unsigned int GetStopSoundEventHash() const;
    unsigned int *GetStartSoundEventHashPointer();
    unsigned int *GetStopSoundEventHashPointer();
    void SendStartSound(bool);
    void SendStopSound(bool);
    bool ShouldSendStartSound() const;
    bool ShouldSendStopSound() const;
    static const Asura_ServerNode_LiftSpline *GetSplineFromNode(const Asura_ServerNode_LiftNode *pxNodeArrivedAt, const bool bReverse);
protected:
    Asura_ServerEntity_Lift(unsigned short usClassification);
    virtual ~Asura_ServerEntity_Lift();
    virtual void MakeClientUpdateMessage();
    void HandleLiftFlagsMessage(const Asura_Message_Lift_SetFlags *pxLiftMessage);
    void TriggerMessagesFromMovement(const Asura_ServerNode_LiftSpline *pxStartSpline, float fStartProgress, bool bStartReversed, const Asura_ServerNode_LiftSpline *pxEndSpline, float fEndProgress, bool bEndReversed, const bool bFinished);
    virtual bool IsInstanceBlockingMovement(const Asura_Physics_RigidBodyInstance *pxInstance, const Asura_Vector_3 &xLiftPos, const Asura_Matrix_3x3 &xLiftOri) const; // vtable +0x00
    union {
        /* 0x0008 */ unsigned int m_uLiftFlags;
        struct {
            /* 0x0008:0 */ unsigned int m_bOldActive : 1;
            /* 0x0008:1 */ unsigned int m_bReversing : 1;
            /* 0x0008:2 */ unsigned int m_bAutoReverse : 1;
            /* 0x0008:3 */ unsigned int m_bPauseOnCollide : 1;
            /* 0x0008:4 */ unsigned int m_bCollideEnv : 1;
            /* 0x0008:5 */ unsigned int m_bCollideStatic : 1;
            /* 0x0008:6 */ unsigned int m_bCollideDynamic : 1;
            /* 0x0008:7 */ unsigned int m_bRunning : 1;
            /* 0x0008:8 */ unsigned int m_bJustStarted : 1;
            /* 0x0008:9 */ unsigned int m_bSendStartSound : 1;
            /* 0x0008:10 */ unsigned int m_bSendStopSound : 1;
            /* 0x0008:11 */ unsigned int m_bAtNode : 1;
            /* 0x0008:12 */ unsigned int m_uLiftSpareFlags : 20;
        };
    };
    /* 0x000C */ float m_fProgress;
    /* 0x0010 */ unsigned int m_uSplineGuid;
    /* 0x0014 */ unsigned int m_uGotoNodeGuid;
    /* 0x0018 */ unsigned int m_uStartSoundEventHash;
    /* 0x001C */ unsigned int m_uStopSoundEventHash;
private:
    const Asura_ServerNode_LiftSpline *GetNextSpline(const Asura_ServerNode_LiftSpline *pxSpline, bool bForwards);
    void BlockLiftNodeLinks(const bool bBlock);
public:
    typedef Asura_ServerEntity_PhysicalObject PARENT;
private:
    static const unsigned int uCHUNK_VERSION;
    static Asura_Hashed_List<Asura_ServerEntity_Lift> s_xList;
};

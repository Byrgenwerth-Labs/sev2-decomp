#pragma once
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_List.h"
class Asura_AVector3;
class Asura_Chunk_Stream;
class Asura_ClientEntity_PhysicalObject;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Move;
class Asura_Quat;
class Asura_Vector_3;
// pdbx: 0x79A3, 8 bytes
class Asura_Msg_Move {
public:
    enum {
        ASURA_MSG_MOVE_FLAG_IGNOREDBYOWNER = 1,
        ASURA_MSG_MOVE_START_FLAG_FORCEABORT = 2,
    };
    // match: 0x00E521B0
    unsigned int GetMoveID() const { return m_uID; }
    void SetForceAbort(const bool bInput);
    // match: 0x00E521F0
    bool GetIgnoredByOwner() const { return (m_usAsuraFlags & ASURA_MSG_MOVE_FLAG_IGNOREDBYOWNER) != 0; }
    void SetIgnoredByOwner(const bool bInput);
    // match: 0x00E52240
    bool GetForceAbort() const { return (m_usAsuraFlags & ASURA_MSG_MOVE_START_FLAG_FORCEABORT) != 0; }
    // match: 0x00E5A400
    void SetMoveID(const unsigned int uInput) { m_uID = uInput; }
    // match: 0x00E5A450
    void ClearFlags() { m_usAsuraFlags = 0; m_usProjectFlags = 0; }
    unsigned short GetProjectFlags() const;
    void SetProjectFlags(unsigned short);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    unsigned int GetSizeOfChunkData() const;
protected:
    /* 0x0000 */ unsigned int m_uID;
    /* 0x0004 */ unsigned short m_usAsuraFlags;
    /* 0x0006 */ unsigned short m_usProjectFlags;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
class Asura_Msg_MoveChainComplete {
public:
    unsigned int GetInitialMoveID() const;
    // match: 0x00E539B0
    void SetInitialMoveID(const unsigned int uID) { m_uInitialMoveID = uID; }
    // match: 0x0157E4A0
    unsigned int GetFinalMoveID() const { return m_uFinalMoveID; }
    // match: 0x00E53A00
    void SetFinalMoveID(const unsigned int uID) { m_uFinalMoveID = uID; }
private:
    /* 0x0000 */ unsigned int m_uInitialMoveID;
    /* 0x0004 */ unsigned int m_uFinalMoveID;
};
// pdbx: 0x7C93, 56 bytes
class Asura_Msg_Move_Start_AnimTemplateAnim : public Asura_Msg_Move {
public:
    // match: 0x01538490
    unsigned int GetControllerGroupHash() const { return m_uControllerGroupHash; }
    // match: 0x015384D0
    unsigned int GetAnimTemplateUniqueID() const { return m_uAnimTemplateUniqueID; }
    // match: 0x01538510
    unsigned int GetAnimPriority() const { return m_uAnimPriority; }
    // match: 0x01538550
    float GetTemplateStartTime() const { return m_fTemplateStartTime; }
    // match: 0x01538590
    const Asura_Vector_3 &GetPosition() const { return m_xPos; }
    // match: 0x015385D0
    const Asura_Quat &GetOrientQ() const { return m_xOriQ; }
    // match: 0x01538610
    bool GetIsStartNotDestPosOri() const { return m_bIsStartNotDestPosOri; }
    // match: 0x01538650
    bool GetOwnerIsExternalControl() const { return m_bOwnerIsExternalControl; }
    // match: 0x017DE230
    void SetControllerGroupHash(const unsigned int uControllerGroupHash) { m_uControllerGroupHash = uControllerGroupHash; }
    // match: 0x017DE280
    void SetAnimTemplateUniqueID(const unsigned int uUniqueID) { m_uAnimTemplateUniqueID = uUniqueID; }
    // match: 0x017DE2D0
    void SetAnimPriority(const unsigned int uAnimPriority) { m_uAnimPriority = uAnimPriority; }
    // match: 0x017DE320
    void SetTemplateStartTime(const float fParametricStartTime) { m_fTemplateStartTime = fParametricStartTime; }
    // match: 0x017DE370
    void SetPosition(const Asura_Vector_3 &xPos) { m_xPos = xPos; }
    // match: 0x017DE3D0
    void SetOrientQ(const Asura_Quat &xOriQ) { m_xOriQ = xOriQ; }
    // match: 0x017DE430
    void SetIsStartNotDestPosOri(const bool bIsStartNotDestPosOri) { m_bIsStartNotDestPosOri = bIsStartNotDestPosOri; }
    // match: 0x017DE480
    void SetOwnerIsExternalControl(const bool bIsExternalControl) { m_bOwnerIsExternalControl = bIsExternalControl; }
private:
    /* 0x0008 */ unsigned int m_uControllerGroupHash;
    /* 0x000C */ unsigned int m_uAnimTemplateUniqueID;
    /* 0x0010 */ unsigned int m_uAnimPriority;
    /* 0x0014 */ float m_fTemplateStartTime;
    /* 0x0018 */ Asura_Vector_3 m_xPos;
    /* 0x0024 */ Asura_Quat m_xOriQ;
    /* 0x0034 */ bool m_bIsStartNotDestPosOri;
    /* 0x0035 */ bool m_bOwnerIsExternalControl;
};
// vtable: 0x019548AC
class Asura_Movement_System {
public:
    Asura_Movement_System(Asura_ClientEntity_PhysicalObject &xOwner);
    virtual ~Asura_Movement_System(); // vtable +0x00
    virtual void Update(); // vtable +0x04
    virtual void Render() const; // vtable +0x08
    virtual bool HandleMessage(const Asura_Message *pxMessage); // vtable +0x0C
    virtual void Reset(); // vtable +0x10
    void AddInitialMove(Asura_Move *pxMove);
    bool AbortCurrentMove(bool bForceAbort, bool bSuppressAbortMessage);
    // match: 0x00E51580
    virtual bool IsControlledByAnyPlayer(const unsigned int uGuid) const { return false; } // vtable +0x14
    bool IsControlledByAnyPlayer() const;
    // match: 0x00E515C0
    virtual bool IsControlledByLocalPlayer(const unsigned int uGuid) const { return false; } // vtable +0x18
    // match: 0x00E18E40
    void GetCurrentMoveOrientation(Asura_Matrix_3x3 &xOrientation) const { m_xCurrentMoveOrientation.ToMatrix(xOrientation); }
    void GetPreviousMovePosition(Asura_Vector_3 &) const;
    void GetPreviousMoveOrientation(Asura_Matrix_3x3 &) const;
    void GetPreviousMoveOrientation(Asura_Quat &) const;
    // match: 0x017698F0
    void GetInitialMoveOrientation(Asura_Matrix_3x3 &xOrientation) const { m_xInitialMoveOrientation.ToMatrix(xOrientation); }
    void GetInitialMoveOrientation(Asura_Quat &) const;
    // match: 0x00E18BC0
    void GetCurrentMovePosition(Asura_Vector_3 &xPosition) const { xPosition = m_xCurrentMovePosition; }
    // match: 0x00E18C60
    bool IsMoveInProgress() const { return m_pxCurrentMove != NULL; }
    // match: 0x01769950
    void GetInitialMovePosition(Asura_Vector_3 &xPosition) const { xPosition = m_xInitialMovePosition; }
    // match: 0x00E18FC0
    void GetCurrentMoveVelocity(Asura_Vector_3 &xVelocity) const { xVelocity = m_xCurrentMoveVelocity; }
    // match: 0x00E52FE0
    void GetCurrentMoveVelocity(Asura_AVector3 &xVelocity) const { xVelocity = m_xCurrentMoveVelocity; }
    void GetInitialMoveVelocity(Asura_Vector_3 &) const;
    void GetInitialMoveVelocity(Asura_AVector3 &) const;
    // match: 0x00E49700
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    const Asura_ClientEntity_PhysicalObject &GetOwner() const;
    // match: 0x00E18C20
    const Asura_Move *GetCurrentMove() const { return m_pxCurrentMove; }
    void GetInitialMovePosition(Asura_AVector3 &) const;
    const Asura_Move *GetMove(const unsigned int uHashID) const;
    Asura_Move *GetMove(const unsigned int uHashID);
    void UpdateMoveVelocityFromPosition(const float fTimeStep, const Asura_AVector3 &xPosition, const bool bWorldSpace);
    void UpdateMovePositionFromVelocity(const float fTimeStep, const Asura_AVector3 &xVelocity, const bool bWorldSpace);
    void UpdateMoveOrientationFromAngularVelocity(const float fTimerStep, const Asura_AVector3 &xAxis, const float fAngle, const bool bWorldSpace);
    // match: 0x00E53660
    void SetCurrentMoveOrientation(const Asura_Quat &xOrientation) { m_xPreviousMoveOrientation = m_xCurrentMoveOrientation; m_xCurrentMoveOrientation = xOrientation; }
    // match: 0x00E53040
    void SetCurrentMovePosition(const Asura_AVector3 &xPosition) { m_xPreviousMovePosition = m_xCurrentMovePosition; m_xCurrentMovePosition = xPosition; }
    void SetCurrentMoveVelocity(const Asura_Vector_3 &xVelocity);
    // match: 0x00E530C0
    void SetCurrentMoveVelocity(const Asura_AVector3 &xVelocity) { SetCurrentMoveVelocity(Asura_Vector_3(xVelocity)); }

    void SetInitialMoveOrientation(const Asura_Quat &);

    void SetInitialMovePosition(const Asura_AVector3 &);

    void SetInitialMoveVelocity(const Asura_AVector3 &);
    void GetLSMOInitialOrientation(Asura_Quat &) const;
    // match: 0x00E4E4C0
    // Asura_Movement_System::GetLSMOCurrentOrientation
    void GetLSMOCurrentOrientation(Asura_Quat &xOrientation) const { xOrientation = m_xLSMOCurrentOrientation; }
    void GetLSMOPreviousOrientation(Asura_Quat &) const;
    // match: 0x00E4E520
    // Asura_Movement_System::GetLSMOFinalOrientation
    void GetLSMOFinalOrientation(Asura_Quat &xOrientation) const { xOrientation = m_xLSMOFinalOrientation; }
    void GetLSMOInitialPosition(Asura_AVector3 &) const;

    void GetLSMOPreviousPosition(Asura_AVector3 &) const;

    static void DeferredUpdate();

protected:
    void AddMove(Asura_Move *pxMove);
    bool StartMove(Asura_Move &xMove, const Asura_Msg_Move *pxStartMsg);
    void SetSendChainCompleteMessages(bool bSendMessages);
    virtual void SendChainCompleteMessage(unsigned int uFinalMoveID) const; // vtable +0x1C
    unsigned int GetFirstMoveInChain() const;
    /* 0x0010 */ Asura_ClientEntity_PhysicalObject &m_xOwner;
    /* 0x0014 */ unsigned int m_uOwnerGuid;
    /* 0x0018 */ Asura_Message *m_pxPendingMoveMessage;
    /* 0x001C */ Asura_Move *m_pxCurrentMove;
private:
    /* 0x0020 */ Asura_List<Asura_Move> m_xInitialMoveList;
    /* 0x002C */ Asura_TemplateHashTree<Asura_Move *> m_xMasterMoveTree;
    /* 0x004C */ Asura_Vector_3 m_xCurrentMovePosition;
    /* 0x0058 */ Asura_Vector_3 m_xCurrentMoveVelocity;
    /* 0x0064 */ Asura_Quat m_xCurrentMoveOrientation;
    /* 0x0074 */ Asura_Vector_3 m_xInitialMovePosition;
    /* 0x0080 */ Asura_Vector_3 m_xInitialMoveVelocity;
    /* 0x008C */ Asura_Quat m_xInitialMoveOrientation;
    /* 0x00A0 */ Asura_AVector3 m_xPreviousMovePosition;
    /* 0x00B0 */ Asura_Quat m_xPreviousMoveOrientation;
    /* 0x00C0 */ Asura_AVector3 m_xLSMOInitialPosition;
    /* 0x00D0 */ Asura_Quat m_xLSMOInitialOrientation;
    /* 0x00E0 */ Asura_AVector3 m_xLSMOPreviousPosition;
    /* 0x00F0 */ Asura_Quat m_xLSMOPreviousOrientation;
    /* 0x0100 */ Asura_AVector3 m_xLSMOCurrentPosition;
    /* 0x0110 */ Asura_Quat m_xLSMOCurrentOrientation;
    /* 0x0120 */ Asura_AVector3 m_xLSMOFinalPosition;
    /* 0x0130 */ Asura_Quat m_xLSMOFinalOrientation;
    /* 0x0140 */ float m_fStationaryTimer;
    /* 0x0144 */ unsigned int m_uFirstMoveInChain;
    union {
        /* 0x0148 */ unsigned int m_uFlags;
        struct {
            /* 0x0148:0 */ unsigned int m_bUpdatingCurrentMove : 1;
            /* 0x0148:1 */ unsigned int m_bSendChainCompleteMessages : 1;
        };
    };
    static Asura_TemplateHashTree<Asura_Movement_System *> s_xDeferredUpdateTree;
    static bool s_bUseDeferredUpdate;
    static bool s_bRunningDeferredUpdate;
    friend class Asura_Move; // guess: Asura_Move's constructor, updates and interrupt search call the protected AddMove, SetLSMO* and read m_xInitialMoveList







public:
    // match: 0x00E585D0
    void GetCurrentMoveOrientation(Asura_Quat &xOrientation) const { xOrientation = m_xCurrentMoveOrientation; }
    // match: 0x00E58B50
    void GetCurrentMovePosition(Asura_AVector3 &xPosition) const { xPosition = m_xCurrentMovePosition; }
    // match: 0x00E5A9D0
    void GetPreviousMovePosition(Asura_AVector3 &xPosition) const { xPosition = m_xPreviousMovePosition; }
    // match: 0x00E57AD0
    Asura_ClientEntity_PhysicalObject &GetOwner() { return m_xOwner; }
    // match: 0x00E5C360
    bool IsControlledByLocalPlayer() const { return IsControlledByLocalPlayer(m_uOwnerGuid); }











    // match: 0x00E59EE0
    void SetCurrentMoveOrientation(const Asura_Matrix_3x3 &xOrientation) { m_xPreviousMoveOrientation = m_xCurrentMoveOrientation; m_xCurrentMoveOrientation.FromMatrix(xOrientation); }




    // match: 0x00E5A010
    void SetCurrentMovePosition(const Asura_Vector_3 &xPosition) { m_xPreviousMovePosition = m_xCurrentMovePosition; m_xCurrentMovePosition = xPosition; }




    // match: 0x00E5A090
    void SetInitialMoveOrientation(const Asura_Matrix_3x3 &xOrientation) { m_xInitialMoveOrientation.FromMatrix(xOrientation); }


    // match: 0x00E5A0F0
    void SetInitialMovePosition(const Asura_Vector_3 &xPosition) { m_xInitialMovePosition = xPosition; }


    // match: 0x00E5A150
    void SetInitialMoveVelocity(const Asura_Vector_3 &xVelocity) { ASURA_ASSERT((xVelocity.MagnitudeSquared() < (250.0f * 250.f)), "Suspicious velocity set for move."); m_xInitialMoveVelocity = xVelocity; }







    // match: 0x00E5CA40
    void GetLSMOCurrentPosition(Asura_AVector3 &xPosition) const { xPosition = m_xLSMOCurrentPosition; }
    // match: 0x00E583F0
    void GetLSMOFinalPosition(Asura_AVector3 &xPosition) const { xPosition = m_xLSMOFinalPosition; }

    // match: 0x014F4890
    static void SetUseDeferredUpdate(bool bUseDeferred) { s_bUseDeferredUpdate = bUseDeferred; }
protected:
    // match: 0x00E5AA30
    void ResetStationaryTimer() { m_fStationaryTimer = 0.0f; }
    // match: 0x00E5AA80
    bool UpdateStationaryTimer(const float fTimeStep, const float fMaxDuration) { m_fStationaryTimer += fTimeStep; return m_fStationaryTimer < fMaxDuration; }
    // match: 0x00E57B10
    void SetLSMOInitialOrientation(const Asura_Quat &xOrientation) { m_xLSMOInitialOrientation = xOrientation; m_xLSMOPreviousOrientation = xOrientation; m_xLSMOCurrentOrientation = xOrientation; }
    // match: 0x00E580F0
    void SetLSMOCurrentOrientation(const Asura_Quat &xOrientation) { m_xLSMOPreviousOrientation = m_xLSMOCurrentOrientation; m_xLSMOCurrentOrientation = xOrientation; }
    // match: 0x00E57BD0
    void SetLSMOFinalOrientation(const Asura_Quat &xOrientation) { m_xLSMOFinalOrientation = xOrientation; }
    // match: 0x00E57C40
    void SetLSMOInitialPosition(const Asura_AVector3 &xPosition) { m_xLSMOInitialPosition = xPosition; m_xLSMOPreviousPosition = xPosition; m_xLSMOCurrentPosition = xPosition; }
    // match: 0x00E58190
    void SetLSMOCurrentPosition(const Asura_AVector3 &xPosition) { m_xLSMOPreviousPosition = m_xLSMOCurrentPosition; m_xLSMOCurrentPosition = xPosition; }
    // match: 0x00E57CD0
    void SetLSMOFinalPosition(const Asura_AVector3 &xPosition) { m_xLSMOFinalPosition = xPosition; }
};

// match: 0x015969A0
inline void Asura_Movement_System::SetSendChainCompleteMessages(bool bSendMessages) { m_bSendChainCompleteMessages = bSendMessages; }

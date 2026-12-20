#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"

static const float fLOOKAT_TRIGGER_UPDATE_TIME = 0.2f;
static const float fLOOKAT_TRIGGER_ONE_OVER_STANDARD_FOV = 1.0f / (2.0f * Asura_Maths::ArcTangent(9.0f, 16.0f));

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;
class Asura_Vector_3;

// pdbx: 0x1F523, 128 bytes, vtable 0x01958648
class Asura_ServerEntity_LookAtTrigger : public Asura_ServerEntity_Trigger {
public:
    Asura_ServerEntity_LookAtTrigger(unsigned short usClassification, bool bActive);
    Asura_ServerEntity_LookAtTrigger(unsigned short usClassification, unsigned int uGuid);
    // match: 0x00E82A00
    virtual ~Asura_ServerEntity_LookAtTrigger() {}
    // match: 0x00E828C0
    virtual bool HasClientEntities() const { return true; }
    virtual void Update();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00E83010
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x00E82900
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(unsigned int uGuid);
protected:
    virtual bool ShouldTrigger();
    virtual bool ShouldUnTrigger();
    // match: 0x00E82940
    virtual bool IsTriggered() const { return static_cast<bool>(m_bTriggered); }
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void OnUnTrigger();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    /* 0x0028 */ float m_fMaxDistance;
    /* 0x002C */ float m_fMinDistance;
    /* 0x0030 */ float m_fCosMaxAngle;
    /* 0x0034 */ float m_fCosMinAngle;
    /* 0x0038 */ float m_fScreenEdgeDeadzone;
    /* 0x003C */ float m_fScreenCentreDeadzone;
    /* 0x0040 */ float m_fTime;
    /* 0x0044 */ float m_fInwardConeCosMaxAngle;
    /* 0x0048 */ unsigned int m_uTriggeringTypes;
    /* 0x004C */ int m_iSpecifiedPlayer;
    /* 0x0050 */ int m_iNumberRequired;
    /* 0x0054 */ Asura_Vector_3 m_xPosition;
    /* 0x0060 */ Asura_Vector_3 m_xDirection;
    union {
        /* 0x006C */ unsigned int m_uLookAtFlags;
        struct {
            /* 0x006C:0 */ unsigned int m_bUseScreenArea : 1;
            /* 0x006C:1 */ unsigned int m_bUseLOS : 1;
            /* 0x006C:2 */ unsigned int m_bResetTimeOnEarlyLookAway : 1;
            /* 0x006C:3 */ unsigned int m_bAdjustForFOV : 1;
            /* 0x006C:4 */ unsigned int m_bTriggered : 1;
            /* 0x006C:5 */ unsigned int m_bTriggerOnNotLooking : 1;
            /* 0x006C:6 */ unsigned int m_bTriggerOnce : 1;
        };
    };
    /* 0x0070 */ float m_fTimeRemaining;
    /* 0x0074 */ int m_iNumberCurrentlyTriggering;
    /* 0x0078 */ float m_fUpdateTimer;
    /* 0x007C */ int m_iClientNumberCurrentlyTriggering;
public:
    typedef Asura_ServerEntity_Trigger PARENT;
};

// guess: Asura_Msg_LookAtTrigger_ClientCountChange: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x1F525, 8 bytes
class Asura_Msg_LookAtTrigger_ClientCountChange {
public:
    /* 0x0000 */ int m_iPrevious;
    /* 0x0004 */ int m_iCurrent;
};

// guess: Asura_Msg_LookAtTrigger_ClientCreate: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x1F531, 56 bytes
class Asura_Msg_LookAtTrigger_ClientCreate {
public:
    /* 0x0000 */ float m_fMaxDistance;
    /* 0x0004 */ float m_fMinDistance;
    /* 0x0008 */ float m_fMaxAngleOrEdgeDeadzone;
    /* 0x000C */ float m_fMinAngleOrCentreDeadzone;
    /* 0x0010 */ float m_fInwardConeCosMaxAngle;
    /* 0x0014 */ unsigned int m_uTriggeringTypes;
    /* 0x0018 */ int m_iSpecifiedPlayer;
    /* 0x001C */ Asura_Vector_3 m_xPosition;
    /* 0x0028 */ Asura_Vector_3 m_xDirection;
    union {
        /* 0x0034 */ unsigned int m_uClientLookAtFlags;
        struct {
            /* 0x0034:0 */ unsigned int m_bUseScreenArea : 1;
            /* 0x0034:1 */ unsigned int m_bUseLOS : 1;
            /* 0x0034:2 */ unsigned int m_bTriggerOnNotLooking : 1;
            /* 0x0034:3 */ unsigned int m_bAdjustForFOV : 1;
        };
    };
};

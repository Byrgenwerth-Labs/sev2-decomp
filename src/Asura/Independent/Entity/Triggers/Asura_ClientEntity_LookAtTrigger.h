#pragma once

#include "Entity/Asura_Entity.h"
class Asura_Message;
// vtable: 0x019568D0
// vtable: 0x01956940
// pdbx: 0x1685C, 104 bytes
class Asura_ClientEntity_LookAtTrigger : public Asura_Entity_Client {
public:
    virtual ~Asura_ClientEntity_LookAtTrigger();
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    static void SetGetCanTriggerCallback(bool (__cdecl *pfnGetCanTriggerCallback)(int));
private:
    Asura_ClientEntity_LookAtTrigger(unsigned short usClassification, unsigned int uGuid);
    static bool (__cdecl *s_pfnGetCanTriggerCallback)(int);
    /* 0x000C */ float m_fMaxDistance;
    /* 0x0010 */ float m_fMinDistance;
    /* 0x0014 */ float m_fMaxAngleOrEdgeDeadzone;
    /* 0x0018 */ float m_fMinAngleOrCentreDeadzone;
    /* 0x001C */ float m_fInwardConeCosMaxAngle;
    /* 0x0020 */ unsigned int m_uTriggeringTypes;
    /* 0x0024 */ int m_iSpecifiedPlayer;
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Vector_3 m_xDirection;
    union {
        /* 0x0040 */ unsigned int m_uLookAtFlags;
        struct {
            /* 0x0040:0 */ unsigned int m_bUseScreenArea : 1;
            /* 0x0040:1 */ unsigned int m_bUseLOS : 1;
            /* 0x0040:2 */ unsigned int m_bTriggerOnNotLooking : 1;
            /* 0x0040:3 */ unsigned int m_bAdjustForFOV : 1;
            /* 0x0040:4 */ unsigned int m_bReceivedCreateMessage : 1;
        };
    };
    /* 0x0044 */ int m_iNumberCurrentlyTriggering;
    /* 0x0048 */ float m_fUpdateTimer;
public:
    typedef Asura_Entity_Client PARENT;
};

// match: 0x014E6090
inline void Asura_ClientEntity_LookAtTrigger::SetGetCanTriggerCallback(bool (__cdecl *pfnGetCanTriggerCallback)(int)) { Asura_ClientEntity_LookAtTrigger::s_pfnGetCanTriggerCallback = pfnGetCanTriggerCallback; }

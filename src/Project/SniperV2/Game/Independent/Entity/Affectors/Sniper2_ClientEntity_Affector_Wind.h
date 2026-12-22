#pragma once

#include "Entity/Asura_Entity.h"
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x019EE278
// vtable: 0x019EE2E8
// pdbx: 0x12245, 60 bytes
class Sniper2_ClientEntity_Affector_Wind : public Asura_Entity_Client {
public:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static void AddVars();
    static Asura_Entity *Create(const Asura_Message *pxMessage);
    static const Asura_Vector_3 &GetVelocity();
    static float GetMaxWindSpeed();
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    // match: 0x016F57C0
    static const Sniper2_ClientEntity_Affector_Wind *GetAffectorInstance() { return s_pxWindInstance; }
protected:
    Sniper2_ClientEntity_Affector_Wind(unsigned short usClassification);
    virtual ~Sniper2_ClientEntity_Affector_Wind();
    void SetVelocity(const Asura_Vector_3 &xVelocity);
    void SetAffectorParams();
    /* 0x000C */ Asura_Vector_3 m_xVelocity;
    /* 0x0018 */ float m_fLastServerTimestamp;
    /* 0x001C */ float m_fMaxWindSpeed;
    static Sniper2_ClientEntity_Affector_Wind *s_pxWindInstance;
    static int s_iAffectorHandle;
};

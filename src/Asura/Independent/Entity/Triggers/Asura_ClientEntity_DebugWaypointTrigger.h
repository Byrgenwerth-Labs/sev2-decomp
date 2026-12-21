#pragma once

#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Triggers/Asura_ServerEntity_DebugWaypointTrigger.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Visibility/Asura_Visibility_System.h"
class Asura_Bounding_Box;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x01956760
// vtable: 0x019567D0
// guess: Asura_ClientEntity_DebugWaypointTrigger: out-of-line functions in Asura_ClientEntity_DebugWaypointTrigger.cpp (13)
// pdbx: 0x1F624, 712 bytes
class Asura_ClientEntity_DebugWaypointTrigger : public Asura_Entity_Renderable {
public:
    Asura_ClientEntity_DebugWaypointTrigger(unsigned short usClassification);
    virtual ~Asura_ClientEntity_DebugWaypointTrigger();
    virtual void Render();
    virtual void Update();
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const;
    void SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void SetSkinAndAnimID(unsigned int uShapeID, unsigned int uAnimID, int iAnimFlags, float fAnimTimer);
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    static Asura_ClientEntity_DebugWaypointTrigger *Create(const Asura_Message *);
    static void SendRequestCreateMessage(unsigned int uGuid);
    static void SetEnableRender(bool);
    static bool GetEnableRender();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
private:
    void ProcessCreateMessage(const Asura_Message_DebugWaypoint_Create *pxData, float fTime);
    void ProcessClientUpdate(const Asura_Message_DebugWaypoint_ClientUpdate *pxData, float fTime);
    void BufferDebugText(bool bShowTitle, bool bShowText);
    /* 0x0058 */ Asura_Message_DebugWaypoint_Create m_xServerData;
    /* 0x021C */ Asura_Skin_Instance m_xSkinInstance;
    /* 0x02A0 */ float m_fTimer;
    /* 0x02A4 */ Asura_Visibility_Query m_xVisibilityQuery;
    union {
        /* 0x02A8 */ unsigned int m_uFlags;
        struct {
            /* 0x02A8:0 */ unsigned int m_bReady : 1;
            /* 0x02A8:1 */ unsigned int m_bTestsPassedLastFrame : 1;
            /* 0x02A8:2 */ unsigned int m_bDebugTextBuffered : 1;
        };
    };
public:
    typedef Asura_Entity_Renderable PARENT;
private:
    static Asura_Hashed_List<Asura_ClientEntity_DebugWaypointTrigger> s_xList;
    static bool s_bRenderDebugWaypointTriggerShapes;
};

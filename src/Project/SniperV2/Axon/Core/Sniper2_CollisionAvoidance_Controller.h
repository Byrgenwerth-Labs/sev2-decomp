#pragma once
#include "Collections/Asura_Collection_LinkedList.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Knowledge/KnowledgeSystemTypes/Axon_Knowledge_System_Standard.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Core/Axon_Brain.h"
class Axon_Project_Brain;
class Sniper2_Brain_Vehicle;
// guess: SNIPER2_AI_ALERT_STATE: read by 169 modules; narrowest common header (169 readers)
// pdbx: 0xD0A0, 4 bytes
enum SNIPER2_AI_ALERT_STATE {
    SNIPER2_ALERT_STATE_PASSIVE = 0,
    SNIPER2_ALERT_STATE_SUSPICIOUS = 1,
    SNIPER2_ALERT_STATE_ALERT = 2,
    SNIPER2_ALERT_STATE_AGGRESSIVE = 3,
    SNIPER2_ALERT_STATE_NUM_ENTRIES = 4,
};
// vtable: 0x019C7178
class Sniper2_CollisionAvoider {
public:
    class AvoidanceData {
    public:
        /* 0x0000 */ unsigned int m_uEntity;
        union {
            struct {
                /* 0x0004:0 */ unsigned int m_bActor : 1;
                /* 0x0004:1 */ unsigned int m_bMoveAsVehicle : 1;
                /* 0x0004:2 */ unsigned int m_bSphereStack : 1;
            };
            /* 0x0004 */ unsigned int m_uFlags;
        };
        /* 0x0008 */ Asura_Vector_3 m_xVelocity;
        /* 0x0020 */ Asura_OBB m_xOBB;
        /* 0x0070 */ Asura_Bounding_Box m_xAABB;
    };
    typedef Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> AvoidanceCollection;
    Sniper2_CollisionAvoider();
    virtual ~Sniper2_CollisionAvoider(); // vtable +0x00
    virtual void Update(const float fTimeslice); // vtable +0x04
    virtual void UpdateBoundingBox(); // vtable +0x08
    virtual unsigned int GetCollisionGroupsToCollideWith(); // vtable +0x0C
    virtual bool ShouldIgnoreHandle(int iHandleToIgnore); // vtable +0x10
    void RequestActiveAvoidance(const Sniper2_CollisionAvoider::AvoidanceData &xData);
    void AvoidanceComplete(unsigned int uEntityAvoided);
    Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> &GetPassiveAvoidanceList();
    // match: 0x01480A50
    Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> &GetActiveAvoidanceList() { return m_xActiveAvoidance; }
protected:
    /* 0x0004 */ Asura_Bounding_Box m_xAABB;
    /* 0x001C */ Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> m_xPassiveAvoidance;
    /* 0x003C */ Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> m_xActiveAvoidance;
};

// vtable: 0x019C7190
class Sniper2_CollisionAvoider_Actor : public Sniper2_CollisionAvoider {
public:
    typedef Sniper2_CollisionAvoider PARENT;
    Sniper2_CollisionAvoider_Actor();
    virtual ~Sniper2_CollisionAvoider_Actor();
    virtual void Update(const float fTimeslice);
    virtual void UpdateBoundingBox();
    virtual unsigned int GetCollisionGroupsToCollideWith();
    virtual bool ShouldIgnoreHandle(int iHandleToIgnore);
    // match: 0x01449FB0
    void SetBrain(Axon_Project_Brain *pxBrain) { m_pxBrain = pxBrain; }
protected:
    /* 0x005C */ Axon_Project_Brain *m_pxBrain;
};
// vtable: 0x019C71A8
class Sniper2_CollisionAvoider_Vehicle : public Sniper2_CollisionAvoider {
public:
    typedef Sniper2_CollisionAvoider PARENT;
    Sniper2_CollisionAvoider_Vehicle();
    virtual ~Sniper2_CollisionAvoider_Vehicle();
    virtual void Update(const float fTimeslice);
    virtual void UpdateBoundingBox();
    virtual unsigned int GetCollisionGroupsToCollideWith();
    virtual bool ShouldIgnoreHandle(int iHandleToIgnore);
    void SetBrain(Sniper2_Brain_Vehicle *pxBrain) { m_pxBrain = pxBrain; } // match: 0x01462F20
protected:
    /* 0x005C */ Sniper2_Brain_Vehicle *m_pxBrain;
};
// match: 0x0146B660
inline Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> &Sniper2_CollisionAvoider::GetPassiveAvoidanceList() { return m_xPassiveAvoidance; }

// match: 0x0143F510
inline Sniper2_CollisionAvoider::~Sniper2_CollisionAvoider() {}

// match: 0x0143F3E0
inline void Sniper2_CollisionAvoider::UpdateBoundingBox() {}

// match: 0x0143F420
inline unsigned int Sniper2_CollisionAvoider::GetCollisionGroupsToCollideWith() { return 0xFFFFFFFFu; }

// match: 0x0143F460
inline bool Sniper2_CollisionAvoider::ShouldIgnoreHandle(int iHandleToIgnore) { return false; }


// match: 0x01440050
inline Sniper2_CollisionAvoider_Actor::~Sniper2_CollisionAvoider_Actor() {}


















// match: 0x01440560
inline Sniper2_CollisionAvoider_Vehicle::~Sniper2_CollisionAvoider_Vehicle() {}

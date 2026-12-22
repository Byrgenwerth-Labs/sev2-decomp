#pragma once

class Asura_Physics_CollisionFX_Report;
































class Asura_Physics_CollisionFX_Report_Iterator {
public:
    Asura_Physics_CollisionFX_Report_Iterator();
    // match: 0x010EBF00
    ~Asura_Physics_CollisionFX_Report_Iterator() {}
    void Start();
    bool NotFinished();
    void Next();
    const Asura_Physics_CollisionFX_Report *GetCurrentReport();
private:
    const Asura_Physics_CollisionFX_Report *m_pxCurrent;
};













class Asura_Physics_CollisionFX_Report {
    friend class Asura_Physics_CollisionFX_Report_System;
    friend class Asura_Physics_CollisionFX_Report_Iterator;
public:
    Asura_Physics_CollisionFX_Report();
    // match: 0x01693E80
    ~Asura_Physics_CollisionFX_Report() {}


    bool IsObjectObjectCollision() const;
    // match: 0x011D10D0
    // Asura_Physics_CollisionFX_Report::IsEnvironmentCollision
    bool IsEnvironmentCollision() const { return m_uEntity2Guid == 0u; }


    // match: 0x011D1990
    // Asura_Physics_CollisionFX_Report::GetObject1EntityGuid
    unsigned int GetObject1EntityGuid() const { return m_uEntity1Guid; }

    // match: 0x011D5B20
    unsigned int GetObject2EntityGuid() const { return m_uEntity2Guid; }
    // match: 0x016931A0
    int GetObject1PhysicsHandle() const { return m_iEntity1PhysicsHandle; }
    // match: 0x016931E0
    int GetObject2PhysicsHandle() const { return m_iEntity2PhysicsHandle; }
    // match: 0x010EBF40
    const Asura_AVector3 &GetPosition() const { return m_xPosition; }


    // match: 0x010EBF80
    const Asura_AVector3 &GetRelVelocity() const { return m_xRelVelocity; }



    // match: 0x011D19D0
    // Asura_Physics_CollisionFX_Report::GetNormal
    const Asura_AVector3 &GetNormal() const { return m_xNormal; }
    // match: 0x011D1120
    // Asura_Physics_CollisionFX_Report::GetEnvironmentFaceID
    unsigned int GetEnvironmentFaceID() const { return m_uEnvironmentFaceID; }
    void SetPosition(const Asura_AVector3 &);
    // match: 0x010EC100
    void SetRelVelocity(const Asura_AVector3 &xRelVel) { m_xRelVelocity = xRelVel; }
    void SetNormal(const Asura_AVector3 &);
    // match: 0x01693EC0
    void SetPosition(const Asura_Vector_3 &xPosition) { m_xPosition = Asura_AVector3(xPosition); }
    // match: 0x01694040
    void SetRelVelocity(const Asura_Vector_3 &xRelVel) { m_xRelVelocity = Asura_AVector3(xRelVel); }
    // match: 0x016940C0
    void SetNormal(const Asura_Vector_3 &xNormal) { m_xNormal = Asura_AVector3(xNormal); }
    // match: 0x010EC160
    void SetEnvironmentFaceID(const unsigned int uID) { m_uEnvironmentFaceID = uID; }
    // match: 0x01694140
    void SetObjectObjectCollision(const unsigned int uEntity1Guid, const int iEntity1PhysicsHandle, unsigned int uEntity2Guid, const int iEntity2PhysicsHandle) {
        SetEntity1(uEntity1Guid, iEntity1PhysicsHandle);
        SetEntity2(uEntity2Guid, iEntity2PhysicsHandle);
    }
    void SetObjectObjectCollision(const unsigned int, unsigned int);

    // match: 0x010EC370
    void SetEnvironmentCollision(const unsigned int uGuid, const int iPhysicsHandle, const unsigned int uFaceID)
    {
        SetEntity1(uGuid, iPhysicsHandle);
        SetEntity2(0, 0);
        m_uEnvironmentFaceID = uFaceID;
    }
    void SetEnvironmentCollision(const unsigned int, const unsigned int);







private:
    // match: 0x010EC1B0
    void SetEntity1(const unsigned int uGuid, const int iPhysicsHandle)
    {
        m_uEntity1Guid = uGuid;
        m_iEntity1PhysicsHandle = iPhysicsHandle;
    }
    // match: 0x010EC200
    void SetEntity2(const unsigned int uGuid, const int iPhysicsHandle)
    {
        m_uEntity2Guid = uGuid;
        m_iEntity2PhysicsHandle = iPhysicsHandle;
    }


    // match: 0x010EC6B0
    const Asura_Physics_CollisionFX_Report *GetNext() const { return m_pxNext; }

    Asura_AVector3 m_xPosition;
    Asura_AVector3 m_xRelVelocity;
    Asura_AVector3 m_xNormal;
    unsigned int m_uEntity1Guid;
    unsigned int m_uEntity2Guid;
    int m_iEntity1PhysicsHandle;
    int m_iEntity2PhysicsHandle;
    unsigned int m_uEnvironmentFaceID;
    Asura_Physics_CollisionFX_Report *m_pxNext;
};



















class Asura_Physics_CollisionFX_Report_System {
    friend class Asura_Physics_CollisionFX_Report_Iterator;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void AddReport(const Asura_AVector3 &xPosition, const Asura_AVector3 &xRelVelocity, const unsigned int uEntity1Guid, const int iPhysicsHandle1, const unsigned int uEntity2Guid, const int iPhysicsHandle2, const Asura_AVector3 &xCollisionAxis);
    static void AddReport(const Asura_AVector3 &xPosition, const Asura_AVector3 &xRelVelocity, const Asura_AVector3 &xNormal, const unsigned int uEntityGuid, const int iEntityPhysicsHandle, const unsigned int uEnvironmentFaceID);
    static void ClearAllReports();
    static void DebugRender();
private:






    // match: 0x010EC5B0
    static const Asura_Physics_CollisionFX_Report *GetFirstReport() { return s_pxFirstReport; }
    static Asura_Physics_CollisionFX_Report *s_pxFirstReport;
};

#pragma once

class Asura_AVector3;
















// pdbx: 0x4934, 12 bytes
class Asura_Physics_ObjectCollisionReport {
public:
    friend class Asura_Physics_RigidBodyInstance;

    // match: 0x014CE1A0
    unsigned int GetEntityGuid() const
    {
        return m_uEntityGuid;
    }
    // match: 0x0112C670
    int GetPhysicsHandle() const
    {
        return m_iPhysicsHandle;
    }
    // match: 0x0112C6B0
    const Asura_Physics_ObjectCollisionReport *GetNextReport() const
    {
        return m_pxNextReport;
    }
private:
    Asura_Physics_ObjectCollisionReport();
    ~Asura_Physics_ObjectCollisionReport();
    /* 0x0000 */ int m_iPhysicsHandle;
    /* 0x0004 */ unsigned int m_uEntityGuid;
    /* 0x0008 */ Asura_Physics_ObjectCollisionReport *m_pxNextReport;
};








// pdbx: 0x4947, 32 bytes
class Asura_Physics_EnvironmentCollisionReport {
public:
    friend class Asura_Physics_RigidBodyInstance;

    // match: 0x0112C980
    unsigned int GetFaceID() const { return m_uFaceID; }



    // match: 0x015C6EC0
    const Asura_AVector3 &GetFaceNormal() const { return m_xNormal; }
    unsigned short GetPolyFlags() const;












    // match: 0x0112C9C0
    const Asura_Physics_EnvironmentCollisionReport *GetNextReport() const
    {
        return m_pxNextReport;
    }
private:
    Asura_Physics_EnvironmentCollisionReport();
    ~Asura_Physics_EnvironmentCollisionReport();
    /* 0x0000 */ Asura_AVector3 m_xNormal;
    /* 0x0010 */ unsigned int m_uFaceID;
    /* 0x0014 */ Asura_Physics_EnvironmentCollisionReport *m_pxNextReport;
};

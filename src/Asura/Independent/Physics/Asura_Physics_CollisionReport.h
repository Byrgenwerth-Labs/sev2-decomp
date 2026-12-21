#pragma once

class Asura_AVector3;
















// pdbx: 0x4934, 12 bytes
class Asura_Physics_ObjectCollisionReport {
public:


    // match: 0x014CE1A0
    unsigned int GetEntityGuid() const
    {
        return m_uEntityGuid;
    }
    int GetPhysicsHandle() const;
    const Asura_Physics_ObjectCollisionReport *GetNextReport() const;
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
    unsigned int GetFaceID() const;
    const Asura_AVector3 &GetFaceNormal() const;
    unsigned short GetPolyFlags() const;
    const Asura_Physics_EnvironmentCollisionReport *GetNextReport() const;
private:
    Asura_Physics_EnvironmentCollisionReport();
    ~Asura_Physics_EnvironmentCollisionReport();
    /* 0x0000 */ Asura_AVector3 m_xNormal;
    /* 0x0010 */ unsigned int m_uFaceID;
    /* 0x0014 */ Asura_Physics_EnvironmentCollisionReport *m_pxNextReport;
};

#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Euler_3;
template <typename T> class Asura_Hashed_List;
class Asura_OrientedVolume;
class Asura_Physics_ForceField_Conveyor;
class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x1FB85, 124 bytes, vtable 0x0194B780
class Asura_ServerEntity_ForceField_Conveyor : public Asura_ServerEntity_ActivatableWithPosition {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    Asura_ServerEntity_ForceField_Conveyor(unsigned short usClassification, bool bInitiallyActive);
    Asura_ServerEntity_ForceField_Conveyor(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Asura_ServerEntity_ForceField_Conveyor();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static Asura_Entity *Create(unsigned int uGuid);
    static Asura_ServerEntity_ForceField_Conveyor *FindEntity(const unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_ForceField_Conveyor> *GetList();
    unsigned int GetNumberOfVolumes();
    Asura_Bounding_Box *GetVolumeBox(unsigned int);
    Asura_Quat *GetVolumeOrient(unsigned int);
    void SetForce(Asura_Vector_3);
    // match: 0x00DCA830
    const Asura_Vector_3 GetForce() const { return m_xForce; }
    void SetForceEuler(Asura_Euler_3);
    const Asura_Euler_3 GetForceEuler() const;
    void CreatePhysicsFields();
    void DestroyPhysicsFields();
    void SetFieldsActive(bool bActive);
    virtual void OnActivation();
    virtual void OnDeactivation();
protected:
    /* 0x0058 */ Asura_Vector_3 m_xForce;
    /* 0x0064 */ Asura_Euler_3 m_xForceEuler;
    /* 0x0070 */ unsigned int m_uNumVolumes;
    /* 0x0074 */ Asura_OrientedVolume *m_pxVolumes;
    /* 0x0078 */ Asura_Physics_ForceField_Conveyor **m_ppxConveyor;
public:
    typedef Asura_ServerEntity_ActivatableWithPosition PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_ForceField_Conveyor> s_xList;
};

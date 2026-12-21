#pragma once

#include "Entity/CameraVolume/Sniper2_CameraVolumeData.h"
#include "Entity/Triggers/Asura_ClientEntity_CameraVolume.h"
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Vector_3;
// vtable: 0x019EB720
// vtable: 0x019EB790
// pdbx: 0x15C39, 188 bytes
class Sniper2_ClientEntity_CameraVolume : public Asura_ClientEntity_CameraVolume {
    friend class Sniper2_ServerEntity_CameraVolume;
public:
    typedef Asura_ClientEntity_CameraVolume PARENT;
    virtual ~Sniper2_ClientEntity_CameraVolume();
    static Asura_Entity *Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    const Sniper2_CameraVolumeData &GetProperties() const;
protected:
    Sniper2_ClientEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid);
    /* 0x0024 */ Sniper2_CameraVolumeData m_xProperties;
public:
    // match: 0x01605060
    static Sniper2_ClientEntity_CameraVolume *FindEntity(unsigned int uGuid)
    {
        return static_cast<Sniper2_ClientEntity_CameraVolume *>(Asura_ClientEntity_CameraVolume::FindEntity(uGuid));
    }
    static const Sniper2_ClientEntity_CameraVolume *FindVolume(const Asura_Vector_3 &, const unsigned int, const unsigned int);
};

#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;
class Asura_VolumeGroup;

// pdbx: 0x14A55, 64 bytes, vtable 0x019F0168
class Sniper2_ServerEntity_MarkupVolume : public Asura_Entity_Server {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    virtual bool Contains(const Asura_Vector_3 &xPosition) const; // vtable +0x7C
    unsigned int GetNumberOfVolumes() const;
    Asura_Quat *GetVolumeOrient(unsigned int) const;
    Asura_Volume *GetVolume(unsigned int);
    void AddVolume(Asura_Volume *);
    void RemoveVolume(Asura_Volume *);
    void RemoveVolume(unsigned int);
    void DisplaceVolumes(Asura_Vector_3 &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool CanBeSavedToChunk() const;
    virtual void PostLoadInitialise();
    virtual bool HasClientEntities() const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_Entity *Create(const unsigned int uGuid);
    static Sniper2_ServerEntity_MarkupVolume *GetVolumeThatContainsPosition(const Asura_Vector_3 &xPosition, const unsigned int uCurrentGPVGuid);
    static Sniper2_ServerEntity_MarkupVolume *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ServerEntity_MarkupVolume> *GetList();
    void SetPosition(const Asura_Vector_3 &);
    const Asura_Vector_3 &GetPosition() const;
    Asura_VolumeGroup *GetVolumes() const;
    int GetNumVolumes() const;
    void ReadFromBlueprint();
    bool GetIsIndoors() const;
protected:
    Sniper2_ServerEntity_MarkupVolume(const unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_MarkupVolume();
    /* 0x0028 */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x002C */ int m_iNumVolumes;
    /* 0x0030 */ Asura_Vector_3 m_xPosition;
    /* 0x003C */ bool m_bIsIndoors;
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_MarkupVolume> s_xList;
};

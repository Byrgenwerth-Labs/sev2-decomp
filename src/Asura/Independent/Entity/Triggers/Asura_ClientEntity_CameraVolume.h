#pragma once

#include "Entity/Triggers/Asura_ClientEntity_Activatable.h"
#include "Volume/Asura_VolumeGroup.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_OrientedVolume;
class Asura_Vector_3;

// pdbx: 0x15C09, 16 bytes, vtable 0x01956520
class Asura_CameraMultiVolume {
public:
    Asura_CameraMultiVolume();
    virtual ~Asura_CameraMultiVolume(); // vtable +0x00
    int GetNumVolumes() const;
    int GetPriority() const;
    const Asura_OrientedVolume *GetVolume(const int) const;
    Asura_OrientedVolume *GetVolume(const int);
    void Displace(const Asura_Vector_3 &xMove);
    Asura_CameraMultiVolume &operator=(const Asura_CameraMultiVolume &xOther);
    bool Contains(const Asura_Vector_3 &xPosition) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    static void SkipChunkStream(Asura_Chunk_Stream &xStream);
    void ConvertToVolumeGroup(Asura_VolumeGroup &xVolumeGroup);
private:
    /* 0x0004 */ int m_iNumOBB;
    /* 0x0008 */ Asura_OrientedVolume *m_pxVolumes;
    /* 0x000C */ int m_iPriority;
    static const int s_iCurrentChunkVersion;
};

// pdbx: 0x15C22, 64 bytes
class Asura_ClientEntity_CameraVolume : public Asura_ClientEntity_Activatable {
    friend class Asura_ServerEntity_CameraVolume;
public:
    typedef Asura_ClientEntity_Activatable PARENT;
    virtual ~Asura_ClientEntity_CameraVolume();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    const Asura_VolumeGroup &GetMultiVolume() const;
    virtual void SetOwnerGuid(const unsigned int uOwnerGuid); // vtable +0x18
    virtual unsigned int GetOwnerGuid(); // vtable +0x1C
    static Asura_ClientEntity_CameraVolume *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Asura_ClientEntity_CameraVolume> *GetList();
    void SetPriority(int);
    int GetPriority() const;
    static const Asura_ClientEntity_CameraVolume *FindVolume(const Asura_Vector_3 &xPosition, const unsigned int uPreviousVolume, const unsigned int uGuidRequesting);
protected:
    Asura_ClientEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid);
    virtual bool CheckVolume(const Asura_Vector_3 &xPosition, int &iPriority, unsigned int uGuidRequesting) const; // vtable +0x20
    /* 0x000C */ Asura_VolumeGroup m_xVolume;
    /* 0x001C */ unsigned int m_uOwnerGuid;
    /* 0x0020 */ int m_iPriority;
private:
    static Asura_Hashed_List<Asura_ClientEntity_CameraVolume> s_xList;
    static const int s_iCurrentChunkVersion;
};

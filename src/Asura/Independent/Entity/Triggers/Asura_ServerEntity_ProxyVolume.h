#pragma once

#include "Collections/Asura_Collection_SortedVector.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Volume/Asura_VolumeGroup.h"

class Asura_Chunk_Stream;
class Asura_Message;



















































// vtable: 0x01958EC0
// pdbx: 0x1F41E, 80 bytes
class Asura_ServerEntity_ProxyVolume : public Asura_Entity_Server {


    enum SpecifiedEntityTypeOperation {
        EXCLUDE_SPECIFIED_ENTITY_TYPES = 0,
        CHECK_SPECIFIED_ENTITY_TYPES_ONLY = 1,
        NUM_SPECIFIED_ENTITY_TYPE_OPERATIONS = 2,
    };
public:
    virtual ~Asura_ServerEntity_ProxyVolume();
    static void Create(const unsigned int, Asura_Chunk_Stream &);
    static Asura_Entity *Create(const unsigned int);
    virtual bool HandleMessage(const Asura_Message *);
    // match: 0x00E86EA0
    // Asura_ServerEntity_ProxyVolume::HasClientEntities
    virtual bool HasClientEntities() const { return false; }
    bool SendMessageIfContained(const Asura_Message *, const unsigned int, const Asura_Vector_3 &) const;
    bool SendMessageIfOverlapping(const Asura_Message *, const unsigned int, const Asura_Bounding_Box &) const;
    Asura_VolumeGroup &GetVolumeGroup();
    const Asura_VolumeGroup &GetVolumeGroup() const;
    static Asura_ServerEntity_ProxyVolume *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_ProxyVolume> *GetList();
protected:










    // match: 0x00E86EE0
    // Asura_ServerEntity_ProxyVolume::CanBeSavedToChunk
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    bool CanSendMessageToEntity(const unsigned short) const;
    class ServerInstancesOverlapFunctor;
    typedef Asura_Entity_Server PARENT;
    typedef Asura_Collection_SortedVector<unsigned short,unsigned short,Asura_GeneralPurposeFunctors::LessThan<unsigned short> > SpecifiedEntityTypeCollection;
private:
    /* 0x0028 */ Asura_VolumeGroup m_xVolumeGroup;
    /* 0x0038 */ Asura_Collection_SortedVector<unsigned short,unsigned short,Asura_GeneralPurposeFunctors::LessThan<unsigned short> > m_xSpecifiedEntityTypes;
    /* 0x004C */ unsigned int m_uSpecifiedEntityTypeOperation;
    static Asura_Hashed_List<Asura_ServerEntity_ProxyVolume> s_xList;
    static const unsigned int s_uChunkVersion;
    Asura_ServerEntity_ProxyVolume(const unsigned short, const unsigned int);
    Asura_ServerEntity_ProxyVolume();
    Asura_ServerEntity_ProxyVolume(const Asura_ServerEntity_ProxyVolume &);
    Asura_ServerEntity_ProxyVolume &operator=(const Asura_ServerEntity_ProxyVolume &);
};

// guess: Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor: its out-of-line functions are in asura_serverentity_proxyvolume.cpp (3)
// vtable: 0x0195900C
// pdbx: 0x1F430, 24 bytes
class Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor : public Asura_Container_ServerFunctor {

public:
    ServerInstancesOverlapFunctor(const Asura_ServerEntity_Container &, const Asura_VolumeGroup &);
private:
    ServerInstancesOverlapFunctor();
    ServerInstancesOverlapFunctor(const Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor &);
public:
    virtual void Process(const Asura_ServerContainerInstance *);
    bool AllInstancesOverlap() const;
    typedef Asura_Container_ServerFunctor PARENT;
private:
    /* 0x0008 */ const Asura_ServerEntity_Container &m_xServer;
    /* 0x000C */ const Asura_VolumeGroup &m_xVolumeGroup;
    /* 0x0010 */ unsigned int m_uNumInstances;
    /* 0x0014 */ unsigned int m_uNumOverlappingInstances;
    Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor &operator=(const Asura_ServerEntity_ProxyVolume::ServerInstancesOverlapFunctor &);
};

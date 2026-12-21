#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_AI_NavConnection_Index;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_OrientedVolume;

// guess: Asura_ServerEntity_WaypointBlockerVolume: out-of-line functions in Asura_ServerEntity_WaypointBlockerVolume.cpp (16)
// pdbx: 0x1F355, 112 bytes, vtable 0x01959AC8
class Asura_ServerEntity_WaypointBlockerVolume : public Asura_ServerEntity_ActivatableWithPosition {
public:
    typedef Asura_ServerEntity_ActivatableWithPosition PARENT;
    Asura_ServerEntity_WaypointBlockerVolume(unsigned short usClassification, bool bActive);
    Asura_ServerEntity_WaypointBlockerVolume(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_WaypointBlockerVolume();
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();
    virtual void PreDestructionShutdown();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    void UpdateWaypointLinkBlocks();
    static Asura_ServerEntity_WaypointBlockerVolume *FindEntity(unsigned int);
    static Asura_Hashed_List<Asura_ServerEntity_WaypointBlockerVolume> *GetList();
protected:
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void OnDestruction();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void BlockLinks(bool bBlockLinks); // vtable +0x90
    /* 0x0058 */ float m_fSphericalVolumeRadius;
    /* 0x005C */ int m_iNumVolumes;
    /* 0x0060 */ Asura_OrientedVolume *m_pxVolumes;
    /* 0x0064 */ unsigned int m_uNumLinksToBlock;
    /* 0x0068 */ Asura_AI_NavConnection_Index *m_pxLinksToBlock;
    union {
        /* 0x006C */ unsigned int m_uWBVFlags;
        /* 0x006C:0 */ unsigned int m_bBlockedLinks : 1;
    };
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2u;
    static Asura_Hashed_List<Asura_ServerEntity_WaypointBlockerVolume> s_xList;
};

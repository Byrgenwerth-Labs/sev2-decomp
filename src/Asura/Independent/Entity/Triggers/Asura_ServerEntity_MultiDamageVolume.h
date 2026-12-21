#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"
#include "Volume/Asura_VolumeGroup.h"

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_OBB;
class Asura_Vector_3;





















// pdbx: 0x1592B, 88 bytes, vtable 0x01958B58
class Asura_ServerEntity_MultiDamageVolume : public Asura_ServerEntity_Activatable {
public:
    struct ChunkData {
        enum {
            CURRENT_VERSION = 2,
        };
    };
    Asura_ServerEntity_MultiDamageVolume(unsigned short usClassification, unsigned int uGuid);
    Asura_ServerEntity_MultiDamageVolume(unsigned short usClassification, Asura_Bounding_Box &xBox, bool bInitiallyActive);
    virtual ~Asura_ServerEntity_MultiDamageVolume();
    /* 0x0028 */ int m_iListFlags;
    bool Overlaps(const Asura_Bounding_Box &xBox);
    bool Contains(const Asura_Vector_3 &xPos) const;





    // match: 0x01527270
    bool IntersectsOBB(const Asura_OBB &xOBB) const { return m_pxVolumeGroup->IntersectsOBB(xOBB); }
    void SetPhysicalObjectParentGuid(const unsigned int);
    unsigned int GetPhysicalObjectParentGuid() const;
    void UpdatePreviousParentObjectPosition();
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();












    // match: 0x00E85080
    static const Asura_Hashed_List<Asura_ServerEntity_MultiDamageVolume> *GetList() { return &s_xList; }
    static Asura_ServerEntity_MultiDamageVolume *FindEntity(unsigned int);
protected:
    virtual void Update();
    virtual void ApplyDamage(); // vtable +0x90
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;


    // match: 0x00E84080
    virtual void MakeClientUpdateMessage() {}
    /* 0x002C */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x0030 */ float m_fDamageRate;
    union {
        struct {
            /* 0x0034:0 */ unsigned int m_bUsesDynamicsWhenActive : 1;
            /* 0x0034:1 */ unsigned int m_bVolumesBlockWaypointCreation : 1;
            /* 0x0034:2 */ unsigned int m_bInstantDeath : 1;
            /* 0x0034:3 */ unsigned int m_bDoneTestWhenUsingDynamics : 1;
            /* 0x0034:4 */ unsigned int m_bRotateWithParent : 1;
            /* 0x0034:5 */ unsigned int SpareBits : 27;
        };
        /* 0x0034 */ unsigned int m_uFlags;
    };
    static const int s_iMaxNumberOfLists;
public:
    typedef Asura_ServerEntity_Activatable PARENT;
private:
    /* 0x0038 */ unsigned int m_uParentObjectGuid;
    /* 0x003C */ Asura_Vector_3 m_xPreviousParentObjectPosition;
    /* 0x0048 */ Asura_Quat m_xPreviousParentObjectOrient;
    static Asura_Hashed_List<Asura_ServerEntity_MultiDamageVolume> s_xList;
};

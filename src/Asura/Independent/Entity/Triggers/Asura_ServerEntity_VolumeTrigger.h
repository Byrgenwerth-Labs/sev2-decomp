#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Entity/Asura_Entity_Classification.h"
class Asura_Any_Type;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;

#define iASURA_VOLUME_TRIGGER_CHUNK_VERSION_SERVER 5


// vtable: 0x019598D0
class Asura_ServerEntity_VolumeTrigger : public Asura_ServerEntity_Trigger {
public:
    virtual ~Asura_ServerEntity_VolumeTrigger();
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);





    // match: 0x00E90A90
    virtual bool Contains(const Asura_Vector_3 &xPosition) const { return m_pxVolumeGroup->Contains(xPosition); } // vtable +0xA4
    // match: 0x00E90AF0
    virtual bool IntersectsOBB(const Asura_OBB &xOBB) const { return m_pxVolumeGroup->IntersectsOBB(xOBB); } // vtable +0xA8
    // match: 0x00E90B50
    virtual bool HasClientEntities() const { return PARENT::HasClientEntities() || m_bTriggersOnClient; }
    // match: 0x0160EBE0
    unsigned int GetNumberOfVolumes() const { return m_pxVolumeGroup->GetNumberOfVolumes(); }
    Asura_Quat *GetVolumeOrient(unsigned int) const;
    // match: 0x0152BA70
    const Asura_VolumeGroup *GetVolumeGroup() const { return m_pxVolumeGroup; }
    // match: 0x0160EC40
    Asura_Volume *GetVolume(unsigned int uIndex) { return m_pxVolumeGroup->GetVolume(uIndex); }
    void AddVolume(Asura_Volume *);
    void RemoveVolume(Asura_Volume *);
    void RemoveVolume(unsigned int);
    void DisplaceVolumes(Asura_Vector_3 &);
    void RotateVolumesAbout(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void MoveVolumes(const Asura_Matrix_3x3 &, const Asura_Vector_3 &);
    void SetPhysicalObjectParentGuid(const unsigned int);
    unsigned int GetPhysicalObjectParentGuid() const;
    // match: 0x00D86CB0
    static const Asura_Hashed_List<Asura_ServerEntity_VolumeTrigger> *GetList() { return &s_xList; }
    static Asura_ServerEntity_VolumeTrigger *FindEntity(unsigned int);
    void SetSpecificGuid(unsigned int);
    unsigned int GetSpecificGuid() const;
    // match: 0x00D905A0
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const { if (m_pxVolumeGroup == NULL) { return LargeFloat; } else { Asura_Bounding_Box xBB; m_pxVolumeGroup->GetEncompassingAABB(xBB); return xBB.GetSqdMinDistFromPoint(xPosition); } }
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void Update();
    void UpdatePreviousParentObjectPosition();
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    Asura_VolumeGroup *GetVolumeGroup();
protected:
    Asura_ServerEntity_VolumeTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual bool ShouldTrigger();
    virtual bool ShouldUnTrigger();



































    // match: 0x00E90BE0
    virtual bool IsTriggered() const { return m_bHasAlreadyTriggered; }
    virtual void OnUnTrigger();
    virtual unsigned int GetOccupierGuid() const = 0; // vtable +0xAC
    virtual int GetNumOccupiers() const = 0; // vtable +0xB0
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void OnDestruction();


    // match: 0x00E90C20
    virtual bool ShouldSkipUpdate() const { return m_bTriggersOnClient; } // vtable +0xB4
    // match: 0x00E90C70
    virtual void Reset() {}
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0028 */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x002C */ unsigned int m_uSpecificGuid;
    union {
        struct {
            /* 0x0030:0 */ unsigned int m_bHasAlreadyTriggered : 1;
            /* 0x0030:1 */ unsigned int m_bTriggerOnce : 1;
            /* 0x0030:2 */ unsigned int m_bTriggerOnNotOccupied : 1;
            /* 0x0030:3 */ unsigned int m_bTriggersOnClient : 1;
            /* 0x0030:4 */ unsigned int m_bRotateWithParent : 1;
            /* 0x0030:5 */ unsigned int SpareBits : 27;
        };
        /* 0x0030 */ unsigned int m_uFlags;
    };
    /* 0x0034 */ unsigned int m_uTriggeringGuid;
    /* 0x0038 */ float m_fUntriggerDelay;
    /* 0x003C */ float m_fNextUntriggerTime;
public:
    typedef Asura_ServerEntity_Trigger PARENT;
private:
    /* 0x0040 */ unsigned int m_uParentObjectGuid;
    /* 0x0044 */ Asura_Vector_3 m_xPreviousParentObjectPosition;
    /* 0x0050 */ Asura_Quat m_xPreviousParentObjectOrient;
    static Asura_Hashed_List<Asura_ServerEntity_VolumeTrigger> s_xList;
};

#pragma once

#include "Entity/Triggers/Asura_ClientEntity_Trigger.h"
#include "Volume/Asura_VolumeGroup.h"
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;
class Asura_VolumeGroup;
// vtable: 0x01956EC0
// vtable: 0x01956F30
// pdbx: 0x11E65, 68 bytes
class Asura_ClientEntity_VolumeTrigger : public Asura_ClientEntity_Trigger {
public:
    virtual ~Asura_ClientEntity_VolumeTrigger();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00E75550
    virtual bool Contains(const Asura_Vector_3 &xPosition) const { return m_pxVolumeGroup->Contains(xPosition); } // vtable +0x2C
    // match: 0x01712450
    // Asura_ClientEntity_VolumeTrigger::DistanceFrom
    float DistanceFrom(const Asura_Vector_3 &xPosition) const { return m_pxVolumeGroup->DistanceFrom(xPosition); }
    unsigned int GetNumberOfVolumes() const;
    Asura_Quat *GetVolumeOrient(unsigned int) const;
    Asura_Volume *GetVolume(unsigned int);
    void AddVolume(Asura_Volume *);
    void RemoveVolume(Asura_Volume *);
    void RemoveVolume(unsigned int);
    void DisplaceVolumes(Asura_Vector_3 &);
    // match: 0x017124B0
    // Asura_ClientEntity_VolumeTrigger::GetVolumeGroup
    const Asura_VolumeGroup *GetVolumeGroup() const { return m_pxVolumeGroup; }
    void SetSpecificGuid(unsigned int);
    unsigned int GetSpecificGuid() const;
    virtual void Update();
    virtual void RenderDebugInfo();
protected:
    Asura_ClientEntity_VolumeTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream);
    virtual bool ShouldTrigger();
    virtual bool ShouldUnTrigger();
    virtual void OnUnTrigger();
    virtual bool IsVolumeOccupied(); // vtable +0x30
    // match: 0x00E755B0
    virtual void Reset() {}
    /* 0x0014 */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x0018 */ unsigned int m_uSpecificGuid;
    union {
        struct {
            /* 0x001C:0 */ unsigned int m_bHasAlreadyTriggered : 1;
            /* 0x001C:1 */ unsigned int m_bTriggerOnce : 1;
            /* 0x001C:2 */ unsigned int m_bTriggerOnNotOccupied : 1;
            /* 0x001C:3 */ unsigned int m_bTriggersOnClient : 1;
            /* 0x001C:4 */ unsigned int SpareBits : 28;
        };
        /* 0x001C */ unsigned int m_uFlags;
    };
    /* 0x0020 */ float m_fUntriggerDelay;
    /* 0x0024 */ float m_fNextUntriggerTime;
public:
    typedef Asura_ClientEntity_Trigger PARENT;
};

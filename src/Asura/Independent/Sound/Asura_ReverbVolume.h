#pragma once

#include "Zone/Asura_Zone_Controller.h"

// vtable: 0x0199E708
class Asura_ReverbVolume_Controller : public Asura_Zone_Controller {
protected:
    virtual Asura_Zone *AllocateZone(const bool);
    // match: 0x011B26B0
    // Asura_ReverbVolume_Controller::UseMostRecentZoneByDefault
    virtual bool UseMostRecentZoneByDefault() const { return false; }
    // match: 0x011B26F0
    // Asura_ReverbVolume_Controller::UsePriorityForOverlaps
    virtual bool UsePriorityForOverlaps() const { return true; }
};

// vtable: 0x0199E620
class Asura_ReverbVolume : public Asura_Zone {
public:
    Asura_ReverbVolume(const bool);
    virtual ~Asura_ReverbVolume();
    // match: 0x011B2BD0
    // Asura_ReverbVolume::GetReverbType
    unsigned int GetReverbType() const { return m_uReverbType; }
    // match: 0x011B2C10
    // Asura_ReverbVolume::GetReverbAmount
    float GetReverbAmount() const { return m_fReverbAmount; }
    virtual float GetPriority(int) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

private:
    unsigned int m_uReverbType;
    float m_fReverbAmount;
};

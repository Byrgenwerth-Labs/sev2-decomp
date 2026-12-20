#pragma once

#include "Zone/Asura_Zone_Controller.h"

class Asura_ReverbVolume_Controller : public Asura_Zone_Controller {
protected:
    virtual Asura_Zone *AllocateZone(const bool);
    virtual bool UseMostRecentZoneByDefault() const;
    virtual bool UsePriorityForOverlaps() const;
};

// vtable: 0x0199E620
class Asura_ReverbVolume : public Asura_Zone {
public:
    Asura_ReverbVolume(const bool);
    virtual ~Asura_ReverbVolume();
    unsigned int GetReverbType() const { return m_uReverbType; }
    float GetReverbAmount() const { return m_fReverbAmount; }
    virtual float GetPriority(int) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

private:
    unsigned int m_uReverbType;
    float m_fReverbAmount;
};

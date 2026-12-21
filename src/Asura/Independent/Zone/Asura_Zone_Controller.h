#pragma once

#include "Zone/Asura_Zone.h"

class Asura_AABB_Tree;
// vtable: 0x019BA1E8
class Asura_Zone_Controller {
public:
    Asura_Zone_Controller();
    virtual ~Asura_Zone_Controller();
    void Reset();
    const Asura_Zone *GetZoneFromPosition(const Asura_Vector_3 &) const;
    const Asura_Zone *GetZoneByID(const unsigned int) const;
    Asura_Zone *GetZoneByID(const unsigned int);
    const Asura_Zone *GetZoneByIndex(int) const;
    Asura_Zone *GetZoneByIndex(int);
    int GetNumberOfZones() const;
    virtual void InitialiseFromChunkBuffer(const char *&);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

protected:
    virtual Asura_Zone *AllocateZone(const bool) = 0;
    // match: 0x013BD7A0
    virtual bool UseMostRecentZoneByDefault() const { return true; }
    // match: 0x013BD7E0
    virtual bool UsePriorityForOverlaps() const { return false; }

private:
    void Initialise();
    void Shutdown();
    static bool VolumeTreeCallback(unsigned short);
    int m_iNumberOfZones;
    Asura_Zone **m_ppxZones;
    int m_iNumberOfVolumes;
    Asura_AABB_Tree *m_pxVolumeTree;
    mutable int m_iPreviousZoneIndex;
};

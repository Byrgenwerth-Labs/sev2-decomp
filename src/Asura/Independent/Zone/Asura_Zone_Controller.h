#pragma once

#include "Zone/Asura_Zone.h"

class Asura_AABB_Tree;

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
    virtual bool UseMostRecentZoneByDefault() const { return false; }
    virtual bool UsePriorityForOverlaps() const { return false; }

private:
    void Initialise();
    void Shutdown();
    static bool VolumeTreeCallback(unsigned short);
    int m_iNumberOfZones;
    Asura_Zone **m_ppxZones;
    int m_iNumberOfVolumes;
    Asura_AABB_Tree *m_pxVolumeTree;
    int m_iPreviousZoneIndex;
};

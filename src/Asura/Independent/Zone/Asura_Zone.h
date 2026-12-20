#pragma once

class Asura_Vector_3;
class Asura_Chunk_Stream;
class Asura_OrientedVolume;

// vtable: 0x019BA0B8
class Asura_Zone {
public:
    Asura_Zone(const bool);
    virtual ~Asura_Zone();
    bool Contains(const Asura_Vector_3 &) const;
    bool Contains(const Asura_Vector_3 &, int) const;
    // match: 0x011B2250
    virtual bool IsEnabled() const { return true; }
    // match: 0x013BCF20
    virtual float GetPriority(int iVolumeIndex) const { return 0.0f; }
    // match: 0x013BDD50
    bool IsDefaultZone() const { return m_bDefaultZone; }
    // match: 0x013BDE30
    unsigned int GetZoneID() const { return m_uZoneID; }
    virtual void InitialiseFromChunkBuffer(const char *&);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    // match: 0x013BE7B0
    int GetNumberOfVolumes() const { return m_iNumberOfVolumes; }

protected:
    float GetVolumeSize(int) const;

    enum {
        ASURA_INVALID_ZONE_ID = 0,
    };

private:
    unsigned int m_uZoneID;
    int m_iNumberOfVolumes;
    Asura_OrientedVolume *m_pxVolumes;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bDefaultZone : 1;
        };
    };
    mutable int m_iPreviousVolumeIndex;
    struct ChunkData;
    static unsigned int s_uNextZoneID;
};

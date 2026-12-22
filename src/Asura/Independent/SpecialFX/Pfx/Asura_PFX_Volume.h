#pragma once

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_RandomGenerator;
class Asura_Vector_3;

// guess: ASURA_PFX_VOLUME_TYPE: read by 102 modules; narrowest common header (102 readers)
// pdbx: 0x928D, 4 bytes
enum ASURA_PFX_VOLUME_TYPE {
    ASURA_PFX_VOLUME_POINT = 0,
    ASURA_PFX_VOLUME_CUBOID = 1,
    ASURA_PFX_VOLUME_SPHERE = 2,
    ASURA_PFX_VOLUME_SPHEROID = 3,
    ASURA_PFX_VOLUME_TORUS = 4,
    ASURA_PFX_VOLUME_TORUSOID = 5,
};

// guess: Asura_PFX_Volume_Cuboid_Desc: read by 102 modules; narrowest common header (102 readers)
// pdbx: 0x94F8, 24 bytes
struct Asura_PFX_Volume_Cuboid_Desc {
    /* 0x0000 */ Asura_Bounding_Box m_xBB;
};

// guess: Asura_PFX_Volume_Sphere_Desc: read by 102 modules; narrowest common header (102 readers)
// pdbx: 0x94FA, 4 bytes
struct Asura_PFX_Volume_Sphere_Desc {
    /* 0x0000 */ float m_fRadius;
};

// guess: Asura_PFX_Volume_Spheroid_Desc: read by 102 modules; narrowest common header (102 readers)
// pdbx: 0x94FC, 12 bytes
struct Asura_PFX_Volume_Spheroid_Desc {
    /* 0x0000 */ float m_fExtentX;
    /* 0x0004 */ float m_fExtentY;
    /* 0x0008 */ float m_fExtentZ;
};

// guess: Asura_PFX_Volume_Torus_Desc: read by 102 modules; narrowest common header (102 readers)
// pdbx: 0x94FE, 8 bytes
struct Asura_PFX_Volume_Torus_Desc {
    /* 0x0000 */ float m_fRingRadius;
    /* 0x0004 */ float m_fTubeRadius;
};

// guess: Asura_PFX_Volume_Torusoid_Desc: read by 102 modules; narrowest common header (102 readers)
// pdbx: 0x9500, 12 bytes
struct Asura_PFX_Volume_Torusoid_Desc {
    /* 0x0000 */ float m_fRingWidth;
    /* 0x0004 */ float m_fRingHeight;
    /* 0x0008 */ float m_fTubeRadius;
};
























class Asura_PFX_Volume {
public:
    // match: 0x00C44EE0
    Asura_PFX_Volume() : m_eType(ASURA_PFX_VOLUME_POINT), m_uFlags(0) {
    }



    // match: 0x0169A480
    Asura_PFX_Volume(const Asura_Bounding_Box &xBB) : m_eType(ASURA_PFX_VOLUME_CUBOID), m_uFlags(0) {
        m_xCuboidDesc.m_xBB = xBB;
    }
    Asura_PFX_Volume(float);
    Asura_PFX_Volume(const Asura_Vector_3 &);
    Asura_PFX_Volume(int iFileHandle);
    void ProcessFromFileHandle(int iFileHandle);
    void ProcessFromChunkBuffer(const char *&);
    void FillInChunkBuffer(char *&) const;
    unsigned int GetChunkBufferSize() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Vector_3 GeneratePointInVolume(Asura_RandomGenerator *pxRNG) const;
    float GetVolumeSize() const;
    float GetVolumeApproxSurfaceArea() const;
    Asura_PFX_Volume &operator*=(float);
    /* 0x0000 */ ASURA_PFX_VOLUME_TYPE m_eType;
    union {
        /* 0x0004 */ Asura_PFX_Volume_Cuboid_Desc m_xCuboidDesc;
        /* 0x0004 */ Asura_PFX_Volume_Sphere_Desc m_xSphereDesc;
        /* 0x0004 */ Asura_PFX_Volume_Spheroid_Desc m_xSpheroidDesc;
        /* 0x0004 */ Asura_PFX_Volume_Torus_Desc m_xTorusDesc;
        /* 0x0004 */ Asura_PFX_Volume_Torusoid_Desc m_xTorusoidDesc;
    };
    union {
        /* 0x001C */ unsigned int m_uFlags;
        struct {
            /* 0x001C:0 */ unsigned int m_bSpawnOnSurface : 1;
            /* 0x001C:1 */ unsigned int m_bUseOrientation : 1;
        };
    };
};

// match: 0x00C49650
// stop: match.exe cannot disambiguate multiple static operator>> lprocs in one module
static inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_PFX_Volume &xVolume)
{
    xVolume.ReadFromChunkStream(xStream);
    return xStream;
}

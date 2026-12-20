#pragma once

#include "Core/Asura_Maths.h"

class Asura_Chunk_Stream;

static const int iSNIPER2_MAX_NUM_INTERPOLATION_GUIDS = 4;

// vtable: 0x019EB4C0
class Sniper2_CameraVolumeData {
public:
    Sniper2_CameraVolumeData();
    virtual ~Sniper2_CameraVolumeData();
    void Reset();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    static void SkipStream(Asura_Chunk_Stream &);

    enum CameraType {
        TYPE_FIXED_ANGLE = 0,
        TYPE_STATIC_CAM = 1,
        TYPE_RAIL_CAM = 2,
        TYPE_SPIRAL_CAM = 3,
        NUM_CAMERA_TYPES = 4,
    };

    enum FLAGS {
        FLAG_SHARED_OVERRIDE_TIME_TO_RESET = 1,
        FLAG_SHARED_OVERRIDE_FOV = 2,
        FLAG_SHARED_OVERRIDE_TARGET = 4,
        FLAG_RAIL_CAM_USE_PLAYER_RAIL = 8,
        FLAG_RAIL_CAM_SPIRAL_STAIRS = 16,
        FLAG_RAIL_CAM_RIGHTHANDED_SPIRAL = 32,
        FLAG_RAIL_CAM_ENFORCE_SPIRAL_RADIUS = 64,
    };

    struct ChunkData_Shared {
        int m_iType;
        unsigned int m_uFlags;
        float m_fTimeToReset;
        float m_fFOV;
        unsigned int m_uTarget;
        int m_iNumInterpolateFrom;
    };

    struct ChunkData_FixedAngle {
        float m_fRotation;
        float m_fElevation;
        float m_fDistance;
    };

    struct ChunkData_StaticCam {
        Asura_Vector_3 m_xPosition;
    };

    struct ChunkData_RailCam {
        Asura_Vector_3 m_xCameraRailStart;
        Asura_Vector_3 m_xCameraRailEnd;
        Asura_Vector_3 m_xPlayerRailStart;
        Asura_Vector_3 m_xPlayerRailEnd;
        float m_fSpiralTargetOffset;
        float m_fRadius;
    };

    // match: 0x01604090
    CameraType GetType() const { return static_cast<CameraType>(m_xShared.m_iType); }
    const ChunkData_Shared &GetProperties_Shared() const;
    ChunkData_Shared &GetProperties_Shared();
    const ChunkData_FixedAngle &GetProperties_FixedAngle() const;
    ChunkData_FixedAngle &GetProperties_FixedAngle();
    const ChunkData_StaticCam &GetProperties_StaticCam() const;
    ChunkData_StaticCam &GetProperties_StaticCam();
    const ChunkData_RailCam &GetProperties_RailCam() const;
    ChunkData_RailCam &GetProperties_RailCam();
    bool IsEnabledOverrideTimeToReset() const;
    bool IsEnabledOverrideFOV() const;
    bool IsEnabledOverrideTarget() const;
    bool IsEnabledUsePlayerRail() const;
    bool IsRightHandedSpiral() const;
    bool IsEnforcingSpiralRadius() const;
    bool ShouldInterpolateFrom(const unsigned int uGuid) const;

private:
    ChunkData_Shared m_xShared;
    ChunkData_FixedAngle m_xFixedAngle;
    ChunkData_StaticCam m_xStaticCam;
    ChunkData_RailCam m_xRailCam;
    unsigned int m_auInterpolateFromGuid[4];
    static const unsigned int s_auChunkSize[4];
};

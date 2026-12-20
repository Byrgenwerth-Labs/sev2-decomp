#include "Entity/CameraVolume/Sniper2_CameraVolumeData.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_GUID.h"

// data: 0x019EB49C
static const float fCAMERA_DEFAULT_TIME_TO_RESET = 1.0f;
// data: 0x019EB4A0
static const float fSPIRAL_DEFAULT_TARGET_OFFSET = 2.0f;
// data: 0x019EB4A4
const unsigned int Sniper2_CameraVolumeData::s_auChunkSize[4] = {
    sizeof(Sniper2_CameraVolumeData::ChunkData_FixedAngle),
    sizeof(Sniper2_CameraVolumeData::ChunkData_StaticCam),
    sizeof(Sniper2_CameraVolumeData::ChunkData_RailCam),
    sizeof(Sniper2_CameraVolumeData::ChunkData_RailCam),
};

// data: 0x01E64EB8
static const float fCAMERA_DEFAULT_FOV = Asura_Maths::Deg180 / 3.0f;

// data: 0x01E64EBC
static Sniper2_CameraVolumeData::ChunkData_Shared g_xShared_Default = {
    Sniper2_CameraVolumeData::TYPE_FIXED_ANGLE,
    0,
    fCAMERA_DEFAULT_TIME_TO_RESET,
    fCAMERA_DEFAULT_FOV,
    999,
    0
};

// data: 0x01E64ED4
static Sniper2_CameraVolumeData::ChunkData_FixedAngle g_xFixedAngle_Default = {
    0.0f,
    Asura_Maths::Deg180 / 6.0f,
    6.0f
};






































// match: 0x01603A00
Sniper2_CameraVolumeData::Sniper2_CameraVolumeData()
{
    Reset();
}

// match: 0x01603BD0
Sniper2_CameraVolumeData::~Sniper2_CameraVolumeData()
{
}

// match: 0x01603C10
void Sniper2_CameraVolumeData::Reset()
{
    m_xShared = g_xShared_Default;
    m_xFixedAngle = g_xFixedAngle_Default;

    m_xStaticCam.m_xPosition.Zero();

    m_xRailCam.m_xCameraRailStart.Zero();
    m_xRailCam.m_xCameraRailEnd.Zero();
    m_xRailCam.m_xPlayerRailStart.Zero();
    m_xRailCam.m_xPlayerRailEnd.Zero();
    m_xRailCam.m_fSpiralTargetOffset = fSPIRAL_DEFAULT_TARGET_OFFSET;
    m_xRailCam.m_fRadius = 0.0f;

    for (int i = 0; i < iSNIPER2_MAX_NUM_INTERPOLATION_GUIDS; i++) {
        m_auInterpolateFromGuid[i] = 999;
    }
}





// match: 0x01603D70
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Sniper2_CameraVolumeData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 2;
    xStream << m_xShared.m_iType;
    xStream << m_xShared.m_uFlags;
    xStream << m_xShared.m_fTimeToReset;
    xStream << m_xShared.m_fFOV;
    xStream << m_xShared.m_uTarget;
    xStream << m_xShared.m_iNumInterpolateFrom;





    ASURA_ASSERT(m_xShared.m_iNumInterpolateFrom <= iSNIPER2_MAX_NUM_INTERPOLATION_GUIDS, "Error: too many interpolation guids in camera volume");
    for (int i = 0; i < m_xShared.m_iNumInterpolateFrom; i++) {
        xStream << m_auInterpolateFromGuid[i];
    }

    switch (GetType()) {
    default:




        ASURA_ASSERT(0, "Error: Invalid camera volume type");
        break;
    case TYPE_FIXED_ANGLE:
        xStream << 0;
        xStream << m_xFixedAngle.m_fRotation;
        xStream << m_xFixedAngle.m_fElevation;
        xStream << m_xFixedAngle.m_fDistance;
        break;
    case TYPE_STATIC_CAM:
        xStream << 0;
        xStream << m_xStaticCam.m_xPosition;
        break;
    case TYPE_RAIL_CAM:
    case TYPE_SPIRAL_CAM:
        xStream << 2;
        xStream << m_xRailCam.m_xCameraRailStart;
        xStream << m_xRailCam.m_xCameraRailEnd;
        xStream << m_xRailCam.m_xPlayerRailStart;
        xStream << m_xRailCam.m_xPlayerRailEnd;
        xStream << m_xRailCam.m_fSpiralTargetOffset;
        xStream << m_xRailCam.m_fRadius;
        break;
    }
}



// match: 0x016040D0
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Sniper2_CameraVolumeData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0 || uVersion > 2) {


        ASURA_ASSERT(uVersion == 0, "Sniper2_CameraVolumeData: Unrecognised chunk version");
        Reset();
        return;
    }

    if (uVersion == 2) {
        xStream >> m_xShared.m_iType;
        xStream >> m_xShared.m_uFlags;
        xStream >> m_xShared.m_fTimeToReset;
        xStream >> m_xShared.m_fFOV;
        xStream >> m_xShared.m_uTarget;
        xStream >> m_xShared.m_iNumInterpolateFrom;
    } else if (uVersion == 1) {
        xStream >> m_xShared.m_iType;
        xStream >> m_xShared.m_uFlags;
        xStream >> m_xShared.m_fTimeToReset;
        xStream >> m_xShared.m_fFOV;
        xStream >> m_xShared.m_uTarget;
        m_xShared.m_fTimeToReset = fSPIRAL_DEFAULT_TARGET_OFFSET;
        m_xShared.m_iNumInterpolateFrom = 0;
    } else {










        ASURA_ASSERT(0, "Camera volume data unhandled chunk version");
    }

    for (int i = 0; i < m_xShared.m_iNumInterpolateFrom; i++) {
        unsigned int uGuid;
        xStream >> uGuid;
        if (i < iSNIPER2_MAX_NUM_INTERPOLATION_GUIDS) {
            m_auInterpolateFromGuid[i] = uGuid;
        }
    }

    if (m_xShared.m_iNumInterpolateFrom > iSNIPER2_MAX_NUM_INTERPOLATION_GUIDS) {














        ASURA_ASSERT(0, "Warning: truncating list of interpolation guids for camera volume");
        m_xShared.m_iNumInterpolateFrom = iSNIPER2_MAX_NUM_INTERPOLATION_GUIDS;
    }

    xStream >> uVersion;
    bool bLoaded = false;

    switch (GetType()) {
    default:
        break;
    case TYPE_FIXED_ANGLE:
        if (uVersion == 0) {
            bLoaded = true;
            xStream >> m_xFixedAngle.m_fRotation;
            xStream >> m_xFixedAngle.m_fElevation;
            xStream >> m_xFixedAngle.m_fDistance;
        }
        break;
    case TYPE_STATIC_CAM:
        if (uVersion == 0) {
            bLoaded = true;
            xStream >> m_xStaticCam.m_xPosition;
        }
        break;
    case TYPE_RAIL_CAM:
    case TYPE_SPIRAL_CAM:
        if (uVersion == 2) {
            bLoaded = true;
            xStream >> m_xRailCam.m_xCameraRailStart;
            xStream >> m_xRailCam.m_xCameraRailEnd;
            xStream >> m_xRailCam.m_xPlayerRailStart;
            xStream >> m_xRailCam.m_xPlayerRailEnd;
            xStream >> m_xRailCam.m_fSpiralTargetOffset;
            xStream >> m_xRailCam.m_fRadius;
        } else if (uVersion == 1) {
            bLoaded = true;
            xStream >> m_xRailCam.m_xCameraRailStart;
            xStream >> m_xRailCam.m_xCameraRailEnd;
            xStream >> m_xRailCam.m_xPlayerRailStart;
            xStream >> m_xRailCam.m_xPlayerRailEnd;
            xStream >> m_xRailCam.m_fSpiralTargetOffset;
            m_xRailCam.m_fRadius = 0.0f;
        } else if (uVersion == 0) {
            bLoaded = true;
            xStream >> m_xRailCam.m_xCameraRailStart;
            xStream >> m_xRailCam.m_xCameraRailEnd;
            xStream >> m_xRailCam.m_xPlayerRailStart;
            xStream >> m_xRailCam.m_xPlayerRailEnd;
            m_xRailCam.m_fSpiralTargetOffset = fSPIRAL_DEFAULT_TARGET_OFFSET;
            m_xRailCam.m_fRadius = 0.0f;
        }
        break;
    }

    if (m_xShared.m_uFlags & FLAG_RAIL_CAM_SPIRAL_STAIRS) {
        if (GetType() == TYPE_RAIL_CAM) {
            m_xShared.m_iType = TYPE_SPIRAL_CAM;
        }
        m_xShared.m_uFlags &= ~FLAG_RAIL_CAM_SPIRAL_STAIRS;
    }

    if (!bLoaded) {
































        ASURA_ASSERT(0, "Error: Invalid camera volume type.");
        Reset();
    }
}

// match: 0x01604730
void Sniper2_CameraVolumeData::SkipStream(Asura_Chunk_Stream &xStream)
{
    Sniper2_CameraVolumeData xDummy;
    xDummy.ReadFromChunkStream(xStream);
}

// match: 0x016047D0
bool Sniper2_CameraVolumeData::ShouldInterpolateFrom(const unsigned int uGuid) const
{
    for (int i = 0; i < m_xShared.m_iNumInterpolateFrom; i++) {
        if (m_auInterpolateFromGuid[i] == uGuid) {
            return true;
        }
    }
    return false;
}

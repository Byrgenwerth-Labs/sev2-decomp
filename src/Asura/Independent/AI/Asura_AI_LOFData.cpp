#include "AI/Asura_AI_Navigation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_LogFile.h"
#include "Interface/Asura_CommandConsole.h"






























// match: 0x00B3C6D0
Asura_AI_LOFData::Asura_AI_LOFData()
    : m_bIsInitialised(false), m_uNumEntries(0), m_pxWaypointLOFData(NULL)
{
}


// match: 0x00B3C7B0
Asura_AI_LOFData::~Asura_AI_LOFData()
{
    Shutdown();
}



// match: 0x00B3C810
void Asura_AI_LOFData::Initialise()
{
    m_uNumEntries = Asura_AI_Navigation_System::GetNumberOfWaypoints();

    m_pxWaypointLOFData = new WaypointLOFData[m_uNumEntries];

    m_bIsInitialised = true;
}

// match: 0x00B3C900
void Asura_AI_LOFData::Shutdown()
{
    Reset();
}

// match: 0x00B3C950
void Asura_AI_LOFData::Reset()
{
    delete[] m_pxWaypointLOFData;
    m_pxWaypointLOFData = NULL;
    m_bIsInitialised = false;
    m_uNumEntries = 0;
}

// match: 0x00B3C9E0
void Asura_AI_LOFData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << eCURRENT_CHUNK_VERSION;
    xStream << m_bIsInitialised;

    if (m_bIsInitialised) {
        xStream << m_uNumEntries;

        for (unsigned int uWPID = 0; uWPID < m_uNumEntries; ++uWPID) {
            for (unsigned int uDir = 0; uDir < NUM_LOF_SECTORS; ++uDir) {
                xStream << m_pxWaypointLOFData[uWPID].m_ucMinData[uDir];
            }
            for (unsigned int uDir = 0; uDir < NUM_LOF_SECTORS; ++uDir) {
                xStream << m_pxWaypointLOFData[uWPID].m_ucMaxData[uDir];
            }
        }
    }
}














// match: 0x00B3CB30
bool Asura_AI_LOFData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_bIsInitialised;

    if (m_bIsInitialised) {
        xStream >> m_uNumEntries;

        delete[] m_pxWaypointLOFData;
        m_pxWaypointLOFData = NULL;


        m_pxWaypointLOFData = new WaypointLOFData[m_uNumEntries];

        for (unsigned int uWPID = 0; uWPID < m_uNumEntries; ++uWPID) {
            for (unsigned int uDir = 0; uDir < NUM_LOF_SECTORS; ++uDir) {
                xStream >> m_pxWaypointLOFData[uWPID].m_ucMinData[uDir];
            }
            for (unsigned int uDir = 0; uDir < NUM_LOF_SECTORS; ++uDir) {
                xStream >> m_pxWaypointLOFData[uWPID].m_ucMaxData[uDir];
            }
        }
    }

    return true;
}
// match: 0x00B3CD30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_AI_LOFData::HasCoverFrom(const unsigned int uBaseWPID, const unsigned int uThreatWPID) const
{
    if (m_pxWaypointLOFData == NULL) {
        return false;
    }

    if (uBaseWPID == uThreatWPID) {
        return false;
    }

    const Asura_AI_NavVertex *pxBaseWP = Asura_AI_Navigation_System::GetWaypoint(uBaseWPID);
    const Asura_AI_NavVertex *pxThreatWP = Asura_AI_Navigation_System::GetWaypoint(uThreatWPID);

    if (pxBaseWP == NULL || pxThreatWP == NULL) {
        return false;
    }

    Asura_Vector_3 xBaseToThreat = GetLOFPosForWaypoint(*pxThreatWP) - GetLOFPosForWaypoint(*pxBaseWP);
    float fBaseToThreat = xBaseToThreat.Normalise();
    fBaseToThreat = static_cast<float>(Asura_Maths::ClampToRange(Asura_Maths::FloatToInt_Near(fBaseToThreat), 0, 255));

    const unsigned int uSector = GetSectorFromDirection(xBaseToThreat);
    const unsigned int uSectorDash = GetOppositeSector(uSector);

    return (m_pxWaypointLOFData[uBaseWPID].GetMaxLOFValue(uSector) < fBaseToThreat) ||
           (m_pxWaypointLOFData[uThreatWPID].GetMaxLOFValue(uSectorDash) < fBaseToThreat);
}

// match: 0x00B3D430
float Asura_AI_LOFData::GetMinLOFValue(const unsigned int uWaypointID, const Asura_Vector_3 &xDirection) const
{
    if (m_pxWaypointLOFData != NULL && uWaypointID != ASURA_INVALID_WAYPOINT_ID) {
        const unsigned int uSector = GetSectorFromDirection(xDirection);
        return m_pxWaypointLOFData[uWaypointID].GetMinLOFValue(uSector);
    } else {
        return 0.0f;
    }
}

// match: 0x00B3D4D0
float Asura_AI_LOFData::GetMaxLOFValue(const unsigned int uWaypointID, const Asura_Vector_3 &xDirection) const
{
    if (m_pxWaypointLOFData != NULL && uWaypointID != ASURA_INVALID_WAYPOINT_ID) {
        const unsigned int uSector = GetSectorFromDirection(xDirection);
        return m_pxWaypointLOFData[uWaypointID].GetMaxLOFValue(uSector);
    } else {
        return 0.0f;
    }
}

// match: 0x00B3D570
void Asura_AI_LOFData::GetMinLOFDirection(const unsigned int uWaypointID, Asura_Vector_3 &xDirection) const
{
    if (uWaypointID == ASURA_INVALID_WAYPOINT_ID) {
        xDirection.Zero();
    } else if (m_pxWaypointLOFData != NULL) {
        float fMin = LargeFloat;
        unsigned int uBestSector = 0;

        for (unsigned int uSector = 0; uSector < NUM_LOF_SECTORS; ++uSector) {
            const float fSectorMin = m_pxWaypointLOFData[uWaypointID].GetMinLOFValue(uSector);
            if (fSectorMin < fMin) {
                fMin = fSectorMin;
                uBestSector = uSector;
            }
        }

        CalcDirectionFromSector(uBestSector, xDirection);
    }
}
















// match: 0x00B3D6E0
void Asura_AI_LOFData::GetMaxLOFDirection(const unsigned int uWaypointID, Asura_Vector_3 &xDirection) const
{
    if (uWaypointID == ASURA_INVALID_WAYPOINT_ID) {
        xDirection.Zero();
    } else if (m_pxWaypointLOFData != NULL) {
        float fMax = -1.0f;
        unsigned int uBestSector = 0;

        for (unsigned int uSector = 0; uSector < NUM_LOF_SECTORS; ++uSector) {
            const float fSectorMax = m_pxWaypointLOFData[uWaypointID].GetMaxLOFValue(uSector);
            if (fSectorMax > fMax) {
                fMax = fSectorMax;
                uBestSector = uSector;
            }
        }

        CalcDirectionFromSector(uBestSector, xDirection);
    } else {






        ASURA_ASSERT(false, "Invalid waypoint line-of-fire data, please recalculate this mission's Extra Waypointing Data in Waypointing Mode in Tools, thank you.");
        xDirection.Zero();
    }
}

// match: 0x00B3D850
// stop: static-local guard symbol index ($S1 vs $S4 from earlier headers; bytes identical)
void Asura_AI_LOFData::GetSectorLimits(const unsigned int uSector, Asura_Vector_3 &xLimitOne, Asura_Vector_3 &xLimitTwo) const
{
    static const float s_fCosSectorAngle = 0.707106781f;
    static const Asura_Vector_3 s_axSectorLimits[NUM_LOF_SECTORS] = {
        Asura_Vector_3(0.0f, 0.0f, 1.0f),
        Asura_Vector_3(s_fCosSectorAngle, 0.0f, s_fCosSectorAngle),
        Asura_Vector_3(1.0f, 0.0f, 0.0f),
        Asura_Vector_3(s_fCosSectorAngle, 0.0f, -s_fCosSectorAngle),
        Asura_Vector_3(0.0f, 0.0f, -1.0f),
        Asura_Vector_3(-s_fCosSectorAngle, 0.0f, -s_fCosSectorAngle),
        Asura_Vector_3(-1.0f, 0.0f, 0.0f),
        Asura_Vector_3(-s_fCosSectorAngle, 0.0f, s_fCosSectorAngle)
    };

    xLimitOne = s_axSectorLimits[uSector];
    xLimitTwo = s_axSectorLimits[(uSector + 1) % NUM_LOF_SECTORS];
}

// match: 0x00B3DA80
float Asura_AI_LOFData::GetMinLOFValue(const unsigned int uWaypointID, const unsigned int uSector) const
{
    if (m_pxWaypointLOFData != NULL) {
        return m_pxWaypointLOFData[uWaypointID].GetMinLOFValue(uSector);
    } else {
        return 0.0f;
    }
}

// match: 0x00B3DB00
float Asura_AI_LOFData::GetMaxLOFValue(const unsigned int uWaypointID, const unsigned int uSector) const
{
    if (m_pxWaypointLOFData != NULL) {
        return m_pxWaypointLOFData[uWaypointID].GetMaxLOFValue(uSector);
    } else {
        return 0.0f;
    }
}

// match: 0x00B3DB80
Asura_Vector_3 Asura_AI_LOFData::GetLOFPosForWaypoint(const Asura_AI_NavVertex &xWP)
{
    return xWP.GetPosition() + xWP.GetNormal();
}

// match: 0x00B3DCE0
void Asura_AI_LOFData::PrintAllocations()
{
    __Asura_OutputToDebugger("Waypoint LOF data: %u bytes\n", m_uNumEntries * sizeof(WaypointLOFData));
    Asura_CommandConsole::Printf("Waypoint LOF data: %u bytes", m_uNumEntries * sizeof(WaypointLOFData));
}

// match: 0x00B3DD60
unsigned int Asura_AI_LOFData::GetSectorFromDirection(const Asura_Vector_3 &xDirection)
{
    Asura_Vector_3 xNorth(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xEast(1.0f, 0.0f, 0.0f);

    Asura_Vector_3 xFlatDirection(xDirection.x, 0.0f, xDirection.z);

    if (xFlatDirection.Normalise() > 0.0f) {
        const float fCosSectorAngle = 0.707106781f;
        const float fNorthDot = xFlatDirection * xNorth;
        const float fEastDot = xFlatDirection * xEast;

        if (fEastDot > 0.0f) {
            if (fNorthDot > fCosSectorAngle) {
                return 0;
            } else if (fNorthDot > 0.0f) {
                return 1;
            } else if (fNorthDot > -fCosSectorAngle) {
                return 2;
            } else {
                return 3;
            }
        } else if (fEastDot == 0.0f) {
            if (fNorthDot > 0.0f) {
                return 0;
            } else {
                return 4;
            }
        } else {
            if (fNorthDot < -fCosSectorAngle) {
                return 4;
            } else if (fNorthDot < 0.0f) {
                return 5;
            } else if (fNorthDot < fCosSectorAngle) {
                return 6;
            } else {
                return 7;
            }
        }
    } else {
        return 0;
    }
}

// match: 0x00B3E060
// stop: static-local guard symbol index ($S2 vs $S5 from earlier headers; bytes identical)
void Asura_AI_LOFData::CalcDirectionFromSector(const unsigned int uSector, Asura_Vector_3 &xDirection)
{
    static const Asura_Vector_3 s_axSectorMidDirection[NUM_LOF_SECTORS] = {
        Asura_Vector_3(0.382683f, 0.0f, 0.923880f),
        Asura_Vector_3(0.923880f, 0.0f, 0.382683f),
        Asura_Vector_3(0.923880f, 0.0f, -0.382683f),
        Asura_Vector_3(0.382683f, 0.0f, -0.923880f),
        Asura_Vector_3(-0.382683f, 0.0f, -0.923880f),
        Asura_Vector_3(-0.923880f, 0.0f, -0.382683f),
        Asura_Vector_3(-0.923880f, 0.0f, 0.382683f),
        Asura_Vector_3(-0.382683f, 0.0f, 0.923880f)
    };

    xDirection = s_axSectorMidDirection[uSector];
}

// match: 0x00B3E250
unsigned int Asura_AI_LOFData::GetOppositeSector(const unsigned int uSector) const
{
    return (uSector + 4) % NUM_LOF_SECTORS;
}

// match: 0x00B3E2A0
void Asura_AI_LOFData::WaypointLOFData::Reset()
{
    Asura_Mem::Set(m_ucMinData, 255, sizeof(m_ucMinData));
    Asura_Mem::Set(m_ucMaxData, 0, sizeof(m_ucMaxData));
}

// match: 0x00B3E320
float Asura_AI_LOFData::WaypointLOFData::GetMinLOFValue(const unsigned int uSector) const
{
    return static_cast<float>(m_ucMinData[uSector]);
}

// match: 0x00B3E380
float Asura_AI_LOFData::WaypointLOFData::GetMaxLOFValue(const unsigned int uSector) const
{
    return static_cast<float>(m_ucMaxData[uSector]);
}

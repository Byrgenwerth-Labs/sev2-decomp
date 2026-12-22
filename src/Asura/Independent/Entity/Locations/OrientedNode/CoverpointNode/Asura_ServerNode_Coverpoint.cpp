#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Core/Asura_Maths.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "AI/Asura_AI_Navigation.h"



































// data: 0x01BA2D10


Asura_Hashed_List<Asura_ServerNode_Coverpoint> Asura_ServerNode_Coverpoint::s_xValidCoverpointList(6);
// data: 0x01BA2D00
unsigned int Asura_ServerNode_Coverpoint::s_uNumValidCoverpoints = 0;
// data: 0x01A2D7E0
unsigned char Asura_ServerNode_Coverpoint::s_ucMaxRange = 250;
// data: 0x01A2D7E4
unsigned int Asura_ServerNode_Coverpoint::s_uCoverDataNumSlices = 4;
// data: 0x01A2D7E8
unsigned int Asura_ServerNode_Coverpoint::s_uCoverDataNumSegments = 16;
// data: 0x01A2D7EC
float Asura_ServerNode_Coverpoint::s_fCharacterHeightForHighCover = 2.0f;
// data: 0x01A2D7F0
float Asura_ServerNode_Coverpoint::s_fCharacterHeightForLowCover = 1.0f;
// data: 0x01A2D7F4
float Asura_ServerNode_Coverpoint::s_fCharacterEmergeHeightForLowCover = 1.25f;



















// match: 0x00DDAFA0
Asura_ServerNode_Coverpoint::Asura_ServerNode_Coverpoint(unsigned short usClassification, unsigned int uGuid)
    : PARENT(usClassification, uGuid), m_fCosHalfHorizontalFOV(Asura_Maths::Cosine(Asura_Maths::DegToRad(90.0f) * 0.5f)), m_fHorizontalCoverAngle(90.0f), m_fHalfVerticalFOV(Asura_Maths::DegToRad(90.0f) * 0.5f), m_fVerticalCoverAngle(90.0f), m_fMinCoverRange(0.0f), m_fMaxCoverRange(40.0f), m_uNumSlices(s_uCoverDataNumSlices), m_uNumSegments(s_uCoverDataNumSegments), m_uPreviousNumSlices(m_uNumSlices), m_uPreviousNumSegments(m_uNumSegments), m_uCoverpointDataBitfield(0u), m_pxCoverPointDistanceData(NULL), m_pxEmergePointDistanceData(NULL)
{
    m_bIsLowCover = false;
    m_usNearestWaypoint = ASURA_INVALID_WAYPOINT_ID;

    for (unsigned int u = 0u; u < MAX_NUM_EMERGE_POINTS; ++u) {

        m_axEmergePoint[u].m_xPosition = Asura_Maths::ZeroVector3;
        m_axEmergePoint[u].m_xOrientation = Asura_Maths::ZeroEuler3;
        m_axEmergePoint[u].m_fHorizontalAngle = 90.0f;
        m_axEmergePoint[u].m_fVerticalAngle = 60.0f;
        m_axEmergePoint[u].m_uNumSlices = 4;
        m_axEmergePoint[u].m_uNumSegments = 8;
        m_axEmergePoint[u].m_uPreviousNumSlices = 4;
        m_axEmergePoint[u].m_uPreviousNumSegments = 8;
        m_axEmergePoint[u].m_fCosHalfHorizontalAngle = Asura_Maths::Cosine(Asura_Maths::DegToRad(90.0f) * 0.5f);
        m_axEmergePoint[u].m_fHalfVerticalAngle = Asura_Maths::DegToRad(90.0f) * 0.5f;
        m_abEmergePointValid[u] = false;
    }





}
// match: 0x00DDB510
Asura_ServerNode_Coverpoint::~Asura_ServerNode_Coverpoint()
{




    s_xValidCoverpointList.RemoveFromList(this);
    --s_uNumValidCoverpoints;


    CleanupCoverData();
}
// match: 0x00DDB5A0
Asura_Entity *Asura_ServerNode_Coverpoint::Create(unsigned int uGuid)
{
    return new Asura_ServerNode_Coverpoint(AsuraEntityClass_CoverpointNode, uGuid);
}
// match: 0x00DDB650
void Asura_ServerNode_Coverpoint::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerNode_Coverpoint *pxCoverpointNode = new Asura_ServerNode_Coverpoint(AsuraEntityClass_CoverpointNode, uGuid);
    if (pxCoverpointNode != NULL) {

        pxCoverpointNode->ReadFromChunkStream(xStream);
    }
}
// match: 0x00DDB730
void Asura_ServerNode_Coverpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;


    PARENT::ReadFromChunkStream(xStream);


    if (uVersion == CURRENT_CHUNK_VERSION) {

        xStream >> m_fHorizontalCoverAngle;
        xStream >> m_fMinCoverRange;
        xStream >> m_fMaxCoverRange;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xDataBitfield(m_uCoverpointDataBitfield);
        xStream >> xDataBitfield;

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_abEmergePointValid[u];
        }

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_axEmergePoint[u].m_xPosition;
            xStream >> m_axEmergePoint[u].m_xOrientation;
            xStream >> m_axEmergePoint[u].m_fHorizontalAngle;
            xStream >> m_axEmergePoint[u].m_fVerticalAngle;
            xStream >> m_axEmergePoint[u].m_uNumSlices;
            xStream >> m_axEmergePoint[u].m_uNumSegments;
            xStream >> m_axEmergePoint[u].m_uPreviousNumSlices;
            xStream >> m_axEmergePoint[u].m_uPreviousNumSegments;
            m_axEmergePoint[u].m_uPreviousNumSlices = m_axEmergePoint[u].m_uNumSlices;
            m_axEmergePoint[u].m_uPreviousNumSegments = m_axEmergePoint[u].m_uNumSegments;
        }

        ReadCoverDataFromChunkStream(xStream, uVersion);

    } else if (uVersion == 11u) {

        xStream >> m_fHorizontalCoverAngle;
        xStream >> m_fMinCoverRange;
        xStream >> m_fMaxCoverRange;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xDataBitfield(m_uCoverpointDataBitfield);
        xStream >> xDataBitfield;

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_abEmergePointValid[u];
        }

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_axEmergePoint[u].m_xPosition;
            xStream >> m_axEmergePoint[u].m_xOrientation;
            xStream >> m_axEmergePoint[u].m_fHorizontalAngle;
            xStream >> m_axEmergePoint[u].m_fVerticalAngle;
            xStream >> m_axEmergePoint[u].m_uNumSlices;
            xStream >> m_axEmergePoint[u].m_uNumSegments;
            xStream >> m_axEmergePoint[u].m_uPreviousNumSlices;
            xStream >> m_axEmergePoint[u].m_uPreviousNumSegments;
            m_axEmergePoint[u].m_uPreviousNumSlices = m_axEmergePoint[u].m_uNumSlices;
            m_axEmergePoint[u].m_uPreviousNumSegments = m_axEmergePoint[u].m_uNumSegments;
        }

        ReadCoverDataFromChunkStream(xStream, uVersion);

    } else if (uVersion == 10u) {

        xStream >> m_fHorizontalCoverAngle;
        xStream >> m_fMinCoverRange;
        xStream >> m_fMaxCoverRange;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xDataBitfield(m_uCoverpointDataBitfield);
        xStream >> xDataBitfield;

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_abEmergePointValid[u];
        }

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_axEmergePoint[u].m_xPosition;
            xStream >> m_axEmergePoint[u].m_xOrientation;
        }

        ReadCoverDataFromChunkStream(xStream, uVersion);

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            m_axEmergePoint[u].m_fHorizontalAngle = 90.0f;
            m_axEmergePoint[u].m_fVerticalAngle = 60.0f;
            m_axEmergePoint[u].m_uPreviousNumSlices = m_axEmergePoint[u].m_uNumSlices;
            m_axEmergePoint[u].m_uPreviousNumSegments = m_axEmergePoint[u].m_uNumSegments;
        }




    }
    else if (uVersion == 9u) {

        xStream >> m_fHorizontalCoverAngle;
        xStream >> m_fMinCoverRange;
        xStream >> m_fMaxCoverRange;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xDataBitfield(m_uCoverpointDataBitfield);
        xStream >> xDataBitfield;

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            unsigned char ucFlags;
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xEmergePointBitfield(ucFlags);
            xStream >> xEmergePointBitfield;
            m_abEmergePointValid[u] = (ucFlags & 2) != 0;
        }


        const unsigned int uNumPadBytes = (4 - (m_uEmergepointCount & 3)) & 3;
        for (unsigned int u = 0u; u < uNumPadBytes; ++u) {

            unsigned char ucPadding;
            xStream >> ucPadding;
        }

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_axEmergePoint[u].m_xPosition;
            xStream >> m_axEmergePoint[u].m_xOrientation;
        }

        ReadCoverDataFromChunkStream(xStream, uVersion);





    } else if (uVersion == 8u) {

        xStream >> m_fHorizontalCoverAngle;
        xStream >> m_fMinCoverRange;
        xStream >> m_fMaxCoverRange;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xDataBitfield(m_uCoverpointDataBitfield);
        xStream >> xDataBitfield;

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            unsigned char ucFlags;
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xEmergePointBitfield(ucFlags);
            xStream >> xEmergePointBitfield;
            m_abEmergePointValid[u] = (ucFlags & 2) != 0;
        }


        const unsigned int uNumPadBytes = (4 - (m_uEmergepointCount & 3)) & 3;
        for (unsigned int u = 0u; u < uNumPadBytes; ++u) {

            unsigned char ucPadding;
            xStream >> ucPadding;
        }

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_axEmergePoint[u].m_xPosition;
            xStream >> m_axEmergePoint[u].m_xOrientation;
        }

        ReadCoverDataFromChunkStreamOld(xStream);





    } else if (uVersion == 7u) {

        xStream >> m_fHorizontalCoverAngle;
        xStream >> m_fMinCoverRange;
        xStream >> m_fMaxCoverRange;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xDataBitfield(m_uCoverpointDataBitfield);
        xStream >> xDataBitfield;

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            unsigned char ucFlags;
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xEmergePointBitfield(ucFlags);
            xStream >> xEmergePointBitfield;
            m_abEmergePointValid[u] = (ucFlags & 2) != 0;
        }


        const unsigned int uNumPadBytes = (4 - (m_uEmergepointCount & 3)) & 3;
        for (unsigned int u = 0u; u < uNumPadBytes; ++u) {

            unsigned char ucPadding;
            xStream >> ucPadding;
        }

        for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

            xStream >> m_axEmergePoint[u].m_xPosition;
            xStream >> m_axEmergePoint[u].m_xOrientation;
        }




































    }
    else {

        ASURA_ASSERTF(false, "Asura_ServerNode_Coverpoint::ReadFromChunkStream - unhandled chunk version (%d) - may still be handled in tools", uVersion);
    }

    UpdateAngles();

    if (IsValid()) {

        s_xValidCoverpointList.AddToList(this, true);
        ++s_uNumValidCoverpoints;
    }
}
// match: 0x00DDC770
void Asura_ServerNode_Coverpoint::ReadCoverDataFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    if (m_bUsesAutoGeneratedData) {

        CleanupCoverData();

        xStream >> m_uNumSlices;
        xStream >> m_uNumSegments;

        InitialiseCoverData();

        if (uVersion < 10u) {

            for (unsigned int u = 0u; u < m_uNumSlices; ++u) {

                for (unsigned int v = 0u; v < m_uNumSegments; ++v) {

                    float fValue;
                    xStream >> fValue;
                    m_pxCoverPointDistanceData[u][v].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                    xStream >> fValue;
                    m_pxCoverPointDistanceData[u][v].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                }
            }

            unsigned int uNumEmergePoints = GetEmergePointCount();

            if (uNumEmergePoints > 0u) {

                for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

                    for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uNumSlices; ++v) {

                        for (unsigned int w = 0u; w < m_axEmergePoint[u].m_uNumSegments; ++w) {

                            float fValue;
                            xStream >> fValue;
                            m_pxEmergePointDistanceData[u][v][w].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                            xStream >> fValue;
                            m_pxEmergePointDistanceData[u][v][w].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                        }
                    }
                }
            }

            m_uPreviousNumSlices = m_uNumSlices;
            m_uPreviousNumSegments = m_uNumSegments;

        } else if (uVersion == 10u) {

            for (unsigned int u = 0u; u < m_uNumSlices; ++u) {

                for (unsigned int v = 0u; v < m_uNumSegments; ++v) {

                    float fValue;
                    xStream >> fValue;
                    m_pxCoverPointDistanceData[u][v].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                    xStream >> fValue;
                    m_pxCoverPointDistanceData[u][v].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                }
            }

            unsigned int uNumEmergePoints = GetEmergePointCount();

            if (uNumEmergePoints > 0u) {

                for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

                    for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uNumSlices; ++v) {

                        for (unsigned int w = 0u; w < m_axEmergePoint[u].m_uNumSegments; ++w) {

                            float fValue;
                            xStream >> fValue;
                            m_pxEmergePointDistanceData[u][v][w].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                            xStream >> fValue;
                            m_pxEmergePointDistanceData[u][v][w].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                        }
                    }
                }
            }

            m_uPreviousNumSlices = m_uNumSlices;
            m_uPreviousNumSegments = m_uNumSegments;

        } else if (uVersion == 11u) {

            for (unsigned int u = 0u; u < m_uNumSlices; ++u) {

                for (unsigned int v = 0u; v < m_uNumSegments; ++v) {

                    float fValue;
                    xStream >> fValue;
                    m_pxCoverPointDistanceData[u][v].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                    xStream >> fValue;
                    m_pxCoverPointDistanceData[u][v].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                }
            }

            unsigned int uNumEmergePoints = GetEmergePointCount();

            if (uNumEmergePoints > 0u) {

                for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

                    for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uNumSlices; ++v) {

                        for (unsigned int w = 0u; w < m_axEmergePoint[u].m_uNumSegments; ++w) {

                            float fValue;
                            xStream >> fValue;
                            m_pxEmergePointDistanceData[u][v][w].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                            xStream >> fValue;
                            m_pxEmergePointDistanceData[u][v][w].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                        }
                    }
                }
            }

            xStream >> m_uPreviousNumSlices;
            xStream >> m_uPreviousNumSegments;
        }
        else {

            for (unsigned int u = 0u; u < m_uNumSlices; ++u) {

                for (unsigned int v = 0u; v < m_uNumSegments; ++v) {

                    xStream >> m_pxCoverPointDistanceData[u][v].ucMax;
                    xStream >> m_pxCoverPointDistanceData[u][v].ucMin;
                }
            }

            unsigned int uNumEmergePoints = GetEmergePointCount();

            if (uNumEmergePoints > 0u) {

                for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

                    for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uNumSlices; ++v) {

                        for (unsigned int w = 0u; w < m_axEmergePoint[u].m_uNumSegments; ++w) {

                            xStream >> m_pxEmergePointDistanceData[u][v][w].ucMax;
                            xStream >> m_pxEmergePointDistanceData[u][v][w].ucMin;
                        }
                    }
                }
            }

            xStream >> m_uPreviousNumSlices;
            xStream >> m_uPreviousNumSegments;
        }
    }
}
// match: 0x00DDD3E0
void Asura_ServerNode_Coverpoint::ReadCoverDataFromChunkStreamOld(Asura_Chunk_Stream &xStream)
{
    CleanupCoverData();

    xStream >> m_uNumSlices;
    xStream >> m_uNumSegments;

    InitialiseCoverData();

    for (unsigned int u = 0u; u < m_uNumSlices; ++u) {

        for (unsigned int v = 0u; v < m_uNumSegments; ++v) {

            float fValue;
            xStream >> fValue;
            m_pxCoverPointDistanceData[u][v].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
            xStream >> fValue;
            m_pxCoverPointDistanceData[u][v].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
        }
    }

    unsigned int uNumEmergePoints = GetEmergePointCount();

    if (uNumEmergePoints > 0u) {

        for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

            for (unsigned int v = 0u; v < m_uNumSlices; ++v) {

                for (unsigned int w = 0u; w < m_uNumSegments; ++w) {

                    float fValue;
                    xStream >> fValue;
                    m_pxEmergePointDistanceData[u][v][w].ucMax = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                    xStream >> fValue;
                    m_pxEmergePointDistanceData[u][v][w].ucMin = static_cast<unsigned char>(Asura_Maths::FloatToInt(fValue));
                }
            }
        }
    }

    unsigned int uDummy;
    xStream >> uDummy;
}
// match: 0x00DDD6D0
void Asura_ServerNode_Coverpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{



    xStream << CURRENT_CHUNK_VERSION;


    PARENT::WriteToChunkStream(xStream);


    xStream << m_fHorizontalCoverAngle;
    xStream << m_fMinCoverRange;
    xStream << m_fMaxCoverRange;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uCoverpointDataBitfield);
    xFlagsBitfield.Add(m_bIsLowCover, 1);
    xFlagsBitfield.Add(m_uEmergepointCount, 2);
    xFlagsBitfield.Add(m_bUsesAutoGeneratedData, 1);
    xFlagsBitfield.Add(m_bValidationDependsOnWaypoiting, 1);
    xFlagsBitfield.Add(m_bFailedValidation, 1);
    xFlagsBitfield.Add(0, 10);
    xFlagsBitfield.Add(m_usNearestWaypoint, 16);
    xStream << xFlagsBitfield;

    for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

        xStream << m_abEmergePointValid[u];
    }

    for (unsigned int u = 0u; u < m_uEmergepointCount; ++u) {

        xStream << m_axEmergePoint[u].m_xPosition;
        xStream << m_axEmergePoint[u].m_xOrientation;
        xStream << m_axEmergePoint[u].m_fHorizontalAngle;
        xStream << m_axEmergePoint[u].m_fVerticalAngle;
        xStream << m_axEmergePoint[u].m_uNumSlices;
        xStream << m_axEmergePoint[u].m_uNumSegments;
        xStream << m_axEmergePoint[u].m_uPreviousNumSlices;
        xStream << m_axEmergePoint[u].m_uPreviousNumSegments;
    }

    WriteCoverDataToChunkStream(xStream);


}
// match: 0x00DDDA50
void Asura_ServerNode_Coverpoint::WriteCoverDataToChunkStream(Asura_Chunk_Stream &xStream) const
{
    if (m_bUsesAutoGeneratedData) {

        unsigned int uNumSlices = m_uNumSlices;
        unsigned int uNumSegments = m_uNumSegments;

        xStream << uNumSlices;
        xStream << uNumSegments;

        for (unsigned int u = 0u; u < uNumSlices; ++u) {

            for (unsigned int v = 0u; v < uNumSegments; ++v) {

                xStream << m_pxCoverPointDistanceData[u][v].ucMax;
                xStream << m_pxCoverPointDistanceData[u][v].ucMin;
            }
        }

        unsigned int uNumEmergePoints = GetEmergePointCount();

        if (uNumEmergePoints > 0u) {

            for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

                for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uNumSlices; ++v) {

                    for (unsigned int w = 0u; w < m_axEmergePoint[u].m_uNumSegments; ++w) {

                        xStream << m_pxEmergePointDistanceData[u][v][w].ucMax;
                        xStream << m_pxEmergePointDistanceData[u][v][w].ucMin;
                    }
                }
            }
        }

        xStream << m_uPreviousNumSlices;
        xStream << m_uPreviousNumSegments;
    }
}
// match: 0x00DDDCB0
void Asura_ServerNode_Coverpoint::UpdateAngles()
{
    m_fCosHalfHorizontalFOV = Asura_Maths::Cosine(Asura_Maths::DegToRad(m_fHorizontalCoverAngle) * 0.5f);
    m_fHalfVerticalFOV = Asura_Maths::DegToRad(m_fVerticalCoverAngle) * 0.5f;

    unsigned int uNumEmergePoints = GetEmergePointCount();

    if (uNumEmergePoints > 0u) {

        for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

            m_axEmergePoint[u].m_fCosHalfHorizontalAngle = Asura_Maths::Cosine(Asura_Maths::DegToRad(m_axEmergePoint[u].m_fHorizontalAngle) * 0.5f);
            m_axEmergePoint[u].m_fHalfVerticalAngle = Asura_Maths::DegToRad(m_axEmergePoint[u].m_fVerticalAngle) * 0.5f;
        }
    }
}
// match: 0x00DDDE20
bool Asura_ServerNode_Coverpoint::ProvidesCoverFrom(const Asura_Vector_3 &xPosition) const
{
    if (m_bUsesAutoGeneratedData) {


        Asura_Vector_3 xToPosition = xPosition - GetPosition();

        Asura_Matrix_3x3 xOri;
        GetOrientation(xOri);
        Asura_Vector_3 xDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xOri;

        Asura_Vector_3 xCoverCheckPos(GetPosition());
        float fDistance = xDirection.Normalise();
        xToPosition.Normalise();

        if (xToPosition * xDirection < m_fCosHalfHorizontalFOV) {

            return false;
        }

        const float fRangeSq = xToPosition.MagnitudeSquared();
        const float fMaxRangeSq = static_cast<float>(s_ucMaxRange) * static_cast<float>(s_ucMaxRange);

        if (fRangeSq > fMaxRangeSq) {

            return true;
        }

        unsigned char uDistance = static_cast<unsigned char>(Asura_Maths::FloatToInt(fDistance));
        if (fDistance > 256.0f) {

            uDistance = 255;
        }

        unsigned char ucMin = 0;
        unsigned char ucMax = 0;

        TestFunction(xToPosition, ucMin, ucMax);

        if (ucMax < uDistance) {

            return true;

        } else {

            return false;
        }

    } else {


        Asura_Vector_3 xToPosition = xPosition - GetPosition();

        Asura_Matrix_3x3 xOri;
        GetOrientation(xOri);
        Asura_Vector_3 xDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xOri;

        xToPosition.y = 0.0f;
        xDirection.y = 0.0f;

        const float fRangeSq = xToPosition.MagnitudeSquared();

        if (m_fMinCoverRange * m_fMinCoverRange > fRangeSq) {

            return false;
        }

        if (xToPosition * xDirection < Asura_Maths::Sqrt(fRangeSq) * m_fCosHalfHorizontalFOV) {

            return false;
        }

        return true;
    }
}
// match: 0x00DDE320
bool Asura_ServerNode_Coverpoint::ProvidesCoverFrom(int iThreatCount, const Asura_Vector_3 *axThreatPositions) const
{
    for (int i = 0; i < iThreatCount; ++i) {

        if (!ProvidesCoverFrom(axThreatPositions[i])) {

            return false;
        }
    }

    return true;
}
// match: 0x00DDE3D0
bool Asura_ServerNode_Coverpoint::ProvidesCoverFromAndCanSeePosition(const Asura_Vector_3 &xPosition) const
{
    if (!m_bUsesAutoGeneratedData) {



        ASURA_ASSERT(false, "Asura_ServerNode_Coverpoint::ProvidesCoverFromAndCanSeePosition - Not using auto generated data. This function cannot be used; use ProvidesCoverFrom instead.");
        return false;
    }

    bool bProvidesCoverFrom = false;
    bool bCanSeePositionFrom = false;

    Asura_Vector_3 xCoverCheckPos = GetPosition();

    Asura_Vector_3 xDirection = xPosition - xCoverCheckPos;
    float fDistance = xDirection.Normalise();

    unsigned char ucDistance = static_cast<unsigned char>(Asura_Maths::FloatToInt(fDistance));
    if (fDistance > 256.0f) {

        ucDistance = 255;
    }

    unsigned char ucMin = 0;
    unsigned char ucMax = 0;

    bProvidesCoverFrom = ProvidesCoverFrom(xPosition);

    if (ucDistance > s_ucMaxRange && bProvidesCoverFrom) {

        return true;
    }

    for (unsigned int u = 0u; u < GetEmergePointCount(); ++u) {

        EmergePointTestFunction(u, xDirection, ucMin, ucMax);

        if (ucDistance < ucMax) {

            bCanSeePositionFrom = true;
        }
    }

    if (GetEmergePointCount() > 0u) {

        return bProvidesCoverFrom && bCanSeePositionFrom;

    } else {

        return bProvidesCoverFrom;
    }
}
// match: 0x00DDE6B0
const Asura_Vector_3 &Asura_ServerNode_Coverpoint::GetEmergePointPosition(unsigned int uEmergepointIndex) const
{
    if (uEmergepointIndex < m_uEmergepointCount) {

        return m_axEmergePoint[uEmergepointIndex].m_xPosition;

    } else {

        ASURA_ASSERT(false, "Attempted to access a non-existant emerge point (from ServerNode_Coverpoint)");
        return Asura_Maths::ZeroVector3;
    }
}
// match: 0x00DDE790
void Asura_ServerNode_Coverpoint::SetEmergePointPosition(unsigned int uEmergepointIndex, const Asura_Vector_3 &xPosition)
{
    if (uEmergepointIndex < m_uEmergepointCount) {

        m_axEmergePoint[uEmergepointIndex].m_xPosition = xPosition;

    } else {

        ASURA_ASSERT(false, "Attempted to access a non-existant emerge point (from ServerNode_Coverpoint)");
    }
}
// match: 0x00DDE880
const Asura_Euler_3 &Asura_ServerNode_Coverpoint::GetEmergePointOrientation(unsigned int uEmergepointIndex) const
{
    if (uEmergepointIndex < m_uEmergepointCount) {

        return m_axEmergePoint[uEmergepointIndex].m_xOrientation;

    } else {

        ASURA_ASSERT(false, "Attempted to access a non-existant emerge point (from ServerNode_Coverpoint)");
        return Asura_Maths::ZeroEuler3;
    }
}
// match: 0x00DDE960
bool Asura_ServerNode_Coverpoint::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_CoverpointNode) {

        return true;
    }

    return PARENT::IsBaseOrDerivativeOf(usClassification);
}
















































































































































































































































































































































































// match: 0x00DDE9D0
void Asura_ServerNode_Coverpoint::CleanupCoverData()
{

    if (m_pxCoverPointDistanceData != NULL) {

        for (unsigned int u = 0u; u < m_uPreviousNumSlices; ++u) {

            delete[] m_pxCoverPointDistanceData[u];
            m_pxCoverPointDistanceData[u] = NULL;
        }

        delete[] m_pxCoverPointDistanceData;
        m_pxCoverPointDistanceData = NULL;
    }


    unsigned int uNumEmergePoints = GetEmergePointCount();

    if (uNumEmergePoints > 0u) {

        if (m_pxEmergePointDistanceData != NULL) {

            for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

                for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uPreviousNumSlices; ++v) {

                    delete[] m_pxEmergePointDistanceData[u][v];
                    m_pxEmergePointDistanceData[u][v] = NULL;
                }

                delete[] m_pxEmergePointDistanceData[u];
                m_pxEmergePointDistanceData[u] = NULL;

                m_axEmergePoint[u].m_uPreviousNumSlices = m_axEmergePoint[u].m_uNumSlices;
                m_axEmergePoint[u].m_uPreviousNumSegments = m_axEmergePoint[u].m_uNumSegments;
            }

            delete[] m_pxEmergePointDistanceData;
            m_pxEmergePointDistanceData = NULL;
        }
    }

    m_uPreviousNumSlices = m_uNumSlices;
    m_uPreviousNumSegments = m_uNumSegments;

}
// match: 0x00DDECA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerNode_Coverpoint::InitialiseCoverData() {

    m_pxCoverPointDistanceData = new DistanceData *[m_uNumSlices];

    for (unsigned int u = 0u; u < m_uNumSlices; ++u) {

        m_pxCoverPointDistanceData[u] = new DistanceData[m_uNumSegments];

        for (unsigned int v = 0u; v < m_uNumSegments; ++v) {

            m_pxCoverPointDistanceData[u][v].ucMax = 0;
            m_pxCoverPointDistanceData[u][v].ucMin = s_ucMaxRange;
        }
    }

    m_uPreviousNumSlices = m_uNumSlices;
    m_uPreviousNumSegments = m_uNumSegments;

    unsigned int uNumEmergePoints = GetEmergePointCount();

    if (uNumEmergePoints > 0u) {

        m_pxEmergePointDistanceData = new DistanceData **[uNumEmergePoints];

        for (unsigned int u = 0u; u < uNumEmergePoints; ++u) {

            m_pxEmergePointDistanceData[u] = new DistanceData *[m_axEmergePoint[u].m_uNumSlices];

            for (unsigned int v = 0u; v < m_axEmergePoint[u].m_uNumSlices; ++v) {

                m_pxEmergePointDistanceData[u][v] = new DistanceData[m_axEmergePoint[u].m_uNumSegments];

                for (unsigned int w = 0u; w < m_axEmergePoint[u].m_uNumSegments; ++w) {

                    m_pxEmergePointDistanceData[u][v][w].ucMax = 0;
                    m_pxEmergePointDistanceData[u][v][w].ucMin = s_ucMaxRange;
                }
            }

            m_axEmergePoint[u].m_uPreviousNumSlices = m_axEmergePoint[u].m_uNumSlices;
            m_axEmergePoint[u].m_uPreviousNumSegments = m_axEmergePoint[u].m_uNumSegments;
        }
    }
}
// match: 0x00DDF0D0
void Asura_ServerNode_Coverpoint::TestFunction(Asura_Vector_3 &xTestDirection, unsigned char &ucMin, unsigned char &ucMax) const
{
    int iSlice = 0;
    int iSegment = 0;

    GetSliceAndSegmentFromDirection_UsingAngle(xTestDirection, iSlice, iSegment);

    if (iSlice == -1 || iSegment == -1) {

        ucMin = 0;
        ucMax = 0;
        return;
    }
    ucMin = m_pxCoverPointDistanceData[iSlice][iSegment].ucMin;
    ucMax = m_pxCoverPointDistanceData[iSlice][iSegment].ucMax;
}
// match: 0x00DDF200
void Asura_ServerNode_Coverpoint::EmergePointTestFunction(unsigned int uEmergepointIndex, Asura_Vector_3 &xTestDirection, unsigned char &ucMin, unsigned char &ucMax) const
{
    int iSlice = 0;
    int iSegment = 0;

    EmergePoint_GetSliceAndSegmentFromDirection_UsingAngle(uEmergepointIndex, xTestDirection, iSlice, iSegment);

    if (iSlice == -1 || iSegment == -1) {

        ucMin = 0;
        ucMax = 0;
        return;
    }

    ucMin = m_pxEmergePointDistanceData[uEmergepointIndex][iSlice][iSegment].ucMin;
    ucMax = m_pxEmergePointDistanceData[uEmergepointIndex][iSlice][iSegment].ucMax;
}
// match: 0x00DDF340
void Asura_ServerNode_Coverpoint::GetSliceAndSegmentFromDirection(Asura_Vector_3 &xTestDirection, unsigned int &uSlice, unsigned int &uSegment) const
{
    int iNumSlices = m_uNumSlices;
    int iNumSegments = m_uNumSegments;

    Asura_Vector_3 xFirstSliceTest(0.0f, 1.0f, 0.0f);
    float fSliceDot = xFirstSliceTest * xTestDirection;
    float xSliceAngle = Asura_Maths::ArcCosine(fSliceDot);
    float xAnglePerSlice = Asura_Maths::Deg180 / static_cast<float>(iNumSlices);
    float fSliceSector = xSliceAngle / xAnglePerSlice;
    int iYSlice = Asura_Maths::FloatToInt_Chop(fSliceSector);


    if (iYSlice == iNumSlices) {

        --iYSlice;
    }

    Asura_Vector_3 xTempTestDirection(xTestDirection.x, 0.0f, xTestDirection.z);
    Asura_Vector_3 xFirstSegmentTest(0.0f, 0.0f, 1.0f);
    Asura_Vector_3 xXTest(1.0f, 0.0f, 0.0f);
    float fPlaneDot = xTempTestDirection * xXTest;
    float fSegmentDot = xTempTestDirection * xFirstSegmentTest;
    float xSegmentAngle = Asura_Maths::ArcCosine(fSegmentDot);
    float xAnglePerSegment = Asura_Maths::Deg360 / static_cast<float>(iNumSegments);
    float fSegmentSector = xSegmentAngle / xAnglePerSegment;
    int iXZSegment = Asura_Maths::FloatToInt_Chop(fSegmentSector);

    if (fPlaneDot < 0.0f) {

        iXZSegment = iNumSegments - iXZSegment - 1;
    }

    if (iXZSegment == iNumSegments || iXZSegment < 0 || iYSlice < 0 || iYSlice == iNumSlices) {

        ASURA_ASSERT(false, "WRONG MATHS!");
    }

    uSlice = iYSlice;
    uSegment = iXZSegment;

}
// match: 0x00DDF7D0
void Asura_ServerNode_Coverpoint::GetSliceAndSegmentFromDirection_UsingAngle(Asura_Vector_3 &xTestDirection, int &iSlice, int &iSegment) const
{
    float fRange = xTestDirection.Magnitude();

    if (fRange > s_ucMaxRange) {

        iSlice = -1;
        iSegment = -1;
        return;
    }


    Asura_Vector_3 xTempTestDir(xTestDirection);

    Asura_Matrix_3x3 xOri;
    GetOrientation(xOri);
    Asura_Vector_3 xDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xOri;

    xTempTestDir.y = 0.0f;
    xDirection.y = 0.0f;




    float fDot = xTempTestDir * xDirection;

    if (fDot < m_fCosHalfHorizontalFOV) {


        iSlice = -1;
        iSegment = -1;
        return;
    }

    xDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xOri;
    xTempTestDir = xTestDirection;

    float fTestY = xTempTestDir.y;
    float fOurY = xDirection.y;

    fTestY = Asura_Maths::Abs(fTestY);

    float fOpposite = fTestY - fOurY;
    float fTheta = fOpposite / fRange;

    float fTestAngle = Asura_Maths::ArcSine(fTheta);

    fTestAngle = fTestAngle; // RULE-EXCEPTION: R17, the bytes load and store fTestAngle in a statement of its own

    if (fTestAngle > m_fHalfVerticalFOV) {


        iSlice = -1;
        iSegment = -1;
        return;
    }

    int iNumSlices = m_uNumSlices;
    int iNumSegments = m_uNumSegments;

    Asura_Vector_3 xFwd = xOri.GetColumn2();
    Asura_Quat xRot;
    float fCoverAngle = Asura_Maths::DegToRad(m_fVerticalCoverAngle);
    float fAngle = fCoverAngle * 0.5f;

    xRot.FromMatrix(xOri);
    xRot.FromRotation(-fAngle, xOri.GetColumn0());
    Asura_Vector_3 xFirstSliceTest = xRot.RotateVector(xFwd);

    float fSliceDot = xFirstSliceTest * xTestDirection;
    fSliceDot = Asura_Maths::ClampToRange(fSliceDot, -1.0f, 1.0f);
    float xSliceAngle = Asura_Maths::ArcCosine(fSliceDot);
    float xAnglePerSlice = m_fVerticalCoverAngle / static_cast<float>(iNumSlices);
    float fSliceSector = xSliceAngle / xAnglePerSlice;
    int iYSlice = Asura_Maths::FloatToInt_Chop(fSliceSector);


    if (iYSlice == iNumSlices) {

        --iYSlice;
    }

    fCoverAngle = Asura_Maths::DegToRad(m_fHorizontalCoverAngle);
    fAngle = fCoverAngle * 0.5f;

    xFwd = xOri.GetColumn2();
    Asura_Vector_3 xObjectNormal = xOri.GetColumn1();

    xRot.FromMatrix(xOri);
    xRot.FromRotation(-fAngle, xObjectNormal);
    Asura_Vector_3 xStartDir = xRot.RotateVector(xFwd);
    xStartDir.y = 0.0f;
    Asura_Vector_3 xTempTestDirection(xTestDirection.x, 0.0f, xTestDirection.z);

    float fSegmentDot = xTempTestDirection * xStartDir;
    fSegmentDot = Asura_Maths::ClampToRange(fSegmentDot, -1.0f, 1.0f);
    float xSegmentAngle = Asura_Maths::ArcCosine(fSegmentDot);
    float xAnglePerSegment = fCoverAngle / static_cast<float>(iNumSegments);
    float fSegmentSector = xSegmentAngle / xAnglePerSegment;
    int iXZSegment = Asura_Maths::FloatToInt_Chop(fSegmentSector);

    if (iXZSegment == iNumSegments) {

        --iXZSegment;
    }

    if (iXZSegment >= iNumSegments || iXZSegment < 0 || iYSlice < 0 || iYSlice >= iNumSlices) {

        ASURA_ASSERT(false, "WRONG MATHS!");
        iSlice = -1;
        iSegment = -1;
        return;
    }

    iSlice = iYSlice;
    iSegment = iXZSegment;
}
// match: 0x00DE01B0
void Asura_ServerNode_Coverpoint::EmergePoint_GetSliceAndSegmentFromDirection_UsingAngle(unsigned int uEmergePointIndex, Asura_Vector_3 &xTestDirection, int &iSlice, int &iSegment) const
{
    float fRange = xTestDirection.Magnitude();

    if (fRange > s_ucMaxRange) {

        iSlice = -1;
        iSegment = -1;
        return;
    }


    Asura_Vector_3 xTempTestDir(xTestDirection);

    float fHorizontalAngle = m_axEmergePoint[uEmergePointIndex].m_fHorizontalAngle;
    float fVerticalAngle = m_axEmergePoint[uEmergePointIndex].m_fVerticalAngle;
    int iNumSlices = m_axEmergePoint[uEmergePointIndex].m_uNumSlices;
    int iNumSegments = m_axEmergePoint[uEmergePointIndex].m_uNumSegments;
    float fCosHalfHorizontalAngle = m_axEmergePoint[uEmergePointIndex].m_fCosHalfHorizontalAngle;
    float fHalfVerticalAngle = m_axEmergePoint[uEmergePointIndex].m_fHalfVerticalAngle;

    Asura_Matrix_3x3 xOri;
    m_axEmergePoint[uEmergePointIndex].m_xOrientation.ToMatrix(xOri);

    Asura_Vector_3 xDirection = Asura_Vector_3(0.0f, 0.0f, 1.0f) * xOri;

    xTempTestDir.y = 0.0f;
    xDirection.y = 0.0f;

    float fDot = xTempTestDir * xDirection;

    if (fDot < fCosHalfHorizontalAngle) {


        iSlice = -1;
        iSegment = -1;
        return;
    }

    float fTestY = xTempTestDir.y;
    float fOurY = xDirection.y;

    fTestY = Asura_Maths::Abs(fTestY);

    float fOpposite = fTestY - fOurY;
    float fTheta = fOpposite / fRange;

    float fTestAngle = Asura_Maths::ArcSine(fTheta);

    fTestAngle = fTestAngle; // RULE-EXCEPTION: R17, the bytes load and store fTestAngle in a statement of its own

    if (fTestAngle > fHalfVerticalAngle) {


        iSlice = -1;
        iSegment = -1;
        return;
    }

    Asura_Vector_3 xFwd = xOri.GetColumn2();
    Asura_Quat xRot;
    float fCoverAngle = Asura_Maths::DegToRad(fVerticalAngle);
    float fAngle = fCoverAngle * 0.5f;

    xRot.FromMatrix(xOri);
    xRot.FromRotation(-fAngle, xOri.GetColumn0());
    Asura_Vector_3 xFirstSliceTest = xRot.RotateVector(xFwd);

    float fSliceDot = xFirstSliceTest * xTestDirection;
    fSliceDot = Asura_Maths::ClampToRange(fSliceDot, -1.0f, 1.0f);
    float xSliceAngle = Asura_Maths::ArcCosine(fSliceDot);
    float xAnglePerSlice = m_fVerticalCoverAngle / static_cast<float>(iNumSlices);
    float fSliceSector = xSliceAngle / xAnglePerSlice;
    int iYSlice = Asura_Maths::FloatToInt_Chop(fSliceSector);


    if (iYSlice == iNumSlices) {

        --iYSlice;
    }

    fCoverAngle = Asura_Maths::DegToRad(fHorizontalAngle);
    fAngle = fCoverAngle * 0.5f;

    xFwd = xOri.GetColumn2();
    Asura_Vector_3 xObjectNormal = xOri.GetColumn1();

    xRot.FromMatrix(xOri);
    xRot.FromRotation(-fAngle, xObjectNormal);
    Asura_Vector_3 xStartDir = xRot.RotateVector(xFwd);
    xStartDir.y = 0.0f;
    Asura_Vector_3 xTempTestDirection(xTestDirection.x, 0.0f, xTestDirection.z);

    float fSegmentDot = xTempTestDirection * xStartDir;
    fSegmentDot = Asura_Maths::ClampToRange(fSegmentDot, -1.0f, 1.0f);
    float xSegmentAngle = Asura_Maths::ArcCosine(fSegmentDot);
    float xAnglePerSegment = fCoverAngle / static_cast<float>(iNumSegments);
    float fSegmentSector = xSegmentAngle / xAnglePerSegment;
    int iXZSegment = Asura_Maths::FloatToInt_Chop(fSegmentSector);

    if (iXZSegment == iNumSegments) {

        --iXZSegment;
    }

    if (iXZSegment >= iNumSegments || iXZSegment < 0 || iYSlice < 0 || iYSlice >= iNumSlices) {

        ASURA_ASSERT(false, "WRONG MATHS!");
        iSlice = -1;
        iSegment = -1;
        return;
    }

    iSlice = iYSlice;
    iSegment = iXZSegment;
}
// match: 0x00DE0B40
float Asura_ServerNode_Coverpoint::GetCharacterHeightForCover() const
{
    if (GetIsLowCover()) {

        return GetCharacterHeightForLowCover();

    } else {

        return GetCharacterHeightForHighCover();
    }
}
// match: 0x00DE0C80
float Asura_ServerNode_Coverpoint::GetEmergedCharacterHeightForCover() const
{
    if (GetIsLowCover()) {

        return GetEmergedCharacterHeightForLowCover();

    } else {

        return GetCharacterHeightForHighCover();
    }
}
// match: 0x00DE0D30
void Asura_ServerNode_Coverpoint::RemoveFromHashedListIfValid()
{
    if (IsValid()) {

        s_xValidCoverpointList.RemoveFromList(this);
    }
}

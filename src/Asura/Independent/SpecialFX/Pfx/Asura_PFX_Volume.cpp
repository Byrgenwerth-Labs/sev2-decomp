#include "SpecialFX/Pfx/Asura_PFX_Volume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Core/Asura_Maths.h"














// match: 0x01217430
Asura_PFX_Volume::Asura_PFX_Volume(int iFileHandle)
{
    ProcessFromFileHandle(iFileHandle);
}
// match: 0x01217490
void Asura_PFX_Volume::ProcessFromFileHandle(int iFileHandle)
{
    Asura_FileAccess::ReadData(iFileHandle, &m_eType, sizeof(m_eType), false);
    Asura_FileAccess::ReadData(iFileHandle, &m_uFlags, sizeof(m_uFlags), false);
    switch (m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        break;
    case ASURA_PFX_VOLUME_CUBOID:
        Asura_FileAccess::ReadData(iFileHandle, &m_xCuboidDesc, sizeof(m_xCuboidDesc), false);
        break;
    case ASURA_PFX_VOLUME_SPHERE:
        Asura_FileAccess::ReadData(iFileHandle, &m_xSphereDesc, sizeof(m_xSphereDesc), false);
        break;
    case ASURA_PFX_VOLUME_SPHEROID:
        Asura_FileAccess::ReadData(iFileHandle, &m_xSpheroidDesc, sizeof(m_xSpheroidDesc), false);
        break;
    case ASURA_PFX_VOLUME_TORUS:
        Asura_FileAccess::ReadData(iFileHandle, &m_xTorusDesc, sizeof(m_xTorusDesc), false);
        break;
    case ASURA_PFX_VOLUME_TORUSOID:
        Asura_FileAccess::ReadData(iFileHandle, &m_xTorusoidDesc, sizeof(m_xTorusoidDesc), false);
        break;
    default:

        ASURA_ASSERT(0, "Unknown volume type"); break;
    }
}
// match: 0x01217670
void Asura_PFX_Volume::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    Asura_ReadFromStream_Enum_Wrapper<ASURA_PFX_VOLUME_TYPE> xVolumeTypeEnum(m_eType);
    xStream >> xVolumeTypeEnum;
    xStream >> xFlagsBitfield;

    switch (m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        break;
    case ASURA_PFX_VOLUME_CUBOID:
        xStream >> m_xCuboidDesc.m_xBB;
        break;
    case ASURA_PFX_VOLUME_SPHERE:
        xStream >> m_xSphereDesc.m_fRadius;
        break;
    case ASURA_PFX_VOLUME_SPHEROID:
        xStream >> m_xSpheroidDesc.m_fExtentX >> m_xSpheroidDesc.m_fExtentY >> m_xSpheroidDesc.m_fExtentZ;
        break;
    case ASURA_PFX_VOLUME_TORUS:
        xStream >> m_xTorusDesc.m_fRingRadius >> m_xTorusDesc.m_fTubeRadius;
        break;
    case ASURA_PFX_VOLUME_TORUSOID:
        xStream >> m_xTorusoidDesc.m_fRingWidth >> m_xTorusoidDesc.m_fRingHeight >> m_xTorusoidDesc.m_fTubeRadius;
        break;
    default:

        ASURA_ASSERT(0, "Unknown volume type"); break;
    }
}
// match: 0x012178E0
void Asura_PFX_Volume::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    Asura_WriteToStream_Enum_Wrapper<ASURA_PFX_VOLUME_TYPE> xVolumeTypeEnum(m_eType);
    xFlagsBitfield.Add(m_bSpawnOnSurface, 1);
    xFlagsBitfield.Add(m_bUseOrientation, 1);

    xStream << xVolumeTypeEnum;
    xStream << xFlagsBitfield;

    switch (m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        break;
    case ASURA_PFX_VOLUME_CUBOID:
        xStream << m_xCuboidDesc.m_xBB;
        break;
    case ASURA_PFX_VOLUME_SPHERE:
        xStream << m_xSphereDesc.m_fRadius;
        break;
    case ASURA_PFX_VOLUME_SPHEROID:
        xStream << m_xSpheroidDesc.m_fExtentX << m_xSpheroidDesc.m_fExtentY << m_xSpheroidDesc.m_fExtentZ;
        break;
    case ASURA_PFX_VOLUME_TORUS:
        xStream << m_xTorusDesc.m_fRingRadius << m_xTorusDesc.m_fTubeRadius;
        break;
    case ASURA_PFX_VOLUME_TORUSOID:
        xStream << m_xTorusoidDesc.m_fRingWidth << m_xTorusoidDesc.m_fRingHeight << m_xTorusoidDesc.m_fTubeRadius;
        break;
    default:







        ASURA_ASSERT(0, "Unknown volume type"); break;
    }
}

// match: 0x01217BB0
unsigned int Asura_PFX_Volume::GetChunkBufferSize() const
{
    switch (m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        return sizeof(m_eType) + sizeof(m_uFlags);
    case ASURA_PFX_VOLUME_CUBOID:
        return sizeof(m_eType) + sizeof(m_uFlags) + sizeof(m_xCuboidDesc);
    case ASURA_PFX_VOLUME_SPHERE:
        return sizeof(m_eType) + sizeof(m_uFlags) + sizeof(m_xSphereDesc);
    case ASURA_PFX_VOLUME_SPHEROID:
        return sizeof(m_eType) + sizeof(m_uFlags) + sizeof(m_xSpheroidDesc);
    case ASURA_PFX_VOLUME_TORUS:
        return sizeof(m_eType) + sizeof(m_uFlags) + sizeof(m_xTorusDesc);
    case ASURA_PFX_VOLUME_TORUSOID:
        return sizeof(m_eType) + sizeof(m_uFlags) + sizeof(m_xTorusoidDesc);
    default:
        ASURA_ASSERT(0, "Unknown volume type");
        return 0;
    }
}

// match: 0x01217CE0
Asura_Vector_3 Asura_PFX_Volume::GeneratePointInVolume(Asura_RandomGenerator *pxRNG) const {
    switch (m_eType)
    {
    case ASURA_PFX_VOLUME_POINT:
        return Asura_Maths::ZeroVector3;

    case ASURA_PFX_VOLUME_CUBOID:
        {
            if (m_bSpawnOnSurface)
            {

                int iSide = Asura_Random::GetInt(0, 5);

                Asura_Vector_3 xPos;
                if (iSide == 0)
                {
                    xPos.x = m_xCuboidDesc.m_xBB.MinX;
                }
                else if (iSide == 1)
                {
                    xPos.x = m_xCuboidDesc.m_xBB.MaxX;
                }
                else
                {
                    xPos.x = pxRNG->GetFloat(m_xCuboidDesc.m_xBB.MinX, m_xCuboidDesc.m_xBB.MaxX);
                }

                if (iSide == 2)
                {
                    xPos.y = m_xCuboidDesc.m_xBB.MinY;
                }
                else if (iSide == 3)
                {
                    xPos.y = m_xCuboidDesc.m_xBB.MaxY;
                }
                else
                {
                    xPos.y = pxRNG->GetFloat(m_xCuboidDesc.m_xBB.MinY, m_xCuboidDesc.m_xBB.MaxY);
                }

                if (iSide == 4)
                {
                    xPos.z = m_xCuboidDesc.m_xBB.MinZ;
                }
                else if (iSide == 5)
                {
                    xPos.z = m_xCuboidDesc.m_xBB.MaxZ;
                }
                else
                {
                    xPos.z = pxRNG->GetFloat(m_xCuboidDesc.m_xBB.MinZ, m_xCuboidDesc.m_xBB.MaxZ);
                }

                return xPos;
            }

            else
            {
                Asura_Vector_3 xPos;
                xPos.x = pxRNG->GetFloat(m_xCuboidDesc.m_xBB.MinX, m_xCuboidDesc.m_xBB.MaxX);
                xPos.y = pxRNG->GetFloat(m_xCuboidDesc.m_xBB.MinY, m_xCuboidDesc.m_xBB.MaxY);
                xPos.z = pxRNG->GetFloat(m_xCuboidDesc.m_xBB.MinZ, m_xCuboidDesc.m_xBB.MaxZ);

                return xPos;
            }
        }

    case ASURA_PFX_VOLUME_SPHERE:
        {
            Asura_Vector_3 xPos;
            if (m_bSpawnOnSurface)
            {

                xPos.RandomDirection(pxRNG);
            }
            else
            {

                xPos.RandomVector(pxRNG);
            }


            xPos *= m_xSphereDesc.m_fRadius;

            return xPos;
        }

    case ASURA_PFX_VOLUME_SPHEROID:
        {
            Asura_Vector_3 xPos;
            if (m_bSpawnOnSurface)
            {

                xPos.RandomDirection(pxRNG);
            }
            else
            {

                xPos.RandomVector(pxRNG);
            }


            xPos.x *= m_xSpheroidDesc.m_fExtentX;
            xPos.y *= m_xSpheroidDesc.m_fExtentY;
            xPos.z *= m_xSpheroidDesc.m_fExtentZ;

            return xPos;
        }


    case ASURA_PFX_VOLUME_TORUS:
        {
            Asura_Vector_2 xVector2;
            xVector2.RandomDirection();

            Asura_Vector_3 xRingPerp(xVector2.x, xVector2.y, 0.0f);


            if (m_bSpawnOnSurface)
            {
                xVector2.RandomDirection();
            }
            else
            {
                xVector2.RandomVector();
            }

            Asura_Vector_3 xOffset;
            xOffset.x = xVector2.x * xRingPerp.x;
            xOffset.y = xVector2.x * xRingPerp.y;
            xOffset.z = xVector2.y;

            Asura_Vector_3 xPos = xRingPerp * m_xTorusDesc.m_fRingRadius + xOffset * m_xTorusDesc.m_fTubeRadius;

            return xPos;
        }



    case ASURA_PFX_VOLUME_TORUSOID:
        {
            Asura_Vector_2 xVector2;
            xVector2.RandomDirection();

            Asura_Vector_3 xRingPos(xVector2.x * m_xTorusoidDesc.m_fRingWidth, xVector2.y * m_xTorusoidDesc.m_fRingHeight, 0.0f);
            Asura_Vector_3 xRingPerp(xVector2.x * m_xTorusoidDesc.m_fRingHeight, xVector2.y * m_xTorusoidDesc.m_fRingWidth, 0.0f);
            xRingPerp.Normalise();


            if (m_bSpawnOnSurface)
            {
                xVector2.RandomDirection();
            }
            else
            {
                xVector2.RandomVector();
            }

            Asura_Vector_3 xOffset;
            xOffset.x = xVector2.x * xRingPerp.x;
            xOffset.y = xVector2.x * xRingPerp.y;
            xOffset.z = xVector2.y;

            Asura_Vector_3 xPos = xRingPos + xOffset * m_xTorusoidDesc.m_fTubeRadius;

            return xPos;
        }



    default:
        ASURA_ASSERT(0, "Unknown volume type"); return Asura_Maths::ZeroVector3;
    }
}
// match: 0x012185E0
float Asura_PFX_Volume::GetVolumeSize() const
{
    switch (m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        return 0.0f;
    case ASURA_PFX_VOLUME_CUBOID:
        {
            const Asura_Bounding_Box &xBB = m_xCuboidDesc.m_xBB;
            const float fX = xBB.MaxX - xBB.MinX;
            const float fY = xBB.MaxY - xBB.MinY;
            const float fZ = xBB.MaxZ - xBB.MinZ;
            return fX * fY * fZ;
        }
    case ASURA_PFX_VOLUME_SPHERE:
        {
            const float fRadius = m_xSphereDesc.m_fRadius;
            return (4.0f / 3.0f) * Pi * fRadius * fRadius * fRadius;
        }
    case ASURA_PFX_VOLUME_SPHEROID:
        {
            const float fX = m_xSpheroidDesc.m_fExtentX;
            const float fY = m_xSpheroidDesc.m_fExtentY;
            const float fZ = m_xSpheroidDesc.m_fExtentZ;
            return (4.0f / 3.0f) * Pi * fX * fY * fZ;
        }
    case ASURA_PFX_VOLUME_TORUS:
        {
            const float fR1 = m_xTorusDesc.m_fRingRadius;
            const float fR2 = m_xTorusDesc.m_fTubeRadius;
            return 2.0f * Pi * Pi * fR1 * fR2 * fR2;
        }
    case ASURA_PFX_VOLUME_TORUSOID:
        {
            const float fR1 = (m_xTorusoidDesc.m_fRingWidth + m_xTorusoidDesc.m_fRingHeight) / 2.0f;
            const float fR2 = m_xTorusoidDesc.m_fTubeRadius;
            return 2.0f * Pi * Pi * fR1 * fR2 * fR2;
        }
    default:


        ASURA_ASSERT(0, "Unknown volume type");
        return 0.0f;
    } }
// match: 0x01218880
float Asura_PFX_Volume::GetVolumeApproxSurfaceArea() const
{
    switch (m_eType) {
    case ASURA_PFX_VOLUME_POINT:
        return 0.0f;

    case ASURA_PFX_VOLUME_CUBOID:
        {
            const Asura_Bounding_Box &xBB = m_xCuboidDesc.m_xBB;
            const float fX = xBB.MaxX - xBB.MinX;
            const float fY = xBB.MaxY - xBB.MinY;
            const float fZ = xBB.MaxZ - xBB.MinZ;
            return 2.0f * (fX * fY + fY * fZ + fZ * fX);
        }

    case ASURA_PFX_VOLUME_SPHERE:
        {
            const float fRadius = m_xSphereDesc.m_fRadius;
            return 4.0f * Pi * fRadius * fRadius;
        }

    case ASURA_PFX_VOLUME_SPHEROID:
        {
            const float fX = m_xSpheroidDesc.m_fExtentX;
            const float fY = m_xSpheroidDesc.m_fExtentY;
            const float fZ = m_xSpheroidDesc.m_fExtentZ;




            return (4.0f * Pi / 3.0f) * (fX * fY + fY * fZ + fZ * fX);
        }

    case ASURA_PFX_VOLUME_TORUS:
        {
            const float fR1 = m_xTorusDesc.m_fRingRadius;
            const float fR2 = m_xTorusDesc.m_fTubeRadius;
            return 4.0f * Pi * Pi * fR1 * fR2;
        }

    case ASURA_PFX_VOLUME_TORUSOID:
        {
            const float fR1 = (m_xTorusoidDesc.m_fRingWidth + m_xTorusoidDesc.m_fRingHeight) / 2.0f;
            const float fR2 = m_xTorusoidDesc.m_fRingHeight;
            return 4.0f * Pi * Pi * fR1 * fR2;
        }

    default:
        ASURA_ASSERT(0, "Unknown volume type");
        return 0.0f;
    }
}

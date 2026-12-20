#include "Asura_Zone.h"
#include "Core/Asura_OrientedVolume.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A30E90
unsigned int Asura_Zone::s_uNextZoneID = 1;












































// match: 0x013BCE50
Asura_Zone::Asura_Zone(const bool bCreateFromLoad)
    : m_uZoneID(bCreateFromLoad ? ASURA_INVALID_ZONE_ID : s_uNextZoneID++),
      m_iNumberOfVolumes(0),
      m_pxVolumes(0),
      m_uFlags(0),
      m_iPreviousVolumeIndex(-1)
{
}
// match: 0x013BCFD0
Asura_Zone::~Asura_Zone()
{
    delete[] m_pxVolumes;
}
// match: 0x013BD050
bool Asura_Zone::Contains(const Asura_Vector_3 &xPos) const
{
    if (!IsEnabled()) {
        return false;
    }
    if (m_iPreviousVolumeIndex >= 0 && m_iPreviousVolumeIndex < m_iNumberOfVolumes) {
        if (m_pxVolumes[m_iPreviousVolumeIndex].Contains(xPos)) {
            return true;
        }
    }
    for (int i = 0; i < m_iNumberOfVolumes; ++i) {
        if (i == m_iPreviousVolumeIndex) {
            continue;
        }
        if (m_pxVolumes[i].Contains(xPos)) {
            m_iPreviousVolumeIndex = i;
            return true;
        }
    }
    return false;
}
// match: 0x013BD180
bool Asura_Zone::Contains(const Asura_Vector_3 &xPos, int iVolumeIndex) const
{
    if (!IsEnabled())
        return false;
    ASURA_ASSERT(iVolumeIndex>=0 && iVolumeIndex< m_iNumberOfVolumes, "");
    if (m_pxVolumes[iVolumeIndex].Contains(xPos)) {
        m_iPreviousVolumeIndex = iVolumeIndex;
        return true;
    }
    return false;
}



// match: 0x013BD2A0
void Asura_Zone::InitialiseFromChunkBuffer(const char *&pcChunkBuffer)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    Asura_Zone::ReadFromChunkStream(xStream);
}

// match: 0x013BD350
// stop: VC9 $T9999/$T10000 temp sort wrap at current PCH symbol count (identical code & reloc CRC)
void Asura_Zone::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion == 1) {

        xStream >> m_uZoneID;
        xStream >> m_iNumberOfVolumes;
        xStream >> m_uFlags;

        if (m_iNumberOfVolumes != 0) {

            m_pxVolumes = new Asura_OrientedVolume[m_iNumberOfVolumes];
            for (int i = 0; i < m_iNumberOfVolumes; ++i) {

                xStream >> m_pxVolumes[i].m_xBox;
                xStream >> m_pxVolumes[i].m_xOrient;
            }
        }





        xStream.SkipString();



        s_uNextZoneID = Asura_Maths::Max(s_uNextZoneID, m_uZoneID + 1);

    } else {

        ASURA_ASSERTF(false, "Asura_Zone::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
    }
}


























































































// match: 0x013BD600
float Asura_Zone::GetVolumeSize(int iVolumeIndex) const
{
    ASURA_ASSERT(iVolumeIndex>=0 && iVolumeIndex < m_iNumberOfVolumes, "");
    return m_pxVolumes[iVolumeIndex].m_xBox.GetVolume();
}

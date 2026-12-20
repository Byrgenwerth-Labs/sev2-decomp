#include "Decals/Asura_Decal_Buffer.h"
#include "Decals/Asura_Decal_Template.h"
#include "Core/Asura_Timers.h"















// match: 0x013C5F90
Asura_DecalBuffer_Trilist::Asura_DecalBuffer_Trilist(const Asura_Decal_Template &xDecalTemplate,
    const unsigned int uVertexBudgetPerDecal, Asura_DecalBuffer_Trilist *pxNext)
    : m_uMaxDecals(0),
      m_iDecalMaterialIndex(xDecalTemplate.m_iDecalMaterialIndex),
      m_uNextVertex(0),
      m_uMaxVertices(0),
      m_uNumVertices(0),
      m_uMaxIndices(0),
      m_pusIndices(NULL),
      m_uFirstDecal(0),
      m_uNumDecals(0),
      m_uNumTris(0),
      m_pxNextDecalBuffer(pxNext),
      m_pxDecalInfo(NULL)
{
    const Asura_Decal_Material *pxMaterial = Asura_Decal_System::Project_GetDecalMaterial(xDecalTemplate.m_iDecalMaterialIndex);

    const unsigned int uMaxDecals = pxMaterial ? pxMaterial->m_iMaxDecals : 0;

    m_uMaxDecals = uMaxDecals;
    m_pxDecalInfo = new Trilist[m_uMaxDecals];
    m_uMaxVertices = m_uMaxDecals * uVertexBudgetPerDecal;
    m_uMaxIndices = (m_uMaxVertices - 2) * 3;
    m_pusIndices = new unsigned short[m_uMaxIndices];
}
// match: 0x013C6320
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_DecalBuffer_Trilist::~Asura_DecalBuffer_Trilist() {
    if (m_pxNextDecalBuffer) {

        delete m_pxNextDecalBuffer;
    }

    delete[] m_pxDecalInfo;
    delete[] m_pusIndices;
}
// match: 0x013C6430
void Asura_DecalBuffer_Trilist::RemoveFadedDecals()
{

    const Asura_Decal_Material *pxMaterial = Asura_Decal_System::Project_GetDecalMaterial(m_iDecalMaterialIndex);
    if (!pxMaterial) {

        return;
    }

    const float fCurrentTime = Asura_Timers::GetLocalScaledTime();
    const float fLifeTime = pxMaterial->m_fDecalStayTime + pxMaterial->m_fFadeOutTime;

    while (m_uNumDecals > 0 &&
           fCurrentTime > m_pxDecalInfo[m_uFirstDecal].m_fCreationTime + fLifeTime) {

        RemoveOldestStrip();
    }
}
// match: 0x013C6500
void Asura_DecalBuffer_Trilist::RemoveOldestStrip()
{
    ASURA_ASSERT(m_uNumDecals, "");

    unsigned int uNumTrisInFirstDecal = m_pxDecalInfo[m_uFirstDecal].m_uNumIndices / 3;

    --m_uNumDecals;
    m_uFirstDecal = (m_uFirstDecal + 1) % m_uMaxDecals;

    m_uNumVertices -= uNumTrisInFirstDecal + 2;
    m_uNumTris -= uNumTrisInFirstDecal;
}
// match: 0x013C6630
unsigned int Asura_DecalBuffer_Trilist::GetNextIndex(const unsigned int uStripLength, const unsigned int uNumNewIndices)
{

    unsigned int uFirstIndex = 0;
    if (m_uNumDecals) {

        const unsigned int uLastDecal = (m_uFirstDecal + (m_uNumDecals - 1)) % m_uMaxDecals;

        uFirstIndex = m_pxDecalInfo[uLastDecal].m_uFirstIndex + m_pxDecalInfo[uLastDecal].m_uNumIndices;


        if (uFirstIndex + uNumNewIndices > m_uMaxIndices) {

            unsigned int uShiftDown = m_pxDecalInfo[m_uFirstDecal].m_uFirstIndex;

            Asura_Mem::Move(m_pusIndices, m_pusIndices + uShiftDown, m_uNumTris * 3 * sizeof(unsigned short));

            unsigned int uDecal = m_uFirstDecal;
            while (true) {

                m_pxDecalInfo[uDecal].m_uFirstIndex -= uShiftDown;

                if (uDecal == uLastDecal) {

                    break;

                } else {

                    ++uDecal;
                    if (uDecal == m_uMaxDecals) {

                        uDecal = 0;
                    }
                }
            }

            uFirstIndex = m_pxDecalInfo[uLastDecal].m_uFirstIndex + m_pxDecalInfo[uLastDecal].m_uNumIndices;
        }
    }


    if (uFirstIndex + uNumNewIndices > m_uMaxIndices || m_uNumVertices + uStripLength > m_uMaxVertices) {

        RemoveOldestStrip();
        return GetNextIndex(uStripLength, uNumNewIndices);
    }
    return uFirstIndex;
}
// match: 0x013C6830
void Asura_DecalBuffer_Trilist::AddTrilist(unsigned int uFirstIndex, const unsigned int uStripLength, const unsigned int uNumNewIndices)
{

    const unsigned int uDecal = (m_uFirstDecal + m_uNumDecals) % m_uMaxDecals;

    m_pxDecalInfo[uDecal].m_uFirstIndex = uFirstIndex;
    m_pxDecalInfo[uDecal].m_uNumIndices = uNumNewIndices;
    m_pxDecalInfo[uDecal].m_fCreationTime = Asura_Timers::GetLocalScaledTime();
    ++m_uNumDecals;

    for (unsigned int i = 2; i < uStripLength; ++i) {

        m_pusIndices[uFirstIndex++] = static_cast<unsigned short>(m_uNextVertex + i - 2) % m_uMaxVertices;
        m_pusIndices[uFirstIndex++] = static_cast<unsigned short>(m_uNextVertex + i - 1) % m_uMaxVertices;
        m_pusIndices[uFirstIndex++] = static_cast<unsigned short>(m_uNextVertex + i) % m_uMaxVertices;
    }

    m_uNumVertices += uStripLength;
    m_uNumTris += uStripLength - 2;
}
// match: 0x013C69F0
void Asura_DecalBuffer_Trilist::AddStrip_Internal(const unsigned int uStripLength)
{
    if (m_uNumDecals >= m_uMaxDecals) {

        RemoveOldestStrip();
    }

    const unsigned int uNumNewTris = uStripLength - 2;
    const unsigned int uNumNewIndices = uNumNewTris * 3;
    const unsigned int uFirstIndex = GetNextIndex(uStripLength, uNumNewIndices);

    AddTrilist(uFirstIndex, uStripLength, uNumNewIndices);
}
// match: 0x013C6AA0
void Asura_DecalBuffer_Trilist::CalculateTangentSpace(const Asura_Decal_Vertex *pxStripVertices, Asura_Vector_3 &xNormal, Asura_Vector_3 &xBinormal, Asura_Vector_3 &xTangent)
{






    Asura_Vector_3 axPositions[3];
    Asura_Vector_2 axUVs[3];
    for (int i = 0; i < 3; ++i) {

        axPositions[i] = pxStripVertices[i].m_xPosition;
        axUVs[i].x = pxStripVertices[i].m_fU;
        axUVs[i].y = 1.0f - pxStripVertices[i].m_fV;
    }
    Asura_Decal_System::CalculateNormalTangentAndBinormal(axPositions, axUVs, xTangent, xBinormal, xNormal);
}
// match: 0x013C6C10
Asura_DecalBuffer_Trilist *Asura_DecalBuffer_Trilist::GetBufferForMaterial(int iDecalMaterialIndex)
{
    Asura_DecalBuffer_Trilist *pxDecalBuffer = this;

    while (pxDecalBuffer) {

        if (pxDecalBuffer->m_iDecalMaterialIndex == iDecalMaterialIndex) {

            break;
        }
        pxDecalBuffer = pxDecalBuffer->GetNextDecalBuffer();
    }

    return pxDecalBuffer;
}

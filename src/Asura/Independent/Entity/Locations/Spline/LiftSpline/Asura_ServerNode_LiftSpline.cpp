#include "Entity/Locations/Spline/LiftSpline/Asura_ServerNode_LiftSpline.h"
#include "Entity/Locations/OrientedNode/LiftNode/Asura_ServerNode_LiftNode.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Classification.h"


































// data: 0x01BA2E74
Asura_Hashed_List<Asura_ServerNode_LiftSpline> Asura_ServerNode_LiftSpline::s_xLiftSplineList(6, false);
// match: 0x00DF63F0
Asura_ServerNode_LiftSpline::Asura_ServerNode_LiftSpline(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_Spline(usClassification, uGuid), m_uLiftSplineFlags(0u), m_pxSpeedOverTimeGraph(NULL), m_fTotalTimeRequired(0.0f), m_fDurationOverride(0.0f)




{
    m_pxSpeedOverTimeGraph = new Asura_Graph<float>(16u, 1.75f, 1.75f, 0.0f, 1.0f);
    m_pxSpeedOverTimeGraph->SetClampingValues(true, false, 0.0f, LargeFloat);

    s_xLiftSplineList.AddToList(this, true);
}
// match: 0x00DF6600
Asura_ServerNode_LiftSpline::~Asura_ServerNode_LiftSpline()
{
    delete m_pxSpeedOverTimeGraph;

    s_xLiftSplineList.RemoveFromList(this);
}
// match: 0x00DF66D0
Asura_Entity *Asura_ServerNode_LiftSpline::Create(unsigned int uGuid)
{
    return new Asura_ServerNode_LiftSpline(AsuraEntityClass_LiftSpline, uGuid);
}
// match: 0x00DF6780
void Asura_ServerNode_LiftSpline::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerNode_LiftSpline *pxNode = new Asura_ServerNode_LiftSpline(AsuraEntityClass_LiftSpline, uGuid);
    if (pxNode != NULL)
    {
        pxNode->ReadFromChunkStream(xStream);
    }
}
// match: 0x00DF6860
void Asura_ServerNode_LiftSpline::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;


    Asura_ServerNode_Spline::ReadFromChunkStream(xStream);

    if (iVersion <= CURRENT_CHUNK_VERSION) {


        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftSplineFlags);
        xStream >> xFlagsBitfield;

        if (iVersion < 2) {

            m_bDistanceVsTimeGraph = 0;
        }


        delete m_pxSpeedOverTimeGraph;
        m_pxSpeedOverTimeGraph = new Asura_Graph<float>(xStream);










        xStream >> m_fTotalTimeRequired;
        if (iVersion >= 1) {

            xStream >> m_fDurationOverride;
        }
        if (iVersion < 1) {

            unsigned int uNumDistanceTimeGraphEntries;
            float fDistance, fCumulativeTime;

            xStream >> uNumDistanceTimeGraphEntries;
            for (unsigned int i = 0u; i < uNumDistanceTimeGraphEntries; ++i) {

                xStream >> fDistance;
                xStream >> fCumulativeTime;
            }
        }

    } else {

        ASURA_ASSERTF(false, "Asura_ServerNode_LiftSpline::InitialiseFromChunkStream - unhandled chunk version (%d)", iVersion);
    }
}
// match: 0x00DF6BB0
void Asura_ServerNode_LiftSpline::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{



    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);


    Asura_ServerNode_Spline::WriteToChunkStream(xStream);

    bool bSamplesOnly = true;
    bool bIntegrate = false;










    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uLiftSplineFlags);
    xFlagsBitfield.Add(m_bTakeOrientationFromPoints, 1);
    xFlagsBitfield.Add(m_bDeprecated1, 1);
    xFlagsBitfield.Add(m_bOverrideDuration, 1);
    xFlagsBitfield.Add(m_bIntegratedGraph, 1);
    xFlagsBitfield.Add(m_bDistanceVsTimeGraph, 1);
    xStream << xFlagsBitfield;





    m_pxSpeedOverTimeGraph->WriteToChunkStream(xStream, bSamplesOnly, bIntegrate);

    xStream << m_fTotalTimeRequired;
    xStream << m_fDurationOverride;

}
// match: 0x00DF6D80
float Asura_ServerNode_LiftSpline::GetAverageLinkSpeed() const
{
    return GetTotalLinkTime() > 0.001f ? GetTotalLength() / GetTotalLinkTime() : LargeFloat;
}
// match: 0x00DF6ED0
float Asura_ServerNode_LiftSpline::GetPositionFromTime(const float fTimeElapsed, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const
{
    const float fProportion = GetProportionFromTime(fTimeElapsed);
    GetPositionFromProportion(fProportion, xOutput, pxOutputOrientation);
    return fTimeElapsed > GetTotalLinkTime() ? fTimeElapsed - GetTotalLinkTime() : 0.0f;
}
// match: 0x00DF6FB0
float Asura_ServerNode_LiftSpline::GetSpeedFromTime(const float fTimeElapsed) const
{
    float fProportion = GetProportionFromTime(fTimeElapsed);
    if (m_bDistanceVsTimeGraph) {

        ASURA_ASSERT(0, "Unimplemented!");
        return 1.0f;

    } else if (m_bOverrideDuration) {

        return m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fProportion) * m_fTotalTimeRequired / m_fDurationOverride;

    } else {

        return m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fProportion);
    }
}
// match: 0x00DF70F0
const Asura_Quat &Asura_ServerNode_LiftSpline::GetLinkOrientation(const int iIndex) const
{
    ASURA_ASSERT(iIndex != static_cast<int>(m_uNumberOfPoints) - 1 && iIndex != 0, "Asura_ServerNode_LiftSpline::GetLinkOrientation - index out of range");
    return GetPointOrientation(iIndex - 1);
}
// match: 0x00DF71C0
float Asura_ServerNode_LiftSpline::GetProportionFromTime(float fTimeElapsed) const
{

    if (((m_bOverrideDuration || m_bDistanceVsTimeGraph) && 0.0f >= m_fDurationOverride) || 0.0f >= m_fTotalTimeRequired) {

        if (m_bOverrideDuration && m_fDurationOverride > 0.0f && 0.0f >= m_fTotalTimeRequired) {




            return Asura_Maths::ClampToRange(fTimeElapsed / m_fDurationOverride, 0.0f, 1.0f);

        } else {

            return 0.0f;
        }
    }

    if (m_bDistanceVsTimeGraph) {

        return m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fTimeElapsed / m_fDurationOverride);

    } else {

        const float fLength = GetTotalLength();


        const float fTime = m_bOverrideDuration ? fTimeElapsed / m_fDurationOverride : fTimeElapsed / m_fTotalTimeRequired;


        const float fValue = m_bIntegratedGraph ? m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fTime) : m_pxSpeedOverTimeGraph->GetAreaUnderGraph(fTime);

        return fValue * m_fTotalTimeRequired / fLength;
    }
}
// match: 0x00DF7480
bool Asura_ServerNode_LiftSpline::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_LiftSpline)
    {
        return true;
    }
    return Asura_ServerNode_Spline::IsBaseOrDerivativeOf(usClassification);
}

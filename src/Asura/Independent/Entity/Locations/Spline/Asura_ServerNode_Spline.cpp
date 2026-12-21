#include "Entity/Locations/Spline/Asura_ServerNode_Spline.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity_Classification.h"










































// match: 0x00DF0940
Asura_ServerNode_Spline::DistanceAndMessageBlock::DistanceAndMessageBlock()
    : m_fDistance(0.0f), m_xMessageBlock(), m_uFlags(0u) {
}





// match: 0x00DF09C0
Asura_ServerNode_Spline::Asura_ServerNode_Spline(unsigned short usClassification, unsigned int uGuid)
    : PARENT_NODE(usClassification, uGuid), PARENT_SPLINE(), m_uSourceNode(999u), m_uTargetNode(999u), m_pxSplineEvents(NULL), m_uNumSplineEvents(0u) {
}
// match: 0x00DF0B00
Asura_ServerNode_Spline::~Asura_ServerNode_Spline()
{
    delete[] m_pxSplineEvents;
}
// match: 0x00DF0BA0
Asura_Entity *Asura_ServerNode_Spline::Create(unsigned int uGuid)
{
    return new Asura_ServerNode_Spline(AsuraEntityClass_Spline, uGuid);
}
// match: 0x00DF0C50
void Asura_ServerNode_Spline::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerNode_Spline *pxObject = new Asura_ServerNode_Spline(AsuraEntityClass_Spline, uGuid);
    if (pxObject != NULL) {

        pxObject->ReadFromChunkStream(xStream);
    }
}
// match: 0x00DF0D30
void Asura_ServerNode_Spline::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    int iVersion;
    xStream >> iVersion;


    PARENT_NODE::ReadFromChunkStream(xStream);


    if (iVersion >= 5) {

        xStream >> m_uSourceNode;
        xStream >> m_uTargetNode;





        PARENT_SPLINE::ReadFromChunkStream(xStream);

        xStream >> m_uNumSplineEvents;
        if (m_uNumSplineEvents != 0u) {

            m_pxSplineEvents = new DistanceAndMessageBlock[m_uNumSplineEvents];
            for (unsigned int u = 0u; u < m_uNumSplineEvents; ++u) {

                xStream >> m_pxSplineEvents[u].m_fDistance;
                m_pxSplineEvents[u].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 7);
                if (iVersion > 5) {

                    xStream >> m_pxSplineEvents[u].m_uFlags;
                }



                Asura_String xDummyString;
                xStream >> xDummyString;

            }
        }

        xStream.Skip4BytePadding();

    } else if (iVersion == 3 || iVersion == 4) {

        xStream >> m_uSourceNode;
        xStream >> m_uTargetNode;





        PARENT_SPLINE::ReadFromChunkStream(xStream);
        if (iVersion == 4) {

            xStream.Skip4BytePadding();
        }




































































































    } else {

        ASURA_ASSERTF(false, "Asura_ServerNode_Spline::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
    }








}
// match: 0x00DF10E0
void Asura_ServerNode_Spline::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{



    xStream << CURRENT_CHUNK_VERSION;


    PARENT_NODE::WriteToChunkStream(xStream);


    xStream << m_uSourceNode;
    xStream << m_uTargetNode;

    PARENT_SPLINE::WriteToChunkStream(xStream);

    xStream << m_uNumSplineEvents;
    for (unsigned int u = 0u; u < m_uNumSplineEvents; ++u) {





        xStream << m_pxSplineEvents[u].m_fDistance;
        m_pxSplineEvents[u].m_xMessageBlock.WriteToChunkStream(xStream);

        Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_pxSplineEvents[u].m_uFlags);
        xFlagsBitfield.Add(m_pxSplineEvents[u].m_bTriggerWhenReversed, 1);
        xStream << xFlagsBitfield;




        Asura_String xDummyString;
        xStream << xDummyString;

    }

    xStream.Write4BytePadding();


}
// match: 0x00DF1310
float Asura_ServerNode_Spline::GetPositionFromDistance(const float fDistanceRequest, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const
{
    if (pxOutputOrientation != NULL) {

        const float fActualDistance = GetPosAndOriFromDistance(fDistanceRequest, xOutput, *pxOutputOrientation);
        ASURA_ASSERTF(*pxOutputOrientation == *pxOutputOrientation, "Spline orientation check failed, this will cause a crash at some point. Spline guid is %u", GetGuid());
        return fActualDistance;

    } else {

        return PARENT_SPLINE::GetPositionFromDistance(fDistanceRequest, xOutput);
    }
}
// match: 0x00DF1440
void Asura_ServerNode_Spline::GetPositionFromProportion(float fProportionIntoTrack, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const
{
    const float fDistance = GetTotalLength() * fProportionIntoTrack;
    if (fDistance == 0.0f && fProportionIntoTrack > 0.0f && pxOutputOrientation != NULL && m_uNumberOfPoints >= 4u) {





        const unsigned int uNumSection = m_uNumberOfPoints - 3;

        const float fFakeDistance = uNumSection * fProportionIntoTrack;

        unsigned int uSection = Asura_Maths::FloatToInt_Chop(fFakeDistance);
        uSection = Asura_Maths::ClampToRange<unsigned int>(uSection, 0u, uNumSection - 1);

        float fLerp = fFakeDistance - uSection;
        fLerp = Asura_Maths::ClampToRange<float>(fLerp, 0.0f, 1.0f);

        GetPositionInSection(uSection, fLerp, xOutput);
        pxOutputOrientation->Slerp(m_xOrientations[uSection], m_xOrientations[uSection + 1], fLerp);


    } else {

        GetPositionFromDistance(fDistance, xOutput, pxOutputOrientation);
    }
}
// match: 0x00DF18B0
void Asura_ServerNode_Spline::GetTangentFromProportion(float fProportionIntoTrack, Asura_Vector_3 &xOutput) const
{
    const float fDistance = GetTotalLength() * fProportionIntoTrack;
    GetTangentFromDistance(fDistance, xOutput);
}
// match: 0x00DF1930
bool Asura_ServerNode_Spline::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_Spline) {

        return true;
    }
    return PARENT_NODE::IsBaseOrDerivativeOf(usClassification);
}




































































































































































































































































































































// match: 0x00DF19A0
float Asura_ServerNode_Spline::GetSplineEventDistance(const unsigned int uIndex) const
{
    return m_pxSplineEvents[uIndex].m_fDistance;
}
// match: 0x00DF19F0
bool Asura_ServerNode_Spline::GetSplineEventFlag_TriggerWhenReversed(const unsigned int uIndex) const
{
    return m_pxSplineEvents[uIndex].m_bTriggerWhenReversed;
}
// match: 0x00DF1A50
void Asura_ServerNode_Spline::SendMessagesForSplineEvent(const unsigned int uIndex) const
{
    m_pxSplineEvents[uIndex].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
}

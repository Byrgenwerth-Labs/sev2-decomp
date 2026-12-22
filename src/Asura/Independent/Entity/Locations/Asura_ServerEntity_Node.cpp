#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/spline/Asura_ServerNode_Spline.h"
#include "Entity/Asura_Entity_Classification.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_KDTree.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_Entity_Property.h"
#include "Camera/Asura_Camera.h"
#include "Network/Asura_Message.h"
#include "Debugging/Asura_Assert.h"



























// data: 0x01BA2CB4
Asura_Hashed_List<Asura_ServerEntity_Node> Asura_ServerEntity_Node::s_xNodeList(9, false);
// data: 0x01BA2CC8
Asura_KDTree<Asura_ServerEntity_Node const *,Asura_Vector_3,3> Asura_ServerEntity_Node::s_xNodeKDTree;
// match: 0x00DD5630
Asura_Entity *Asura_ServerEntity_Node::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_Node(AsuraEntityClass_Node, uGuid);
}










// match: 0x00DD56E0
Asura_ServerEntity_Node::Asura_ServerEntity_Node(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_uNodeFlags(0u), m_xPosition(Asura_Maths::ZeroVector3), m_puSplines(NULL), m_xDebugTextPos(Asura_Maths::ZeroVector3), m_bDebugTextPosOnScreen(false)
{
    m_bObsoleteIsActive = true;
    m_bIsValid = true;

    SetNeverUpdateClient();
    SetNeverUpdates(true);

    s_xNodeList.AddToList(this, true);
}
// match: 0x00DD5A80
Asura_ServerEntity_Node::~Asura_ServerEntity_Node()
{
    if (m_puSplines != NULL)
    {
        delete[] m_puSplines;
        m_puSplines = NULL;
    }

    s_xNodeList.RemoveFromList(this);
}
// match: 0x00DD5B30
unsigned int Asura_ServerEntity_Node::GetNumIncomingLinks() const
{

    unsigned int uNumIncomingLinks = 0;
    for (Asura_Hashed_List_ConstIt<Asura_ServerEntity_Node> xNodeIter(&s_xNodeList, true); !xNodeIter.Done(); xNodeIter.Next())
    {
        const Asura_ServerEntity_Node *pxNode = xNodeIter.GetCurrent();
        if (pxNode->IsBaseOrDerivativeOf(AsuraEntityClass_Spline))
        {
            const Asura_ServerNode_Spline *pxSpline = static_cast<const Asura_ServerNode_Spline *>(pxNode);
            if (pxSpline->GetTargetGuid() == GetGuid())
            {
                ++uNumIncomingLinks;
            }
        }
    }
    return uNumIncomingLinks;
}
// match: 0x00DD5CF0
bool Asura_ServerEntity_Node::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return usClassification == AsuraEntityClass_Node ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}
struct KDTreeNodeEqualityAccessHelper {

    // match: 0x00DD7D70
    bool AreEqual(const Asura_ServerEntity_Node *pxOne, const Asura_ServerEntity_Node *pxTwo)
    {
        return pxOne == pxTwo;
    }
};
// match: 0x00DD5D70
bool Asura_ServerEntity_Node::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage->GetMsgID() == ASURA_MSG_DESTRUCT)
    {

        KDTreeNodeEqualityAccessHelper xAccessHelper;
        s_xNodeKDTree.SetNodeValid(this, false, xAccessHelper);
    }

    return Asura_Entity_Server::HandleMessage(pxMessage);
}
// match: 0x00DD5E50
bool Asura_ServerEntity_Node::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x8EDA9A38)
    {
        xValue = IsOccupied();
        return true;
    }
    else if (uProperty == 0x2A6AF24)
    {
        xValue = GetPosition();
        return true;
    }
    else
    {
        return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);
    }
}

// match: 0x00DD5F10
void Asura_ServerEntity_Node::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Entity::EnumerateProperties(xEnumerator);




    xEnumerator.Enumerate(0x8EDA9A38, IsOccupied(), 3u, 1u, "Is Occupied", "Whether this object is occupied by an AI or not.");



    xEnumerator.Enumerate(0x2A6AF24, GetPosition(), 3u, 1u, "Position", "The position of this object.");
}
// match: 0x00DD60D0
void Asura_ServerEntity_Node::RenderDebugInfo()
{
    m_xDebugTextPos = GetPosition();
    m_bDebugTextPosOnScreen = Asura_Camera::ProjectWorldCoordsToScreenSpace(m_xDebugTextPos, true);
    m_bDebugTextPosOnScreen &= (m_xDebugTextPos.z > 0.0f);
}







































































































// match: 0x00DD61A0
void Asura_ServerEntity_Node::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Node *pxNode = new Asura_ServerEntity_Node(AsuraEntityClass_Node, uGuid);
    if (pxNode != NULL)
    {
        pxNode->ReadFromChunkStream(xStream);
    }
}
// match: 0x00DD6270
void Asura_ServerEntity_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{



    xStream << CURRENT_CHUNK_VERSION;


    Asura_Entity_Server::WriteToChunkStream(xStream);


    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uNodeFlags);
    xFlagsBitfield.Add(m_bObsoleteIsActive, 1u);
    xFlagsBitfield.Add(m_bIsOccupied, 1u);
    xFlagsBitfield.Add(m_usSplittingPlane, 2u);
    xFlagsBitfield.Add(m_uNumberOfSplines, 8u);
    xFlagsBitfield.Add(m_bIsSmoothOverNode, 1u);
    xFlagsBitfield.Add(m_bIsValid, 1u);
    xFlagsBitfield.Add(m_uTraverseHelper, 2u);
    xStream << xFlagsBitfield;

    xStream << m_xPosition;

    Asura_WriteToStream_Array_Wrapper<unsigned int> xGuidArrayWrapper(m_uNumberOfSplines, m_puSplines);
    xStream << xGuidArrayWrapper;











    xStream << 0;



}
// match: 0x00DD6480
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerEntity_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    int iVersion;

    xStream >> iVersion;


    if (iVersion > 0)
    {
        Asura_Entity_Server::ReadFromChunkStream(xStream);
    }


    if (iVersion == 3)
    {

        unsigned int uNumSplines = m_uNumberOfSplines;

        ASURA_ASSERT(( m_uNumberOfSplines == uNumSplines ) || ( uNumSplines == 0 ), "Number of splines has changed since last load.");
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uNodeFlags);
        xStream >> xFlagsBitfield;
        xStream >> m_xPosition;
        if (m_uNumberOfSplines != 0)
        {
            m_puSplines = new unsigned int[m_uNumberOfSplines];
            Asura_ReadFromStream_Array_Wrapper<unsigned int> xGuidArrayWrapper(m_uNumberOfSplines, m_puSplines);
            xStream >> xGuidArrayWrapper;
        }




        unsigned int uDummy;
        xStream >> uDummy;
    }

    else if (iVersion == 2)
    {

        unsigned int uNumSplines = m_uNumberOfSplines;

        ASURA_ASSERT(( m_uNumberOfSplines == uNumSplines ) || ( uNumSplines == 0 ), "Number of splines has changed since last load.");
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uNodeFlags);
        xStream >> xFlagsBitfield;
        xStream >> m_xPosition;
        if (m_uNumberOfSplines != 0)
        {
            m_puSplines = new unsigned int[m_uNumberOfSplines];
            Asura_ReadFromStream_Array_Wrapper<unsigned int> xGuidArrayWrapper(m_uNumberOfSplines, m_puSplines);
            xStream >> xGuidArrayWrapper;
        }
    }
    else if (iVersion == 1)
    {

        unsigned int uNumSplines = m_uNumberOfSplines;

        ASURA_ASSERT(( m_uNumberOfSplines == uNumSplines ) || ( uNumSplines == 0 ), "Number of splines has changed since last load.");
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uNodeFlags);
        xStream >> xFlagsBitfield;
        xStream >> m_xPosition;
        if (m_uNumberOfSplines != 0)
        {
            m_puSplines = new unsigned int[m_uNumberOfSplines];
            Asura_ReadFromStream_Array_Wrapper<unsigned int> xGuidArrayWrapper(m_uNumberOfSplines, m_puSplines);
            xStream >> xGuidArrayWrapper;
        }

        SetStatusFromLoad(Asura_Entity::Status(m_bObsoleteIsActive, false));
    }
    else if (iVersion == 0)
    {

        unsigned int uNumSplines = m_uNumberOfSplines;

        ASURA_ASSERT(( m_uNumberOfSplines == uNumSplines ) || ( uNumSplines == 0 ), "Number of splines has changed since last load.");
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uNodeFlags);
        xStream >> xFlagsBitfield;
        xStream >> m_xPosition;
        if (m_uNumberOfSplines != 0)
        {
            m_puSplines = new unsigned int[m_uNumberOfSplines];
            Asura_ReadFromStream_Array_Wrapper<unsigned int> xGuidArrayWrapper(m_uNumberOfSplines, m_puSplines);
            xStream >> xGuidArrayWrapper;
        }





        SetStatusFromLoad(Asura_Entity::Status(m_bObsoleteIsActive, false));
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_ServerEntity_Node::InitialiseFromChunkStream - unhandled chunk version (%d)", iVersion);
    }
}

// match: 0x00DD6D40
void Asura_ServerEntity_Node::DoRenderDebugInfo()
{
    Asura_Hashed_List_It<Asura_ServerEntity_Node> xNodeIt(GetList(), true);

    while (!xNodeIt.Done())
    {
        Asura_Entity *pxEntity = xNodeIt.GetCurrent();
        xNodeIt.Next();

        if (pxEntity != NULL && !pxEntity->IsDestroyed())
        {
            pxEntity->RenderDebugInfo();
        }
    }
}
class AccessHelper {
public:
    // match: 0x00DD6F30
    AccessHelper() : m_xNodeIter(Asura_ServerEntity_Node::GetList(), true) {}
    // match: 0x00DD8370
    unsigned int GetNumItems() const { return Asura_ServerEntity_Node::GetList()->GetNumEntries(); }
    // match: 0x00DD83D0
    void BeginIteration() { m_xNodeIter.Restart(); }
    // match: 0x00DD8420
    bool IsIterating() const { return !m_xNodeIter.Done(); }
    // match: 0x00DD8480
    void Next() { m_xNodeIter.Next(); }
    // match: 0x00DD84D0
    void EndIteration() {}
    // match: 0x00DD8510
    void GetCurrentItem(const Asura_ServerEntity_Node *&pxData) const { pxData = m_xNodeIter.GetCurrent(); }
    // match: 0x00DD8570
    void GetItemPosition(const Asura_ServerEntity_Node *pxNode, Asura_Vector_3 &xPosition) const { xPosition = pxNode->GetPosition(); }
private:
    Asura_Hashed_List_ConstIt<Asura_ServerEntity_Node> m_xNodeIter;
};
// match: 0x00DD6E80
void Asura_ServerEntity_Node::CreateKDTree()
{
    AccessHelper xAccessHelper;
    s_xNodeKDTree.Create(xAccessHelper);
}
// match: 0x00DD6FE0
void Asura_ServerEntity_Node::ResetKDTree()
{
    s_xNodeKDTree.Reset();
}

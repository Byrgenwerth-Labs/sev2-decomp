#include "Core/NodeGraph/Asura_NodeGraph.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_String.h"

// data: 0x01A2D084
int Asura_NodeGraph::s_iNextHandle = 1000;

// data: 0x01B9A898
Asura_NG_NodeFactory Asura_NodeGraph::s_xDefaultNodeFactory;

// match: 0x00D1F0F0
Asura_NodeGraph::Asura_NodeGraph()
    : m_pxNodeFactory(&s_xDefaultNodeFactory)
    , m_xNodes(64u, NULL)
    , m_xCommentGroups(32u, NULL)
{
}

// match: 0x00D1F1F0
Asura_NodeGraph::~Asura_NodeGraph()
{
    Clear();
}



























// match: 0x00D1F270
bool Asura_NodeGraph::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {
        return false;
    }

    unsigned int uNumNodes;
    xStream >> uNumNodes;
    while (uNumNodes--) {
        unsigned int uNodeTypeHash;
        xStream >> uNodeTypeHash;
        Asura_NG_Node *pxNewNode = (GetNodeFactory() != NULL) ? GetNodeFactory()->CreateNode(uNodeTypeHash) : NULL;
        if (pxNewNode == NULL) {
            return false;
        }
        pxNewNode->m_pxParentNodeGraph = this;
        if (!pxNewNode->ReadFromChunkStream(xStream)) {
            delete pxNewNode;
            return false;
        } else {
            m_xNodes.Insert(pxNewNode->GetHandle(), pxNewNode);
        }
    }

    unsigned int uNumCommentBlocks;
    xStream >> uNumCommentBlocks;
    while (uNumCommentBlocks--) {












        Asura_NG_CommentGroup *pxNewCommentGroup = new Asura_NG_CommentGroup;
        if (pxNewCommentGroup == NULL) {
            return false;
        }
        pxNewCommentGroup->m_pxParentNodeGraph = this;
        if (!pxNewCommentGroup->ReadFromChunkStream(xStream)) {
            delete pxNewCommentGroup;
            return false;
        } else {
            m_xCommentGroups.Insert(pxNewCommentGroup->GetHandle(), pxNewCommentGroup);
        }
    }

    if (uVersion == 0u) {










        ASURA_ASSERT(false, "Loading a nodegraph in non tools build?");
    } else {
        bool bHasDisplaySettings = false;
        xStream >> bHasDisplaySettings;










        ASURA_ASSERT(!bHasDisplaySettings, "Did not expect to be loading display settings from a nodegraph in non-tools builds \t\t\t\t\t\t\t\t\t\t\t(has display data been exported by accident?)");
    }

    return true;
}

// match: 0x00D1F7E0
void Asura_NodeGraph::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_xNodes.GetSize();
    for (NodeConstIter xIter = m_xNodes.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        const Asura_NG_Node *pxNode = xIter.GetData();
        xStream << pxNode->GetTypeHash();
        pxNode->WriteToChunkStream(xStream);
    }
    xStream << m_xCommentGroups.GetSize();
    for (CommentGroupConstIter xIter = m_xCommentGroups.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xIter.GetData()->WriteToChunkStream(xStream);
    }
    xStream << false;
}

// match: 0x00D1F9A0
bool Asura_NodeGraph::HandleMessage(const Asura_Message *)
{
    return false;
}

// match: 0x00D1F9E0
Asura_NG_Node *Asura_NodeGraph::GetNode(const int iHandle)
{
    Asura_NG_Node **ppxNode = m_xNodes.Find(iHandle);
    if (ppxNode != NULL) {
        return *ppxNode;
    } else {
        return NULL;
    }
}

// match: 0x00D1FA60
const Asura_NG_Node *Asura_NodeGraph::GetNode(const int iHandle) const
{
    Asura_NG_Node **ppxNode = m_xNodes.Find(iHandle);
    if (ppxNode != NULL) {
        return *ppxNode;
    } else {
        return NULL;
    }
}

// match: 0x00D1FAE0
int Asura_NodeGraph::CreateNode(const unsigned int uNodeTypeHash)
{
    Asura_NG_Node *pxNewNode = (GetNodeFactory() != NULL) ? GetNodeFactory()->CreateNode(uNodeTypeHash) : NULL;
    if (pxNewNode != NULL) {
        pxNewNode->m_pxParentNodeGraph = this;
        const int iNewHandle = AllocateHandle();
        pxNewNode->m_iHandle = iNewHandle;
        m_xNodes.Insert(iNewHandle, pxNewNode);
        return iNewHandle;
    }
    return -1;
}

// match: 0x00D1FC40
void Asura_NodeGraph::Clear()
{
    for (NodeIter xIter = m_xNodes.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        delete xIter.GetData();
    }
    m_xNodes.Clear();
    for (CommentGroupIter xIter = m_xCommentGroups.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        delete xIter.GetData();
    }
    m_xCommentGroups.Clear();
}

// match: 0x00D1FDF0
void Asura_NodeGraph::DestroyNode(const int iHandle)
{
    Asura_NG_Node **ppxNode = m_xNodes.Find(iHandle);
    if (ppxNode != NULL) {
        delete *ppxNode;
        m_xNodes.Erase(iHandle);
    }
}

// match: 0x00D1FED0
Asura_NG_Node::Asura_NG_Node()
    : m_iHandle(-1)
    , m_pxParentNodeGraph(NULL)
    , m_xInputConnectors(16u, NULL)
    , m_xOutputConnectors(16u, NULL)
{
}

// match: 0x00D1FFE0
Asura_NG_Node::~Asura_NG_Node()
{
    for (ConnectorIter xIter = m_xInputConnectors.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        delete xIter.GetData();
    }
    m_xInputConnectors.Clear();
    for (ConnectorIter xIter = m_xOutputConnectors.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        delete xIter.GetData();
    }
    m_xOutputConnectors.Clear();
}














































































































































































































































































































































































// match: 0x00D20240
bool Asura_NG_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {
        return false;
    }

    xStream >> m_iHandle;
    Asura_NodeGraph::RegisterHandle(m_iHandle);

    unsigned int uNumInputConnectors;
    xStream >> uNumInputConnectors;
    while (uNumInputConnectors--) {






        Asura_NG_Connector *pxNewConnector = new Asura_NG_Connector;
        if (pxNewConnector == NULL) {
            return false;
        }
        if (!pxNewConnector->ReadFromChunkStream(xStream)) {
            delete pxNewConnector;
            return false;
        } else {
            m_xInputConnectors.Insert(pxNewConnector->GetHashID(), pxNewConnector);
        }
    }

    unsigned int uNumOutputConnectors;
    xStream >> uNumOutputConnectors;
    while (uNumOutputConnectors--) {







        Asura_NG_Connector *pxNewConnector = new Asura_NG_Connector;
        if (pxNewConnector == NULL) {
            return false;
        }
        if (!pxNewConnector->ReadFromChunkStream(xStream)) {
            delete pxNewConnector;
            return false;
        } else {
            m_xOutputConnectors.Insert(pxNewConnector->GetHashID(), pxNewConnector);
        }
    }

    if (uVersion == 1u) {
        xStream.Skip(16u);
        xStream.Skip(4u);
        xStream.Skip(16u);
    } else {
        xStream.Skip(16u);
    }

    return true;
}

// match: 0x00D20710
void Asura_NG_Node::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_iHandle;

    xStream << m_xInputConnectors.GetSize();
    for (ConnectorConstIter xIter = m_xInputConnectors.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xIter.GetData()->WriteToChunkStream(xStream);
    }

    xStream << m_xOutputConnectors.GetSize();
    for (ConnectorConstIter xIter = m_xOutputConnectors.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xIter.GetData()->WriteToChunkStream(xStream);
    }

    xStream << Asura_Bounding_Rectangle(0.0f, 0.0f, 0.0f, 0.0f);
}

// match: 0x00D20950
bool Asura_NG_Node::HandleMessage(const Asura_Message *)
{
    return false;
}

// match: 0x00D20990
Asura_NG_Connector::Asura_NG_Connector()
    : m_uHashID(0u)
    , m_bSupportsMultipleLinks(false)
    , m_xLinks(0u, NULL)
{
}

// match: 0x00D20A00
Asura_NG_Connector::~Asura_NG_Connector()
{
    for (LinkIter xIter = m_xLinks.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        delete xIter.GetData();
    }
    m_xLinks.Clear();
}






























































































































































































































































































































































































































































































































































































































































// match: 0x00D20B00
bool Asura_NG_Connector::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return false;
    }
    xReadHelper.Read(0u, m_uHashID);
    xReadHelper.Read(0u, m_bSupportsMultipleLinks);
    unsigned int uNumLinks;
    xReadHelper.Read(0u, uNumLinks);
    m_xLinks.Reserve(uNumLinks);
    while (uNumLinks--) {




        Asura_NG_Link *pxNewLink = new Asura_NG_Link;
        if (pxNewLink == NULL) {
            return false;
        }
        if (!pxNewLink->ReadFromChunkStream(xStream)) {
            delete pxNewLink;
            return false;
        } else {
            m_xLinks.PushBack(pxNewLink);
        }
    }

    xStream.SkipString();
    xReadHelper.Skip(1u, 4u);

    return true;
}

// match: 0x00D20D30
void Asura_NG_Connector::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uHashID;
    xStream << m_bSupportsMultipleLinks;
    xStream << m_xLinks.GetSize();
    for (LinkConstIter xIter = m_xLinks.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        xIter.GetData()->WriteToChunkStream(xStream);
    }

    xStream << Asura_String();
    xStream << -1;
}






































































































































// match: 0x00D20E80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_NG_LinkIterator::Asura_NG_LinkIterator(Asura_NG_Node &xNode, const bool bOutputNotInputLinks)
    : m_xConnectorIter(bOutputNotInputLinks ? xNode.BeginOutputConnectorIteration() : xNode.BeginInputConnectorIteration())
    , m_pxLinkIter(NULL)
{
    if (m_xConnectorIter.IsValid()) {


        m_pxLinkIter = new Asura_NG_Connector::LinkIter(m_xConnectorIter.GetData()->BeginLinkIteration());
        while (m_pxLinkIter != NULL && m_pxLinkIter->IsDone()) {
            delete m_pxLinkIter;
            m_pxLinkIter = NULL;
            m_xConnectorIter.Next();
            if (m_xConnectorIter.IsIterating()) {



                m_pxLinkIter = new Asura_NG_Connector::LinkIter(m_xConnectorIter.GetData()->BeginLinkIteration());
            }
        }
    }
}
// match: 0x00D211E0
Asura_NG_LinkIterator::~Asura_NG_LinkIterator() { delete m_pxLinkIter; m_pxLinkIter = NULL; }




// match: 0x00D21260
void Asura_NG_LinkIterator::Next()
{
    if (m_pxLinkIter == NULL) {
        return;
    }
    m_pxLinkIter->Next();
    while (m_pxLinkIter != NULL && m_pxLinkIter->IsDone()) {
        delete m_pxLinkIter;
        m_pxLinkIter = NULL;
        m_xConnectorIter.Next();
        if (m_xConnectorIter.IsIterating()) {





            m_pxLinkIter = new Asura_NG_Connector::LinkIter(m_xConnectorIter.GetData()->BeginLinkIteration());
        }
    }
}

// match: 0x00D213C0
Asura_NG_Link *Asura_NG_LinkIterator::GetData() const { return (m_pxLinkIter != NULL) ? m_pxLinkIter->GetData() : NULL; }

// match: 0x00D21440
bool Asura_NG_LinkIterator::IsIterating() const { return (m_pxLinkIter != NULL) && m_pxLinkIter->IsIterating(); }

// match: 0x00D214D0
Asura_NG_Connector *Asura_NG_LinkIterator::GetCurrentConnector() const { return m_xConnectorIter.GetData(); }





// match: 0x00D21530
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_NG_LinkConstIterator::Asura_NG_LinkConstIterator(const Asura_NG_Node &xNode, const bool bOutputNotInputLinks)
    : m_xConnectorIter(bOutputNotInputLinks ? xNode.BeginOutputConnectorIteration() : xNode.BeginInputConnectorIteration())
    , m_pxLinkIter(NULL)
{
    if (m_xConnectorIter.IsValid()) {


        m_pxLinkIter = new Asura_NG_Connector::LinkConstIter(m_xConnectorIter.GetData()->BeginLinkIteration());
        while (m_pxLinkIter != NULL && m_pxLinkIter->IsDone()) {
            delete m_pxLinkIter;
            m_pxLinkIter = NULL;
            m_xConnectorIter.Next();
            if (m_xConnectorIter.IsIterating()) {



                m_pxLinkIter = new Asura_NG_Connector::LinkConstIter(m_xConnectorIter.GetData()->BeginLinkIteration());
            }
        }
    }
}

// match: 0x00D21850
Asura_NG_LinkConstIterator::~Asura_NG_LinkConstIterator() { delete m_pxLinkIter; m_pxLinkIter = NULL; }



// match: 0x00D218D0
void Asura_NG_LinkConstIterator::Next()
{
    if (m_pxLinkIter == NULL) {
        return;
    }
    m_pxLinkIter->Next();
    while (m_pxLinkIter != NULL && m_pxLinkIter->IsDone()) {
        delete m_pxLinkIter;
        m_pxLinkIter = NULL;
        m_xConnectorIter.Next();
        if (m_xConnectorIter.IsIterating()) {





            m_pxLinkIter = new Asura_NG_Connector::LinkConstIter(m_xConnectorIter.GetData()->BeginLinkIteration());
        }
    }
}
// match: 0x00D21A40
const Asura_NG_Link *Asura_NG_LinkConstIterator::GetData() const
{
    return (m_pxLinkIter != NULL) ? m_pxLinkIter->GetData() : NULL;
}

// match: 0x00D21AC0
bool Asura_NG_LinkConstIterator::IsIterating() const
{
    return (m_pxLinkIter != NULL) && m_pxLinkIter->IsIterating();
}

// match: 0x00D21B50
const Asura_NG_Connector *Asura_NG_LinkConstIterator::GetCurrentConnector() const
{
    return m_xConnectorIter.GetData();
}

// match: 0x00D21BB0
Asura_NG_Link::Asura_NG_Link()
    : m_iHandle(-1)
    , m_iSourceNodeHandle(-1)
    , m_uSourceConnectorHash(0u)
    , m_iTargetNodeHandle(-1)
    , m_uTargetConnectorHash(0u)
{
}

// match: 0x00D21C30
bool Asura_NG_Link::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {
        return false;
    }
    xStream >> m_iHandle;
    Asura_NodeGraph::RegisterHandle(m_iHandle);
    xStream >> m_iSourceNodeHandle;
    xStream >> m_uSourceConnectorHash;
    xStream >> m_iTargetNodeHandle;
    xStream >> m_uTargetConnectorHash;
    xStream.SkipString();
    xStream.Skip(1u);
    xStream.Skip(16u);
    xStream.Skip(4u);
    return true;
}

// match: 0x00D21DB0
void Asura_NG_Link::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_iHandle;
    xStream << m_iSourceNodeHandle;
    xStream << m_uSourceConnectorHash;
    xStream << m_iTargetNodeHandle;
    xStream << m_uTargetConnectorHash;
    xStream << Asura_String();
    xStream << false;
    xStream << Asura_Maths::ZeroVector2;
    xStream << Asura_Maths::ZeroVector2;
    xStream << 0u;
}

// match: 0x00D21EC0
Asura_NG_CommentGroup::Asura_NG_CommentGroup()
    : m_pxParentNodeGraph(NULL)
{
}

// match: 0x00D21F10
bool Asura_NG_CommentGroup::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {
        return false;
    }
    xStream >> m_iHandle;
    Asura_NodeGraph::RegisterHandle(m_iHandle);

    if (uVersion > 0u) {
        xStream.Skip(16u);
        xStream.SkipString();
        xStream.Skip(4u);
    } else {
        xStream.Skip(16u);
        xStream.SkipString();
        xStream.Skip(4u);
    }

    return true;
}

// match: 0x00D22070
void Asura_NG_CommentGroup::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_iHandle;
    xStream << Asura_Bounding_Rectangle();
    xStream << Asura_String();
    xStream << 0u;
}

// match: 0x00D22130
Asura_NG_NodeFactory::Asura_NG_NodeFactory()
    : m_xSupportedNodeTypeHashes(NULL)
{
    AddSupportedType(Asura_NG_Node::uTYPE_HASH);
}

// match: 0x00D221B0
void Asura_NG_NodeFactory::AddSupportedType(const unsigned int uNodeTypeHash)
{
    m_xSupportedNodeTypeHashes.PushBack(uNodeTypeHash);
}

// match: 0x00D22210
void Asura_NG_NodeFactory::RemoveSupportedType(const unsigned int uNodeTypeHash)
{
    m_xSupportedNodeTypeHashes.FindAndErase(uNodeTypeHash);
}








































































































// match: 0x00D22270
Asura_NG_Node *Asura_NG_NodeFactory::CreateNode(const unsigned int uNodeTypeHash) const
{
    if (uNodeTypeHash == Asura_NG_Node::uTYPE_HASH) {



        return new Asura_NG_Node;
    } else {
        return NULL;
    }
}

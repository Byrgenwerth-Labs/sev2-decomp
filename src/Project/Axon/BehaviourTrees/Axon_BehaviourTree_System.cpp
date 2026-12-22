#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"



































// match: 0x01891AF0
Axon_BehaviourTree::~Axon_BehaviourTree()
{
    delete m_pxRootNode;
}
// match: 0x01891BA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_BehaviourTree::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 2 || uVersion == 3)
    {
        xStream >> m_uHashID;
        xStream >> m_uNodeIDMarker;






        int iDummy;
        xStream >> iDummy;
        unsigned int uDummyHashID;
        xStream >> uDummyHashID;
        unsigned int uDummy;
        xStream >> uDummy;


        bool bOk = true;
        m_pxRootNode = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);

        if (!bOk)
        {
            delete m_pxRootNode;
            m_pxRootNode = NULL;
            return false;
        }
    }
    else if (uVersion == 1)
    {
        xStream >> m_uHashID;
        xStream >> m_uNodeIDMarker;




        int iDummy;
        xStream >> iDummy;


        bool bOk = true;
        m_pxRootNode = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);

        if (!bOk)
        {
            delete m_pxRootNode;
            m_pxRootNode = NULL;
            return false;
        }
    }
    else if (uVersion == 0)
    {
        xStream >> m_uHashID;
        xStream >> m_uNodeIDMarker;

        bool bOk = true;
        m_pxRootNode = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);

        if (!bOk)
        {
            delete m_pxRootNode;
            m_pxRootNode = NULL;
            return false;
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourTree::ReadFromChunkStream - bad chunk version (%u)", uVersion);
        return false;
    }


























    return true;
}
// match: 0x01892020
bool Axon_BehaviourTree::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << m_uHashID;
    xStream << m_uNodeIDMarker;






    xStream << 0;
    xStream << 0u;
    xStream << 0u;


    Axon_BehaviourParams::WriteTreeToChunkStream(m_pxRootNode, xStream);

    return true;
}
// match: 0x018920E0
void Axon_BehaviourTree::SetHashID(const unsigned int uHashID)
{
    m_uHashID = uHashID;






}













// match: 0x01892130
Axon_BehaviourParams *Axon_BehaviourTree::GetNodeByID(unsigned int uParamsID)
{













    if (m_pxRootNode != NULL)
    {
        return m_pxRootNode->DoFindByUniqueID(uParamsID);
    }

    return NULL;
}
// match: 0x018921A0
const Axon_BehaviourParams *Axon_BehaviourTree::GetNodeByID(unsigned int uParamsID) const
{













    if (m_pxRootNode != NULL)
    {
        return m_pxRootNode->DoFindByUniqueID(uParamsID);
    }

    return NULL;
}
// match: 0x01892210
void Axon_BehaviourTree::AdoptNodes(Axon_BehaviourParams *pxParams)
{
    ASURA_ASSERT(GetRootNode() == NULL, "Axon_BehaviourTree::AdoptNodes - we already have nodes");

    if (pxParams != NULL)
    {
        SetRootNode(pxParams);



        Asura_Collection_HashTable<unsigned int, unsigned int, Asura_Default_Hash<unsigned int> > xUniqueIDMappings(8u, NULL);
        GetRootNode()->DoAllocatePerTreeUniqueID(this, xUniqueIDMappings);
    }
}

























































// match: 0x018923A0
unsigned int Axon_BehaviourTree::CalculateUniqueID(const Asura_String &xName)
{
    unsigned int uUniqueID = Asura_GetHashID(xName.GetString());

    while (Axon_BehaviourTree_System::GetBT(uUniqueID)) ++uUniqueID;
    return uUniqueID;
}




// data: 0x01E6B304
Axon_BehaviourTree_System *Axon_BehaviourTree_System::s_pxThis = NULL;

// data: 0x01E6B308
Axon_BehaviourTree_System::BehaviourTreeCollection Axon_BehaviourTree_System::s_xBTCollection(256u, NULL);
// match: 0x01892430
void Axon_BehaviourTree_System::Initialise()
{
    s_pxThis = Project_CreateBehaviourTreeSystem();




}
// match: 0x01892480
void Axon_BehaviourTree_System::Shutdown()
{
    BehaviourTreeCollection::Iterator xIt = s_xBTCollection.BeginIteration();
    while (!xIt.IsDone())
    {
        Axon_BehaviourTree *pxTree = xIt.GetData();
        delete pxTree;
        xIt.Next();
    }
    s_xBTCollection.Clear();

    delete s_pxThis;
    s_pxThis = NULL;
}
// match: 0x01892600
bool Axon_BehaviourTree_System::AddBT(Axon_BehaviourTree *pxBT)
{
    return s_xBTCollection.Insert(pxBT->GetHashID(), pxBT);
}
// match: 0x01892660
Axon_BehaviourTree *Axon_BehaviourTree_System::GetBT(const unsigned int uHashID)
{
    Axon_BehaviourTree **ppxTree = s_xBTCollection.Find(uHashID);
    if (ppxTree != NULL)
    {
        return *ppxTree;
    }

    return NULL;
}
// match: 0x018926D0
void Axon_BehaviourTree_System::DestroyBT(const unsigned int uHashID)
{
    Axon_BehaviourTree **ppxTree = s_xBTCollection.Find(uHashID);
    if (ppxTree != NULL)
    {
        delete *ppxTree;
        s_xBTCollection.Erase(uHashID);
    }
}
// match: 0x01892790
bool Axon_BehaviourTree_System::ImportFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 0)
    {
        int iNumBTs;
        xStream >> iNumBTs;
        Axon_BehaviourTree *pxBT;

        for (int i = 0; i < iNumBTs; ++i)
        {
            pxBT = new Axon_BehaviourTree;
            if (!pxBT || !pxBT->ReadFromChunkStream(xStream) || !AddBT(pxBT))
            {
                return false;
            }
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourTree_System::ImportFromChunkStream - unhandled chunk version (%u)", uVersion);
        return false;
    }

    return true;
}




















// match: 0x018929B0
void Axon_BehaviourTree_System::ConvertOldGnUDData(const int iOldUserData, unsigned short &usClassification)
{
    if (Project_ConvertOldGnUDData(iOldUserData, usClassification))
    {
        return;
    }

    switch (iOldUserData)
    {



    default:
        usClassification = AsuraEntityClass_PhysicalObject;
        break;

    case 1:
        usClassification = AsuraEntityClass_VolumeTrigger;
        break;

    case 2:
        usClassification = AsuraEntityClass_Node;
        break;

    case 5:
        usClassification = AsuraEntityClass_SpawnController;
        break;
    }
}

#include "Behaviour/Axon_BehaviourParams.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"




































































































// data: 0x01E6AE28
const Axon_BehaviourParams Axon_BehaviourParams::s_xEmptyParams(0, 0);















// match: 0x017F6C10
// Axon_BehaviourParams::Axon_BehaviourParams
Axon_BehaviourParams::Axon_BehaviourParams(const unsigned int uBehaviourType)
    : m_uPerTreeUniqueID(0u), m_uParamsType(AXON_BP_TYPE_BLANK), m_uBehaviourType(uBehaviourType), m_pxParent(NULL), m_pxChild(NULL), m_pxSibling(NULL), m_bEnabled(true), m_bRequestUpdateOnFinish(false)
{
}















// match: 0x017F6E10
// Axon_BehaviourParams::Axon_BehaviourParams
Axon_BehaviourParams::Axon_BehaviourParams(const unsigned int uParamsType, const unsigned int uBehaviourType)
    : m_uPerTreeUniqueID(0u), m_uParamsType(uParamsType), m_uBehaviourType(uBehaviourType), m_pxParent(NULL), m_pxChild(NULL), m_pxSibling(NULL), m_bEnabled(true), m_bRequestUpdateOnFinish(false)
{
}
// match: 0x017F6EB0
Axon_BehaviourParams::~Axon_BehaviourParams()
{
    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        UnlinkChild(pxChild);
        delete pxChild;
        pxChild = GetChild();
    }
}
// match: 0x017F6FE0
void Axon_BehaviourParams::DoAllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT, Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > &xUniqueIDMappings)
{
    const unsigned int uOldUniqueID = m_uPerTreeUniqueID;
    AllocatePerTreeUniqueID(pxBT);
    if (uOldUniqueID != 0u)
    {
        xUniqueIDMappings.Insert(uOldUniqueID, m_uPerTreeUniqueID);
    }

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        pxChild->DoAllocatePerTreeUniqueID(pxBT, xUniqueIDMappings);
        pxChild = pxChild->GetSibling();
    }




}
// match: 0x017F70E0
void Axon_BehaviourParams::AllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT)
{
    m_uPerTreeUniqueID = pxBT->AllocateNewNodeID();
}
// match: 0x017F7190
Axon_BehaviourParams *Axon_BehaviourParams::DoFindByUniqueID(unsigned int uID)
{







    if (GetPerTreeUniqueID() == uID)
    {



        return this;
    }

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        Axon_BehaviourParams *pxFoundParams = pxChild->DoFindByUniqueID(uID);
        if (pxFoundParams != NULL)
        {



            return pxFoundParams;
        }
        pxChild = pxChild->GetSibling();
    }




    return NULL;
}
// match: 0x017F7280
const Axon_BehaviourParams *Axon_BehaviourParams::DoFindByUniqueID(unsigned int uID) const
{







    if (GetPerTreeUniqueID() == uID)
    {



        return this;
    }

    const Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        const Axon_BehaviourParams *pxFoundParams = pxChild->DoFindByUniqueID(uID);
        if (pxFoundParams != NULL)
        {



            return pxFoundParams;
        }
        pxChild = pxChild->GetSibling();
    }




    return NULL;
}
// match: 0x017F7330
unsigned int Axon_BehaviourParams::GetNumChildren(const bool bOnlyDirectChildren) const
{
    unsigned int uChildren = 0u;

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        ++uChildren;

        if (!bOnlyDirectChildren)
        {
            uChildren += pxChild->GetNumChildren(false);
        }

        pxChild = pxChild->GetSibling();
    }

    return uChildren;
}
// match: 0x017F73E0
bool Axon_BehaviourParams::DoHandleMessage(const Asura_Message *pxMessage)
{
    bool bReturnValue = HandleMessage(pxMessage);

    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != NULL)
    {
        bReturnValue |= pxChild->DoHandleMessage(pxMessage);
        pxChild = pxChild->GetSibling();
    }

    return bReturnValue;
}
// match: 0x017F74A0
Axon_BehaviourParams *Axon_BehaviourParams::ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream, bool &bOk)
{



    if (!bOk) { return NULL; }

    unsigned int uTreeChunkVersion;
    xStream >> uTreeChunkVersion;
    if (uTreeChunkVersion == uCURRENT_TREE_CHUNK_VERSION)
    {
        unsigned int uParamType;
        xStream >> uParamType;
        unsigned int uBehaviourType;
        xStream >> uBehaviourType;

        if (uParamType != 0u && uBehaviourType != 0u)
        {

            Axon_BehaviourParams *pxParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
            if (pxParams == NULL)
            {
                bOk = false;
                return NULL;
            }


            unsigned int uNumChildren;
            xStream >> uNumChildren;
            while (uNumChildren-- && bOk)
            {
                Axon_BehaviourParams *pxChild = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);
                if (pxChild != NULL)
                {
                    pxParams->LinkChild(pxChild);
                }
                else
                {
                    bOk = false;
                    return pxParams;
                }
            }

            if (bOk)
            {

                pxParams->ReadFromChunkStream(xStream);
            }

            return pxParams;
        }
        else
        {
            return NULL;
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams::ReadTreeFromChunkStream - unhandled tree chunk version (%u)", uTreeChunkVersion);
        return NULL;
    }
}
// match: 0x017F7760
void Axon_BehaviourParams::WriteTreeToChunkStream(const Axon_BehaviourParams *pxBehaviourParams, Asura_Chunk_Stream &xStream)
{


    xStream << uCURRENT_TREE_CHUNK_VERSION;

    if (pxBehaviourParams != NULL)
    {

        xStream << pxBehaviourParams->GetParamsType();
        xStream << pxBehaviourParams->GetBehaviourType();


        xStream << pxBehaviourParams->GetNumChildren(true);
        Axon_BehaviourParams *pxChild = pxBehaviourParams->GetChild();
        while (pxChild != NULL)
        {
            Axon_BehaviourParams::WriteTreeToChunkStream(pxChild, xStream);
            pxChild = pxChild->GetSibling();
        }


        pxBehaviourParams->WriteToChunkStream(xStream);
    }
    else
    {
        xStream << 0;
        xStream << 0;
    }
}
// match: 0x017F78F0
void Axon_BehaviourParams::CreateTreeFromChunkStream(Asura_Chunk_Stream &xStream, Axon_BehaviourParams *&pxBehaviourParams)
{
    ASURA_ASSERT(pxBehaviourParams == NULL, "Axon_BehaviourParams::CreateTreeFromChunkStream - should not already have parameters");

    int iVersion;
    xStream >> iVersion;

    if (iVersion == 0)
    {
        unsigned int uParamType;
        xStream >> uParamType;
        unsigned int uBehaviourType;
        xStream >> uBehaviourType;

        pxBehaviourParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
        if (pxBehaviourParams != NULL)
        {
            pxBehaviourParams->ReadFromChunkStream(xStream);
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Axon_BehaviourParams::CreateTreeFromChunkStream - unhandled master chunk version (%d)", iVersion);
    }
}
// match: 0x017F7B10
Axon_BehaviourParams *Axon_BehaviourParams::ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uParamType;
    xStream >> uParamType;
    unsigned int uBehaviourType;
    xStream >> uBehaviourType;

    if (uParamType != 0u && uBehaviourType != 0u)
    {
        Axon_BehaviourParams *pxParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
        if (pxParams == NULL) { return NULL; }
        pxParams->ReadFromChunkStream(xStream);

        unsigned int uNumChildren;
        xStream >> uNumChildren;
        while (uNumChildren--)
        {
            Axon_BehaviourParams *pxChild = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream);
            pxParams->LinkChild(pxChild);
        }

        return pxParams;
    }
    else
    {
        return NULL;
    }
}
// match: 0x017F7CB0
// stop: incomplete: factory switch over all behaviour parameter subclasses not yet reconstructed
Axon_BehaviourParams *Axon_BehaviourParams::Create(const unsigned int uParamType, const unsigned int uBehaviourType)
{
    return NULL;
}



























































































// match: 0x017F9F00
void Axon_BehaviourParams::LinkChild(Axon_BehaviourParams *pxBehaviourParams)
{
    if (pxBehaviourParams == NULL) { return; }

    pxBehaviourParams->m_pxParent = this;
    if (m_pxChild != NULL)
    {
        m_pxChild->LinkSibling(pxBehaviourParams);
    }
    else
    {
        m_pxChild = pxBehaviourParams;
    }
}
// match: 0x017F9F90
bool Axon_BehaviourParams::UnlinkChild(Axon_BehaviourParams *pxBehaviourParams)
{
    if (pxBehaviourParams == NULL) { return false; }

    pxBehaviourParams->m_pxParent = NULL;
    if (m_pxChild != NULL)
    {
        if (m_pxChild == pxBehaviourParams)
        {
            m_pxChild = m_pxChild->GetSibling();
            pxBehaviourParams->m_pxSibling = NULL;
            return true;
        }
        else
        {
            return m_pxChild->UnlinkSibling(pxBehaviourParams);
        }
    }

    return false;
}
// match: 0x017FA050
void Axon_BehaviourParams::LinkChildBefore(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild)
{
    if (pxNewChild == NULL || pxExistingChild == NULL) { return; }

    Axon_BehaviourParams *pxPrevChild = NULL;
    Axon_BehaviourParams *pxChild = GetChild();
    while (pxChild != pxExistingChild)
    {
        pxPrevChild = pxChild;
        pxChild = pxChild->GetSibling();
    }

    if (pxPrevChild == NULL)
    {

        pxNewChild->m_pxParent = this;
        pxNewChild->m_pxSibling = GetChild();
        m_pxChild = pxNewChild;
    }
    else
    {
        LinkChildAfter(pxNewChild, pxPrevChild);
    }
}
// match: 0x017FA130
void Axon_BehaviourParams::LinkChildAfter(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild)
{
    if (pxNewChild == NULL || pxExistingChild == NULL) { return; }

    pxNewChild->m_pxParent = this;
    pxNewChild->m_pxSibling = pxExistingChild->m_pxSibling;
    pxExistingChild->m_pxSibling = pxNewChild;
}
// match: 0x017FA1A0
Axon_BehaviourParams *Axon_BehaviourParams::GetParentWithType(const unsigned int uParamsType) const
{
    if (m_pxParent == NULL) { return NULL; }

    if (m_pxParent->GetParamsType() == uParamsType) { return m_pxParent; }
    return m_pxParent->GetParentWithType(uParamsType);
}
// match: 0x017FA230
// stop: incomplete: chunk-versioned field reads (v0..v8) and asserts not yet reconstructed
void Axon_BehaviourParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
}































































































































































































// match: 0x017FA890
void Axon_BehaviourParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;




    xStream << m_uPerTreeUniqueID;
    xStream << m_bEnabled;
    xStream << m_bRequestUpdateOnFinish;







    Asura_String xString;
    xStream << xString;
    xStream << xString;
    xStream << false;
    xStream << 0u;

}
// match: 0x017FA9B0
void Axon_BehaviourParams::LinkSibling(Axon_BehaviourParams *pxBehaviourParams)
{
    if (m_pxSibling != NULL)
    {
        m_pxSibling->LinkSibling(pxBehaviourParams);
    }
    else
    {
        m_pxSibling = pxBehaviourParams;
    }
}
// match: 0x017FAA30
bool Axon_BehaviourParams::UnlinkSibling(Axon_BehaviourParams *pxBehaviourParams)
{
    if (m_pxSibling != NULL)
    {
        if (m_pxSibling == pxBehaviourParams)
        {
            m_pxSibling = m_pxSibling->GetSibling();
            pxBehaviourParams->m_pxSibling = NULL;
            return true;
        }
        else
        {
            return m_pxSibling->UnlinkSibling(pxBehaviourParams);
        }
    }

    return false;
}

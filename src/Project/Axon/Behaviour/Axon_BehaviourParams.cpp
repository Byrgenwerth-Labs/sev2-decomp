#include "Behaviour/Axon_BehaviourParams.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_String.h"
#include "Debugging/Asura_Assert.h"


































































































// data: 0x01E6AE28
const Axon_BehaviourParams Axon_BehaviourParams::s_xEmptyParams(0, 0);















// match: 0x017F6C10
// Axon_BehaviourParams::Axon_BehaviourParams
Axon_BehaviourParams::Axon_BehaviourParams(const unsigned int uBehaviourType)
    : m_uPerTreeUniqueID(0u), m_uParamsType(1u), m_uBehaviourType(uBehaviourType), m_pxParent(NULL), m_pxChild(NULL), m_pxSibling(NULL), m_bEnabled(true), m_bRequestUpdateOnFinish(false)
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
    Axon_BehaviourParams *pxChild;
    pxChild = GetChild();
    while (pxChild != NULL) {
        UnlinkChild(pxChild);
        delete pxChild;
        pxChild = GetChild();
    }
}
// match: 0x017F6FE0
void Axon_BehaviourParams::DoAllocatePerTreeUniqueID(Axon_BehaviourTree *pxBT, Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > &xUniqueIDMappings)
{
    unsigned int uOldUniqueID;
    Axon_BehaviourParams *pxChild;
    uOldUniqueID = m_uPerTreeUniqueID;
    AllocatePerTreeUniqueID(pxBT);
    if (uOldUniqueID != 0u) {
        xUniqueIDMappings.Insert(uOldUniqueID, m_uPerTreeUniqueID);
    }
    pxChild = GetChild();
    while (pxChild != NULL) {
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
    Axon_BehaviourParams *pxChild;
    Axon_BehaviourParams *pxFoundParams;
    if (GetPerTreeUniqueID() == uID) {
        return this;
    }
    pxChild = GetChild();
    while (pxChild != NULL) {
        pxFoundParams = pxChild->DoFindByUniqueID(uID);
        if (pxFoundParams != NULL) {
            return pxFoundParams;
        }
        pxChild = pxChild->GetSibling();
    }
    return NULL;
}



















// match: 0x017F7280
const Axon_BehaviourParams *Axon_BehaviourParams::DoFindByUniqueID(unsigned int uID) const
{
    const Axon_BehaviourParams *pxChild;
    const Axon_BehaviourParams *pxFoundParams;
    if (GetPerTreeUniqueID() == uID) {
        return this;
    }
    pxChild = GetChild();
    while (pxChild != NULL) {
        pxFoundParams = pxChild->DoFindByUniqueID(uID);
        if (pxFoundParams != NULL) {
            return pxFoundParams;
        }
        pxChild = pxChild->GetSibling();
    }
    return NULL;
}



















// match: 0x017F7330
unsigned int Axon_BehaviourParams::GetNumChildren(const bool bOnlyDirectChildren) const
{
    unsigned int uChildren;
    Axon_BehaviourParams *pxChild;
    uChildren = 0u;
    pxChild = GetChild();
    while (pxChild != NULL) {
        uChildren = uChildren + 1;
        if (!bOnlyDirectChildren) {
            uChildren = pxChild->GetNumChildren(false) + uChildren;
        }
        pxChild = pxChild->GetSibling();
    }
    return uChildren;
}




// match: 0x017F73E0
bool Axon_BehaviourParams::DoHandleMessage(const Asura_Message *pxMessage)
{
    bool bReturnValue;
    Axon_BehaviourParams *pxChild;
    bReturnValue = HandleMessage(pxMessage);
    pxChild = GetChild();
    while (pxChild != NULL) {
        bReturnValue = bReturnValue | pxChild->DoHandleMessage(pxMessage);
        pxChild = pxChild->GetSibling();
    }
    return bReturnValue;
}

// match: 0x017F74A0
Axon_BehaviourParams *Axon_BehaviourParams::ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream, bool &bOk)
{
    unsigned int uTreeChunkVersion;
    unsigned int uParamType;
    unsigned int uBehaviourType;
    Axon_BehaviourParams *pxParams;
    unsigned int uNumChildren;
    Axon_BehaviourParams *pxChild;


    if (!bOk) {
        return NULL;
    }
    xStream >> uTreeChunkVersion;
    if (uTreeChunkVersion == 0u) {
        xStream >> uParamType;
        xStream >> uBehaviourType;
        if (uParamType != 0u && uBehaviourType != 0u) {
            pxParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
            if (pxParams == NULL) {
                bOk = false;
                return NULL;
            }
            xStream >> uNumChildren;
            while (uNumChildren-- && bOk) {
                pxChild = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);
                if (pxChild != NULL) {
                    pxParams->LinkChild(pxChild);
                } else {
                    bOk = false;
                    return pxParams;
                }
            }
            if (bOk) {
                pxParams->ReadFromChunkStream(xStream);
            }
            return pxParams;
        } else {
            return NULL;
        }
    } else {

















    ASURA_ASSERTF(false, "Axon_BehaviourParams::ReadTreeFromChunkStream - unhandled tree chunk version (%u)", uTreeChunkVersion);
        return NULL;
    }
}
// match: 0x017F7760
void Axon_BehaviourParams::WriteTreeToChunkStream(const Axon_BehaviourParams *pxBehaviourParams, Asura_Chunk_Stream &xStream)
{
    Axon_BehaviourParams *pxChild;
    xStream << 0u;
    if (pxBehaviourParams != NULL) {
        xStream << pxBehaviourParams->GetParamsType();
        xStream << pxBehaviourParams->GetBehaviourType();
        xStream << pxBehaviourParams->GetNumChildren(true);
        pxChild = pxBehaviourParams->GetChild();
        while (pxChild != NULL) {
            Axon_BehaviourParams::WriteTreeToChunkStream(pxChild, xStream);
            pxChild = pxChild->GetSibling();
        }
        pxBehaviourParams->WriteToChunkStream(xStream);

        return;
    }
    xStream << 0;
    xStream << 0;

}









// match: 0x017F78F0
void Axon_BehaviourParams::CreateTreeFromChunkStream(Asura_Chunk_Stream &xStream, Axon_BehaviourParams *&pxBehaviourParams)
{
    ASURA_ASSERT(pxBehaviourParams == NULL, "Axon_BehaviourParams::CreateTreeFromChunkStream - should not already have parameters");
    int iVersion;

    xStream >> iVersion;

    if (iVersion == 0) {
        unsigned int uParamType;
        unsigned int uBehaviourType;
        xStream >> uParamType;

        xStream >> uBehaviourType;

        pxBehaviourParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
        if (pxBehaviourParams != NULL) {

            pxBehaviourParams->ReadFromChunkStream(xStream);
        } else { // RULE-EXCEPTION: R17, the original's empty else sets the static scope and $LN numbering (reloc CRC)
        }
        return;
    }
    ASURA_ASSERTF(false, "Axon_BehaviourParams::CreateTreeFromChunkStream - unhandled master chunk version (%d)", iVersion);

}









// match: 0x017F7B10
Axon_BehaviourParams *Axon_BehaviourParams::ReadTreeFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uParamType;
    unsigned int uBehaviourType;
    Axon_BehaviourParams *pxParams;
    unsigned int uNumChildren;
    Axon_BehaviourParams *pxChild;
    xStream >> uParamType;
    xStream >> uBehaviourType;
    if (uParamType != 0u && uBehaviourType != 0u) {
        pxParams = Axon_BehaviourParams::Create(uParamType, uBehaviourType);
        if (pxParams == NULL) {
            return NULL;
        }
        pxParams->ReadFromChunkStream(xStream);
        xStream >> uNumChildren;
        while (uNumChildren--) {
            pxChild = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream);
            pxParams->LinkChild(pxChild);
        }
        return pxParams;
    } else {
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
    if (pxBehaviourParams == NULL) {
        return;
    }
    pxBehaviourParams->m_pxParent = this;
    if (m_pxChild != NULL) {
        m_pxChild->LinkSibling(pxBehaviourParams);
        return;
    }
    m_pxChild = pxBehaviourParams;
}

// match: 0x017F9F90
bool Axon_BehaviourParams::UnlinkChild(Axon_BehaviourParams *pxBehaviourParams)
{
    if (pxBehaviourParams == NULL) {
        return false;
    }
    pxBehaviourParams->m_pxParent = NULL;
    if (m_pxChild != NULL) {
        if (m_pxChild == pxBehaviourParams) {
            m_pxChild = m_pxChild->GetSibling();
            pxBehaviourParams->m_pxSibling = NULL;
            return true;
        } else {
            return m_pxChild->UnlinkSibling(pxBehaviourParams);
        }
    }
    return false;
}

// match: 0x017FA050
void Axon_BehaviourParams::LinkChildBefore(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild)
{
    Axon_BehaviourParams *pxPrevChild;
    Axon_BehaviourParams *pxChild;
    if (pxNewChild == NULL || pxExistingChild == NULL) {
        return;
    }
    pxPrevChild = NULL;
    pxChild = GetChild();
    while (pxChild != pxExistingChild) {
        pxPrevChild = pxChild;
        pxChild = pxChild->GetSibling();
    }
    if (pxPrevChild == NULL) {
        pxNewChild->m_pxParent = this;
        pxNewChild->m_pxSibling = GetChild();
        m_pxChild = pxNewChild;
        return;
    }
    LinkChildAfter(pxNewChild, pxPrevChild);
}

// match: 0x017FA130
void Axon_BehaviourParams::LinkChildAfter(Axon_BehaviourParams *pxNewChild, Axon_BehaviourParams *pxExistingChild)
{
    if (pxNewChild == NULL || pxExistingChild == NULL) {
        return;
    }
    pxNewChild->m_pxParent = this;
    pxNewChild->m_pxSibling = pxExistingChild->m_pxSibling;
    pxExistingChild->m_pxSibling = pxNewChild;
}

// match: 0x017FA1A0
Axon_BehaviourParams *Axon_BehaviourParams::GetParentWithType(const unsigned int uParamsType) const
{
    if (m_pxParent == NULL) {
        return NULL;
    }
    if (m_pxParent->GetParamsType() == uParamsType) {
        return m_pxParent;
    }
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
    xStream << 8u;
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
    if (m_pxSibling != NULL) {
        m_pxSibling->LinkSibling(pxBehaviourParams);
        return;
    }
    m_pxSibling = pxBehaviourParams;

}

// match: 0x017FAA30
bool Axon_BehaviourParams::UnlinkSibling(Axon_BehaviourParams *pxBehaviourParams)
{
    if (m_pxSibling != NULL) {
        if (m_pxSibling == pxBehaviourParams) {
            m_pxSibling = m_pxSibling->GetSibling();
            pxBehaviourParams->m_pxSibling = NULL;
            return true;
        } else {
            return m_pxSibling->UnlinkSibling(pxBehaviourParams);
        }
    }

    return false;
}

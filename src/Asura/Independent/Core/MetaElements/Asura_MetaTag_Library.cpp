#include "Core/MetaElements/Asura_MetaTag_Library.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"












































// match: 0x00D11880
Asura_MetaTag_Library::Asura_MetaTag_Library()
    : PARENT(128, NULL)
{
}

















// match: 0x00D118E0
bool Asura_MetaTag_Library::IsInList(const unsigned int uMetaTagHash, const Asura_Collection_Vector<unsigned int> &xList, const bool bCheckParents) const
{
    for (Asura_Collection_Vector<unsigned int>::ConstIterator xIterator = xList.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const unsigned int uListMetaTagHash = xIterator.GetData();
        if (uMetaTagHash == uListMetaTagHash) {
            return true;
        } else if (bCheckParents) {
            const Asura_MetaTag *pxMetaTag = FindMetaTag(uMetaTagHash);
            if (pxMetaTag != NULL) {
                const Asura_MetaTag *pxListMetaTag = FindMetaTag(uListMetaTagHash);
                if (pxListMetaTag != NULL) {
                    if (IsAParentOf(*pxMetaTag, *pxListMetaTag)) {
                        return true;
                    } else if (IsAParentOf(*pxListMetaTag, *pxMetaTag)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}





























// match: 0x00D11A50
bool Asura_MetaTag_Library::IsAParentOf(const Asura_MetaTag &xParent, const Asura_MetaTag &xChild) const
{
    unsigned int uParentHash = xChild.GetHash();
    while (uParentHash != 0) {
        if (uParentHash == xParent.GetHash()) {
            return true;
        } else {
            const Asura_MetaTag *pxParentMetaTag = FindMetaTag(uParentHash);
            if (pxParentMetaTag != NULL) {
                uParentHash = pxParentMetaTag->GetParentHash();
            }
        }
    }
    return false;
}























// match: 0x00D11B80
bool Asura_MetaTag_Library::AddToReferenceList(const unsigned int uMetaTagHash, const Asura_Collection_Vector<unsigned int> &xList, const bool bAddUniqueOnly, Asura_Collection_Vector<unsigned int> &xMergedList) const
{
    const Asura_MetaTag *pxMetaTag = FindMetaTag(uMetaTagHash);
    if (pxMetaTag == NULL) {
        return false;
    } else {
        for (Asura_Collection_Vector<unsigned int>::ConstIterator xIterator = xList.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
            const unsigned int uListMetaTagHash = xIterator.GetData();
            const Asura_MetaTag *pxListMetaTag = FindMetaTag(uListMetaTagHash);
            if (pxListMetaTag != NULL) {
                if (bAddUniqueOnly) {
                    if (pxMetaTag == pxListMetaTag) {
                        return false;
                    } else if (IsAParentOf(*pxListMetaTag, *pxMetaTag)) {
                        return false;
                    }
                } else {
                    if (pxMetaTag == pxListMetaTag) { // RULE-EXCEPTION: R17, the target jumps past the else-if chain from an empty then-branch
                    } else if (IsAParentOf(*pxListMetaTag, *pxMetaTag)) {
                        xMergedList.Insert(uMetaTagHash);
                        return true;
                    } else if (IsAParentOf(*pxMetaTag, *pxListMetaTag)) {
                        return false;
                    }
                }
            }
        }
        xMergedList.Insert(uMetaTagHash);
        return true;
    }
}




































// match: 0x00D11D50
bool Asura_MetaTag_Library::MergeReferenceLists(Asura_Collection_Vector<unsigned int> &xInOutList, const Asura_Collection_Vector<unsigned int> &xInList) const
{
    const Asura_Collection_Vector<unsigned int> &xList1 = xInOutList;
    const Asura_Collection_Vector<unsigned int> &xList2 = xInList;
    const unsigned int uMaxSize = xList1.GetSize() + xList2.GetSize();
    Asura_Collection_Vector<unsigned int> xNewList(uMaxSize, NULL);

    for (Asura_Collection_Vector<unsigned int>::ConstIterator xIterator = xList1.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const unsigned int uHash = xIterator.GetData();
        AddToReferenceList(uHash, xList2, false, xNewList);
    }
    for (Asura_Collection_Vector<unsigned int>::ConstIterator xIterator = xList2.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const unsigned int uHash = xIterator.GetData();
        AddToReferenceList(uHash, xList1, false, xNewList);
    }

    bool bModified;
    bModified = (xInOutList.GetSize() != xNewList.GetSize()) || !Asura_CollectionHelper_Algorithms::Equal(xInOutList.GetBegin(), xInOutList.GetEnd(), xNewList.GetBegin());
    xInOutList = xNewList;
    return bModified;
}















// match: 0x00D11FD0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_MetaTag_Library::RemoveReferenceLists(Asura_Collection_Vector<unsigned int> &xInOutList, const Asura_Collection_Vector<unsigned int> &xInList) const
{
    const Asura_Collection_Vector<unsigned int> &xList1 = xInOutList;
    const Asura_Collection_Vector<unsigned int> &xList2 = xInList;
    const unsigned int uMaxSize = Asura_Maths::Max(xList1.GetSize(), xList2.GetSize());
    Asura_Collection_Vector<unsigned int> xNewList(uMaxSize, NULL);

    for (Asura_Collection_Vector<unsigned int>::ConstIterator xIterator = xList1.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const unsigned int uHash = xIterator.GetData();
        AddToReferenceList(uHash, xList2, true, xNewList);
    }

    bool bModified;
    bModified = (xInOutList.GetSize() != xNewList.GetSize()) || !Asura_CollectionHelper_Algorithms::Equal(xInOutList.GetBegin(), xInOutList.GetEnd(), xNewList.GetBegin());
    xInOutList = xNewList;
    return bModified;
}













































































































































































































































// match: 0x00D121F0
bool Asura_MetaTag_Library::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xStreamReader(xStream);
    bool bOK = xStreamReader.ReadAndCheckVersion(2, 0xFFFFFFFFu);
    bOK &= Asura_CollectionHelper_Serialisation::ReadFromChunkStream(*this, xStream);
    Asura_MetaTag_RunTime_Library::Initialise(*this);
    return bOK;
}





















// data: 0x01B9A854
Asura_MetaTag_RunTime_Library::MetaTagsRTTable Asura_MetaTag_RunTime_Library::s_xMetaTagsTable(1024);

// match: 0x00D122D0
void Asura_MetaTag_RunTime_Library::Initialise(const Asura_MetaTag_Library &xMetaTagLibrary)
{
    s_xMetaTagsTable.Clear();
    BuildMetaTagsRunTable(xMetaTagLibrary);
}



















// match: 0x00D12330
void Asura_MetaTag_RunTime_Library::BuildMetaTagsRunTable(const Asura_MetaTag_Library &xMetaTagLibrary)
{
    MetaTagRTData xMetaTagData;
    xMetaTagData.m_xAncestorsVector.Reserve(32);
    xMetaTagData.m_uOrderIndex = 0;

    MetaTagAncestorsVector xMetaTagAncestorsVector(32, NULL);

    bool bWorkInProgress = true;
    bool bWorkRequired = false;

    while (bWorkInProgress) {
        bWorkInProgress = false;
        bWorkRequired = false;
        for (Asura_MetaTag_Library::ConstIterator xIter = xMetaTagLibrary.GetBegin(); xIter.IsIterating(); xIter.Next()) {
            const Asura_MetaTag &xMetaTag = xIter.GetData();
            unsigned int uMetaTag = xMetaTag.GetHash();
            if (s_xMetaTagsTable.Find(uMetaTag)) {
                continue;
            }
            bWorkRequired = true;
            unsigned int uMetaTagParent = xMetaTag.GetParentHash();
            if (uMetaTagParent == 0) {
                xMetaTagData.m_xAncestorsVector.Clear();
                xMetaTagData.m_xAncestorsVector.Reserve(2);

                MetaTagNode xMetaTagNode;
                xMetaTagNode.m_uTag = uMetaTag;
                xMetaTagNode.m_uNumberOfRegistersAnimations = 0;
                xMetaTagData.m_xAncestorsVector.PushBack(xMetaTagNode);

                xMetaTagNode.m_uTag = 0;
                xMetaTagData.m_xAncestorsVector.PushBack(xMetaTagNode);

                xMetaTagData.m_uOrderIndex = xMetaTag.GetOrderIndex();

                bWorkInProgress = true;
                s_xMetaTagsTable.Insert(uMetaTag, xMetaTagData);
            } else {
                const MetaTagRTData *pxParentMetaTagRTData = s_xMetaTagsTable.Find(uMetaTagParent);
                if (pxParentMetaTagRTData == NULL) {
                    continue;
                }

                const MetaTagAncestorsVector &xAncestorsVector = pxParentMetaTagRTData->m_xAncestorsVector;

                xMetaTagData.m_xAncestorsVector.Clear();
                xMetaTagData.m_xAncestorsVector.Reserve(xAncestorsVector.GetSize() + 1);

                MetaTagNode xMetaTagNode;
                xMetaTagNode.m_uTag = uMetaTag;
                xMetaTagNode.m_uNumberOfRegistersAnimations = 0;
                xMetaTagData.m_xAncestorsVector.PushBack(xMetaTagNode);

                xMetaTagData.m_uOrderIndex = xMetaTag.GetOrderIndex();

                unsigned int uParentSize = xAncestorsVector.GetSize();
                for (unsigned int u = 0; u < uParentSize; ++u) {
                    xMetaTagData.m_xAncestorsVector.PushBack(xAncestorsVector[u]);
                }

                bWorkInProgress = true;
                s_xMetaTagsTable.Insert(uMetaTag, xMetaTagData);
            }
        }












        ASURA_ASSERT(!bWorkRequired || bWorkInProgress, "BuildMetaTagsAncestorsTable - could not advance there must be some bug");
        if (bWorkRequired && !bWorkInProgress) {
            return;
        }
    }


    ASURA_ASSERT(xMetaTagLibrary.GetSize() == s_xMetaTagsTable.GetSize(), "BuildMetaTagsAncestorsTable - Not all tags were copied to run time library");
}

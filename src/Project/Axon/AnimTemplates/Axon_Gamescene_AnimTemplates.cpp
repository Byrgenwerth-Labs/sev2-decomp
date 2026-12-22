#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PrimeSearch.h"
#include "Core/Asura_String.h"
#include "Core/MetaElements/Asura_MetaTag.h"
#include "Core/MetaElements/Asura_MetaTag_Library.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
































































// match: 0x017EAF10
Axon_Gamescene_AnimTemplate_Entry::Axon_Gamescene_AnimTemplate_Entry()
    : m_uAnimTemplateFlags(0u),
      m_uTweenType(TT_ANIMATED),
      m_fTweenInTime(0.2f),
      m_uTweenInCurve(0u),
      m_fTweenOutTime(0.0f),
      m_uTweenOutCurve(0u),
      m_fMinBlendWeight(0.0f),
      m_fMaxBlendWeight(1.0f),
      m_uAnimHashID(0u),
      m_uAnimFilenameHashID(0u)
{
    m_xLoopTimeCount.m_uLoopCount = 0;
    m_bHasMovement = true;
}





// match: 0x017EB110
// stop: CRC: 1st ucIgnore scope 8 vs 9 (1 extra empty scope before ASURA_ASSERTF); bytes identical
void Axon_Gamescene_AnimTemplate_Entry::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Axon_Gamescene_AnimTemplate &xParentTemplate, unsigned int uOldType)
{
    unsigned int uOldEntryVersion = 0;
    if (uOldType != 0xFFFFFFFFu) {
        xStream >> uOldEntryVersion;
    }
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(8u)) {





        ASURA_ASSERTF(false, "Axon_Gamescene_AnimTemplate_Entry::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uAnimTemplateFlags);
    xReadHelper.Read(0u, xFlagsBitfield);
    if (xReadHelper.GetVersion() < 6u) {
        m_bHasMovement = true;
    }
    xReadHelper.Read(3u, m_xLoopTimeCount.m_uLoopCount);
    xReadHelper.Read(3u, m_uTweenType, static_cast<unsigned int>(m_bTween_Deprecated ? TT_STANDARD : TT_ANIMATED));
    xReadHelper.Read(1u, m_fTweenInTime);
    xReadHelper.Read(8u, m_uTweenInCurve, 0u);
    xReadHelper.Read(5u, m_fTweenOutTime, 0.0f);
    xReadHelper.Read(8u, m_uTweenOutCurve, 0u);
    xReadHelper.Read(5u, m_fMinBlendWeight, 0.0f);
    xReadHelper.Read(5u, m_fMaxBlendWeight, 1.0f);
    xReadHelper.Read(0u, m_uAnimHashID);
    xReadHelper.Read(0u, m_uAnimFilenameHashID);
    unsigned int uFidgetTemplate = 0xFFFFFFFFu;
    xReadHelper.ReadOld(3u, 4u, uFidgetTemplate);
    unsigned int uDummy;
    xReadHelper.ReadOld(0u, 2u, uDummy);
    xReadHelper.ReadOld(0u, 2u, uDummy);
    unsigned int uNumTags = 0;
    xReadHelper.Read(7u, uNumTags);
    m_xMetaTagList.Reserve(uNumTags);
    for (unsigned int u = 0; u < uNumTags; ++u) {
        unsigned int uMetaTagHash;
        xReadHelper.Read(7u, uMetaTagHash);
        m_xMetaTagList.PushBack(uMetaTagHash);
    }
    if (xReadHelper.GetVersion() <= 1u) {
        m_bContainsAnim = true;
    }
    if (xReadHelper.GetVersion() <= 2u && uOldType != 0xFFFFFFFFu) {
        ConvertFromOldEntryType(xStream, uOldEntryVersion, xParentTemplate, uOldType);
    }
}









































































































































































































































// match: 0x017EB590
float Axon_Gamescene_AnimTemplate_Entry::GetAnimationDuration(const Asura_MetaTag_Query &xMetaTagContext) const
{
    const Asura_Hierarchy_Anim *pxHierAnim = Asura_Animation_System::GetAnimByHash(CalcAnimHashIDToPlay(xMetaTagContext, 999u));
    return (pxHierAnim != NULL) ? pxHierAnim->GetDuration() : 0.0f;
}



// match: 0x017EB640
float Axon_Gamescene_AnimTemplate_Entry::GetDuration(const bool /*bIsFirstEntry*/, const Axon_Gamescene_AnimTemplate_Entry *pxNextEntry, const Asura_MetaTag_Query &xMetaTagContext, const Asura_Hierarchy_Anim *pxAnim) const
{
    if (pxAnim == NULL) {
        pxAnim = Asura_Animation_System::GetAnimByHash(CalcAnimHashIDToPlay(xMetaTagContext, 999u));
    }
    if (pxAnim == NULL) {
        return 0.0f;
    }
    float fDuration;
    if (m_bLoop) {
        const bool bLoopForever = m_bLoopTimeInSeconds ? (m_xLoopTimeCount.m_fLoopTime == 0.0f) : (m_xLoopTimeCount.m_uLoopCount == 0u);
        if (bLoopForever) {
            return LargeFloat;
        } else {
            fDuration = m_bLoopTimeInSeconds ? m_xLoopTimeCount.m_fLoopTime : (static_cast<float>(m_xLoopTimeCount.m_uLoopCount) * pxAnim->GetDuration());
        }
    } else {
        fDuration = pxAnim->GetDuration();
    }
    if (GetTweenType() == TT_STANDARD) {
        fDuration += GetTweenInTime();
    }
    if (pxNextEntry != NULL && pxNextEntry->GetTweenType() == TT_ANIMATED) {
        fDuration -= pxNextEntry->GetTweenInTime();
    }
    return fDuration;
}





















// match: 0x017EB850
unsigned int Axon_Gamescene_AnimTemplate_Entry::CalcAnimHashIDToPlay(const Asura_MetaTag_Query &xMetaTagContext, const unsigned int /*uOwnerGuid*/) const
{
    if (ContainsAnim()) {
        return GetAnimHashID();
    } else {
        Asura_MetaTag_Query xFinalQuery(xMetaTagContext.GetSize() + m_xMetaTagList.GetSize());
        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIt = m_xMetaTagList.GetBegin(); xIt.IsIterating(); xIt.Next()) {
            xFinalQuery.Insert(Asura_Metatag_Query_Element(xIt.GetData(), Asura_Metatag_Query_Element::DONT_FALL_BACK));
        }
        const Asura_MetaTag_Library &xLibrary = Asura_Animation_System::GetMetaTagLibrary();
        for (Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> xContextTagIt = xMetaTagContext.GetBegin(); xContextTagIt.IsIterating(); xContextTagIt.Next()) {
            bool bAlreadyInQuery = false;
            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xOurTagIt = m_xMetaTagList.GetBegin(); xOurTagIt.IsIterating(); xOurTagIt.Next()) {
                const Asura_MetaTag *pxOurMetaTag = xLibrary.FindMetaTag(xOurTagIt.GetData());
                const Asura_MetaTag *pxContextMetaTag = xLibrary.FindMetaTag(xContextTagIt.GetData().GetTagHash());
                if (pxOurMetaTag != NULL && pxContextMetaTag != NULL) {
                    bAlreadyInQuery = xLibrary.IsAParentOf(*pxOurMetaTag, *pxContextMetaTag) || xLibrary.IsAParentOf(*pxContextMetaTag, *pxOurMetaTag);
                } else {
                    bAlreadyInQuery = true;
                }
                if (bAlreadyInQuery) {
                    break;
                }
            }
            if (!bAlreadyInQuery) {
                xFinalQuery.Insert(xContextTagIt.GetData());
            }
        }
        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::FindMatchingAnimation(xFinalQuery);
        return (pxAnim != NULL) ? pxAnim->GetHashID() : 0u;
    }
}











































































// match: 0x017EC090
bool Axon_Gamescene_AnimTemplate_Entry::ShouldLoopForever() const
{
    return m_bLoop && (m_bLoopTimeInSeconds ? (m_xLoopTimeCount.m_fLoopTime == 0.0f) : (m_xLoopTimeCount.m_uLoopCount == 0u));
}

// match: 0x017EC170
unsigned int Axon_Gamescene_AnimTemplate_Entry::GetAnimHashID() const
{
    ASURA_ASSERT(m_bContainsAnim, "Axon_Gamescene_AnimTemplate_Entry::GetAnimHashID - we don't contain an anim");
    return m_uAnimHashID;
}


// match: 0x017EC230
// stop: CRC: ucIgnore scope numbering; bytes identical
void Axon_Gamescene_AnimTemplate_Entry::ConvertFromOldEntryType(Asura_Chunk_Stream &xStream, const unsigned int uVersion, Axon_Gamescene_AnimTemplate & /*xParentTemplate*/, const unsigned int uOldType)
{
    switch (uOldType) {
    case 0:
        if (uVersion == 0u) {
            xStream >> m_xLoopTimeCount.m_fLoopTime;
            unsigned int uFidgetTemplateID;
            xStream >> uFidgetTemplateID;
        } else {













            ASURA_ASSERTF(false, "Axon_Gamescene_AnimTemplate_Entry::ConvertFromOldEntryType - unhandled static entry chunk version (%u)", uVersion);
        }
        break;
    case 1:
        if (uVersion == 0u) {
            xStream >> m_xLoopTimeCount.m_fLoopTime;
        } else {









            ASURA_ASSERTF(false, "Axon_Gamescene_AnimTemplate_Entry::ConvertFromOldEntryType - unhandled looping entry chunk version (%u)", uVersion);
        }
        break;
    case 2:
        if (uVersion == 1u) { // RULE-EXCEPTION: R17, version 1 intentionally has no rigid offset data
        } else if (uVersion == 0u) {
            Asura_Matrix_3x3 xOrientationOffset;
            Asura_Vector_3 xPositionOffset;
            xStream >> xOrientationOffset;
            xStream >> xPositionOffset;
        } else {










            ASURA_ASSERTF(false, "Axon_Gamescene_AnimTemplate_Entry::ConvertFromOldEntryType - unhandled rigid entry chunk version (%u)", uVersion);
        }
        break;
    default:






        ASURA_ASSERTF(false, "Axon_Gamescene_AnimTemplate_Entry::ConvertFromOldEntryType - bad old type value (%u)", uOldType);
        break;
    }
}









// match: 0x017EC5F0
Axon_Gamescene_FidgetAnimTemplate_Entry::Axon_Gamescene_FidgetAnimTemplate_Entry()
    : m_fFidgetWeight(1.0f)
{
    SetHasMovement(false);
}


// match: 0x017EC790
void Axon_Gamescene_FidgetAnimTemplate_Entry::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Axon_Gamescene_AnimTemplate &xParentTemplate, unsigned int uOldType)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(2u)) {


        ASURA_ASSERTF(false, "Axon_Gamescene_FidgetAnimTemplate_Entry::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }
    PARENT::ReadFromChunkStream(xStream, xParentTemplate, 0xFFFFFFFFu);
    if (xReadHelper.GetVersion() >= 1u) {







        ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_FidgetAnimTemplate_Entry::ReadFromChunkStream - latest chunk version shouldn't need any conversion");
    }
    xReadHelper.Read(0u, m_fFidgetWeight);
    if (xReadHelper.GetVersion() < 2u) {
        SetHasMovement(false);
    }
}







































// match: 0x017EC980
Axon_Gamescene_AnimTemplate::FidgetEntry::FidgetEntry()
    : m_uFidgetTemplateID(0xFFFFFFFFu), m_bContainsTemplateID(true)
{
}












// match: 0x017EC9F0
Axon_Gamescene_AnimTemplate::Axon_Gamescene_AnimTemplate(const TemplateType eType)
    : m_eTemplateType(eType),
      m_uUniqueID(0xFFFFFFFFu),
      m_pxExitAnimEntry(NULL),
      m_uAttachmentBPHash(0u)
{
}





// match: 0x017ECB20
Axon_Gamescene_AnimTemplate::~Axon_Gamescene_AnimTemplate()
{
    Clear();
}
// match: 0x017ECBB0
void Axon_Gamescene_AnimTemplate::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const unsigned int uOldType)
{
    unsigned int uOldEntryVersion;
    if (uOldType != 0xFFFFFFFFu) {
        xStream >> uOldEntryVersion;
    }
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 6u) {








        ASURA_ASSERTF(false, "Axon_Gamescene_AnimTemplate::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }
    if (uVersion == 6u) {







        ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_AnimTemplate::ReadFromChunkStream - latest chunk version shouldn't need any conversion");
        xStream >> m_uUniqueID;
        Asura_String xDummy;
        xStream >> xDummy;
        unsigned int uNumMetaTags;
        xStream >> uNumMetaTags;
        m_xMetaTagList.Reserve(uNumMetaTags);
        while (uNumMetaTags--) {
            unsigned int uMetaTagHash;
            xStream >> uMetaTagHash;
            m_xMetaTagList.PushBack(uMetaTagHash);
        }
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        m_xEntries.Reserve(uNumEntries);
        while (uNumEntries--) {
            Axon_Gamescene_AnimTemplate_Entry *pxEntry = CreateNewEntry();
            if (pxEntry != NULL) {
                pxEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
                m_xEntries.PushBack(pxEntry);
            }
        }
        unsigned int uNumFidgetTemplates;
        xStream >> uNumFidgetTemplates;
        m_xFidgetEntries.Reserve(uNumFidgetTemplates);
        while (uNumFidgetTemplates--) {
            FidgetEntry xFTE;
            xStream >> xFTE.m_bContainsTemplateID;
            if (xFTE.m_bContainsTemplateID) {
                xStream >> xFTE.m_uFidgetTemplateID;
            } else {
                unsigned int uNumFidgetEntryMetaTags;
                xStream >> uNumFidgetEntryMetaTags;
                xFTE.m_xMetaTagList.Reserve(uNumFidgetEntryMetaTags);
                while (uNumFidgetEntryMetaTags--) {
                    unsigned int uMetaTagHash;
                    xStream >> uMetaTagHash;
                    xFTE.m_xMetaTagList.PushBack(uMetaTagHash);
                }
            }
            m_xFidgetEntries.PushBack(xFTE);
        }
        bool bHasExitEntry;
        xStream >> bHasExitEntry;
        if (bHasExitEntry) {
            m_pxExitAnimEntry = CreateNewEntry();
            if (m_pxExitAnimEntry != NULL) {
                m_pxExitAnimEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
            }
        }
        xStream >> m_uAttachmentBPHash;
    } else if (uVersion == 5u) {
























        ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_AnimTemplate::ReadFromChunkStream - latest chunk version shouldn't need any conversion");
        xStream >> m_uUniqueID;
        Asura_String xDummy;
        xStream >> xDummy;
        unsigned int uNumMetaTags;
        xStream >> uNumMetaTags;
        m_xMetaTagList.Reserve(uNumMetaTags);
        while (uNumMetaTags--) {
            unsigned int uMetaTagHash;
            xStream >> uMetaTagHash;
            m_xMetaTagList.PushBack(uMetaTagHash);
        }
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        m_xEntries.Reserve(uNumEntries);
        while (uNumEntries--) {
            Axon_Gamescene_AnimTemplate_Entry *pxEntry = CreateNewEntry();
            if (pxEntry != NULL) {
                pxEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
                m_xEntries.PushBack(pxEntry);
            }
        }
        unsigned int uNumFidgetTemplates;
        xStream >> uNumFidgetTemplates;
        m_xFidgetEntries.Reserve(uNumFidgetTemplates);
        while (uNumFidgetTemplates--) {
            FidgetEntry xFTE;
            xStream >> xFTE.m_bContainsTemplateID;
            if (xFTE.m_bContainsTemplateID) {
                xStream >> xFTE.m_uFidgetTemplateID;
            } else {
                unsigned int uNumFidgetEntryMetaTags;
                xStream >> uNumFidgetEntryMetaTags;
                xFTE.m_xMetaTagList.Reserve(uNumFidgetEntryMetaTags);
                while (uNumFidgetEntryMetaTags--) {
                    unsigned int uMetaTagHash;
                    xStream >> uMetaTagHash;
                    xFTE.m_xMetaTagList.PushBack(uMetaTagHash);
                }
            }
            m_xFidgetEntries.PushBack(xFTE);
        }
        bool bHasExitEntry;
        xStream >> bHasExitEntry;
        if (bHasExitEntry) {
            m_pxExitAnimEntry = CreateNewEntry();
            if (m_pxExitAnimEntry != NULL) {
                m_pxExitAnimEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
            }
        }
    } else if (uVersion == 4u) {























        ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_AnimTemplate::ReadFromChunkStream - latest chunk version shouldn't need any conversion");
        xStream >> m_uUniqueID;
        Asura_String xDummy;
        xStream >> xDummy;
        unsigned int uNumMetaTags;
        xStream >> uNumMetaTags;
        m_xMetaTagList.Reserve(uNumMetaTags);
        while (uNumMetaTags--) {
            unsigned int uMetaTagHash;
            xStream >> uMetaTagHash;
            m_xMetaTagList.PushBack(uMetaTagHash);
        }
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        m_xEntries.Reserve(uNumEntries);
        while (uNumEntries--) {
            Axon_Gamescene_AnimTemplate_Entry *pxEntry = CreateNewEntry();
            if (pxEntry != NULL) {
                pxEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
                m_xEntries.PushBack(pxEntry);
            }
        }
        unsigned int uNumFidgetTemplates;
        xStream >> uNumFidgetTemplates;
        m_xFidgetEntries.Reserve(uNumFidgetTemplates);
        while (uNumFidgetTemplates--) {
            FidgetEntry xFTE;
            xStream >> xFTE.m_bContainsTemplateID;
            if (xFTE.m_bContainsTemplateID) {
                xStream >> xFTE.m_uFidgetTemplateID;
            } else {
                unsigned int uNumFidgetEntryMetaTags;
                xStream >> uNumFidgetEntryMetaTags;
                xFTE.m_xMetaTagList.Reserve(uNumFidgetEntryMetaTags);
                while (uNumFidgetEntryMetaTags--) {
                    unsigned int uMetaTagHash;
                    xStream >> uMetaTagHash;
                    xFTE.m_xMetaTagList.PushBack(uMetaTagHash);
                }
            }
            m_xFidgetEntries.PushBack(xFTE);
        }
    } else if (uVersion == 3u) {




















        ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_AnimTemplate::ReadFromChunkStream - latest chunk version shouldn't need any conversion");
        xStream >> m_uUniqueID;
        Asura_String xDummy;
        xStream >> xDummy;
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        m_xEntries.Reserve(uNumEntries);
        while (uNumEntries--) {
            Axon_Gamescene_AnimTemplate_Entry *pxEntry = CreateNewEntry();
            if (pxEntry != NULL) {
                pxEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
                m_xEntries.PushBack(pxEntry);
            }
        }
        unsigned int uNumFidgetTemplates;
        xStream >> uNumFidgetTemplates;
        m_xFidgetEntries.Reserve(uNumFidgetTemplates);
        while (uNumFidgetTemplates--) {
            FidgetEntry xFTE;
            xStream >> xFTE.m_bContainsTemplateID;
            if (xFTE.m_bContainsTemplateID) {
                xStream >> xFTE.m_uFidgetTemplateID;
            } else {
                unsigned int uNumMetaTags;
                xStream >> uNumMetaTags;
                xFTE.m_xMetaTagList.Reserve(uNumMetaTags);
                while (uNumMetaTags--) {
                    unsigned int uMetaTagHash;
                    xStream >> uMetaTagHash;
                    xFTE.m_xMetaTagList.PushBack(uMetaTagHash);
                }
            }
            m_xFidgetEntries.PushBack(xFTE);
        }
    } else if (uVersion == 2u) {


















        ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_AnimTemplate::ReadFromChunkStream - latest chunk version shouldn't need any conversion");
        xStream >> m_uUniqueID;
        Asura_String xDummy;
        xStream >> xDummy;
        unsigned int uNumEntries;
        xStream >> uNumEntries;
        m_xEntries.Reserve(uNumEntries);
        while (uNumEntries--) {
            Axon_Gamescene_AnimTemplate_Entry *pxEntry = CreateNewEntry();
            if (pxEntry != NULL) {
                pxEntry->ReadFromChunkStream(xStream, *this, 0xFFFFFFFFu);
                m_xEntries.PushBack(pxEntry);
            }
        }
        unsigned int uNumFidgetTemplates;
        xStream >> uNumFidgetTemplates;
        m_xFidgetEntries.Reserve(uNumFidgetTemplates);
        while (uNumFidgetTemplates--) {
            FidgetEntry xFTE;
            xFTE.m_bContainsTemplateID = true;
            xStream >> xFTE.m_uFidgetTemplateID;
            if (xFTE.m_uFidgetTemplateID != 0xFFFFFFFFu) {
                m_xFidgetEntries.PushBack(xFTE);
            }
        }
    } else {


































































        ASURA_ASSERTF(false, "Very old chunk version (%u). This may still be handled in tools.", uVersion);
    }
}
// match: 0x017EE1E0
void Axon_Gamescene_AnimTemplate::Clear()
{
    m_xMetaTagList.Clear();
    for (EntryIterator xIter = m_xEntries.BeginIteration(); xIter.IsIterating(); xIter.Next()) {
        delete xIter.GetData();
    }
    m_xEntries.Clear();
    m_xFidgetEntries.Clear();
    delete m_pxExitAnimEntry;
    m_pxExitAnimEntry = NULL;
}




// match: 0x017EE3A0
const Axon_Gamescene_AnimTemplate_Entry *Axon_Gamescene_AnimTemplate::GetCurrentEntry(float fTime, const Asura_MetaTag_Query &xMetaTagContext, float &fTimeRemainder) const
{
    fTimeRemainder = 0.0f;
    EntryConstIterator xIter = m_xEntries.BeginIteration();
    while (xIter.IsIterating()) {
        const Axon_Gamescene_AnimTemplate_Entry *pxCurrent = xIter.GetData();
        xIter.Next();
        const Axon_Gamescene_AnimTemplate_Entry *pxNext = xIter.IsIterating() ? xIter.GetData() : NULL;
        if (fTime <= 0.0f) {
            fTimeRemainder = 0.0f;
            return pxCurrent;
        }
        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(pxCurrent->CalcAnimHashIDToPlay(xMetaTagContext, 999u));
        if (pxAnim == NULL) {
            continue;
        }
        const float fAnimDuration = pxAnim->GetDuration();
        if (fAnimDuration <= 0.0f) {
            continue;
        }
        const float fEntryDuration = pxCurrent->GetDuration(pxCurrent == m_xEntries[0], pxNext, xMetaTagContext, pxAnim);
        if (fEntryDuration <= 0.0f) {
            continue;
        }
        if (fTime <= fEntryDuration) {
            float fTimeInAnim = fTime;
            if (pxCurrent != m_xEntries[0] && pxCurrent->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {
                fTimeInAnim -= pxCurrent->GetTweenInTime();
            }
            if (fTimeInAnim > 0.0f && fTimeInAnim < LargeFloat) {
                fTimeRemainder = Asura_Maths::FloatMod(fTimeInAnim, fAnimDuration);
            } else {
                fTimeRemainder = 0.0f;
            }
            return pxCurrent;
        } else if (pxNext == NULL) {
            fTimeRemainder = fEntryDuration;
            return pxCurrent;
        } else {
            fTime -= fEntryDuration;
        }
    }
    return NULL;
}



























// match: 0x017EE7D0
const Axon_Gamescene_AnimTemplate_Entry *Axon_Gamescene_AnimTemplate::GetFirstEntry() const
{
    if (m_xEntries.GetSize() > 0) {
        return m_xEntries[0];
    } else {
        return NULL;
    }
}



// match: 0x017EE850
const Axon_Gamescene_AnimTemplate_Entry *Axon_Gamescene_AnimTemplate::GetExitEntry() const
{
    return m_pxExitAnimEntry;
}
// match: 0x017EE890
float Axon_Gamescene_AnimTemplate::GetDuration(const Asura_MetaTag_Query &xMetaTagContext) const
{
    float fTotalDuration = 0.0f;
    EntryConstIterator xIter = m_xEntries.BeginIteration();
    while (xIter.IsIterating()) {
        const Axon_Gamescene_AnimTemplate_Entry *pxCurrent = xIter.GetData();
        xIter.Next();
        const Axon_Gamescene_AnimTemplate_Entry *pxNext = xIter.IsIterating() ? xIter.GetData() : NULL;
        const float fEntryDuration = pxCurrent->GetDuration(pxCurrent == m_xEntries[0], pxNext, xMetaTagContext, NULL);
        if (fEntryDuration == LargeFloat) {
            return fEntryDuration;
        }
        if (fEntryDuration <= 0.0f) {
            continue;
        }
        fTotalDuration += fEntryDuration;
    }
    return fTotalDuration;
}










// match: 0x017EEA40
bool Axon_Gamescene_AnimTemplate::GetMovementOffset(float fTime, const Asura_MetaTag_Query &xMetaTagContext, Asura_Vector_3 &xPosOffset, Asura_Matrix_3x3 &xOriOffsetM) const
{
    Asura_Quat xOriOffsetQ;
    if (GetMovementOffset(fTime, xMetaTagContext, xPosOffset, xOriOffsetQ)) {
        xOriOffsetQ.ToMatrix(xOriOffsetM);
        return true;
    } else {
        return false;
    }
}





// match: 0x017EEB20
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Gamescene_AnimTemplate::GetMovementOffset(float fTime, const Asura_MetaTag_Query &xMetaTagContext, Asura_Vector_3 &xPosOffset, Asura_Quat &xOriOffsetQ) const
{
    xPosOffset.Zero();
    xOriOffsetQ.Identity();
    Asura_Vector_3 xMovementPos;
    Asura_Quat xMovementOriQ;
    EntryConstIterator xIter = m_xEntries.BeginIteration();
    while (xIter.IsIterating()) {
        const Axon_Gamescene_AnimTemplate_Entry *pxCurrent = xIter.GetData();
        xIter.Next();
        const Axon_Gamescene_AnimTemplate_Entry *pxNext = xIter.IsIterating() ? xIter.GetData() : NULL;
        if (fTime <= 0.0f) {
            break;
        }
        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(pxCurrent->CalcAnimHashIDToPlay(xMetaTagContext, 999u));
        if (pxAnim == NULL) {
            continue;
        }
        const float fAnimDuration = pxAnim->GetDuration();
        if (fAnimDuration <= 0.0f) {
            continue;
        }
        float fEntryDuration = pxCurrent->GetDuration(pxCurrent == m_xEntries[0], pxNext, xMetaTagContext, pxAnim);
        if (fEntryDuration <= 0.0f) {
            continue;
        }
        if (pxCurrent->ShouldLoop()) {
            if (pxCurrent->ShouldLoopForever() && fTime == LargeFloat) {
                return false;
            }
            if (pxCurrent != m_xEntries[0] && pxCurrent->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {
                fTime -= pxCurrent->GetTweenInTime();
            }
            while (fTime >= fAnimDuration && fEntryDuration >= fAnimDuration) {
                fTime -= fAnimDuration;
                fEntryDuration -= fAnimDuration;
                if (pxAnim->GetMovementOffset(NULL, 1.0f, &xMovementPos, &xMovementOriQ, false)) {
                    xPosOffset += xOriOffsetQ.RotateVector(xMovementPos);
                    xOriOffsetQ = xMovementOriQ * xOriOffsetQ;
                }
            }
            if (fTime >= 0.0f && fEntryDuration >= 0.0f) {
                const float fLeastDuration = Asura_Maths::Min<float>(fTime, fEntryDuration);
                const float fProportion = Asura_Maths::ClampToRange<float>(fLeastDuration / fAnimDuration, 0.0f, 1.0f);
                if (pxAnim->GetMovementOffset(NULL, fProportion, &xMovementPos, &xMovementOriQ, false)) {
                    xPosOffset += xOriOffsetQ.RotateVector(xMovementPos);
                    xOriOffsetQ = xMovementOriQ * xOriOffsetQ;
                }
                fTime -= fLeastDuration;
            }
        } else {
            float fTimeInAnim = fTime;
            if (pxCurrent != m_xEntries[0] && pxCurrent->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {
                fTimeInAnim -= pxCurrent->GetTweenInTime();
            }
            const float fProportion = Asura_Maths::ClampToRange<float>(fTimeInAnim / fAnimDuration, 0.0f, 1.0f);
            if (pxAnim->GetMovementOffset(NULL, fProportion, &xMovementPos, &xMovementOriQ, false)) {
                xPosOffset += xOriOffsetQ.RotateVector(xMovementPos);
                xOriOffsetQ = xMovementOriQ * xOriOffsetQ;
            }
            fTime -= fEntryDuration;
        }
    }
    return true;
}
















































// match: 0x017EF270
bool Axon_Gamescene_AnimTemplate::GetMovementVelocity(float fTime, const Asura_MetaTag_Query &xMetaTagContext, Asura_Vector_3 &xVelocity) const
{
    float fTimeRemainder = 0.0f;
    const Axon_Gamescene_AnimTemplate_Entry *pxCurrentEntry = GetCurrentEntry(fTime, xMetaTagContext, fTimeRemainder);
    if (pxCurrentEntry == NULL) {
        return false;
    }
    const Asura_Hierarchy_Anim *pxCurrentAnim = Asura_Animation_System::GetAnimByHash(pxCurrentEntry->CalcAnimHashIDToPlay(xMetaTagContext, 999u));
    if (pxCurrentAnim == NULL) {
        return false;
    }
    if (pxCurrentAnim->GetDuration() == 0.0f) {
        xVelocity.Zero();
        return true;
    }
    if (fTimeRemainder >= 0.0f) {
        const float fProportion = Asura_Maths::ClampToRange<float>(fTimeRemainder / pxCurrentAnim->GetDuration(), 0.0f, 1.0f);
        return pxCurrentAnim->GetVelocity(NULL, fProportion, pxCurrentAnim->GetDuration(), &xVelocity, pxCurrentEntry->ShouldPlayMirrored(), pxCurrentEntry->ShouldPlayBackwards());
    }
    return false;
}















// match: 0x017EF470
bool Axon_Gamescene_AnimTemplate::GetAverageVelocity(const Asura_MetaTag_Query &xMetaTagContext, Asura_Vector_3 &xVelocity) const
{
    xVelocity.Zero();
    unsigned int uNumResults = 0;
    EntryConstIterator xIter = m_xEntries.BeginIteration();
    while (xIter.IsIterating()) {
        const Axon_Gamescene_AnimTemplate_Entry *pxCurrent = xIter.GetData();
        xIter.Next();
        const Axon_Gamescene_AnimTemplate_Entry *pxNext = xIter.IsIterating() ? xIter.GetData() : NULL;
        const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(pxCurrent->CalcAnimHashIDToPlay(xMetaTagContext, 999u));
        if (pxAnim == NULL || !pxAnim->HasMovementData()) {
            continue;
        }
        const float fAnimDuration = pxAnim->GetDuration();
        if (fAnimDuration <= 0.0f) {
            continue;
        }
        const float fEntryDuration = pxCurrent->GetDuration(pxCurrent == m_xEntries[0], pxNext, xMetaTagContext, pxAnim);
        if (fEntryDuration <= 0.0f) {
            continue;
        }
        const float fDuration = pxCurrent->ShouldLoopForever() ? fAnimDuration : fEntryDuration;
        for (float fTime = 0.0f; fTime < fDuration; fTime += fDuration / 40.0f) {
            float fTimeInAnim = fTime;
            if (pxCurrent != m_xEntries[0] && pxCurrent->GetTweenType() == Axon_Gamescene_AnimTemplate_Entry::TT_STANDARD) {
                fTimeInAnim -= pxCurrent->GetTweenInTime();
            }
            fTimeInAnim = Asura_Maths::Max<float>(fTimeInAnim, 0.0f);
            const float fParametricTime = Asura_Maths::FloatMod(fTimeInAnim / fAnimDuration, 1.0f);
            Asura_Vector_3 xV;
            if (pxAnim->GetVelocity(NULL, fParametricTime, fAnimDuration, &xV, false, false)) {
                xVelocity += xV;
                ++uNumResults;
            }
        }
    }
    if (uNumResults > 0) {
        xVelocity /= static_cast<float>(uNumResults);
        return true;
    } else {
        return false;
    }
}






















// match: 0x017EF8B0
bool Axon_Gamescene_AnimTemplate::GetAngularVelocity(float fTime, const Asura_MetaTag_Query &xMetaTagContext, Asura_Vector_3 &xAxis, float &fAngle) const
{
    float fTimeRemainder = 0.0f;
    const Axon_Gamescene_AnimTemplate_Entry *pxCurrentEntry = GetCurrentEntry(fTime, xMetaTagContext, fTimeRemainder);
    if (pxCurrentEntry == NULL) {
        return false;
    }
    const Asura_Hierarchy_Anim *pxCurrentAnim = Asura_Animation_System::GetAnimByHash(pxCurrentEntry->CalcAnimHashIDToPlay(xMetaTagContext, 999u));
    if (pxCurrentAnim == NULL) {
        return false;
    }
    if (pxCurrentAnim->GetDuration() == 0.0f) {
        xAxis.Zero();
        xAxis.y = -1.0f;
        fAngle = 0.0f;
        return true;
    }
    if (fTimeRemainder >= 0.0f) {
        const float fProportion = Asura_Maths::ClampToRange<float>(fTimeRemainder / pxCurrentAnim->GetDuration(), 0.0f, 1.0f);
        return pxCurrentAnim->GetAngularVelocity(fProportion, pxCurrentAnim->GetDuration(), &xAxis, &fAngle, pxCurrentEntry->ShouldPlayMirrored(), pxCurrentEntry->ShouldPlayBackwards());
    }
    return false;
}
















// match: 0x017EFAD0
unsigned int Axon_Gamescene_AnimTemplate::GetFidgetTemplateID(const unsigned int uIndex, const Asura_MetaTag_Query &xMetaTagContext, const unsigned int /*uOwnerGuid*/) const
{
    const FidgetEntry &xFTE = m_xFidgetEntries[uIndex];
    if (xFTE.m_bContainsTemplateID) {
        return xFTE.m_uFidgetTemplateID;
    } else {
        Asura_MetaTag_Query xFinalQuery(xMetaTagContext.GetSize() + xFTE.m_xMetaTagList.GetSize());
        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIt = xFTE.m_xMetaTagList.GetBegin(); xIt.IsIterating(); xIt.Next()) {
            xFinalQuery.Insert(Asura_Metatag_Query_Element(xIt.GetData(), Asura_Metatag_Query_Element::DONT_FALL_BACK));
        }
        const Asura_MetaTag_Library &xLibrary = Asura_Animation_System::GetMetaTagLibrary();
        for (Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> xContextTagIt = xMetaTagContext.GetBegin(); xContextTagIt.IsIterating(); xContextTagIt.Next()) {
            bool bAlreadyInQuery = false;
            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xOurTagIt = m_xMetaTagList.GetBegin(); xOurTagIt.IsIterating(); xOurTagIt.Next()) {
                const Asura_MetaTag *pxOurMetaTag = xLibrary.FindMetaTag(xOurTagIt.GetData());
                const Asura_MetaTag *pxContextMetaTag = xLibrary.FindMetaTag(xContextTagIt.GetData().GetTagHash());
                if (pxOurMetaTag != NULL && pxContextMetaTag != NULL) {
                    bAlreadyInQuery = xLibrary.IsAParentOf(*pxOurMetaTag, *pxContextMetaTag) || xLibrary.IsAParentOf(*pxContextMetaTag, *pxOurMetaTag);
                } else {
                    bAlreadyInQuery = true;
                }
                if (bAlreadyInQuery) {
                    break;
                }
            }
            if (!bAlreadyInQuery) {
                xFinalQuery.Insert(xContextTagIt.GetData());
            }
        }
        const unsigned int uTemplateID = Axon_Gamescene_AnimTemplate_System::FindMatchingTemplate(xFinalQuery);
        return uTemplateID;
    }
}





















































































































































































































































































































































































































































































































// match: 0x017EFE70
Axon_Gamescene_AnimTemplate_Entry *Axon_Gamescene_AnimTemplate::CreateNewEntry() const
{
    return new Axon_Gamescene_AnimTemplate_Entry;
}

// data: 0x01E6AE04
static float dbg_fDefaultVertFOV = 0.375f * Pi;





// match: 0x017EFF20
Axon_Gamescene_FidgetAnimTemplate::Axon_Gamescene_FidgetAnimTemplate()
    : PARENT(TT_FIDGET),
      m_fMaxFidgetDelay(30.0f),
      m_fMinFidgetDelay(10.0f),
      m_fTotalWeighting(0.0f),
      m_fNearLODFOVScaledDistance(50.0f * dbg_fDefaultVertFOV),
      m_fFarLODFOVScaledDistance(60.0f * dbg_fDefaultVertFOV),
      m_uFidgetSelectionMethod(FSM_WEIGHTED_RANDOM),
      m_bUseLOD(false)
{
}
// match: 0x017F00D0
void Axon_Gamescene_FidgetAnimTemplate::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const unsigned int uOldType)
{


    ASURA_ASSERT(uOldType == 0xffffffff, "Axon_Gamescene_FidgetAnimTemplate::ReadFromChunkStream - shouldn't need any conversion");
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 3u) {




        ASURA_ASSERTF(false, "Axon_Gamescene_FidgetAnimTemplate::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }
    PARENT::ReadFromChunkStream(xStream, uOldType);
    if (uVersion == 3u) {
        xStream >> m_fMaxFidgetDelay;
        xStream >> m_fMinFidgetDelay;
        xStream >> m_fTotalWeighting;
        xStream >> m_uFidgetSelectionMethod;
        xStream >> m_fNearLODFOVScaledDistance;
        xStream >> m_fFarLODFOVScaledDistance;
        xStream >> m_bUseLOD;
    } else if (uVersion == 2u) {
        xStream >> m_fMaxFidgetDelay;
        xStream >> m_fMinFidgetDelay;
        xStream >> m_fTotalWeighting;
        xStream >> m_uFidgetSelectionMethod;
    } else if (uVersion == 1u) {
        xStream >> m_fMaxFidgetDelay;
        xStream >> m_fMinFidgetDelay;
        xStream >> m_fTotalWeighting;
    } else if (uVersion == 0u) {
        xStream >> m_fMaxFidgetDelay;
        xStream >> m_fMinFidgetDelay;
        xStream >> m_fTotalWeighting;
        CalculateTotalWeighting();
    }
}














// match: 0x017F03D0
void Axon_Gamescene_FidgetAnimTemplate::InitialiseSelectionData(SelectionData &xSelectionData) const
{
    xSelectionData.m_pxPrevFidget = NULL;
    if (m_uFidgetSelectionMethod == FSM_CD_RANDOM) {

        xSelectionData.m_pxCDRandomSearch = new Asura_PrimeSearch(GetNumEntries());
    }
}
// match: 0x017F0500
void Axon_Gamescene_FidgetAnimTemplate::ShutdownSelectionData(SelectionData &xSelectionData) const
{
    xSelectionData.m_pxPrevFidget = NULL;
    if (xSelectionData.m_pxCDRandomSearch != NULL) {
        delete xSelectionData.m_pxCDRandomSearch;
        xSelectionData.m_pxCDRandomSearch = NULL;
    }
}

// match: 0x017F0590
const Axon_Gamescene_FidgetAnimTemplate_Entry *Axon_Gamescene_FidgetAnimTemplate::ChooseFidget(SelectionData &xSelectionData) const
{
    switch (m_uFidgetSelectionMethod) {
    case FSM_WEIGHTED_RANDOM:
    default:
        if (m_fTotalWeighting == 0.0f) {
            return NULL;
        }
        {
            unsigned int uMaxLoops = 10u;
            const Axon_Gamescene_FidgetAnimTemplate_Entry *pxFidget = NULL;
            do {
                float fRandom = Asura_Random::GetFloat(0.0f, 1.0f) * m_fTotalWeighting;
                for (EntryConstIterator xIter = GetEntryIterator(); xIter.IsIterating(); xIter.Next()) {
                    pxFidget = static_cast<const Axon_Gamescene_FidgetAnimTemplate_Entry *>(xIter.GetData());
                    fRandom -= pxFidget->GetFidgetWeight();
                    if (fRandom < 0.0f) {
                        break;
                    }
                }
            } while (GetNumEntries() > 1u && pxFidget != NULL && pxFidget == xSelectionData.m_pxPrevFidget && uMaxLoops-- > 0u);
            xSelectionData.m_pxPrevFidget = pxFidget;
            return pxFidget;
        }
    case FSM_CD_RANDOM:
        if (xSelectionData.m_pxCDRandomSearch->Done()) {
            xSelectionData.m_pxCDRandomSearch->Regenerate();
        }
        {
            int iIndex = xSelectionData.m_pxCDRandomSearch->GetNext();
            if (iIndex > -1) {
                xSelectionData.m_pxPrevFidget = static_cast<const Axon_Gamescene_FidgetAnimTemplate_Entry *>(GetEntries()[iIndex]);
                return xSelectionData.m_pxPrevFidget;
            } else {
                return NULL;
            }
        }
    case FSM_SEQUENTIAL:
        if (xSelectionData.m_pxPrevFidget != NULL) {
            EntryConstIterator xEntryIter = GetEntries().FindIterator(const_cast<Axon_Gamescene_FidgetAnimTemplate_Entry *>(xSelectionData.m_pxPrevFidget));
            xEntryIter.Next();
            if (xEntryIter.IsValid()) {
                xSelectionData.m_pxPrevFidget = static_cast<const Axon_Gamescene_FidgetAnimTemplate_Entry *>(xEntryIter.GetData());
                return xSelectionData.m_pxPrevFidget;
            }
        }
        {
            EntryConstIterator xEntryIter = GetEntryIterator();
            if (xEntryIter.IsValid()) {
                xSelectionData.m_pxPrevFidget = static_cast<const Axon_Gamescene_FidgetAnimTemplate_Entry *>(xEntryIter.GetData());
            } else {
                xSelectionData.m_pxPrevFidget = NULL;
            }
            return xSelectionData.m_pxPrevFidget;
        }
    }
}




















































































































// match: 0x017F09B0
void Axon_Gamescene_FidgetAnimTemplate::CalculateTotalWeighting()
{
    m_fTotalWeighting = 0.0f;
    for (EntryConstIterator xIter = GetEntryIterator(); xIter.IsIterating(); xIter.Next()) {
        const Axon_Gamescene_FidgetAnimTemplate_Entry *pxFidgetEntry = static_cast<const Axon_Gamescene_FidgetAnimTemplate_Entry *>(xIter.GetData());
        m_fTotalWeighting += pxFidgetEntry->GetFidgetWeight();
    }
}


// match: 0x017F0AA0
Axon_Gamescene_AnimTemplate_Entry *Axon_Gamescene_FidgetAnimTemplate::CreateNewEntry() const
{
    return new Axon_Gamescene_FidgetAnimTemplate_Entry;
}

#pragma once

#include "Animation/Asura_Hierarchy.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_Library.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_QueryCache.h"
#include "Core/Resources/Asura_ResourceSet.h"

class Asura_Animation_SoundInstance;
template <typename T1, typename T2, typename T3> class Asura_Collection_HashTable;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_ConstReferenceWrapper;
template <typename T> struct Asura_Default_Hash;
class Asura_Hierarchy_Anim;
class Asura_Hierarchy_Skin;
class Asura_MetaTag_Library;
class Asura_MetaTag_Query;
template <typename T> class Asura_MetaTaggedResource_Library;
template <typename T> class Asura_MetaTaggedResource_QueryCache;
class Asura_ResizingMempool;
template <typename T1, typename T2, int N1> class Asura_ResourceSet;

// pdbx: 0x67D5, 1 bytes
class Asura_Animation_System {
public:
    typedef Asura_Collection_HashTable<unsigned int,Asura_Hierarchy_Anim,Asura_Default_Hash<unsigned int> > AnimCollection;
    typedef Asura_Collection_HashTable<unsigned int,Asura_Hierarchy_Skin *,Asura_Default_Hash<unsigned int> > SkinCollection;
    typedef Asura_MetaTaggedResource_Library<Asura_Hierarchy_Anim> MetaTaggedResourceLibrary;
    typedef Asura_MetaTaggedResource_QueryCache<Asura_Hierarchy_Anim> QueryCache;
    typedef Asura_Collection_Vector<int> Asura_Animation_BoneLookupTable;
    typedef Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<int> *,Asura_Default_Hash<unsigned int> > BoneLookupTableCollection;
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static Asura_Animation_SoundInstance *AllocateSoundInstance();
    static void DeallocateSoundInstance(Asura_Animation_SoundInstance *pxSoundInstance);
    static bool NewAnimation(const char *szAnimName, Asura_Hierarchy_Anim *&pxAnim);
    static void DeleteAnimation(unsigned int);
    static Asura_Hierarchy_Anim *GetAnimByHash(unsigned int uHash);















    // match: 0x00C317A0
    static Asura_Hierarchy_Anim *GetAnim(const char *szAnimName) { return GetAnimByHash(Asura_GetHashID(szAnimName)); }

    static const Asura_Hierarchy_Anim *FindMatchingAnimation(const Asura_MetaTag_Query &xQuery);
    static const Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > *FindAllMatchingAnimations(const Asura_MetaTag_Query &xQuery);
    static bool NewSkin(const char *szSkinName, Asura_Hierarchy_Skin *&pxSkin);
    static Asura_Hierarchy_Skin *GetSkinByHash(unsigned int uHash);






    // match: 0x00C306C0
    static Asura_Hierarchy_Skin *GetSkin(const char *szSkinName) { return GetSkinByHash(Asura_GetHashID(szSkinName)); }

    static const Asura_Collection_Vector<int> *GetBoneLookupTable(const Asura_Hierarchy_Skin *pxSkin, const Asura_Hierarchy_Anim *pxAnim);
    static void SetPrintDebugInfoGuid(unsigned int uGuid);
    static void SetDebugInfoScreenOffset(float fOffset);
    static unsigned int GetDebugInfoGuid();
    static float GetDebugInfoScreenOffset();
    static void SetPrintFullDebugInfo(bool bFull);
    static bool GetPrintFullDebugInfo();
    static Asura_MetaTag_Library &GetMetaTagLibrary() { return s_xMetaTagLibrary; } // match: 0x00BFD1D0
    // match: 0x00BBC3F0
    static Asura_MetaTaggedResource_Library<Asura_Hierarchy_Anim> &GetMetaTaggedResourceLibrary() { return s_xMetaTaggedResourceLibrary; }





















    // match: 0x00C33420
    static Asura_MetaTaggedResource_QueryCache<Asura_Hierarchy_Anim> &GetMetaTagQueryCache() { return s_xQueryCache; }

    // match: 0x00BBC430
    static bool GetShouldRegisterHierarchyAnimsWithMetaTagLibrary() { return s_bRegisterAnimsWithTagLibrary; }
private:
    static Asura_ResourceSet<Asura_Hierarchy_Anim,unsigned int,10> s_xAnimResourceSet;
    static Asura_ResourceSet<Asura_Hierarchy_Skin,unsigned int,10> s_xSkinResourceSet;
    static Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<int> *,Asura_Default_Hash<unsigned int> > s_xBoneTables;
    static Asura_ResizingMempool s_xSoundInstanceMempool;
    static Asura_MetaTag_Library s_xMetaTagLibrary;
    static Asura_MetaTaggedResource_Library<Asura_Hierarchy_Anim> s_xMetaTaggedResourceLibrary;
    static Asura_MetaTaggedResource_QueryCache<Asura_Hierarchy_Anim> s_xQueryCache;
    static bool s_bAllAnimsLoaded;
    static bool s_bRegisterAnimsWithTagLibrary;
    static void ReleaseAll();
    static void ReleaseSkins();
    static void ReleaseBoneTables();
};

// guess: Asura_Hierarchy_Sound: read by 3 modules; narrowest common header (373 readers)
// pdbx: 0x664E, 36 bytes
class Asura_Hierarchy_Sound {
public:
    /* 0x0000 */ int m_iAnimSoundID;
    /* 0x0004 */ unsigned int m_uSoundHash;
    /* 0x0008 */ float m_fVolume;
    /* 0x000C */ float m_fInnerRadius;
    /* 0x0010 */ float m_fOuterRadius;
    /* 0x0014 */ float m_fPitch;
    /* 0x0018 */ unsigned int m_uSoundEvent;
    /* 0x001C */ unsigned int m_uAltSoundEvent;
    /* 0x0020 */ unsigned int m_uDialogueEvent;
};






// match: 0x00B8B6E0
inline Asura_Hierarchy_Anim *Asura_Animation_System::GetAnimByHash(unsigned int uHash)
{
    return s_xAnimResourceSet.GetResource(uHash);
}




// match: 0x017EBD50
inline const Asura_Hierarchy_Anim *Asura_Animation_System::FindMatchingAnimation(const Asura_MetaTag_Query &xQuery)
{
    const Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > *pxResults = FindAllMatchingAnimations(xQuery);
    if (pxResults == NULL) {
        return NULL;
    } else {
        Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > > xIterator = pxResults->GetBegin();
        if (xIterator.IsValid()) {
            if (pxResults->GetSize() != 1u) {
                Asura_StringBuffer<256> xTagBuffer;
                xQuery.WriteTagsToString(xTagBuffer, &GetMetaTagLibrary());
                Asura_StringBuffer<2048> xAssertString("We have found ");
                xAssertString += pxResults->GetSize();
                xAssertString += " matches for this query, expecting at most 1.\n";
                xAssertString += "Query: ";
                xAssertString += xTagBuffer.GetString();
                xAssertString += "\nAnimations found:";
                for (; xIterator.IsValid(); xIterator.Next()) {
                    const Asura_Hierarchy_Anim &xAnimation = xIterator.GetData();
                    xAssertString.CatPrint("\n\t%s", xAnimation.GetName());
                }







                ASURA_ASSERT(false, xAssertString.GetString());
                return NULL;
            } else {
                const Asura_Hierarchy_Anim &xAnimation = xIterator.GetData();
                return &xAnimation;
            }
        } else {
            return NULL;
        }
    }
}







// match: 0x017EC040
inline const Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > *Asura_Animation_System::FindAllMatchingAnimations(const Asura_MetaTag_Query &xQuery)
{
    return s_xQueryCache.FindResources(xQuery);
}




// match: 0x00B71B40
inline Asura_Hierarchy_Skin *Asura_Animation_System::GetSkinByHash(unsigned int uHash)
{
    return s_xSkinResourceSet.GetResource(uHash);
}

extern unsigned int dvs_uRenderDebugInfoGuid;
extern int dvs_uRenderDebugInfoMarkerIndex;
extern bool dvs_bRenderFullAnimDebugInfo;
extern bool dvs_bRenderAnimControllerDebugInfo;
extern wchar_t dvs_wszRenderMarkerPointName[256];
extern float dvs_fRenderDebugInfoScreenOffset;
extern float dvs_fInterpolatedDebugInfoOffset;
extern bool dvs_bRenderBoundingSpheres;
extern bool dvs_bRenderAllBoundingSpheres;
extern bool dvs_bRenderMarkerPoints;

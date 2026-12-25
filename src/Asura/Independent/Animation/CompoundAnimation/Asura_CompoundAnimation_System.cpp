#include "Animation/CompoundAnimation/Asura_CompoundAnimation_System.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/CompoundAnimation/Asura_CompoundAnimation_HierarchyAnim.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_PlatformMaths.h"
































// data: 0x01A43780
static Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor> g_xAsura_AbstractClassFactory_Registration40;
// match: 0x00BF6F70
bool Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::OnResourceNotFound(unsigned int uTagLstHash, const Asura_Collection_Vector<unsigned int> &xSortedTagList, Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > &xResults) const
{


    Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > xItermediateResults;
    Asura_Animation_System::GetMetaTaggedResourceLibrary().FindResourcesForwarded(uTagLstHash, xSortedTagList, xItermediateResults);
    if (!xItermediateResults.GetSize()) {

        xResults.Clear();
        return false;
    }

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > > xItr(xItermediateResults.GetBegin());
         xItr.IsValid(); xItr.Next())
    {
        const Asura_Hierarchy_Anim &xHA = xItr.GetData();
        Asura_CompoundAnimation_HierarchyAnim xNewCAHA(xHA.GetHashID());
        xNewCAHA.GetMetaTagReferenceList() = xHA.GetMetaTagReferenceList();




        Asura_CompoundAnimation *pxCA = Asura_CompoundAnimation_System::CreateCompoundAnimation(xNewCAHA, xHA.GetHashID());
        ASURA_ASSERT(pxCA, "Unable to create compound anim, maybe a hash collision?");
        if (pxCA != NULL) {

            if (xResults.IsFull()) {

                xResults.Reserve(xResults.GetCapacity() + 1);
            }
            xResults.PushBack(*pxCA);

        } else {

            return false;
        }
    }
    return true;
}
// data: 0x01A43788
Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9> Asura_CompoundAnimation_System::s_xCompoundAnimations("Compound-Animations");
// data: 0x01A43FA0
Asura_MetaTaggedResource_Library<Asura_CompoundAnimation> Asura_CompoundAnimation_System::s_xMetaTaggedResourceLibrary(Asura_Animation_System::GetMetaTagLibrary(), 1024u);
// data: 0x01A44000
Asura_MetaTaggedResource_QueryCache<Asura_CompoundAnimation> Asura_CompoundAnimation_System::s_xQueryCache(Asura_CompoundAnimation_System::s_xMetaTaggedResourceLibrary, 1024u);










// match: 0x00BF72F0
// Asura_CompoundAnimation_System::Initialise
void Asura_CompoundAnimation_System::Initialise()
{





}



// match: 0x00BF7320
// Asura_CompoundAnimation_System::Reset
void Asura_CompoundAnimation_System::Reset()
{
    Asura_CompoundAnimation_System::s_xQueryCache.Clear();
}



// match: 0x00BF7370
// Asura_CompoundAnimation_System::Shutdown
void Asura_CompoundAnimation_System::Shutdown()
{

}



// match: 0x00BF73A0
// stop: relocation CRC: ucIgnore scope 14, ours 13; one more scope before the assert, no PDB block or line entry shows whose
Asura_CompoundAnimation *Asura_CompoundAnimation_System::CreateCompoundAnimation(Asura_Chunk_Stream &xStream, const unsigned int uAnimHash)
{
    Asura_AbstractClassFactory<Asura_CompoundAnimation> &xClassFactory = Asura_CompoundAnimation::GetClassFactory();
    Asura_CompoundAnimation *pxCompoundAnimation;
    if (xClassFactory.Create(xStream, pxCompoundAnimation, true)) {

        pxCompoundAnimation->SetHashID(uAnimHash);
        if (Asura_CompoundAnimation_System::s_xCompoundAnimations.AddResource(uAnimHash, *pxCompoundAnimation, true)) {




            Asura_CompoundAnimation_System::s_xMetaTaggedResourceLibrary.Register(uAnimHash, *pxCompoundAnimation);


            return pxCompoundAnimation;

        } else {

            xClassFactory.Destroy<Asura_CompoundAnimation>(pxCompoundAnimation);
            return NULL;
        }

    } else {


        ASURA_ASSERT(false, "Failed to create a compound-animation from the specified chunk-stream.");
        return NULL;
    }
}
// match: 0x00BF7570
// Asura_CompoundAnimation_System::CreateCompoundAnimation
Asura_CompoundAnimation *Asura_CompoundAnimation_System::CreateCompoundAnimation(const unsigned int uClassHash, const unsigned int uAnimHash)
{
    Asura_AbstractClassFactory<Asura_CompoundAnimation> &xClassFactory = Asura_CompoundAnimation::GetClassFactory();
    Asura_CompoundAnimation *pxNewCompoundAnimation;

    if (xClassFactory.Create(uClassHash, pxNewCompoundAnimation, true)) {

        pxNewCompoundAnimation->SetHashID(uAnimHash);
        if (Asura_CompoundAnimation_System::s_xCompoundAnimations.AddResource(uAnimHash, *pxNewCompoundAnimation, true)) {




            Asura_CompoundAnimation_System::s_xMetaTaggedResourceLibrary.Register(uAnimHash, *pxNewCompoundAnimation);


            return pxNewCompoundAnimation;

        } else {

            xClassFactory.Destroy<Asura_CompoundAnimation>(pxNewCompoundAnimation);
            return NULL;
        }

    } else {
        return NULL;
    }
}


// match: 0x00BF7690
// Asura_CompoundAnimation_System::CreateCompoundAnimation
Asura_CompoundAnimation *Asura_CompoundAnimation_System::CreateCompoundAnimation(const Asura_CompoundAnimation &xOther, const unsigned int uAnimHash)
{
    Asura_AbstractClassFactory<Asura_CompoundAnimation> &xClassFactory = Asura_CompoundAnimation::GetClassFactory();
    Asura_CompoundAnimation *pxNewCompoundAnimation;

    if (xClassFactory.Create(xOther, pxNewCompoundAnimation, true)) {

        pxNewCompoundAnimation->SetHashID(uAnimHash);
        if (Asura_CompoundAnimation_System::s_xCompoundAnimations.AddResource(uAnimHash, *pxNewCompoundAnimation, true)) {




            Asura_CompoundAnimation_System::s_xMetaTaggedResourceLibrary.Register(uAnimHash, *pxNewCompoundAnimation);


            return pxNewCompoundAnimation;

        } else {

            xClassFactory.Destroy<Asura_CompoundAnimation>(pxNewCompoundAnimation);
            return NULL;
        }

    } else {
        return NULL;
    }
}

// pdbx: globals the PDB places in Asura_CompoundAnimation_System.obj (their lines are not recorded):
//   0x01924264  const float LargeFloat;
//   0x01924268  const float Pi;
//   0x0192426C  const float fSQRT_2;
//   0x01A4377C  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Asura_CompoundAnimation_System.obj whose lines are in other files (or that have none):
//   0x00BFD1D0  Asura_Animation_System::GetMetaTagLibrary  c:\sourcecode\asura_root\asura\independent\animation\asura_animation_system.h:103
//   0x00BF7520  Asura_CompoundAnimation::SetHashID  c:\sourcecode\asura_root\asura\independent\animation\compoundanimation\asura_compoundanimation.h:62
//   0x00BF7240  Asura_CompoundAnimation::GetMetaTagReferenceList  c:\sourcecode\asura_root\asura\independent\animation\compoundanimation\asura_compoundanimation.h:84
//   0x00BF7280  Asura_CompoundAnimation_HierarchyAnim::Asura_CompoundAnimation_HierarchyAnim  c:\sourcecode\asura_root\asura\independent\animation\compoundanimation\asura_compoundanimation_hierarchyanim.h:47
//   0x00BFBC20  Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\animation\compoundanimation\asura_compoundanimation_system.h:35
//   0x00BFBD60  Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::GetClassHash  c:\sourcecode\asura_root\asura\independent\animation\compoundanimation\asura_compoundanimation_system.h:35
//   0x00BF7910  Asura_ConstReferenceWrapper<Asura_CompoundAnimation>::Asura_ConstReferenceWrapper<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:165
//   0x00BF8B10  Asura_ConstReferenceWrapper<Asura_CompoundAnimation>::Asura_ConstReferenceWrapper<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:166
//   0x00BFA3C0  Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim>::Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:166
//   0x00BF9B10  Asura_CollectionNode_HashTable<unsigned int,Asura_MetaTag>::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:315
//   0x00BF9B70  Asura_CollectionNode_HashTable<unsigned int,Asura_MetaTag>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:322
//   0x00BF8B60  Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:327
//   0x00BFAC60  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:329
//   0x00BFB290  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<unsigned int> >::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:329
//   0x00BFD510  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:370
//   0x00BFE330  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:370
//   0x00BFD3F0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::~Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:386
//   0x00BFE830  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::~Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:386
//   0x00BFDB40  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::SetNumBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:433
//   0x00BFE3C0  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::SetNumBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:433
//   0x00BF9670  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:520
//   0x00BFA600  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<unsigned int>,Asura_Default_Hash<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:520
//   0x00BF86D0  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:591
//   0x00BFDC50  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:591
//   0x00BFD5A0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:607
//   0x00BFE4D0  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:607
//   0x00BF8C10  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >,Asura_Default_Hash<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:615
//   0x00BF96E0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:615
//   0x00BF99A0  Asura_Collection_HashTable<unsigned int,Asura_MetaTag,Asura_Default_Hash<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:615
//   0x00BFB100  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:687
//   0x00BFB330  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<unsigned int>,Asura_Default_Hash<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:687
//   0x00BF9FF0  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:717
//   0x00BFE060  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::AllocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:738
//   0x00BFE5E0  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::AllocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:738
//   0x00BFDD20  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::DeallocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:759
//   0x00BFE530  Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> >::DeallocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:759
//   0x00BF9C50  Asura_Collection_HashTable<unsigned int,Asura_MetaTag,Asura_Default_Hash<unsigned int> >::Hash  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:782
//   0x00BFA8B0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >,Asura_Default_Hash<unsigned int> >::InsertReturningBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:789
//   0x00BFAD00  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<unsigned int>,Asura_Default_Hash<unsigned int> >::InsertReturningBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:789
//   0x00BFB530  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:863
//   0x00BFB680  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<unsigned int> >::Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:863
//   0x00BF7960  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00BFB8E0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00BF78C0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00BFAC10  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00BFA370  Asura_Collection_Vector<unsigned int>::GetPointerToEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:238
//   0x00BF7BC0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x00BF9CD0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x00BFD600  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x00BFD700  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Ordering>::Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x00BFB760  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:294
//   0x00BFD450  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::~Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00BFD4B0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Ordering>::~Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00BF7A20  Asura_Collection_Vector<unsigned int>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:320
//   0x00BF8D00  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:320
//   0x00BF87A0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00BFA670  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00BFD8F0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00BFD690  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00BFD790  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Ordering>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00BF8BA0  Asura_Collection_Vector<unsigned int>::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:429
//   0x00BF8E10  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00BFB9A0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00BF88C0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00BFA790  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00BFDA10  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00BF9D60  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00BFAF70  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00BFDDD0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00BFDAA0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00BF9E50  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00BFB060  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00BFDEC0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00BFDF90  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00BF97D0  Asura_CollectionHelper_Algorithms::Find<Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> >,unsigned int,Asura_MetaTaggedResource_Library_Base::MissingTagFinder>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:181
//   0x00BFB5A0  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00BFB6F0  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00BFAB90  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00BFAB20  Asura_CollectionHelper_Allocation::AllocateArray<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00BFB4C0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00BFE1E0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00BFE250  Asura_CollectionHelper_Allocation::AllocateArray<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00BFE760  Asura_CollectionHelper_Allocation::AllocateArray<Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00BFDFE0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00BFE160  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00BFE6E0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00BF8E80  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > > >::Create<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > const ,Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00BFBA10  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > >::Create<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > const ,Asura_ConstReferenceWrapper<Asura_CompoundAnimation> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00BFACB0  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > >::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:41
//   0x00BFB2E0  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<unsigned int> > >::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:41
//   0x00BF8A40  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> >::operator==  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:64
//   0x00BF9A90  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> >::operator!=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:65
//   0x00BF77B0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00BFB880  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00BF7810  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:98
//   0x00BFA410  Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:155
//   0x00BFA4C0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x00BFA470  Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x00BF7C40  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_Hierarchy_Anim> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x00BFB610  Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00BFBA90  Asura_Pair<unsigned int,Asura_Collection_Vector<unsigned int> >::Asura_Pair<unsigned int,Asura_Collection_Vector<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00BF9BD0  Asura_Pair<unsigned int,Asura_MetaTag>::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x00BF9C10  Asura_Pair<unsigned int,Asura_MetaTag>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x00BF92D0  Asura_ClassFactory_Base::Create_Internal<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:378
//   0x00BFC420  Asura_ClassFactory_Base::Create_Internal<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:415
//   0x00BF8F00  Asura_ClassFactory_Base::Create_Internal<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:448
//   0x00BFA0D0  Asura_ClassFactory_Base::Destroy_Internal<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:569
//   0x00BFBC60  Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:594
//   0x00BFC030  Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:595
//   0x00BFC220  Asura_AbstractClassFactory<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>::Asura_AbstractClassFactory<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:622
//   0x00BF89E0  Asura_AbstractClassFactory<Asura_CompoundAnimation>::Destroy<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:638
//   0x00BFBB00  Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>::Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:658
//   0x00BFC3B0  Asura_AbstractClassFactory<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>::RegisterCreation  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:690
//   0x00BF7D10  Asura_AbstractClassFactory<Asura_CompoundAnimation>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:708
//   0x00BFC280  Asura_AbstractClassFactory<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:716
//   0x00BF7CA0  Asura_AbstractClassFactory<Asura_CompoundAnimation>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:724
//   0x00BFD800  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x00BF9940  Asura_MetaTag_Library::FindMetaTag  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metatag_library.h:232
//   0x00BF8230  Asura_MetaTaggedResource_Library_Base::MissingTagFinder::MissingTagFinder  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:70
//   0x00BF98D0  Asura_MetaTaggedResource_Library_Base::MissingTagFinder::operator()  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:72
//   0x00BFBF30  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::Duplicate  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:99
//   0x00BFC1A0  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::GetClassFactory  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:99
//   0x00BFBFF0  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::~NotFoundFunctor_Base  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:102
//   0x00BFD210  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:371
//   0x00BF7D80  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::Register  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:382
//   0x00BF7B20  Asura_MetaTaggedResource_Library<Asura_Hierarchy_Anim>::FindResourcesForwarded  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:697
//   0x00BF9530  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::MetaTagsListToHash  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:758
//   0x00BF95F0  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::AddMetaTagsListToHash  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:974
//   0x00BF7860  Asura_MetaTaggedResource_QueryCache<Asura_CompoundAnimation>::Clear  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_querycache.h:76
//   0x00BFE2C0  Asura_MetaTaggedResource_QueryCache<Asura_CompoundAnimation>::Asura_MetaTaggedResource_QueryCache<Asura_CompoundAnimation>  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_querycache.h:196
//   0x00BFC6F0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:57
//   0x00BFCD40  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::~Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:63
//   0x00BF8AC0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::GetName  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:70
//   0x00BFC760  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::CreateEfficiencyReport  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:99
//   0x00BFCAE0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::Verify  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:144
//   0x00BFD0D0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::ResourceNode::~ResourceNode  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:168
//   0x00BF85D0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::GetBucketFromKey  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:190
//   0x00BFA190  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::ResourceNode::ResourceNode  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:208
//   0x00BFA1F0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::ResourceNode::Link  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:212
//   0x00BFD180  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::ResourceNode::Unlink  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:219
//   0x00BF9EF0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::LinearSearchForKeyPosition  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:226
//   0x00BF9F60  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::LinearSearchForBeforeKeyPosition  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:240
//   0x00BF8620  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::GetResource  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:263
//   0x00BF8280  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::AddResource  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:277
//   0x00BFCDB0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::DestroyResourceBank  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:498
//   0x00BFCF50  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::DestroyAllResourceBanks  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:538
//   0x00BFA520  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00BFC680  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00BFA590  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00BFD850  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
//   0x018BC610  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00BFA240  Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::`scalar deleting destructor'  (no line entries)
//   0x00BFA2B0  Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::~Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >  (no line entries)
//   0x00BFA310  Asura_Pair<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >::~Asura_Pair<Asura_MetaTag_QueryCacheKey,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Asura_CompoundAnimation> > >  (no line entries)
//   0x00BFBD00  Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::Asura_CompoundAnimation_HierarchyAnimFallBackFunctor  (no line entries)
//   0x00BFBDB0  Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::`scalar deleting destructor'  (no line entries)
//   0x00BFBE20  Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::~Asura_CompoundAnimation_HierarchyAnimFallBackFunctor  (no line entries)
//   0x00BFBE70  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::NotFoundFunctor_Base  (no line entries)
//   0x00BFBEC0  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::`scalar deleting destructor'  (no line entries)
//   0x00BFC0E0  Asura_CompoundAnimation_HierarchyAnimFallBackFunctor::Asura_CompoundAnimation_HierarchyAnimFallBackFunctor  (no line entries)
//   0x00BFC150  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::NotFoundFunctor_Base  (no line entries)
//   0x00BFC2F0  Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>::`scalar deleting destructor'  (no line entries)
//   0x00BFC360  Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>::~Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnimFallBackFunctor>  (no line entries)
//   0x00BFCCD0  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::`scalar deleting destructor'  (no line entries)
//   0x00BFD060  Asura_ResourceSet<Asura_CompoundAnimation,unsigned int,9>::ResourceNode::`scalar deleting destructor'  (no line entries)
//   0x00BFD2E0  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::`scalar deleting destructor'  (no line entries)
//   0x00BFD350  Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::~Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>  (no line entries)
//   0x00BFE7D0  Asura_MetaTaggedResource_QueryCache<Asura_CompoundAnimation>::~Asura_MetaTaggedResource_QueryCache<Asura_CompoundAnimation>  (no line entries)
//   0x00BFE890  Asura_AbstractClassFactory<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>::~Asura_AbstractClassFactory<Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base>  (no line entries)
//   0x018FB2D0  `dynamic atexit destructor for 'g_xAsura_AbstractClassFactory_Registration40''  (no line entries)
//   0x018FB320  `dynamic atexit destructor for 'Asura_CompoundAnimation_System::s_xCompoundAnimations''  (no line entries)
//   0x018FB370  `dynamic atexit destructor for 'Asura_CompoundAnimation_System::s_xMetaTaggedResourceLibrary''  (no line entries)
//   0x018FB3C0  `dynamic atexit destructor for 'Asura_CompoundAnimation_System::s_xQueryCache''  (no line entries)
//   0x018FB410  `Asura_MetaTaggedResource_Library<Asura_CompoundAnimation>::NotFoundFunctor_Base::GetClassFactory'::`2'::`dynamic atexit destructor for 'xClassFactory''  (no line entries)

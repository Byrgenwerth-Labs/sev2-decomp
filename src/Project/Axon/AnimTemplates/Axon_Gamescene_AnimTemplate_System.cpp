





















#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Timers.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_Library.h"
#include "Network/Asura_Network.h"

// data: 0x01E6AD20
Axon_Gamescene_AnimTemplate_System *Axon_Gamescene_AnimTemplate_System::s_pxThis = NULL;

// data: 0x01E6AD2C
Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *> Axon_Gamescene_AnimTemplate_System::s_xAnimTemplatePtrTree;

// data: 0x01E6AD50
Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate> Axon_Gamescene_AnimTemplate_System::s_xTemplateLibrary(Asura_Animation_System::GetMetaTagLibrary(), 128u);
// match: 0x017E0710
void Axon_Gamescene_AnimTemplate_System::Initialise()
{
    Axon_Gamescene_AnimTemplate_System::s_pxThis = Axon_Gamescene_AnimTemplate_System::Project_CreateAnimTemplateSystem();
}




// match: 0x017E0760
void Axon_Gamescene_AnimTemplate_System::Shutdown()
{
    Axon_Gamescene_AnimTemplate_System::s_xTemplateLibrary.Clear();
    Axon_Gamescene_AnimTemplate_System::s_xAnimTemplatePtrTree.Traverse(Axon_Gamescene_AnimTemplate_System::DeleteAnimTemplate);
    Axon_Gamescene_AnimTemplate_System::s_xAnimTemplatePtrTree.Reset();
    delete Axon_Gamescene_AnimTemplate_System::s_pxThis;
    Axon_Gamescene_AnimTemplate_System::s_pxThis = NULL;
}


// match: 0x017E0840
float Axon_Gamescene_AnimTemplate_System::GetTimeForAnimSequence()
{
    if (Asura_Network::IsExternalNetworkActive()) {
        return Asura_Timers::GetServerAbsoluteTime();
    } else {
        return Asura_Timers::GetLocalScaledTime();
    }
}



// match: 0x017E08A0
Axon_Gamescene_AnimTemplate *Axon_Gamescene_AnimTemplate_System::GetAnimTemplateByID(const unsigned int uUniqueID)
{
    if (uUniqueID == 0xFFFFFFFFu) {
        return NULL;
    }
    Axon_Gamescene_AnimTemplate **ppxTemplate = Axon_Gamescene_AnimTemplate_System::s_xAnimTemplatePtrTree.GetDataByHash(uUniqueID, true);
    return (ppxTemplate != NULL) ? *ppxTemplate : NULL;
}

// match: 0x017E0930
bool Axon_Gamescene_AnimTemplate_System::AddAnimTemplate(Axon_Gamescene_AnimTemplate *pxTemplate)
{
    Axon_Gamescene_AnimTemplate_System::RegisterTemplateWithResourceLibrary(*pxTemplate);
    return Axon_Gamescene_AnimTemplate_System::s_xAnimTemplatePtrTree.AddNode(pxTemplate->GetUniqueID(), pxTemplate) != NULL;
}
// match: 0x017E09F0
unsigned int Axon_Gamescene_AnimTemplate_System::FindMatchingTemplate(const Asura_MetaTag_Query &xQuery)
{
    Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > xResults;
    if (Axon_Gamescene_AnimTemplate_System::s_xTemplateLibrary.FindResources(xQuery, xResults)) {
        if (xResults.GetSize() > 1u) {
            Asura_StringBuffer<256> xTagBuffer;
            xQuery.WriteTagsToString(xTagBuffer, &Asura_Animation_System::GetMetaTagLibrary());
            Asura_StringBuffer<2048> xAssertString("We have found ");
            xAssertString += xResults.GetSize();
            xAssertString += " matches for this query, expecting at most 1.\n";
            xAssertString += "Query: ";
            xAssertString += xTagBuffer.GetString();
            xAssertString += "\nTemplates found:";
            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > xIter(xResults.GetBegin()); xIter.IsValid(); xIter.Next()) {
                const Axon_Gamescene_AnimTemplate &xResult = xIter.GetData();
                xAssertString.CatPrint("\n\t0x%08X", xResult.GetUniqueID());
            }










            ASURA_ASSERT(false, xAssertString.GetString());
        }
        const Axon_Gamescene_AnimTemplate &xResult = *xResults.GetFront();
        return xResult.GetUniqueID();
    } else {
        return 0xFFFFFFFFu;
    }
}






































































// match: 0x017E0D40
void Axon_Gamescene_AnimTemplate_System::RegisterTemplateWithResourceLibrary(const Axon_Gamescene_AnimTemplate &xTemplate)
{
    Axon_Gamescene_AnimTemplate_System::s_xTemplateLibrary.Register(xTemplate.GetUniqueID(), xTemplate);
}
// match: 0x017E0DA0
void Axon_Gamescene_AnimTemplate_System::UnregisterTemplateFromResourceLibrary(const Axon_Gamescene_AnimTemplate &xTemplate)
{
    Axon_Gamescene_AnimTemplate_System::s_xTemplateLibrary.Unregister(xTemplate.GetUniqueID());
} // pdbx: the closing brace's line entry is line 204
// match: 0x017E0E00
void Axon_Gamescene_AnimTemplate_System::DeleteAnimTemplate(unsigned int, Axon_Gamescene_AnimTemplate **ppxTemplate)
{
    delete *ppxTemplate;
    *ppxTemplate = NULL;
}

// pdbx: globals the PDB places in Axon_Gamescene_AnimTemplate_System.obj (their lines are not recorded):
//   0x01A11BB4  const float LargeFloat;
//   0x01A11BB8  const float Pi;
//   0x01A11BBC  const float fSQRT_2;
//   0x01E6AD20  Axon_Gamescene_AnimTemplate_System *Axon_Gamescene_AnimTemplate_System::s_pxThis;
//   0x01E6AD28  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Axon_Gamescene_AnimTemplate_System.obj whose lines are in other files (or that have none):
//   0x017E3AB0  Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate>::Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:165
//   0x017E5F30  Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate>::Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:166
//   0x017E13C0  Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate>::operator Axon_Gamescene_AnimTemplate const &  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:170
//   0x017E74D0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:137
//   0x017E3D50  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:315
//   0x017E3DB0  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:322
//   0x017E5FD0  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:327
//   0x017E7650  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:329
//   0x017EA6E0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:370
//   0x017EA5C0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::~Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:386
//   0x017EAAC0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::SetNumBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:433
//   0x017E4C40  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:453
//   0x017E4980  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:520
//   0x017E64C0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:549
//   0x017E4AC0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:575
//   0x017E49F0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:591
//   0x017EA770  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:607
//   0x017E4B50  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:615
//   0x017E78E0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:687
//   0x017E6600  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:717
//   0x017EAC80  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::AllocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:738
//   0x017EABD0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::DeallocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:759
//   0x017E66E0  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::Hash  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:782
//   0x017E6760  Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >::InsertReturningBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:789
//   0x017E8490  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:863
//   0x017E1200  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:162
//   0x017E3850  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x017E3910  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x017E1980  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x017E1EA0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x017E3C50  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x017E3CA0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x017E1270  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x017E8820  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x017E5E30  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x017E8860  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x017E39D0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x017E5D90  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x017E5DE0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x017E3A20  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x017E7520  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x017E7560  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetPointerToEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:238
//   0x017E75B0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x017E88A0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x017E35E0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x017E5220  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x017EA7D0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x017EA8D0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x017E9390  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:294
//   0x017E3660  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::~Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x017EA620  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::~Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x017EA680  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::~Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x017E52B0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:320
//   0x017E4CA0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x017E4F60  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x017E53C0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x017E54E0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x017EA860  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x017EA960  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x017E36C0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x017E60F0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x017E6160  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:429
//   0x017E6DA0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x017E4DC0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x017E5080  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x017E5550  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x017E6CF0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x017E5700  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:625
//   0x017E4ED0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x017E5190  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x017E5670  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x017E61D0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x017E6A40  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x017E6E10  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x017E62C0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x017E6B30  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x017E6F00  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x017E6360  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x017E6BD0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x017E6FA0  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x017E6410  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x017E6CA0  Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x017E7040  Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x017E9C50  Asura_CollectionHelper_Algorithms::SwapIteratorData<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:44
//   0x017E7BE0  Asura_CollectionHelper_Algorithms::Shift<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> *,Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x017E91A0  Asura_CollectionHelper_Algorithms::InsertionSort<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1282
//   0x017EA1B0  Asura_CollectionHelper_Algorithms::Implementation::Impl_PushHeap<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1349
//   0x017E9CB0  Asura_CollectionHelper_Algorithms::Implementation::Impl_AdjustHeap<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1378
//   0x017E9050  Asura_CollectionHelper_Algorithms::MakeHeap<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1430
//   0x017E9E90  Asura_CollectionHelper_Algorithms::PopHeap<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1476
//   0x017E9110  Asura_CollectionHelper_Algorithms::SortHeap<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1500
//   0x017E9FD0  Asura_CollectionHelper_Algorithms::Implementation::Impl_Median3<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1525
//   0x017E9A60  Asura_CollectionHelper_Algorithms::Implementation::Impl_Median<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1566
//   0x017E8A30  Asura_CollectionHelper_Algorithms::Implementation::Impl_QuickSortPartition<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1601
//   0x017E8250  Asura_CollectionHelper_Algorithms::Implementation::Impl_QuickSort<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1705
//   0x017E7860  Asura_CollectionHelper_Algorithms::Implementation::Sort<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1871
//   0x017E6460  Asura_CollectionHelper_Algorithms::Sort<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:1896
//   0x017E8500  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x017E7A70  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x017E7770  Asura_CollectionHelper_Allocation::AllocateArray<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x017E7AF0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x017E7E90  Asura_CollectionHelper_Allocation::AllocateArray<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x017EAE00  Asura_CollectionHelper_Allocation::AllocateArray<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x017E77E0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x017E7B60  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x017E7F00  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x017EAD80  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x017E69D0  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > > >::Create<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x017E5D10  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::Create<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x017E76F0  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >::Create<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>,Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x017E7E10  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::Create<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > const ,Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x017E76A0  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:41
//   0x017E3BA0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:101
//   0x017E3C00  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:108
//   0x017E5F80  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:110
//   0x017E3B00  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:164
//   0x017E75F0  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:173
//   0x017E7FE0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:198
//   0x017E57E0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_Default_Hash<unsigned int> >,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> >,Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > > >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:303
//   0x017E96D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator==  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:64
//   0x017E9750  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator!=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:65
//   0x017E12B0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x017E97D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x017E9830  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Previous  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:88
//   0x017E1310  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x017E1A40  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x017E1370  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:98
//   0x017E80D0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:155
//   0x017E8130  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:161
//   0x017E9500  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator+  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:167
//   0x017E95C0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:168
//   0x017E3CF0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x017E9900  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x017E3A60  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x017E9680  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x017E5E70  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x017E8190  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x017E5ED0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x017E81F0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x017E7200  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x017E86E0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x017E7090  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x017E8570  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x017E3730  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x017E8770  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x017E7F80  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x017E9960  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x017E87D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:264
//   0x017E3790  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x017E99C0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x017E9A10  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::Decrement  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:318
//   0x017E7290  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x017E89D0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x017E88E0  Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x017E9890  Asura_Pair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >,Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >::Asura_Pair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >,Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x017E8950  Asura_Pair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >,Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:81
//   0x017E3E10  Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x017E3E50  Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x017E8990  Asura_Pair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> >,Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering> > >::GetValue2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:86
//   0x017EA2E0  Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *>::Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:873
//   0x017E0EB0  Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *>::GetDataByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:876
//   0x017E1AA0  Asura_TemplateTree_Node<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree_Node<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:117
//   0x017E2300  Asura_TemplateTree_Node<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::UpdateBalanceFactorAndDepth  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:165
//   0x017EA340  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:258
//   0x017EAEC0  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:262
//   0x017E0F10  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Reset  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:278
//   0x017E1400  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::GetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:285
//   0x017E0F80  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::AddNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:384
//   0x017E1170  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Traverse  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:640
//   0x017E1500  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::FreeAll  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:706
//   0x017E1B20  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::FreeAllRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:734
//   0x017E1BD0  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:748
//   0x017E1740  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::TraverseRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:826
//   0x017E17F0  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::FreeDeletedNodesList  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:950
//   0x017E1EF0  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Compare  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:975
//   0x017E2460  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::RotateOnceLeft  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:995
//   0x017E2550  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::RotateOnceRight  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1013
//   0x017E2640  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::RotateTwiceLeft  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1035
//   0x017E27D0  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::RotateTwiceRight  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1060
//   0x017E1F90  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::ReBalance  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1088
//   0x017E1C90  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Insert  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1129
//   0x017E2070  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Unlink  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1204
//   0x017E18F0  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Insert  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1331
//   0x017E1E00  Asura_TemplateTree<unsigned int,Axon_Gamescene_AnimTemplate *,Asura_TemplateTree_DefaultCompareFunction>::Unlink  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:1350
//   0x017EA9D0  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x017EA110  Asura_Maths::Swap<Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering>  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2025
//   0x017E94B0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Ordering::operator<  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:159
//   0x017E58B0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData::MetaTagQueryData  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:251
//   0x017E5930  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData::Init  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:256
//   0x017E5AE0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:293
//   0x017E5B70  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData::ResetToStart  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:298
//   0x017E5BC0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData::Next  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:304
//   0x017E72F0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagQueryData::FindValidFrom  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:334
//   0x017EA3E0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:371
//   0x017E2960  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Clear  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:376
//   0x017E29C0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Register  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:382
//   0x017E2EF0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Unregister  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:452
//   0x017E3170  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::FindResources  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:493
//   0x017E4160  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Sort  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:713
//   0x017E3E90  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::Sort  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:719
//   0x017E41D0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::MetaTagsListToHash  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:758
//   0x017E4290  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::UpdateAnimationRegisterForTag  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:776
//   0x017E44C0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::AddMetaTagsListToHash  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:974
//   0x017E4540  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::RemoveMetaTagsListToHash  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:983
//   0x017E45C0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::VerifyMetaTagsListToHash  c:\sourcecode\asura_root\asura\independent\core\metaelements\asura_metataggedresource_library.h:992
//   0x017E37E0  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x017E6010  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x017E6080  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x017E16D0  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x017EAA20  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
//   0x018F7B90  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x017E09B0  Axon_Gamescene_AnimTemplate::GetUniqueID  c:\sourcecode\asura_root\project\axon\animtemplates\axon_gamescene_animtemplates.h:228
//   0x017E2E70  Axon_Gamescene_AnimTemplate::GetHashID  c:\sourcecode\asura_root\project\axon\animtemplates\axon_gamescene_animtemplates.h:229
//   0x017E2EB0  Axon_Gamescene_AnimTemplate::GetMetaTagReferenceList  c:\sourcecode\asura_root\project\axon\animtemplates\axon_gamescene_animtemplates.h:230
//   0x017E73A0  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::`scalar deleting destructor'  (no line entries)
//   0x017E7410  Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::~Asura_CollectionNode_HashTable<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  (no line entries)
//   0x017E7470  Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >::~Asura_Pair<unsigned int,Asura_Collection_Vector<Asura_ConstReferenceWrapper<Axon_Gamescene_AnimTemplate> > >  (no line entries)
//   0x017EA4B0  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::`scalar deleting destructor'  (no line entries)
//   0x017EA520  Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>::~Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate>  (no line entries)
//   0x017EAE70  Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *>::~Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *>  (no line entries)
//   0x01911E70  `dynamic atexit destructor for 'Axon_Gamescene_AnimTemplate_System::s_xAnimTemplatePtrTree''  (no line entries)
//   0x01911EC0  `dynamic atexit destructor for 'Axon_Gamescene_AnimTemplate_System::s_xTemplateLibrary''  (no line entries)

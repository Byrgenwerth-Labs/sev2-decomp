#include "Core/Events/Asura_EventContext.h"
































// match: 0x00D0F370
Asura_EventContextCollection::~Asura_EventContextCollection()
{
    Asura_EventContext::ClassFactory &xClassFactory = Asura_EventContext::GetClassFactory();
    for (ContextCollection::Iterator xIterator = m_xContextCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_EventContext *pxContext = xIterator.GetData();
        xClassFactory.Destroy(pxContext);
    }
}












// match: 0x00D0F540
Asura_EventContextCollection *Asura_EventContextCollection::Clone() const
{
    Asura_EventContextCollection *pxClone = new Asura_EventContextCollection(GetFlags());
    if (!pxClone || IsEmpty()) {
        return pxClone;
    }

    Asura_EventContext::ClassFactory &xClassFactory = Asura_EventContext::GetClassFactory();
    for (ContextCollection::ConstIterator xIterator = m_xContextCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventContext *pxContext = xIterator.GetData();
        const unsigned int uClassHash = xIterator.GetKey();







        ASURA_ASSERT(pxContext, "Null event context");
        if (!pxContext) continue;

        ASURA_ASSERT(uClassHash == pxContext->GetClassHash(), "Mismatched event context hashes.");

        Asura_EventContext *pxNewContext = NULL;
        if (xClassFactory.Create(*pxContext, pxNewContext, true)) {
            if (!pxClone->m_xContextCollection.Insert(uClassHash, pxNewContext)) {



                ASURA_ASSERT(0, "Failed to insert new event context");
                xClassFactory.Destroy(pxNewContext);
            }
        } else {


            ASURA_ASSERT(0, "Failed to create new event context");
        }
    }
    return pxClone;
}

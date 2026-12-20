#include "Core/Events/Asura_EventActions.h"
#include "Core/Asura_ClassFactory.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"

// data: 0x0193C0B4
const unsigned int Asura_EventAction_SubActionCollection::s_uChunkVersion = 2u;
























// data: 0x01B9A784
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_SubActionCollection::Cache> g_xAsura_AbstractClassFactory_Registration32;




// match: 0x00D06330
// Asura_EventAction_SubActionCollection::Cache::Cache
Asura_EventAction_SubActionCollection::Cache::Cache(const Asura_EventAction_SubActionCollection::Cache &xOther)
    : Asura_EventAction::Cache(xOther), m_xSubActionCollection()
{
    m_xSubActionCollection.Reserve(xOther.m_xSubActionCollection.GetCapacity());
    for (SubActionConstIterator xIterator = xOther.m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventAction::Cache *pxSubAction = xIterator.GetData();
        Asura_EventAction::Cache *pxNewSubAction = pxSubAction->Duplicate();
        m_xSubActionCollection.PushBack(pxNewSubAction);
    }
}












// match: 0x00D06810
// Asura_EventAction_SubActionCollection::Cache::Cache
Asura_EventAction_SubActionCollection::Cache::Cache(const Asura_EventAction_SubActionCollection &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts), m_xSubActionCollection()
{
    const Asura_Collection_Vector<Asura_EventAction *> &xCollection = xAction.GetSubActionCollection();
    m_xSubActionCollection.Reserve(xCollection.GetCapacity());
    for (Asura_EventAction_SubActionCollection::SubActionConstIterator xIterator = xCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventAction *pxSubAction = xIterator.GetData();
        const bool bCanCreate = pxSubAction->CanCreateCache(xContexts);
        if (bCanCreate) {
            Asura_EventAction::Cache *pxNewCache = pxSubAction->CreateCache(xContexts);
            m_xSubActionCollection.PushBack(pxNewCache);
        }
    }
}












// match: 0x00D06A40
// Asura_EventAction_SubActionCollection::Cache::~Cache
Asura_EventAction_SubActionCollection::Cache::~Cache()
{
    const Asura_AbstractClassFactory<Asura_EventAction::Cache> &xClassFactory = Asura_EventAction::Cache::GetClassFactory();
    for (SubActionIterator xIterator = m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_EventAction::Cache *pxSubAction = xIterator.GetData();
        xClassFactory.Destroy<Asura_EventAction::Cache>(pxSubAction);
    }
    Asura_Event_System::UnregisterActionTimer(this);
}














// match: 0x00D06B70
// Asura_EventAction_SubActionCollection::Cache::Execute
void Asura_EventAction_SubActionCollection::Cache::Execute(Asura_EventContextCollection &xContexts) const
{
    const Asura_EventAction_SubActionCollection &xAction = static_cast<const Asura_EventAction_SubActionCollection &>(GetAction());
    const float fTimeDelay = xAction.GetTimeDelay();
    if (fTimeDelay > 0.0f) {
        Asura_Event_System::RegisterActionTimer(fTimeDelay, this, xContexts);
        return;
    }
    OnTimerExpired(xContexts);
}













// match: 0x00D06CB0
// Asura_EventAction_SubActionCollection::Cache::OnTimerExpired
void Asura_EventAction_SubActionCollection::Cache::OnTimerExpired(Asura_EventContextCollection &xContexts) const
{
    for (SubActionConstIterator xIterator = m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventAction::Cache *pxCache = xIterator.GetData();
        if (pxCache != NULL) {
            pxCache->Execute(xContexts);
        }
    }
}

// data: 0x01B9A788
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_SubActionCollection> g_xAsura_AbstractClassFactory_Registration176;





























// match: 0x00D06DB0
// Asura_EventAction_SubActionCollection::Asura_EventAction_SubActionCollection
Asura_EventAction_SubActionCollection::Asura_EventAction_SubActionCollection(const Asura_EventAction_SubActionCollection &xOther)
    : Asura_EventAction(xOther), m_xSubActionCollection()
{
    m_fTimeDelay = xOther.GetTimeDelay();
    m_xSubActionCollection.Reserve(xOther.m_xSubActionCollection.GetCapacity());
    for (SubActionConstIterator xIterator = xOther.m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventAction *pxOtherSubAction = xIterator.GetData();
        Asura_EventAction *pxNewSubAction = pxOtherSubAction->Duplicate();
        m_xSubActionCollection.PushBack(pxNewSubAction);
    }
}










// match: 0x00D07300
// Asura_EventAction_SubActionCollection::~Asura_EventAction_SubActionCollection
Asura_EventAction_SubActionCollection::~Asura_EventAction_SubActionCollection()
{
    Clear();
}








// match: 0x00D07380
// Asura_EventAction_SubActionCollection::operator=
Asura_EventAction_SubActionCollection &Asura_EventAction_SubActionCollection::operator=(const Asura_EventAction_SubActionCollection &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_fTimeDelay = xOther.GetTimeDelay();
    Clear();
    m_xSubActionCollection.Reserve(xOther.m_xSubActionCollection.GetCapacity());
    for (SubActionConstIterator xIterator = xOther.m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventAction *pxOtherSubAction = xIterator.GetData();
        Asura_EventAction *pxNewSubAction = pxOtherSubAction->Duplicate();
        m_xSubActionCollection.PushBack(pxNewSubAction);
    }
    return *this;
}














// match: 0x00D07510
// Asura_EventAction_SubActionCollection::CanCreateCache
bool Asura_EventAction_SubActionCollection::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{
    for (SubActionConstIterator xIterator = m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_EventAction *pxAction = xIterator.GetData();
        if (pxAction != NULL && pxAction->CanCreateCache(xContexts)) {
            return true;
        }
    }
    return false;
}






































// match: 0x00D07620
// stop: incomplete: needs Asura_CollectionHelper_Serialisation::ReadFromChunkStream definition (static inline)
// Asura_EventAction_SubActionCollection::ReadFromChunkStream
bool Asura_EventAction_SubActionCollection::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion) {
    case 1u:
        {
            m_fTimeDelay = 0.0f;
            const Asura_AbstractClassFactory<Asura_EventAction> &xClassFactory = Asura_EventAction::GetClassFactory();
            return Asura_CollectionHelper_Serialisation::ReadFromChunkStream<SubActionCollection, Asura_EventAction>(xClassFactory, m_xSubActionCollection, xStream);
        }
    case 2u:
        {
            xStream >> m_fTimeDelay;
            const Asura_AbstractClassFactory<Asura_EventAction> &xClassFactory = Asura_EventAction::GetClassFactory();
            return Asura_CollectionHelper_Serialisation::ReadFromChunkStream<SubActionCollection, Asura_EventAction>(xClassFactory, m_xSubActionCollection, xStream);
        }
    default:











        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_SubActionCollection\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
}








// match: 0x00D077E0
// stop: incomplete: needs Asura_CollectionHelper_Serialisation::WriteToChunkStream definition (static inline)
// Asura_EventAction_SubActionCollection::WriteToChunkStream
bool Asura_EventAction_SubActionCollection::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const Asura_AbstractClassFactory<Asura_EventAction> &xClassFactory = Asura_EventAction::GetClassFactory();
    xStream << s_uChunkVersion;
    xStream << m_fTimeDelay;
    return Asura_CollectionHelper_Serialisation::WriteToChunkStream<SubActionCollection, Asura_EventAction>(xClassFactory, m_xSubActionCollection, xStream);
}













// match: 0x00D07880
// Asura_EventAction_SubActionCollection::Clear
void Asura_EventAction_SubActionCollection::Clear()
{
    const Asura_AbstractClassFactory<Asura_EventAction> &xClassFactory = Asura_EventAction::GetClassFactory();
    for (SubActionIterator xIterator = m_xSubActionCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_EventAction *pxSubAction = xIterator.GetData();
        xClassFactory.Destroy<Asura_EventAction>(pxSubAction);
    }
    m_xSubActionCollection.Clear();
}

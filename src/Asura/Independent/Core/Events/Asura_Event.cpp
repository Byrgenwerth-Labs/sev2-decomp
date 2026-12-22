#include "Core/Events/Asura_Event.h"
#include "Core/Events/Asura_EventContext.h"
#include "Core/Asura_MemPool.h"
#include "Core/Asura_Timers.h"
#include "Collections/Asura_Collection_Map.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x0193BE30
const unsigned int Asura_Event::s_uChunkVersion = 1u;

// data: 0x01B9A6A8
static Asura_ConcreteClassFactory_CreationFunctor<Asura_Event::Cache> g_xAsura_ConcreteClassFactory_Registration34;

// match: 0x00CFF590
Asura_Event::Cache::Cache(const Asura_Event &xEvent, const Asura_EventContextCollection &xContexts)
{
    const Asura_EventCondition *pxCondition = xEvent.GetCondition();
    const Asura_EventAction *pxAction = xEvent.GetAction();

    if (pxCondition == NULL) {
        m_pxCondition = NULL;
    } else {
        m_pxCondition = pxCondition->CreateCache(xContexts);
    }

    if (pxAction == NULL) {
        m_pxAction = NULL;
    } else {
        m_pxAction = pxAction->CreateCache(xContexts);
    }
}

// match: 0x00CFF700
Asura_Event::Cache::Cache(const Asura_Event::Cache &xOther)
    : m_pxCondition((xOther.m_pxCondition == NULL) ? NULL : xOther.m_pxCondition->Duplicate())
    , m_pxAction((xOther.m_pxAction == NULL) ? NULL : xOther.m_pxAction->Duplicate())
{
}

// match: 0x00CFF7F0
Asura_Event::Cache::~Cache()
{
    delete m_pxCondition;
    delete m_pxAction;
}































































// match: 0x00CFF900
bool Asura_Event::Cache::Handle(Asura_EventContextCollection &xContexts) const
{
    if (m_pxAction == NULL) {

        ASURA_ASSERT(false, "No action set for this event - nothing to do even if the condition is met.");
        return false;
    } else {
        const bool bSuccess = (m_pxCondition == NULL) ? true : m_pxCondition->IsConditionMet(xContexts);
        if (bSuccess) {
            m_pxAction->Execute(xContexts);
            return true;
        } else {
            return false;
        }
    }
}

// data: 0x01B9A6AC
static Asura_ConcreteClassFactory_CreationFunctor<Asura_Event> g_xAsura_ConcreteClassFactory_Registration151;

// match: 0x00CFFA50
Asura_Event::Asura_Event()
    : m_pxCondition(NULL)
    , m_pxAction(NULL)
{
}

// match: 0x00CFFAA0
Asura_Event::Asura_Event(const Asura_Event &xOther)
    : m_pxCondition((xOther.m_pxCondition == NULL) ? NULL : xOther.m_pxCondition->Duplicate())
    , m_pxAction((xOther.m_pxAction == NULL) ? NULL : xOther.m_pxAction->Duplicate())
{
}

// match: 0x00CFFB90
Asura_Event::Asura_Event(Asura_Chunk_Stream &xStream)
    : m_pxCondition(NULL)
    , m_pxAction(NULL)
{
    ReadFromChunkStream(xStream);
}

// match: 0x00CFFC10
Asura_Event::~Asura_Event()
{
    Asura_EventCondition::GetClassFactory().Destroy(m_pxCondition);
    Asura_EventAction::GetClassFactory().Destroy(m_pxAction);
}

// match: 0x00CFFD80
Asura_Event &Asura_Event::operator=(const Asura_Event &xOther)
{
    Asura_EventCondition::GetClassFactory().Destroy(m_pxCondition);
    Asura_EventAction::GetClassFactory().Destroy(m_pxAction);

    m_pxCondition = (xOther.m_pxCondition == NULL) ? NULL : xOther.m_pxCondition->Duplicate();
    m_pxAction = (xOther.m_pxAction == NULL) ? NULL : xOther.m_pxAction->Duplicate();
    return *this;
}








































































// match: 0x00CFFEA0
bool Asura_Event::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{
    const bool bCanCreateCondition = (m_pxCondition == NULL) || m_pxCondition->CanCreateCache(xContexts);
    const bool bCanCreateAction = (m_pxAction == NULL) || m_pxAction->CanCreateCache(xContexts);


    ASURA_ASSERT((bCanCreateCondition || !bCanCreateAction), "Mismatch between results from \"CanCreateCache()\" function for conditions and actions within event");
    return (bCanCreateCondition && bCanCreateAction);
}








// match: 0x00D00040
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Event::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{



    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion) {
    case 1:
        {


            const Asura_AbstractClassFactory<Asura_EventCondition> &xConditionClassFactory = Asura_EventCondition::GetClassFactory();
            const Asura_AbstractClassFactory<Asura_EventAction> &xActionClassFactory = Asura_EventAction::GetClassFactory();


            delete m_pxCondition;
            delete m_pxAction;


            xConditionClassFactory.Create(xStream, m_pxCondition, true);
            xActionClassFactory.Create(xStream, m_pxAction, true);
            return true;
        }
    default:
        {
            ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_Event\" (found %d, current %d).", uVersion, s_uChunkVersion);
            return false;
        }
    }
}

// match: 0x00D00290
bool Asura_Event::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_AbstractClassFactory<Asura_EventCondition> &xConditionClassFactory = Asura_EventCondition::GetClassFactory();
    Asura_AbstractClassFactory<Asura_EventAction> &xActionClassFactory = Asura_EventAction::GetClassFactory();
    xStream << s_uChunkVersion;
    xConditionClassFactory.WriteToChunkStream(xStream, m_pxCondition);
    xActionClassFactory.WriteToChunkStream(xStream, m_pxAction);
    return true;
}

// match: 0x00D00330
Asura_EventAction_CacheIdentifier::Asura_EventAction_CacheIdentifier(const Asura_EventAction::Cache *pxActionCache, const int iContextHandle)
    : m_pxCache(pxActionCache)
    , m_iContextHandle(iContextHandle)
{
}

// match: 0x00D00380
Asura_EventAction_CacheIdentifier::Asura_EventAction_CacheIdentifier(const Asura_EventAction_CacheIdentifier &xOther)
{
    operator=(xOther);
}

// match: 0x00D003E0
Asura_EventAction_CacheIdentifier &Asura_EventAction_CacheIdentifier::operator=(const Asura_EventAction_CacheIdentifier &xOther)
{
    m_pxCache = xOther.m_pxCache;
    m_iContextHandle = xOther.m_iContextHandle;
    return *this;
}

// match: 0x00D00440
Asura_EventAction_CacheIdentifier::~Asura_EventAction_CacheIdentifier()
{
}

// data: 0x01B9A6B0
Asura_Collection_MultiMap<float, Asura_EventAction_CacheIdentifier> Asura_Event_System::s_xEventActionTimers(512);

// data: 0x01B9A6C8
Asura_TrackingHandlePool<Asura_EventContextCollection *> Asura_Event_System::s_xClonedEventContextPool(32, 0);

// match: 0x00D00480
void Asura_Event_System::Initialise()
{
}

// match: 0x00D004B0
void Asura_Event_System::Reset()
{
    s_xEventActionTimers.Clear();
    ResetClonedEventContextPool();
}

// match: 0x00D00510
void Asura_Event_System::Shutdown()
{
    s_xEventActionTimers.Clear();
    ResetClonedEventContextPool();
}

// match: 0x00D00570
void Asura_Event_System::ResetClonedEventContextPool()
{
    Asura_TrackingHandlePool_Iterator<Asura_EventContextCollection *> xIterator = s_xClonedEventContextPool.GetIterator();
    for (xIterator.Begin(); !xIterator.End(); xIterator.Next()) {
        Asura_EventContextCollection **ppxContext = xIterator.GetCurrent();
        if (ppxContext != NULL && *ppxContext != NULL) {
            delete *ppxContext;
            *ppxContext = NULL;
        }
    }
    s_xClonedEventContextPool.Reset();
}

// match: 0x00D00720
void Asura_Event_System::DeleteClonedEventContext(const int iContextHandle)
{
    Asura_EventContextCollection **ppxContext = s_xClonedEventContextPool.GetPointer(iContextHandle);
    if (ppxContext != NULL) {
        delete *ppxContext;
        *ppxContext = NULL;
    }
    s_xClonedEventContextPool.Deallocate(iContextHandle);
}

// match: 0x00D007F0
void Asura_Event_System::Update()
{
    UpdateTimers();
}


















































// match: 0x00D00840
bool Asura_Event_System::RegisterActionTimer(const float fDuration, const Asura_EventAction::Cache *const pxActionCache, const Asura_EventContextCollection &xContexts)
{
    const float fCurrentTime = Asura_Timers::GetLocalScaledTime();
    const float fEndTime = fCurrentTime + fDuration;


    const int iNewHandle = s_xClonedEventContextPool.Allocate();
    Asura_EventContextCollection **ppxContext = s_xClonedEventContextPool.GetPointer(iNewHandle);
    if (ppxContext == NULL) {

        ASURA_ASSERT(0, "Failed to allocate new event context pointer in mempool.");
        return false;
    }
    *ppxContext = xContexts.Clone();
    Asura_EventAction_CacheIdentifier xIdentifier(pxActionCache, iNewHandle);
    return s_xEventActionTimers.Insert(fEndTime, xIdentifier);
}

// match: 0x00D009D0
bool Asura_Event_System::UnregisterActionTimer(const Asura_EventAction::Cache *const pxActionCache)
{
    bool bRemoved = false;
    EventActionTimerCollection::Iterator xIterator = s_xEventActionTimers.GetBegin();
    while (xIterator.IsIterating()) {
        const Asura_EventAction_CacheIdentifier &xData = xIterator.GetData();
        if (xData.GetCache() == pxActionCache) {
            DeleteClonedEventContext(xData.GetContextHandle());
            s_xEventActionTimers.Erase(xIterator);
            bRemoved = true;
        } else {
            xIterator.Next();
        }
    }
    return bRemoved;
}





















// match: 0x00D00B60
void Asura_Event_System::UpdateTimers()
{
    const float fCurrentTime = Asura_Timers::GetLocalScaledTime();
    EventActionTimerCollection::Iterator xIterator = s_xEventActionTimers.GetBegin();


    while (xIterator.IsIterating() && fCurrentTime >= xIterator.GetKey()) {

        const Asura_EventAction_CacheIdentifier &xIdentifier = xIterator.GetData();

        const Asura_EventAction::Cache *pxCache = xIdentifier.GetCache();
        const int iContextHandle = xIdentifier.GetContextHandle();
        Asura_EventContextCollection **ppxContext = s_xClonedEventContextPool.GetPointer(iContextHandle);

        ASURA_ASSERT(pxCache && ppxContext && *ppxContext, "Couldn't find cache or context!");
        if (pxCache != NULL && ppxContext != NULL && *ppxContext != NULL) {
            pxCache->OnTimerExpired(**ppxContext);
        }
        DeleteClonedEventContext(iContextHandle);
        s_xEventActionTimers.Erase(xIterator);
    }
}

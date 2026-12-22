#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Core/Asura_Maths.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ContainerEventContext.h"
#include "Rendering/Asura_Primitive_Render.h"


















// data: 0x01BA607B
Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Collection> xSCICollection(false); // dynamic initializer 0x018C5070
// data: 0x01BA6080
Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Health> xSCIHealth(false); // dynamic initializer 0x018C50C0
// data: 0x01BA6081
Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Mesh> xSCIMesh(false); // dynamic initializer 0x018C5110
// data: 0x01BA6082
Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_TwoBodyConstraint> xSCITwoBody(false); // dynamic initializer 0x018C5160
// data: 0x01BA6083
Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_OneBodyConstraint> xSCIOneBody(false); // dynamic initializer 0x018C51B0
// data: 0x01BA6084
Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_WaypointBlocker> xSCIWaypointBlocker(false); // dynamic initializer 0x018C5200













// match: 0x00F15890
// Asura_ServerContainerInstance::Asura_ServerContainerInstance
Asura_ServerContainerInstance::Asura_ServerContainerInstance(const Asura_Container &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    : Asura_ContainerInstance(xContainer, 0u), m_pxParentCollection(NULL), m_xInterface(xInterface), m_uOwnerGuid(999u)
{
    m_fLastActivationTime = Asura_Timers::GetLocalScaledTime();
}

// match: 0x00F15EA0
Asura_ServerContainerInstance::~Asura_ServerContainerInstance() {

    const bool bWasBlocked = GetFlag(4u);
    if (bWasBlocked) {


        BlockLink(false);
    }
}



// match: 0x00F15F20
// Asura_ServerContainerInstance::BlockLink
void Asura_ServerContainerInstance::BlockLink(bool bBlock)
{
    if (!m_xContainer.ShouldBlockWaypointLinks() && !m_xContainer.ShouldBlockWaypointLinksAtRuntime())
    {
        return;
    }

    Asura_ServerEntity_Container *pxServer = Asura_ServerEntity_Container::FindEntityIncludingDestroyed(GetOwnerGuid());
    ASURA_ASSERT(pxServer, "Null server entity pointer");
    if (pxServer == NULL) return;

    if (bBlock && !pxServer->IsEntityActive())
    {

        return;
    }

    if (pxServer->BlockLinkForInstance(GetUniqueID(), m_xContainer, bBlock))
    {

        if (bBlock)
        {
            m_uInstanceFlags = m_uInstanceFlags | 4;
        }
        else
        {
            m_uInstanceFlags = m_uInstanceFlags & 0xFFFFFFFB;
        }
    }
}

// match: 0x00F16130
void Asura_ServerContainerInstance::BlockLinkAtRuntime(bool bBlock) {

    if (m_xContainer.ShouldBlockWaypointLinksAtRuntime()) {


        BlockLink(bBlock);

    }
}



// match: 0x00F161C0
// Asura_ServerContainerInstance::Initialise
void Asura_ServerContainerInstance::Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData)
{
    m_pxParentCollection = pxParentCollection;
    m_uOwnerGuid = xData.GetOwnerGuid();
}




// match: 0x00F16270
void Asura_ServerContainerInstance::FillForcedOffInstanceParam(Asura_Container_Create_Stream &xStream) const
{
    if (GetFlag(2u))
    {
        Asura_Container_ForcedOffInstanceParam xParam;
        xParam.m_uUniqueID = m_uUniqueID;
        xStream << xParam;
    }
}










// match: 0x00F16330
// Asura_ServerContainerInstance::ReadAllData
void Asura_ServerContainerInstance::ReadAllData(Asura_Chunk_Stream &xStream, Asura_ServerContainerInstance *pxInstance, Asura_ServerEntity_Container &xServerEntity)
{
    int iVersion = 0;
    xStream >> iVersion;

    if (iVersion == 0)
    {

        return;
    }

    if (iVersion < 0 || iVersion > 1)
    {
        ASURA_ASSERTF(0, "Invalid version (%d) for server container instance data header", iVersion);
        return;
    }

    if (pxInstance == NULL)
    {
        Asura_ServerContainerInstance::SkipAllData(xStream, iVersion);
        return;
    }

    while (true)
    {

        if (xStream.PeekInt() == -1)
        {
            int iTerminator;
            xStream >> iTerminator;
            return;
        }


        unsigned short usSize = 0;
        xStream >> usSize;

        unsigned short usVersion = 0;
        xStream >> usVersion;

        unsigned int uUniqueID = 0u;
        xStream >> uUniqueID;

        unsigned int uHash = 0u;
        xStream >> uHash;

        unsigned int uClass = 0u;
        xStream >> uClass;

        Asura_ServerContainerInstance *pxFound = pxInstance->FindFromUniqueID_Safe(uUniqueID, uHash, uClass);
        ASURA_ASSERT(pxFound, "Server instance not found.");
        if (pxFound != NULL)
        {


            pxFound->ReadFromChunkStream(xStream, usVersion, xServerEntity);
        }
        else
        {

            const unsigned int uBytesToSkip = usSize;
            const unsigned int uSkipped = xStream.Skip(uBytesToSkip);

            if (uBytesToSkip != uSkipped)
            {
                ASURA_ASSERT(0, "Error: Unexpectedly reached end of chunkstream.");
                return;
            }
        }
    }
}


// match: 0x00F16730
// Asura_ServerContainerInstance::SkipAllData
void Asura_ServerContainerInstance::SkipAllData(Asura_Chunk_Stream &xStream, int iVersion)
{
    int iTerminator;
    while ((1 & 1) != 0) {

        if (xStream.PeekInt() == -1) {


            xStream >> iTerminator;
            return;
        }


        const unsigned int uBytesToSkip = Asura_ServerContainerInstance::SkipHeader(xStream);


        const unsigned int uSkipped = xStream.Skip(uBytesToSkip);

        if (uBytesToSkip != uSkipped) {

            ASURA_ASSERT(0, "Error: Unexpectedly reached end of chunkstream.");
            return;
        }
    }
}



// match: 0x00F168A0
// Asura_ServerContainerInstance::WriteAllData
void Asura_ServerContainerInstance::WriteAllData(Asura_Chunk_Stream &xStream, Asura_ServerContainerInstance *pxInstance)
{
    int iZero;
    if (pxInstance == NULL) {

        iZero = 0;
        xStream << iZero;
        return;
    }


    xStream << 1;


    pxInstance->WriteToChunkStream(xStream);


    xStream << -1;
}



// match: 0x00F16940
// Asura_ServerContainerInstance::Traverse
void Asura_ServerContainerInstance::Traverse(Asura_Container_ServerFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags)
{
    xFunctor.Process(this);
}
// match: 0x00F169B0
// Asura_ServerContainerInstance::Traverse
void Asura_ServerContainerInstance::Traverse(Asura_Container_ServerFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const
{
    xFunctor.Process(this);
}



// match: 0x00F16A20
// Asura_ServerContainerInstance::WriteHeader
void Asura_ServerContainerInstance::WriteHeader(Asura_Chunk_Stream &xStream, unsigned int uSize, unsigned short usVersion) const
{
    const unsigned short usSize = static_cast<unsigned short>(uSize);

    xStream << usSize;
    xStream << usVersion;

    const unsigned int uUniqueID = m_uUniqueID;
    xStream << uUniqueID;
    xStream << GetContainerHash();
    xStream << GetClassification();
}



// match: 0x00F16AE0
// Asura_ServerContainerInstance::SkipHeader
unsigned int Asura_ServerContainerInstance::SkipHeader(Asura_Chunk_Stream &xStream)
{
    unsigned short usSize = 0;
    unsigned short usDummy;
    unsigned int uDummy;
    xStream >> usSize;
    xStream >> usDummy;


    xStream >> uDummy;
    xStream >> uDummy;
    xStream >> uDummy;

    return usSize;
}


// match: 0x00F16BF0
// Asura_ServerContainerInstance::GetContainerHash
unsigned int Asura_ServerContainerInstance::GetContainerHash() const
{
    return m_xContainer.GetHash();
}


// match: 0x00F16C50
// Asura_ServerContainerInstance::GetClassification
unsigned int Asura_ServerContainerInstance::GetClassification() const
{
    return m_xContainer.GetClassification();
}





// match: 0x00F16CB0
Asura_ServerContainerInstance_Collection *Asura_ServerContainerInstance::FindFromUniqueID_CollectionOrParent(unsigned int uUniqueID)
{
    const unsigned int uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uUniqueID);
    if (uChildNum == 0xFFFFFFFFu)
    {

        return FindFromUniqueID_Collection(uUniqueID);
    }


    const unsigned int uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    Asura_ServerContainerInstance_Collection *pxParent = FindFromUniqueID_Collection(uParentUniqueID);
    if (pxParent != NULL)
    {


        Asura_ServerContainerInstance *const pxChild = pxParent->GetChild(uChildNum);
        if (pxChild != NULL && pxChild->GetClassification() == AsuraContainerClass_Collection)
        {

            return static_cast<Asura_ServerContainerInstance_Collection *>(pxChild);
        }
    }


    return pxParent;
}


// match: 0x00F16E30
// Asura_ServerContainerInstance::PreStateChange
void Asura_ServerContainerInstance::PreStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor)
{
    if (pxFunctor != NULL) {

        pxFunctor->Process(this);
    }
}




// match: 0x00F16EA0
bool Asura_ServerContainerInstance::ChangeState(const Asura_Container_InputState &xInputState, Asura_Container_ServerFunctor_NonConst *pxFunctor)
{

    if (m_xContainer.ShouldBlockWaypointLinks() || m_xContainer.ShouldBlockWaypointLinksAtRuntime())
    {
        const bool bWasBlocked = GetFlag(4u);
        const bool bShouldBlock = !xInputState.IsOff();

        if (bWasBlocked != bShouldBlock)
        {

            BlockLink(bShouldBlock);
        }
    }


    const bool bWasOff = (m_uInstanceFlags & 1) != 0;
    const bool bIsOff = xInputState.IsOff();

    if (bIsOff)
    {
        m_uInstanceFlags = m_uInstanceFlags | 1;
    }
    else
    {
        m_uInstanceFlags = m_uInstanceFlags & 0xFFFFFFFE;

        if (bWasOff)
        {
            m_fLastActivationTime = Asura_Timers::GetLocalScaledTime();
        }
    }

    if (pxFunctor != NULL)
    {
        pxFunctor->Process(this);
    }

    return bWasOff != bIsOff;
}


// match: 0x00F17040
// Asura_ServerContainerInstance::PostStateChange
void Asura_ServerContainerInstance::PostStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor)
{
    if (pxFunctor != NULL) {

        pxFunctor->Process(this);
    }
}




// match: 0x00F170B0
const Asura_Container_InputState &Asura_ServerContainerInstance::GetInputState() const
{
    if (m_uInstanceFlags & 1) return Asura_Container_InputState::Off();



    return Asura_Container_InputState::On();
}









// match: 0x00F17120
// Asura_ServerContainerInstance::FindFromUniqueID_Safe
Asura_ServerContainerInstance *Asura_ServerContainerInstance::FindFromUniqueID_Safe(unsigned int uUniqueID, unsigned int uHash, unsigned int uClass)
{
    Asura_ServerContainerInstance *pxInstance;
    pxInstance = FindFromUniqueID(uUniqueID);
    if (pxInstance != NULL) {
        if (uHash == pxInstance->GetContainerHash()) {
            if (uClass == pxInstance->GetClassification()) {
                return pxInstance;
            }
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 484


// match: 0x00F171B0
// Asura_ServerContainerInstance::ForceOff
bool Asura_ServerContainerInstance::ForceOff()
{
    if (GetFlag(2u)) {

        return false;
    }

    SetFlag(2u);


    const unsigned int uOffStateHash = Asura_ContainerState::GetOffStateHash();
    Asura_Container_InputState xInputState;
    xInputState.SetSingleInputState(uOffStateHash);
    ChangeState(xInputState, NULL);

    return true;
}




// match: 0x00F1FBE0
template <class T>
T *Asura_Container_Cast(Asura_ServerContainerInstance *pxInstance)
{
    if (pxInstance != NULL && pxInstance->GetClassification() == T::ContainerType::s_uClassification)
    {
        return static_cast<T *>(pxInstance);
    }
    return NULL;

}













// match: 0x00F172C0
Asura_ServerContainerInstance_Mesh *Asura_ServerContainerInstance::FindFromUniqueID_Mesh(unsigned int uUniqueID)
{
    return Asura_Container_Cast<Asura_ServerContainerInstance_Mesh>(FindFromUniqueID(uUniqueID));
}




// match: 0x00F17330
Asura_ServerContainerInstance_Collection *Asura_ServerContainerInstance::FindFromUniqueID_Collection(unsigned int uUniqueID)
{
    return Asura_Container_Cast<Asura_ServerContainerInstance_Collection>(FindFromUniqueID(uUniqueID));
}









// match: 0x00F173A0
Asura_ServerContainerInstance_Collection::Asura_ServerContainerInstance_Collection(const Asura_Container_Collection &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    : Asura_ServerContainerInstance(xContainer, xInterface, pxParent), m_xChildCollection(xContainer.GetNumChildren()), m_pxPosOrientData(NULL), m_pxSharedMeshCachedData(NULL)
{
    m_xInputState.Reset();

    for (unsigned int u = 0u; u < xContainer.GetNumChildren(); u++)
    {
        const unsigned int uChildContainerHash = xContainer.GetChildContainerHash(u);

        m_xChildCollection.PushBack(Asura_Container_System::CreateServerInstance(uChildContainerHash, xInterface, pxParent));
    }


    RefreshTraversalFlags();
}

// match: 0x00F17640
Asura_ServerContainerInstance_Collection::~Asura_ServerContainerInstance_Collection() {
    DeleteAllChildren();
    DeleteAllEvents();
    delete m_pxPosOrientData;
    delete m_pxSharedMeshCachedData;
} // pdbx: the closing brace's line entry is line 581



// match: 0x00F17720
// Asura_ServerContainerInstance_Collection::Initialise
void Asura_ServerContainerInstance_Collection::Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData)
{
    unsigned int uIndex = 0u;

    Asura_ServerContainerInstance::Initialise(pxParentCollection, xData);


    if (GetContainer().HasMeshOnAnimFinishEvent()) {

        SetFlag(0x80000);


    } else if (m_pxParentCollection != NULL && m_pxParentCollection->GetFlag(0x80000)) {

        SetFlag(0x80000);
    }


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next(), uIndex++) {

        Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL) {

            const unsigned int uNextID = Asura_Container_UID_Helper::GetUniqueIDForChild(m_uUniqueID, uIndex);

            ASURA_ASSERTF(uNextID != uASURA_CONTAINER_UNIQUE_ID_INVALID, "Invalid Unique ID generated for server container instance (0x%08x).", GetContainerHash());

            pxChild->SetUniqueID(uNextID);
            pxChild->Initialise(this, xData);
        }
    }

    const Asura_Container_Collection &xContainerCollection = GetContainer();
    const Asura_Collection_Vector<Asura_Event> &xEventCollection = xContainerCollection.GetEventCollection();


    DeleteAllEvents();

    if (!xEventCollection.IsEmpty()) {

        Asura_EventContextCollection xContexts(1u);


        m_xEventCacheCollection.Reserve(xEventCollection.GetSize());


        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Event> > xIterator = xEventCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

            const Asura_Event &xEvent = xIterator.GetData();

            if (xEvent.CanCreateCache(xContexts)) {

                Asura_Event::Cache *pxNewCache = xEvent.CreateCache(xContexts);

                m_xEventCacheCollection.PushBack(pxNewCache);
            }
        }
    }


    RefreshTraversalFlags();
}


// match: 0x00F17AB0
// Asura_ServerContainerInstance_Collection::PreStateChange
void Asura_ServerContainerInstance_Collection::PreStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor)
{
    Asura_ServerContainerInstance::PreStateChange(pxFunctor);

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL) {

            pxChild->PreStateChange(pxFunctor);
        }
    }
}




// match: 0x00F17BC0
// Asura_ServerContainerInstance_Collection::ChangeState
bool Asura_ServerContainerInstance_Collection::ChangeState(const Asura_Container_InputState &xInputState, Asura_Container_ServerFunctor_NonConst *pxFunctor)
{



    bool bStateChanged = Asura_Container_InputStateWithOverride::ChangeState(m_xInputState, m_xStateOverrideFlags, xInputState);
    if (Asura_ServerContainerInstance::ChangeState(m_xInputState, pxFunctor))
    {
        bStateChanged = true;
    }

    const Asura_Container_Collection &xCollection = GetContainer();

    ASURA_ASSERT(xCollection.GetNumInputs() == xInputState.GetNumInputs(), "Mismatch in number of state inputs");


    const Asura_ServerContainerInstance_Health *const pxHealth = FindHealth(false);
    const float fHealthPercent = pxHealth ? pxHealth->GetHealthPercent() : 100.0f;
    unsigned int uIndex = 0u;


    Asura_Container_OutputState xOutputState;
    xCollection.ConvertState(m_xInputState, fHealthPercent, xOutputState);

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next(), uIndex++)
    {
        Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL)
        {
            const unsigned int uChildContainerHash = xCollection.GetChildContainerHash(uIndex);
            Asura_Container_InputState xChildInputState;

            xOutputState.GetChildInputState(uChildContainerHash, xChildInputState);

            if (pxChild->ChangeState(xChildInputState, pxFunctor))
            {
                bStateChanged = true;
            }
        }
    }


    RefreshTraversalFlags();



    if (bStateChanged)
    {
        m_xInterface.RegisterForHandleEvents(*this, true, true);
    }

    return bStateChanged;
}


// match: 0x00F17F30
// Asura_ServerContainerInstance_Collection::PostStateChange
void Asura_ServerContainerInstance_Collection::PostStateChange(Asura_Container_ServerFunctor_NonConst *pxFunctor)
{
    Asura_ServerContainerInstance::PostStateChange(pxFunctor);

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL) {

            pxChild->PostStateChange(pxFunctor);
        }
    }
}




// match: 0x00F18040
void Asura_ServerContainerInstance_Collection::SetInputStateOverride(const Asura_Container_InputStateWithOverride &xNewInputState)
{

    m_xInputState = xNewInputState.GetState();
    m_xStateOverrideFlags = xNewInputState.GetFlags();
}



// match: 0x00F180C0
// Asura_ServerContainerInstance_Collection::FindFromUniqueID_Internal
Asura_ServerContainerInstance *Asura_ServerContainerInstance_Collection::FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID)
{
    if (xRelativeUID.IsInvalid()) return NULL;
    if (xRelativeUID.IsThisNode()) return this;

    const unsigned int uChild = xRelativeUID.GetNextChildIndex();
    if (!m_xChildCollection.IsIndexValid(uChild)) {

        ASURA_ASSERT(0, "Invalid child ID");
        return NULL;
    }

    if (m_xChildCollection[uChild] != NULL) {

        Asura_Container_UID_Relative xNextRelativeUID(xRelativeUID);
        xNextRelativeUID.MoveToNextNode();
        return m_xChildCollection[uChild]->FindFromUniqueID_Internal(xNextRelativeUID);

    }
    return NULL;
} // pdbx: the closing brace's line entry is line 781



// match: 0x00F18290
// Asura_ServerContainerInstance_Collection::ForceOff
bool Asura_ServerContainerInstance_Collection::ForceOff()
{
    if (GetFlag(2u)) {

        return false;
    }

    SetFlag(2u);


    Asura_Container_InputState xInputState(m_xInputState);
    xInputState.SetOff();
    ChangeState(xInputState, NULL);

    return true;
}



// match: 0x00F183A0
Asura_ServerContainerInstance *Asura_ServerContainerInstance_Collection::FindFromHash(const unsigned int uHash)
{
    if (uHash == GetContainerHash())
    {
        return this;
    }
    else
    {
        Asura_ServerContainerInstance *pxFound = NULL;


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); pxFound == NULL && xIterator.IsIterating(); xIterator.Next())
        {
            Asura_ServerContainerInstance *pxChild = xIterator.GetData();

            if (pxChild != NULL)
            {
                const unsigned int uChildHash = pxChild->GetContainerHash();


                if (uChildHash == uHash)
                {
                    pxFound = pxChild;
                }
                else
                {

                    if (pxChild->GetClassification() == AsuraContainerClass_Collection)
                    {
                        Asura_ServerContainerInstance_Collection *pxCollection = static_cast<Asura_ServerContainerInstance_Collection *>(pxChild);

                        pxFound = pxCollection->FindFromHash(uHash);
                    }
                }
            }
        }


        return pxFound;
    }
}


// match: 0x00F18500
// Asura_ServerContainerInstance_Collection::DeleteAllChildren
void Asura_ServerContainerInstance_Collection::DeleteAllChildren()
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        Asura_Container_System::DestroyServerInstance(pxChild);
    }

    m_xChildCollection.Clear();


    RefreshTraversalFlags();
}


// match: 0x00F185F0
// Asura_ServerContainerInstance_Collection::DeleteAllEvents
void Asura_ServerContainerInstance_Collection::DeleteAllEvents()
{
    if (!m_xEventCacheCollection.IsEmpty()) {


        m_xInterface.UnregisterForHandleEvents(*this);


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > xIterator = m_xEventCacheCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

            Asura_Event::Cache *pxCache = xIterator.GetData();

            Asura_Event::DestroyCache(pxCache);
        }


        m_xEventCacheCollection.Clear();
    }


    RefreshTraversalFlags();
}


// match: 0x00F18720
// Asura_ServerContainerInstance_Collection::RefreshTraversalFlags
void Asura_ServerContainerInstance_Collection::RefreshTraversalFlags()
{
    const unsigned int uInitialFlags = m_xEventCacheCollection.IsEmpty() == 0;


    ResetTraversalFlags(AsuraContainerClass_Collection, uInitialFlags);


    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL && !pxChild->IsOff()) {

            MergeTraversalFlags(pxChild->GetTraversalFlags());
        }
    }
} // pdbx: the closing brace's line entry is line 913
















// match: 0x00F18860
void Asura_ServerContainerInstance_Collection::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    for (ChildConstIterator xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL)
        {
            pxChild->WriteToChunkStream(xStream);
        }
    }


    const Asura_ClientContainerInstance_Collection *pxClientCollection = NULL;

    const Asura_ClientEntity_Container *pxClient = Asura_ClientEntity_Container::FindEntity(GetOwnerGuid());
    if (pxClient != NULL)
    {
        const Asura_ClientContainerInstance *pxClientInstance = pxClient->FindFromUniqueID(GetUniqueID());
        if (pxClientInstance != NULL && pxClientInstance->GetClassification() == AsuraContainerClass_Collection)
        {

            if (pxClientInstance->GetFlag(0x20000u))
            {
                pxClientCollection = static_cast<const Asura_ClientContainerInstance_Collection *>(pxClientInstance);


                if (pxClientCollection->IsMeshAttachDataValid()
                    || !pxClientCollection->GetFlag(0x40000u))
                {

                    pxClientCollection = NULL;
                }
            }
        }
    }


    if (m_pxPosOrientData != NULL || m_xStateOverrideFlags.HasOverrides() || pxClientCollection != NULL)
    {
        unsigned int uSize = 4u;
        unsigned int uDataSaveType = 0u;

        if (m_pxPosOrientData != NULL)
        {

            uSize += sizeof(Asura_Container_PosOrientVel);
            uDataSaveType |= 1u;
        }
        if (m_xStateOverrideFlags.HasOverrides())
        {

            uSize += 8 + 4 * m_xInputState.GetNumInputs();
            uDataSaveType |= 2u;
        }
        if (pxClientCollection != NULL)
        {

            uSize += sizeof(Asura_Quat) + 2 * sizeof(Asura_Vector_3);
            uDataSaveType |= 4u;
        }


        WriteHeader(xStream, uSize, 2);


        const unsigned int uPos0 = xStream.GetPosition();



        xStream << uDataSaveType;


        if (m_pxPosOrientData != NULL)
        {
            xStream << m_pxPosOrientData->m_xPosition;
            xStream << m_pxPosOrientData->m_xOrient;
            xStream << m_pxPosOrientData->m_xLinVelocity;
            xStream << m_pxPosOrientData->m_xAngVelocity;
        }


        if (m_xStateOverrideFlags.HasOverrides())
        {
            m_xStateOverrideFlags.WriteToChunkStream(xStream);
            m_xInputState.WriteToChunkStream(xStream);
        }


        if (pxClientCollection != NULL)
        {
            xStream << pxClientCollection->GetSharedOrientQuat();
            xStream << pxClientCollection->GetSharedPosition_Centre();
            xStream << pxClientCollection->GetSharedPosition_Pivot();
        }



        const unsigned int uWritten = xStream.GetPosition() - uPos0;
        ASURA_ASSERTF(uSize == uWritten, "Asura_ServerContainerInstance_Collection: Incorrect chunk size: expected %u bytes, wrote %u bytes", uSize, uWritten);
    }

}




// match: 0x00F18DA0
void Asura_ServerContainerInstance_Collection::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity)
{
    if (usVersion > 2)
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%u) in Asura_ServerContainerInstance_Collection", usVersion);
        return;
    }

    if (usVersion == 0 || usVersion == 1)
    {
        if (m_pxPosOrientData == NULL)
        {
            m_pxPosOrientData = new Asura_Container_PosOrientVel;
        }

        xStream >> m_pxPosOrientData->m_xPosition;
        xStream >> m_pxPosOrientData->m_xOrient;

        if (usVersion > 0)
        {
            xStream >> m_pxPosOrientData->m_xLinVelocity;
            xStream >> m_pxPosOrientData->m_xAngVelocity;
        }

        xServerEntity.IncrementNumPhysicsParam();
        return;
    }


    unsigned int uDataSaveType = 0u;
    xStream >> uDataSaveType;

    ASURA_ASSERTF(uDataSaveType>=1 && uDataSaveType<=7, "Invalid data save type %d", uDataSaveType);

    if (uDataSaveType & 1)
    {
        if (m_pxPosOrientData == NULL)
        {
            m_pxPosOrientData = new Asura_Container_PosOrientVel;
        }

        xStream >> m_pxPosOrientData->m_xPosition;
        xStream >> m_pxPosOrientData->m_xOrient;
        xStream >> m_pxPosOrientData->m_xLinVelocity;
        xStream >> m_pxPosOrientData->m_xAngVelocity;

        xServerEntity.IncrementNumPhysicsParam();
    }

    if (uDataSaveType & 2)
    {
        m_xStateOverrideFlags.ReadFromChunkStream(xStream);
        m_xInputState.ReadFromChunkStream(xStream);

        if (m_xStateOverrideFlags.HasOverrides())
        {
            xServerEntity.IncrementNumOverrideStatesToSend();
        }
    }

    if (uDataSaveType & 4)
    {
        if (m_pxSharedMeshCachedData == NULL)
        {
            m_pxSharedMeshCachedData = new Asura_Container_SharedMeshCachedData;
            m_pxSharedMeshCachedData->m_uUniqueID = GetUniqueID();
        }

        xStream >> m_pxSharedMeshCachedData->m_xSharedOrientQuat;
        xStream >> m_pxSharedMeshCachedData->m_xSharedPosition_Centre;
        xStream >> m_pxSharedMeshCachedData->m_xSharedPosition_Pivot;

        xServerEntity.IncrementNumSharedMeshCachedData();
    }
}






// match: 0x00F19360
Asura_ServerContainerInstance_Health *Asura_ServerContainerInstance_Collection::FindHealth(bool bEnabledOnly)
{
    const Asura_Container_Collection &xCollection = GetContainer();
    const int iIndex = xCollection.FindHealthIndex();

    if (m_xChildCollection.IsIndexValid(iIndex))
    {
        Asura_ServerContainerInstance *pxHealth = m_xChildCollection[iIndex];
        if (pxHealth != NULL && pxHealth->GetClassification() == AsuraContainerClass_Health)
        {
            if (!bEnabledOnly || !pxHealth->IsOff())
            {
                return static_cast<Asura_ServerContainerInstance_Health *>(pxHealth);
            }
        }

        ASURA_ASSERT(pxHealth, "Couldn't find the health container.");
    }

    return NULL;
}




// match: 0x00F194A0
void Asura_ServerContainerInstance_Collection::FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int &uNumLeftToWrite) const
{
    if (uNumLeftToWrite == 0u) return;

    if (m_pxPosOrientData != NULL)
    {
        pxPhysicsData->m_uUniqueID = m_uUniqueID;
        pxPhysicsData->m_xPosition = m_pxPosOrientData->m_xPosition;
        pxPhysicsData->m_xOrient = m_pxPosOrientData->m_xOrient;

        uNumLeftToWrite--;
        pxPhysicsData++;

        if (uNumLeftToWrite == 0u) return;
    }

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL)
        {
            pxChild->FillPhysicsParam(pxPhysicsData, uNumLeftToWrite);
            if (uNumLeftToWrite == 0u) return;
        }
    }
}
// match: 0x00F19650
void Asura_ServerContainerInstance_Collection::FillPhysicsParam(Asura_Container_Create_Stream &xStream) const
{
    if (m_pxPosOrientData != NULL)
    {
        Asura_Container_PhysicsParam xParam;
        xParam.m_uUniqueID = m_uUniqueID;
        xParam.m_xPosition = m_pxPosOrientData->m_xPosition;
        xParam.m_xOrient = m_pxPosOrientData->m_xOrient;

        xStream << xParam;
    }

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL)
        {
            pxChild->FillPhysicsParam(xStream);
        }
    }
}



// match: 0x00F197D0
// Asura_ServerContainerInstance_Collection::FillFloatParam
void Asura_ServerContainerInstance_Collection::FillFloatParam(Asura_Container_Create_Stream &xStream) const
{
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL) {

            pxChild->FillFloatParam(xStream);
        }
    }
} // pdbx: the closing brace's line entry is line 1212



// match: 0x00F198D0
// Asura_ServerContainerInstance_Collection::FillForcedOffInstanceParam
void Asura_ServerContainerInstance_Collection::FillForcedOffInstanceParam(Asura_Container_Create_Stream &xStream) const
{

    Asura_ServerContainerInstance::FillForcedOffInstanceParam(xStream);


    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL) {

            pxChild->FillForcedOffInstanceParam(xStream);
        }
    }
} // pdbx: the closing brace's line entry is line 1232



// match: 0x00F199E0
// Asura_ServerContainerInstance_Collection::FillOverrideStates
void Asura_ServerContainerInstance_Collection::FillOverrideStates(Asura_Container_Create_Stream &xStream) const
{
    if (m_xStateOverrideFlags.HasOverrides()) {
        Asura_Message_Container_OverrideState xParam;

        xParam.m_uUniqueID = m_uUniqueID;
        xParam.m_uStateOverrideFlags = m_xStateOverrideFlags.GetFlags();

        for (unsigned int u = 0u; u < 8u; u++) {

            xParam.m_auStateHash[u] = 0u;



            if (m_xStateOverrideFlags.IsOverridden(u) && u < m_xInputState.GetNumInputs()) {

                xParam.m_auStateHash[u] = m_xInputState.GetStateHash(u);
            }
        }

        xStream << xParam;
    }

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL) {

            pxChild->FillOverrideStates(xStream);
        }
    }
}



// match: 0x00F19BF0
// Asura_ServerContainerInstance_Collection::FillSharedMeshCachedData
void Asura_ServerContainerInstance_Collection::FillSharedMeshCachedData(Asura_Container_Create_Stream &xStream) const
{

    if (m_pxSharedMeshCachedData != NULL) {

        xStream << *m_pxSharedMeshCachedData;
    }


    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL) {

            pxChild->FillSharedMeshCachedData(xStream);
        }
    }
}




// match: 0x00F19D00
bool Asura_ServerContainerInstance_Collection::HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const
{
    const Asura_Container_Collection &xCollection = GetContainer();

    return xCollection.HasDamageOverrideChanged(m_xInputState, fOldHealthPercent, fNewHealthPercent);
}




// match: 0x00F19D80
bool Asura_ServerContainerInstance_Collection::StorePhysicsParam(const Asura_Physics_Object *pxPhysics)
{
    bool bAdded;
    bAdded = false;
    if (m_pxPosOrientData == NULL) {
        m_pxPosOrientData = new Asura_Container_PosOrientVel;
        bAdded = true;
    }

    m_pxPosOrientData->SetDataFromPhysics(pxPhysics);

    return bAdded;
}




// match: 0x00F19E60
void Asura_ServerContainerInstance_Collection::ClampPosition(const Asura_Bounding_Box &xWorldBB)
{
    if (m_pxPosOrientData != NULL)
    {
        Asura_Vector_3 &xPosition = m_pxPosOrientData->m_xPosition;
        xPosition.x = Asura_Maths::ClampToRange<float>(xPosition.x, xWorldBB.MinX, xWorldBB.MaxX);
        xPosition.y = Asura_Maths::ClampToRange<float>(xPosition.y, xWorldBB.MinY, xWorldBB.MaxY);
        xPosition.z = Asura_Maths::ClampToRange<float>(xPosition.z, xWorldBB.MinZ, xWorldBB.MaxZ);
    }
}




// match: 0x00F1A020
void Asura_ServerContainerInstance_Collection::ResetPhysicsParam()
{
    delete m_pxPosOrientData;
    m_pxPosOrientData = NULL;

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ServerContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL) {

            pxChild->ResetPhysicsParam();
        }
    }
}






// match: 0x00F1A140
bool Asura_ServerContainerInstance_Collection::GetPhysicsVelocity(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const {
    if (m_pxPosOrientData != NULL) {

        xLinVelocity = m_pxPosOrientData->m_xLinVelocity;
        xAngVelocity = m_pxPosOrientData->m_xAngVelocity;
        return true;
    }

    return false;
}






// match: 0x00F1A1D0
void Asura_ServerContainerInstance_Collection::Traverse(Asura_Container_ServerFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const {
    xFunctor.Process(this);

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL && pxChild->CanTraverse(xFlags)) {

            pxChild->Traverse(xFunctor, xFlags);
        }
    }
} // pdbx: the closing brace's line entry is line 1392


// match: 0x00F1A300
void Asura_ServerContainerInstance_Collection::Traverse(Asura_Container_ServerFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags) {
    xFunctor.Process(this);

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ServerContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL && pxChild->CanTraverse(xFlags)) {

            pxChild->Traverse(xFunctor, xFlags);
        }
    }
} // pdbx: the closing brace's line entry is line 1408



// match: 0x00F1A430
void Asura_ServerContainerInstance_Collection::HandleEvents(Asura_EventContextCollection &xContexts)
{

    Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID))
    {
        pxContext_UniqueID->SetUniqueID(GetUniqueID());
    }


    for (EventCacheIterator xIterator = m_xEventCacheCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        Asura_Event::Cache *pxCache = xIterator.GetData();

        if (pxCache != NULL)
        {
            pxCache->Handle(xContexts);
        }
    }
}




// match: 0x00F1A570
void Asura_ServerContainerInstance_Collection::OnAnimFinished(const Asura_ClientContainerInstance_Mesh &xMesh)
{

    const bool bHasOnAnimFinishEvents = GetContainer().HasMeshOnAnimFinishEvent();
    if (bHasOnAnimFinishEvents && !m_xEventCacheCollection.IsEmpty())
    {


        const Asura_Collection_Vector<unsigned int> &xMeshList = GetContainer().GetMeshOnAnimFinishEvent();
        const unsigned int uMeshContainerHash = xMesh.GetContainerHash();
        if (xMeshList.Contains(uMeshContainerHash))
        {
            Asura_EventContextCollection *pxContext = m_xInterface.GetEventContext();
            if (pxContext != NULL)
            {
                if (pxContext->IsEmpty())
                {
                    m_xInterface.InitialiseEventContext();
                }


                Asura_EventContext_Container_MeshAnimFinished *pxContext_MeshContainerHash = NULL;
                if (pxContext->Find(pxContext_MeshContainerHash))
                {
                    pxContext_MeshContainerHash->SetMeshContainerHash(uMeshContainerHash);
                }


                HandleEvents(*pxContext);


                if (pxContext_MeshContainerHash != NULL)
                {
                    pxContext_MeshContainerHash->SetMeshContainerHash(0u);
                }
            }
        }
    }



    if (m_pxParentCollection != NULL && m_pxParentCollection->GetFlag(0x80000u))
    {
        m_pxParentCollection->OnAnimFinished(xMesh);
    }
}





// match: 0x00F1A790
void Asura_ServerContainerInstance_Collection::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    const float fIndentSize = 40.0f;
    const unsigned int uColour = IsOff() ? 0xFFFF0000 : 0xFFFFFFFF;
    const unsigned int uNumEvents = m_xEventCacheCollection.GetSize();
    const unsigned int uNumInputs = m_xInputState.GetNumInputs();
    const unsigned int uTraversalFlags = GetTraversalFlags().GetFlags();
    const unsigned int uTraversalClassificationBits = GetTraversalFlags().GetClassificationBits();

    if (Asura_Container_System::GetDebugRenderInstanceStates())
    {

        if (uNumEvents > 0u)
        {
            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "+ %08X - Collection (%d input(s), %d event(s), Trv: %08X/%08X)", m_uUniqueID, uNumInputs, uNumEvents, uTraversalFlags, uTraversalClassificationBits);

        } else
        {
            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "+ %08X - Collection (%d input(s), Trv: %08X/%08X)", m_uUniqueID, uNumInputs, uTraversalFlags, uTraversalClassificationBits);
        }
        xTextPosition[1u] += 14.0f;


        xTextPosition[0u] += fIndentSize;

        Asura_ServerContainerInstance_Collection *pxThis = const_cast<Asura_ServerContainerInstance_Collection *>(this);
        const Asura_ServerContainerInstance_Health *pxHealthInstance = pxThis->FindHealth(false);
        const float fHealthPercentage = pxHealthInstance == NULL ? 100.0f : pxHealthInstance->GetHealthPercent();
        const Asura_Container_Collection &xCollection = GetContainer();
        const Asura_ContainerStateMachine &xStateMachine = xCollection.GetStateMachine();


        if (uNumInputs == 1u)
        {

            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "> I/P State = %08X, O/P State = %08X", m_xInputState.GetStateHash(0u), xStateMachine.GetDamageOverrideState(m_xInputState, fHealthPercentage, 0u));
            xTextPosition[1u] += 14.0f;

        } else
        {
            Asura_Vector_2 xTextPositionInputState(xTextPosition);
            Asura_Vector_2 xTextPositionOutputState(xTextPosition[0u], xTextPosition[1u] + 14.0f);


            Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionInputState, uColour, "> I/P State(s) = %08X", m_xInputState.GetStateHash(0u));
            Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionOutputState, uColour, "> O/P State(s) = %08X", xStateMachine.GetDamageOverrideState(m_xInputState, fHealthPercentage, 0u));
            xTextPositionInputState[0u] += 294.0f;
            xTextPositionOutputState[0u] += 294.0f;

            for (unsigned int u = 1u; u < uNumInputs; u++)
            {
                Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionInputState, uColour, ", %08X", m_xInputState.GetStateHash(u));
                Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionOutputState, uColour, ", %08X", xStateMachine.GetDamageOverrideState(m_xInputState, fHealthPercentage, u));
                xTextPositionInputState[0u] += 140.0f;
                xTextPositionOutputState[0u] += 140.0f;
            }
            xTextPosition[1u] += 28.0f;
        }
    }



    for (ChildConstIterator xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        const Asura_ServerContainerInstance *pxInstance = xIterator.GetData();


        if (pxInstance != NULL && (Asura_Container_System::GetDebugRenderOffInstances() || !pxInstance->IsOff()))
        {

            pxInstance->DebugRender(uDepthLeftToDisplay, xTextPosition);
        }
    }


    if (Asura_Container_System::GetDebugRenderInstanceStates())
    {

        xTextPosition[0u] -= fIndentSize;
    }

}









// match: 0x00F1AE90
// Asura_ServerContainerInstance_Health::Asura_ServerContainerInstance_Health
Asura_ServerContainerInstance_Health::Asura_ServerContainerInstance_Health(const Asura_Container_Health &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    : Asura_ServerContainerInstance(xContainer, xInterface, pxParent)
{
    m_fHealth = Asura_Maths::ClampToRange<float>(xContainer.GetInitialHealth(), 0.0f, xContainer.GetMaxHealth());
} // pdbx: the closing brace's line entry is line 1587


// match: 0x00F1B0B0
// Asura_ServerContainerInstance_Health::ReadFromChunkStream
void Asura_ServerContainerInstance_Health::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity)
{
    if (usVersion > 0) {

        ASURA_ASSERTF(0, "Unknown chunk version (%u) in Asura_ServerContainerInstance_Health", usVersion);
        return;
    }

    xStream >> m_fHealth;
    ClampToRange();
} // pdbx: the closing brace's line entry is line 1603

// match: 0x00F1B1A0
void Asura_ServerContainerInstance_Health::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    const unsigned int uSize = sizeof(m_fHealth);
    WriteHeader(xStream, uSize, 0);

    xStream << m_fHealth;
}



// match: 0x00F1B220
// Asura_ServerContainerInstance_Health::GetHealthPercent
float Asura_ServerContainerInstance_Health::GetHealthPercent() const
{
    const Asura_Container_Health &xContainer = GetContainer();
    const float fMax = xContainer.GetMaxHealth();

    if (fMax > 0.0f && m_fHealth != fMax) {

        const float fPercent = 100.0f * m_fHealth / fMax;

        return Asura_Maths::ClampToRange<float>(fPercent, 0.0f, 100.0f);
    }
    else
    {
        return 100.0f;
    }
} // pdbx: the closing brace's line entry is line 1632



// match: 0x00F1B3A0
// Asura_ServerContainerInstance_Health::GetInitialHealth
float Asura_ServerContainerInstance_Health::GetInitialHealth() const
{
    const Asura_Container_Health &xContainer = GetContainer();

    return xContainer.GetInitialHealth();
} // pdbx: the closing brace's line entry is line 1643



// match: 0x00F1B400
// Asura_ServerContainerInstance_Health::GetMaxHealth
float Asura_ServerContainerInstance_Health::GetMaxHealth() const
{
    const Asura_Container_Health &xContainer = GetContainer();

    return xContainer.GetMaxHealth();
} // pdbx: the closing brace's line entry is line 1654


// match: 0x00F1B460
// Asura_ServerContainerInstance_Health::SetHealth
void Asura_ServerContainerInstance_Health::SetHealth(float fHealth)
{
    m_fHealth = fHealth;
    ClampToRange();
}



// match: 0x00F1B4D0
// Asura_ServerContainerInstance_Health::ApplyDamage
bool Asura_ServerContainerInstance_Health::ApplyDamage(float fDamage)
{
    const float fInitialHealth = m_fHealth;
    m_fHealth = m_fHealth - fDamage;
    ClampToRange();
    return fInitialHealth != m_fHealth;
} // pdbx: the closing brace's line entry is line 1675


// match: 0x00F1B590
// Asura_ServerContainerInstance_Health::ClampToRange
void Asura_ServerContainerInstance_Health::ClampToRange()
{
    const Asura_Container_Health &xContainer = GetContainer();

    m_fHealth = Asura_Maths::ClampToRange<float>(m_fHealth, 0.0f, xContainer.GetMaxHealth());
}




// match: 0x00F1B640
// Asura_ServerContainerInstance_Health::FillFloatParam
void Asura_ServerContainerInstance_Health::FillFloatParam(Asura_Container_Create_Stream &xStream) const
{
    if (m_fHealth != GetInitialHealth()) {

        xStream << Asura_Container_FloatParam(m_uUniqueID, m_fHealth);
    }
}






// match: 0x00F1B740
void Asura_ServerContainerInstance_Health::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    if (Asura_Container_System::GetDebugRenderInstanceStates())
    {
        const float fHealthPercentage = GetHealthPercent();
        const unsigned int uTraversalFlags = GetTraversalFlags().GetFlags();
        const unsigned int uTraversalClassificationBits = GetTraversalFlags().GetClassificationBits();
        const unsigned int uColour = IsOff() ? 0xFFFF0000 : 0xFFFFFFFF;


        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "+ %08X - Health = %.0f (%.0f%%, Trv: %08X/%08X)", m_uUniqueID, m_fHealth, fHealthPercentage, uTraversalFlags, uTraversalClassificationBits);
        xTextPosition[1u] += 14.0f;
    }

}












// match: 0x00F1B880
// Asura_ServerContainerInstance_Mesh::Asura_ServerContainerInstance_Mesh
Asura_ServerContainerInstance_Mesh::Asura_ServerContainerInstance_Mesh(const Asura_Container_Mesh &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    : Asura_ServerContainerInstance(xContainer, xInterface, pxParent), m_pxPosOrientData(NULL)
{
    m_fCurrentAnimTimer = 0.0f;
    m_xRenderAABB.Reset();
} // pdbx: the closing brace's line entry is line 1740
// match: 0x00F1B9D0
Asura_ServerContainerInstance_Mesh::~Asura_ServerContainerInstance_Mesh() {
    delete m_pxPosOrientData;
} // pdbx: the closing brace's line entry is line 1745




// match: 0x00F1BA50
void Asura_ServerContainerInstance_Mesh::FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int &uNumLeftToWrite) const
{
    if (m_pxPosOrientData != NULL && uNumLeftToWrite > 0u)
    {
        pxPhysicsData->m_uUniqueID = m_uUniqueID;
        pxPhysicsData->m_xPosition = m_pxPosOrientData->m_xPosition;
        pxPhysicsData->m_xOrient = m_pxPosOrientData->m_xOrient;

        uNumLeftToWrite--;
        pxPhysicsData++;
    }
}
// match: 0x00F1BB30
void Asura_ServerContainerInstance_Mesh::FillPhysicsParam(Asura_Container_Create_Stream &xStream) const
{
    if (m_pxPosOrientData != NULL)
    {
        Asura_Container_PhysicsParam xParam;
        xParam.m_uUniqueID = m_uUniqueID;
        xParam.m_xPosition = m_pxPosOrientData->m_xPosition;
        xParam.m_xOrient = m_pxPosOrientData->m_xOrient;

        xStream << xParam;
    }
}



// match: 0x00F1BC20
// Asura_ServerContainerInstance_Mesh::StorePhysicsParam
bool Asura_ServerContainerInstance_Mesh::StorePhysicsParam(const Asura_Physics_Object *pxPhysics)
{
    bool bAdded;
    bAdded = false;
    if (m_pxPosOrientData == NULL) {
        m_pxPosOrientData = new Asura_Container_PosOrientVel;
        bAdded = true;
    }

    m_pxPosOrientData->SetDataFromPhysics(pxPhysics);

    return bAdded;
}




// match: 0x00F1BD00
void Asura_ServerContainerInstance_Mesh::ClampPosition(const Asura_Bounding_Box &xWorldBB)
{
    if (m_pxPosOrientData != NULL)
    {
        Asura_Vector_3 &xPosition = m_pxPosOrientData->m_xPosition;
        xPosition.x = Asura_Maths::ClampToRange<float>(xPosition.x, xWorldBB.MinX, xWorldBB.MaxX);
        xPosition.y = Asura_Maths::ClampToRange<float>(xPosition.y, xWorldBB.MinY, xWorldBB.MaxY);
        xPosition.z = Asura_Maths::ClampToRange<float>(xPosition.z, xWorldBB.MinZ, xWorldBB.MaxZ);
    }
}



// match: 0x00F1BDE0
// Asura_ServerContainerInstance_Mesh::ResetPhysicsParam
void Asura_ServerContainerInstance_Mesh::ResetPhysicsParam()
{
    delete m_pxPosOrientData;
    m_pxPosOrientData = NULL;
}




// match: 0x00F1BE60
// Asura_ServerContainerInstance_Mesh::GetPhysicsVelocity
bool Asura_ServerContainerInstance_Mesh::GetPhysicsVelocity(Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity) const
{
    const Asura_Container_PosOrientVel *pxPosOrientVel = GetStoredPhysicsData();


    if (pxPosOrientVel == NULL) {

        const Asura_ServerContainerInstance_Collection *pxParentCollection = GetParentCollection();

        if (pxParentCollection != NULL) {

            pxPosOrientVel = pxParentCollection->GetStoredPhysicsData();
        }
    }


    if (pxPosOrientVel == NULL) {

        return false;
    }
    else
    {
        xLinVelocity = pxPosOrientVel->m_xLinVelocity;
        xAngVelocity = pxPosOrientVel->m_xAngVelocity;
        return true;
    }
}



// match: 0x00F1BF80
bool Asura_ServerContainerInstance_Mesh::GetPhysicsPosition(Asura_Vector_3 &xPosition) const
{
    const Asura_Container_PosOrientVel *pxPosOrientVel = GetStoredPhysicsData();


    if (pxPosOrientVel == NULL)
    {
        const Asura_ServerContainerInstance_Collection *pxParentCollection = GetParentCollection();

        if (pxParentCollection != NULL)
        {
            pxPosOrientVel = pxParentCollection->GetStoredPhysicsData();
        }
    }


    if (pxPosOrientVel == NULL)
    {
        return false;
    }
    else
    {
        xPosition = pxPosOrientVel->m_xPosition;
        return true;
    }
}



// match: 0x00F1C050
bool Asura_ServerContainerInstance_Mesh::GetCachedAABB(Asura_Bounding_Box &xAABB) const
{
    const unsigned int uGuid = GetOwnerGuid();
    const Asura_ClientEntity_Container *pxClient = Asura_ClientEntity_Container::FindEntity(uGuid);


    if (pxClient != NULL)
    {
        const unsigned int uUniqueID = GetUniqueID();
        const Asura_ClientContainerInstance *pxClientInstance = pxClient->FindFromUniqueID(uUniqueID);

        if (pxClientInstance != NULL)
        {
            pxClientInstance->GetRenderAABB(m_xRenderAABB);
        }
    }


    if (m_xRenderAABB.IsValid())
    {
        xAABB = m_xRenderAABB;
        return true;

    } else
    {
        return false;
    }
}

















// match: 0x00F1C170
void Asura_ServerContainerInstance_Mesh::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const Asura_Container_Mesh &xMeshContainer = GetContainer();

    const bool bSaveAnimTimer = xMeshContainer.ShouldSaveAnimTimer() && m_fCurrentAnimTimer != 0.0f;

    const bool bSavePosOri = m_pxPosOrientData != NULL;

    if (!bSaveAnimTimer && !bSavePosOri)
    {
        return;
    }

    unsigned int uSize = 0u;
    unsigned short usVersion = 0;

    if (bSavePosOri)
    {

        uSize += sizeof(Asura_Container_PosOrientVel);
        usVersion |= 1;
    }
    if (bSaveAnimTimer)
    {

        uSize += sizeof(float);
        usVersion |= 2;
    }

    WriteHeader(xStream, uSize, usVersion);


    if (bSavePosOri)
    {
        xStream << m_pxPosOrientData->m_xPosition;
        xStream << m_pxPosOrientData->m_xOrient;
        xStream << m_pxPosOrientData->m_xLinVelocity;
        xStream << m_pxPosOrientData->m_xAngVelocity;
    }


    if (bSaveAnimTimer)
    {
        xStream << m_fCurrentAnimTimer;
    }
}





// match: 0x00F1C330
void Asura_ServerContainerInstance_Mesh::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity)
{
    if (usVersion > 3)
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%u) in Asura_ServerContainerInstance_Mesh", usVersion);
        return;
    }


    if (usVersion == 0 || (usVersion & 1))
    {
        if (m_pxPosOrientData == NULL)
        {
            m_pxPosOrientData = new Asura_Container_PosOrientVel;
        }

        xStream >> m_pxPosOrientData->m_xPosition;
        xStream >> m_pxPosOrientData->m_xOrient;

        if (usVersion > 0)
        {
            xStream >> m_pxPosOrientData->m_xLinVelocity;
            xStream >> m_pxPosOrientData->m_xAngVelocity;
        }

        xServerEntity.IncrementNumPhysicsParam();
    }

    if (usVersion & 2)
    {
        xStream >> m_fCurrentAnimTimer;
    }
}



// match: 0x00F1C520
// Asura_ServerContainerInstance_Mesh::Initialise
void Asura_ServerContainerInstance_Mesh::Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData)
{
    const Asura_Container_Mesh &xMeshContainer = GetContainer();

    Asura_ServerContainerInstance::Initialise(pxParentCollection, xData);

    if (xMeshContainer.ShouldSaveAnimTimer()) {


        xData.m_uNumFloatParam = xData.m_uNumFloatParam + 1;
    }
}




// match: 0x00F1C5B0
// Asura_ServerContainerInstance_Mesh::FillFloatParam
void Asura_ServerContainerInstance_Mesh::FillFloatParam(Asura_Container_Create_Stream &xStream) const
{
    const Asura_Container_Mesh &xMeshContainer = GetContainer();
    if (xMeshContainer.ShouldSaveAnimTimer() && m_fCurrentAnimTimer != 0.0f) {



        xStream << Asura_Container_FloatParam(m_uUniqueID, m_fCurrentAnimTimer);

    }
}


// match: 0x00F1C660
// Asura_ServerContainerInstance_Mesh::IsIgnoreForDamage
bool Asura_ServerContainerInstance_Mesh::IsIgnoreForDamage() const
{
    const Asura_Container_Mesh &xMeshContainer = GetContainer();

    return xMeshContainer.IsIgnoreForDamage();
}






// match: 0x00F1C6C0
void Asura_ServerContainerInstance_Mesh::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    if (Asura_Container_System::GetDebugRenderInstanceStates())
    {
        const unsigned int uTraversalFlags = GetTraversalFlags().GetFlags();
        const unsigned int uTraversalClassificationBits = GetTraversalFlags().GetClassificationBits();
        const unsigned int uColour = IsOff() ? 0xFFFF0000 : 0xFFFFFFFF;






        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "+ %08X - Mesh  (block=%d, anim-timer = %.3f, Trv: %08X/%08X)", m_uUniqueID, GetFlag(4u) != 0, m_fCurrentAnimTimer, uTraversalFlags, uTraversalClassificationBits);
        xTextPosition[1u] += 14.0f;
    }

}











// match: 0x00F1C800
// Asura_ServerContainerInstance_BaseConstraint::Asura_ServerContainerInstance_BaseConstraint
Asura_ServerContainerInstance_BaseConstraint::Asura_ServerContainerInstance_BaseConstraint(const Asura_Container_BaseConstraint &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    : Asura_ServerContainerInstance(xContainer, xInterface, pxParent)
{
    m_fHealth = xContainer.GetParam().GetHealth();
} // pdbx: the closing brace's line entry is line 2103
// match: 0x00F1C900
Asura_ServerContainerInstance_BaseConstraint::~Asura_ServerContainerInstance_BaseConstraint() {
    m_xInterface.UnregisterConstraint(*this);
} // pdbx: the closing brace's line entry is line 2108


// match: 0x00F1C970
void Asura_ServerContainerInstance_BaseConstraint::Initialise(Asura_ServerContainerInstance_Collection *pxParentCollection, Asura_ServerContainerInstance_Properties &xData)
{
    Asura_ServerContainerInstance::Initialise(pxParentCollection, xData);
    xData.m_uNumFloatParam = xData.m_uNumFloatParam + 1;

    m_xInterface.RegisterConstraint(*this);
} // pdbx: the closing brace's line entry is line 2118




// match: 0x00F1C9F0
// Asura_ServerContainerInstance_BaseConstraint::FillFloatParam
void Asura_ServerContainerInstance_BaseConstraint::FillFloatParam(Asura_Container_Create_Stream &xStream) const
{
    const float fInitialHealth = GetInitialHealth();
    if (m_fHealth != fInitialHealth) {

        xStream << Asura_Container_FloatParam(m_uUniqueID, m_fHealth);
    }
}



// match: 0x00F1CB30
// Asura_ServerContainerInstance_BaseConstraint::CopyDataFromClientInstance
void Asura_ServerContainerInstance_BaseConstraint::CopyDataFromClientInstance(const Asura_ClientContainerInstance_BaseConstraint *pxClientInstance)
{
    if (pxClientInstance == NULL) return;


    ASURA_ASSERTF(pxClientInstance->GetUniqueID() == GetUniqueID(), "UIDs differ (%x, %x)", pxClientInstance->GetUniqueID(), GetUniqueID());
    ASURA_ASSERTF(pxClientInstance->GetClassification() == GetClassification(), "Classifications differ (%d, %d)", pxClientInstance->GetClassification(), GetClassification());


    SetHealth(pxClientInstance->GetHealth());
} // pdbx: the closing brace's line entry is line 2148




// match: 0x00F1CD30
// Asura_ServerContainerInstance_BaseConstraint::DebugRender
void Asura_ServerContainerInstance_BaseConstraint::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    DebugRender_Default(xTextPosition, "Constraint");

} // pdbx: the closing brace's line entry is line 2160





// match: 0x00F1CE00
// Asura_ServerContainerInstance_TwoBodyConstraint::~Asura_ServerContainerInstance_TwoBodyConstraint
Asura_ServerContainerInstance_TwoBodyConstraint::~Asura_ServerContainerInstance_TwoBodyConstraint()
{
    delete[] m_pxRelative;
} // pdbx: the closing brace's line entry is line 2171




// match: 0x00F1CEF0
void Asura_ServerContainerInstance_TwoBodyConstraint::CopyDataFromClientInstance(const Asura_ClientContainerInstance_BaseConstraint *pxClientInstance)
{
    if (pxClientInstance == NULL) return;


    ASURA_ASSERTF(pxClientInstance->GetUniqueID() == GetUniqueID(), "UIDs differ (%x, %x)", pxClientInstance->GetUniqueID(), GetUniqueID());
    ASURA_ASSERTF(pxClientInstance->GetClassification() == GetClassification(), "Classifications differ (%d, %d)", pxClientInstance->GetClassification(), GetClassification());


    SetHealth(pxClientInstance->GetHealth());


    const Asura_ClientContainerInstance_TwoBodyConstraint *pxClientTwoBody = static_cast<const Asura_ClientContainerInstance_TwoBodyConstraint *>(pxClientInstance);




    if (pxClientInstance->GetFlag(0x10000u))
    {
        const Asura_Physics_Constraint_TwoBody *pxConstraint = pxClientTwoBody->FindConstraint();
        if (pxConstraint != NULL && pxConstraint->IsValid())
        {
            if (m_pxRelative == NULL)
            {
                m_pxRelative = new Asura_Container_PosOrient[2];
            }

            m_pxRelative[0].m_xPosition = Asura_Vector_3(pxConstraint->GetPositionRelativeToA());
            m_pxRelative[1].m_xPosition = Asura_Vector_3(pxConstraint->GetPositionRelativeToB());

            m_pxRelative[0].m_xOrient = Asura_Quat(pxConstraint->GetJointSpaceRelativeToA());
            m_pxRelative[1].m_xOrient = Asura_Quat(pxConstraint->GetJointSpaceRelativeToB());
        }
    }
}




// match: 0x00F1D550
bool Asura_ServerContainerInstance_TwoBodyConstraint::GetRelativePosOri(Asura_Container_PosOrient &xBodyA, Asura_Container_PosOrient &xBodyB) const
{
    if (m_pxRelative != NULL)
    {
        xBodyA = m_pxRelative[0];
        xBodyB = m_pxRelative[1];
        return true;
    }

    return false;
}












// match: 0x00F1D670
void Asura_ServerContainerInstance_TwoBodyConstraint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    unsigned int uSize = 8u;
    unsigned int uDataSaveType = 0u;

    if (m_pxRelative != NULL)
    {

        uSize += 2 * sizeof(Asura_Container_PosOrient);
        uDataSaveType |= 1u;
    }


    WriteHeader(xStream, uSize, 1);


    xStream << m_fHealth;


    xStream << uDataSaveType;

    if (m_pxRelative != NULL)
    {

        for (int i = 0; i < 2; i++)
        {
            xStream << m_pxRelative[i].m_xPosition;
            xStream << m_pxRelative[i].m_xOrient;
        }
    }
}





// match: 0x00F1D790
void Asura_ServerContainerInstance_TwoBodyConstraint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity)
{
    if (usVersion == 0)
    {
        xStream >> m_fHealth;
    }
    else if (usVersion == 1)
    {
        xStream >> m_fHealth;

        unsigned int uDataSaveType = 0u;
        xStream >> uDataSaveType;

        if (uDataSaveType & 1)
        {
            if (m_pxRelative == NULL)
            {
                m_pxRelative = new Asura_Container_PosOrient[2];
            }

            for (int i = 0; i < 2; i++)
            {
                xStream >> m_pxRelative[i].m_xPosition;
                xStream >> m_pxRelative[i].m_xOrient;
            }
        }

    } else
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%u) in Asura_ServerContainerInstance_TwoBodyConstraint", usVersion);
    }
}








// match: 0x00F1D9F0
void Asura_ServerContainerInstance_OneBodyConstraint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uSize = sizeof(m_fHealth);


    WriteHeader(xStream, uSize, 0);


    xStream << m_fHealth;
}



// match: 0x00F1DA70
void Asura_ServerContainerInstance_OneBodyConstraint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, unsigned short usVersion, Asura_ServerEntity_Container &xServerEntity) {
    if (!usVersion) {

        xStream >> m_fHealth;
    }
    else
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%u) in Asura_ServerContainerInstance_OneBodyConstraint", usVersion);
    }
} // pdbx: the closing brace's line entry is line 2342








// match: 0x00F1DB60
// Asura_ServerContainerInstance_WaypointBlocker::Asura_ServerContainerInstance_WaypointBlocker
Asura_ServerContainerInstance_WaypointBlocker::Asura_ServerContainerInstance_WaypointBlocker(const Asura_Container_WaypointBlocker &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    : Asura_ServerContainerInstance(xContainer, xInterface, pxParent)
{

    m_uInstanceFlags = m_uInstanceFlags | 1;
} // pdbx: the closing brace's line entry is line 2358

// match: 0x00F1DCC0
Asura_ServerContainerInstance_WaypointBlocker::~Asura_ServerContainerInstance_WaypointBlocker() {
} // pdbx: the closing brace's line entry is line 2362

// match: 0x00F1DD20
void Asura_ServerContainerInstance_WaypointBlocker::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    if (Asura_Container_System::GetDebugRenderInstanceStates())
    {
        const unsigned int uTraversalFlags = m_xTraversalFlags.GetFlags();
        const unsigned int uTraversalClassificationBits = m_xTraversalFlags.GetClassificationBits();
        const unsigned int uTextColour = IsOff() ? 0xFFFF0000 : 0xFFFFFFFF;





        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uTextColour, "+ %08X - WaypointBlocker  block=%d  flags=0x%x (Trv: %08X/%08X)", m_uUniqueID, GetFlag(4u) != 0, GetContainer().GetWaypointBlockerFlags(), uTraversalFlags, uTraversalClassificationBits);

        xTextPosition[1u] += 14.0f;
    }

}















// match: 0x00F1DED0
bool Asura_ServerContainerInstance_Interface::RegisterForHandleEvents(Asura_ServerContainerInstance_Collection &xCollection, const bool bIncludeParent, const bool bIncludeChildren)
{
    const unsigned int uUniqueID = xCollection.GetUniqueID();
    HandleEventInstanceCollection::ConstIterator xFoundIterator(m_xHandleEventInstances.FindIterator(uUniqueID));


    if (bIncludeParent)
    {
        Asura_ServerContainerInstance_Collection *pxParentCollection = xCollection.GetParentCollection();
        if (pxParentCollection != NULL)
        {
            RegisterForHandleEvents(*pxParentCollection, true, false);
        }
    }




    if (bIncludeChildren && xCollection.GetContainer().ShouldRegisterChildEvents())
    {
        Asura_ServerContainerInstance_Collection::ChildCollection &xChildren = xCollection.GetChildCollection();
        for (Asura_ServerContainerInstance_Collection::ChildIterator xIterator = xChildren.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
        {
            Asura_ServerContainerInstance *pxChild = xIterator.GetData();
            if (pxChild != NULL && pxChild->HasOnParentStateChangeEvent())
            {

                Asura_ServerContainerInstance_Collection *pxChildCollection = Asura_Container_Cast<Asura_ServerContainerInstance_Collection>(pxChild);
                if (pxChildCollection != NULL)
                {

                    RegisterForHandleEvents(*pxChildCollection, false, false);
                }
            }
        }
    }


    if (xCollection.HasEvents())
    {

        Asura_Container_System::RegisterServerEntityForHandleEvents(xCollection.GetOwnerGuid());


        if (xFoundIterator.IsValid())
        {
            const Asura_ServerContainerInstance_Collection &xFoundCollection = xFoundIterator.GetData();


            return &xFoundCollection == &xCollection;
        }
        else
        {

            return m_xHandleEventInstances.Insert(uUniqueID, xCollection);
        }
    }

    else
    {
    return false;
    }
}



// match: 0x00F1E290
// Asura_ServerContainerInstance_Interface::UnregisterForHandleEvents
bool Asura_ServerContainerInstance_Interface::UnregisterForHandleEvents(const Asura_ServerContainerInstance_Collection &xCollection)
{
    const unsigned int uUniqueID = xCollection.GetUniqueID();

    return m_xHandleEventInstances.Erase(uUniqueID);
}




// match: 0x00F1E300
void Asura_ServerContainerInstance_Interface::HandleEvents(Asura_EventContextCollection &xContexts)
{

    for (Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> > xIterator = m_xHandleEventInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {
        Asura_ServerContainerInstance_Collection &xCollection = xIterator.GetData();

        xCollection.HandleEvents(xContexts);
    }



    m_xHandleEventInstances.Clear();
}


// match: 0x00F1E400
// Asura_ServerContainerInstance_Interface::InitialiseEventContext
void Asura_ServerContainerInstance_Interface::InitialiseEventContext()
{
    if (m_pxEventContext != NULL) {
        if (m_pxEventContext->IsEmpty() && m_pxServerEntity != NULL) {


            m_pxServerEntity->InitialiseEventContext();
        }
    }
} // pdbx: the closing brace's line entry is line 2506




// match: 0x00F1E480
bool Asura_ServerContainerInstance_Interface::RegisterConstraint(Asura_ServerContainerInstance_BaseConstraint &xConstraint)
{
    const unsigned int uUniqueID = xConstraint.GetUniqueID();
    ASURA_ASSERT(uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID, "Invalid unique ID in RegisterConstraint.");

    ConstraintInstanceCollection::ConstIterator xFoundIterator(m_xConstraintInstances.FindIterator(uUniqueID));


    if (xFoundIterator.IsValid())
    {

        const Asura_ServerContainerInstance_BaseConstraint &xFoundInstance = xFoundIterator.GetData();
        return &xFoundInstance == &xConstraint;
    }


    return m_xConstraintInstances.Insert(uUniqueID, xConstraint);
}


// match: 0x00F1E620
// Asura_ServerContainerInstance_Interface::UnregisterConstraint
bool Asura_ServerContainerInstance_Interface::UnregisterConstraint(const Asura_ServerContainerInstance_BaseConstraint &xConstraint)
{
    const unsigned int uUniqueID = xConstraint.GetUniqueID();
    return m_xConstraintInstances.Erase(uUniqueID);
} // pdbx: the closing brace's line entry is line 2538




// match: 0x00F1E690
void Asura_ServerContainerInstance_Interface::TraverseConstraints(Asura_Container_ServerFunctor &xFunctor) const
{
    if (m_xConstraintInstances.IsEmpty()) return;

    for (Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> > xIterator = m_xConstraintInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {


        const Asura_ServerContainerInstance_BaseConstraint &xConstraint = xIterator.GetData();
        xFunctor.Process(&xConstraint);
    }
}
// match: 0x00F1E7B0
void Asura_ServerContainerInstance_Interface::TraverseConstraints(Asura_Container_ServerFunctor_NonConst &xFunctor)
{
    if (m_xConstraintInstances.IsEmpty()) return;

    for (Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> > xIterator = m_xConstraintInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next())
    {


        Asura_ServerContainerInstance_BaseConstraint &xConstraint = xIterator.GetData();
        xFunctor.Process(&xConstraint);
    }
}































// pdbx: globals the PDB places in Asura_ServerContainerInstance.obj (their lines are not recorded):
//   0x01961BE4  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01961BE8  const float LargeFloat;
//   0x01961BEC  const float Pi;
//   0x01961BF0  const float fSQRT_2;
//   0x01BA6079  unsigned char ucIgnore;
//   0x01BA607A  unsigned char ucIgnore;
//   0x01BA607C  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Asura_ServerContainerInstance.obj whose lines are in other files (or that have none):
//   0x00F1EAA0  Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>::Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:130
//   0x00F1EB70  Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>::Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:130
//   0x00F220E0  Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>::Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:131
//   0x00F22130  Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>::Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:131
//   0x00F1EAF0  Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>::operator Asura_ServerContainerInstance_Collection &  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:135
//   0x00F1EBC0  Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>::operator Asura_ServerContainerInstance_BaseConstraint &  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:135
//   0x00F1EB30  Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>::operator Asura_ServerContainerInstance_Collection const &  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:136
//   0x00F1EC00  Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>::operator Asura_ServerContainerInstance_BaseConstraint const &  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:136
//   0x00F1F350  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:233
//   0x00F1F410  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:233
//   0x00F1F3B0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:234
//   0x00F1F470  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:234
//   0x00F21C90  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:297
//   0x00F21E80  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:297
//   0x00F21D90  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Compare  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:558
//   0x00F21F10  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Compare  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:558
//   0x00F21230  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:571
//   0x00F218C0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:571
//   0x00F21370  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:617
//   0x00F21A00  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:617
//   0x00F1FB80  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:872
//   0x00F203F0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::InsertReturningNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:912
//   0x00F205A0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::InsertReturningNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:912
//   0x00F1F940  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:941
//   0x00F1FA60  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:941
//   0x00F20390  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1051
//   0x00F20540  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1051
//   0x00F1F9B0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1057
//   0x00F1FAD0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1057
//   0x00F20E40  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1103
//   0x00F214D0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1103
//   0x00F1E8D0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x00F1F070  Asura_Collection_Vector<Asura_ServerContainerInstance *>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00F1E990  Asura_Collection_Vector<Asura_ServerContainerInstance *>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x00F1EDB0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x00F21B60  Asura_Collection_Vector<Asura_ServerContainerInstance *>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x00F1FF70  Asura_Collection_Vector<Asura_ServerContainerInstance *>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00F1E9E0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:204
//   0x00F1EA40  Asura_Collection_Vector<Asura_ServerContainerInstance *>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:205
//   0x00F1F310  Asura_Collection_Vector<Asura_ServerContainerInstance *>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x00F1FFC0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x00F1F5D0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::Asura_Collection_Vector<Asura_ServerContainerInstance *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:278
//   0x00F1F660  Asura_Collection_Vector<Asura_ServerContainerInstance *>::~Asura_Collection_Vector<Asura_ServerContainerInstance *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00F20000  Asura_Collection_Vector<Asura_ServerContainerInstance *>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00F20120  Asura_Collection_Vector<Asura_ServerContainerInstance *>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00F1F8D0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x00F1F860  Asura_Collection_Vector<Asura_ServerContainerInstance *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00F1F6C0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00F1F7D0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00F20AB0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00F20BA0  Asura_Collection_Vector<Asura_ServerContainerInstance *>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00F20190  Asura_Collection_Vector<Asura_ServerContainerInstance *>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00F20240  Asura_Collection_Vector<Asura_ServerContainerInstance *>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00F21E10  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00F21F90  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00F21BA0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_ServerContainerInstance *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00F21C10  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_ServerContainerInstance *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00F206F0  Asura_CollectionIterator_Factory<Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> > >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00F20290  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > >::Create<Asura_Collection_Vector<Asura_ServerContainerInstance *> const ,Asura_ServerContainerInstance * const>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00F20310  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > >::Create<Asura_Collection_Vector<Asura_ServerContainerInstance *>,Asura_ServerContainerInstance *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00F204C0  Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> > >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00F20670  Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> > >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00F1F190  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:77
//   0x00F1F250  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:77
//   0x00F1F1F0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:78
//   0x00F1F2B0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:78
//   0x00F1EE90  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:142
//   0x00F1EFD0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:142
//   0x00F1EDF0  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:215
//   0x00F1EF30  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:215
//   0x00F20910  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:227
//   0x00F20970  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:227
//   0x00F20FB0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:295
//   0x00F21640  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:295
//   0x00F1FD50  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:355
//   0x00F1FE60  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:355
//   0x00F1EC90  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x00F1ECF0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00F1ED50  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x00F1F130  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x00F1EC40  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x00F20850  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x00F208B0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x00F20DB0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x00F20C40  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x00F1FCA0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x00F1FD00  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x00F22000  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00F22070  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00F1F4D0  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x00F1F550  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x00F1F510  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_Collection> >::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:85
//   0x00F1F590  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_ServerContainerInstance_BaseConstraint> >::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:85
//   0x00F20760  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x00F1D250  Asura_Quat::Asura_Quat  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1000
//   0x00F18C90  Asura_ClientContainerInstance_Collection::GetSharedOrientQuat  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:857
//   0x00F18CD0  Asura_ClientContainerInstance_Collection::GetSharedPosition_Centre  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:858
//   0x00F18D10  Asura_ClientContainerInstance_Collection::GetSharedPosition_Pivot  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:859
//   0x00F18D50  Asura_ClientContainerInstance_Collection::IsMeshAttachDataValid  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:861
//   0x00F1DE50  Asura_Container_WaypointBlocker::GetWaypointBlockerFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1592
//   0x00F1B6E0  Asura_Container_FloatParam::Asura_Container_FloatParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:146
//   0x00F22180  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Collection>::Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Collection>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:176
//   0x00F222A0  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Health>::Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Health>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:176
//   0x00F223C0  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Mesh>::Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Mesh>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:176
//   0x00F224E0  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_TwoBodyConstraint>::Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_TwoBodyConstraint>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:176
//   0x00F22680  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_OneBodyConstraint>::Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_OneBodyConstraint>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:176
//   0x00F228D0  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_WaypointBlocker>::Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_WaypointBlocker>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:176
//   0x00F221F0  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Collection>::CreateInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:184
//   0x00F22310  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Health>::CreateInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:184
//   0x00F22430  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_Mesh>::CreateInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:184
//   0x00F22550  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_TwoBodyConstraint>::CreateInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:184
//   0x00F226F0  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_OneBodyConstraint>::CreateInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:184
//   0x00F22940  Asura_ContainerRegisterServerInstance<Asura_ServerContainerInstance_WaypointBlocker>::CreateInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:184
//   0x00F19BB0  Asura_Container_OverrideFlags::GetFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:404
//   0x00F16230  Asura_ServerContainerInstance_Properties::GetOwnerGuid  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:93
//   0x00F15930  Asura_ServerContainerInstance::FillPhysicsParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:143
//   0x00F15970  Asura_ServerContainerInstance::FillPhysicsParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:144
//   0x00F159B0  Asura_ServerContainerInstance::FillFloatParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:147
//   0x00F159F0  Asura_ServerContainerInstance::FillOverrideStates  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:153
//   0x00F15A30  Asura_ServerContainerInstance::FillSharedMeshCachedData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:156
//   0x00F15A70  Asura_ServerContainerInstance::StorePhysicsParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:160
//   0x00F15B20  Asura_ServerContainerInstance::ClampPosition  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:168
//   0x00F15BD0  Asura_ServerContainerInstance::ResetPhysicsParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:174
//   0x00F15C10  Asura_ServerContainerInstance::GetPhysicsVelocity  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:178
//   0x00F15C50  Asura_ServerContainerInstance::GetPhysicsPosition  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:181
//   0x00F15C90  Asura_ServerContainerInstance::GetStoredPhysicsData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:184
//   0x00F15CD0  Asura_ServerContainerInstance::GetCachedAABB  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:187
//   0x00F15D10  Asura_ServerContainerInstance::FindFromUniqueID_Internal  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:191
//   0x00F1BF40  Asura_ServerContainerInstance::GetParentCollection  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:217
//   0x00F1E1B0  Asura_ServerContainerInstance::GetParentCollection  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:218
//   0x00F15D70  Asura_ServerContainerInstance::ReadFromChunkStream  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:235
//   0x00F15DB0  Asura_ServerContainerInstance::WriteToChunkStream  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:236
//   0x00F15DF0  Asura_ServerContainerInstance::HasOnParentStateChangeEvent  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:256
//   0x00F1CD90  Asura_ServerContainerInstance::DebugRender_Default  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:261
//   0x00F174F0  Asura_ServerContainerInstance_Collection::GetStoredPhysicsData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:352
//   0x00F17530  Asura_ServerContainerInstance_Collection::GetInputState  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:377
//   0x00F1E1F0  Asura_ServerContainerInstance_Collection::GetChildCollection  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:396
//   0x00F16D90  Asura_ServerContainerInstance_Collection::GetChild  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:400
//   0x00F1E230  Asura_ServerContainerInstance_Collection::HasEvents  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:412
//   0x00F17570  Asura_ServerContainerInstance_Collection::HasOnParentStateChangeEvent  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:422
//   0x00F1AF70  Asura_ServerContainerInstance_Health::Initialise  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:459
//   0x00F1B360  Asura_ServerContainerInstance_Health::GetContainer  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:489
//   0x00F1B920  Asura_ServerContainerInstance_Mesh::GetStoredPhysicsData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:545
//   0x00F1CAF0  Asura_ServerContainerInstance_BaseConstraint::GetContainer  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:593
//   0x00F1CA90  Asura_ServerContainerInstance_BaseConstraint::GetInitialHealth  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:597
//   0x00F1CCE0  Asura_ServerContainerInstance_BaseConstraint::SetHealth  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:599
//   0x00F22600  Asura_ServerContainerInstance_TwoBodyConstraint::Asura_ServerContainerInstance_TwoBodyConstraint  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:631
//   0x00F227A0  Asura_ServerContainerInstance_OneBodyConstraint::Asura_ServerContainerInstance_OneBodyConstraint  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:668
//   0x00F1DBF0  Asura_ServerContainerInstance_WaypointBlocker::Initialise  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:696
//   0x00F1DE90  Asura_ServerContainerInstance_WaypointBlocker::GetContainer  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:700
//   0x00F1A750  Asura_ServerContainerInstance_Interface::GetEventContext  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:733
//   0x00F19270  Asura_ServerEntity_Container::IncrementNumPhysicsParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:235
//   0x00F192C0  Asura_ServerEntity_Container::IncrementNumOverrideStatesToSend  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:241
//   0x00F19310  Asura_ServerEntity_Container::IncrementNumSharedMeshCachedData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:245
//   0x00F160D0  Asura_ServerEntity_Container::FindEntityIncludingDestroyed  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:609
//   0x00F1D310  Asura_Physics_Constraint_RigidBodyData::GetRelativePosition  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:49
//   0x00F1D410  Asura_Physics_Constraint_RigidBodyData::GetRelativeJointSpace  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:50
//   0x00F1D2B0  Asura_Physics_Constraint_TwoBody::GetPositionRelativeToA  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:309
//   0x00F1D350  Asura_Physics_Constraint_TwoBody::GetPositionRelativeToB  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:310
//   0x00F1D3B0  Asura_Physics_Constraint_TwoBody::GetJointSpaceRelativeToA  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:312
//   0x00F1D450  Asura_Physics_Constraint_TwoBody::GetJointSpaceRelativeToB  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint.h:313
//   0x00F19F40  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F209D0  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F21D20  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F19FB0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F20A40  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F207B0  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
//   0x00F1D4B0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018C5020  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00F15E30  Asura_ServerContainerInstance::`scalar deleting destructor'  (no line entries)
//   0x00F175D0  Asura_ServerContainerInstance_Collection::`scalar deleting destructor'  (no line entries)
//   0x00F1AFF0  Asura_ServerContainerInstance_Health::`scalar deleting destructor'  (no line entries)
//   0x00F1B060  Asura_ServerContainerInstance_Health::~Asura_ServerContainerInstance_Health  (no line entries)
//   0x00F1B960  Asura_ServerContainerInstance_Mesh::`scalar deleting destructor'  (no line entries)
//   0x00F1C890  Asura_ServerContainerInstance_BaseConstraint::`scalar deleting destructor'  (no line entries)
//   0x00F1CE80  Asura_ServerContainerInstance_TwoBodyConstraint::`scalar deleting destructor'  (no line entries)
//   0x00F1D5E0  Asura_Container_PosOrient::operator=  (no line entries)
//   0x00F1DC50  Asura_ServerContainerInstance_WaypointBlocker::`scalar deleting destructor'  (no line entries)
//   0x00F22810  Asura_ServerContainerInstance_OneBodyConstraint::`scalar deleting destructor'  (no line entries)
//   0x00F22880  Asura_ServerContainerInstance_OneBodyConstraint::~Asura_ServerContainerInstance_OneBodyConstraint  (no line entries)

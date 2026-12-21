#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_ContainerInstance.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Core/Asura_Timers.h"
#include "Camera/Asura_Camera.h"
#include "Network/Asura_Network.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_Assert.h"
















// data: 0x01BA4A60
Asura_ResourceSet<Asura_Container,unsigned int,10> Asura_Container_System::s_xContainerSet("Container_Set");
// data: 0x01BA4A28
bool Asura_Container_System::s_bDoingStateChange = false;
// data: 0x01BA4A29
bool Asura_Container_System::s_bDoingActivate = false;
// data: 0x01BA4A2A
bool Asura_Container_System::s_bDoingDeactivate = false;
// data: 0x01BA4A2B
bool Asura_Container_System::s_bDoingCreate = false;
// data: 0x01BA4A2C
bool Asura_Container_System::s_bDoingDamageOverrideChange = false;
// data: 0x01BA4A2D
bool Asura_Container_System::s_bReportObjectCollision = false;
// data: 0x01BA4A2E
bool Asura_Container_System::s_bReportEnvironmentCollision = false;
// data: 0x01BA4A2F
bool Asura_Container_System::s_bReportObjectCollisionFX = false;
// data: 0x01BA4A30
bool Asura_Container_System::s_bReportEnvironmentCollisionFX = false;
// data: 0x01BA4A31
bool Asura_Container_System::s_bEnableHeartbeats = false;
// data: 0x01A2E004
unsigned int Asura_Container_System::s_uMaxPhysicsBlocksBeforeCulling = 64u;
// data: 0x01BA4A34
Asura_ContainerHeuristic_Base *Asura_Container_System::s_pxPhysicsBlockCullingHeuristic = NULL;


// data: 0x01BA5A74
Asura_Collection_Vector<Asura_ContainerInstance_HeuristicScore> Asura_Container_System::s_xPhysicsBlockCullingHeuristicScores(1024u);
// data: 0x01BA4A5C
Asura_Container_Handle Asura_Container_System::s_xCurrentClientInstanceInterfaceHandle;
// data: 0x01BA5A84
Asura_Collection_BinaryTree<Asura_Container_Handle,Asura_ReferenceWrapper<Asura_ContainerInterface_ClientInstance>,Asura_GeneralPurposeFunctors::LessThan<Asura_Container_Handle> > Asura_Container_System::s_xClientInstanceInterfaces;

// data: 0x01BA5A94
Asura_Collection_SortedVector<Asura_ContainerIdentifier_ClientInstance,Asura_ContainerIdentifier_ClientInstance,Asura_GeneralPurposeFunctors::LessThan<Asura_ContainerIdentifier_ClientInstance> > Asura_Container_System::s_xClientInstanceExternalMovements(1024u);
// data: 0x01BA5AA8
Asura_Collection_SortedVector<Asura_ContainerIdentifier_ClientInstance,Asura_ContainerIdentifier_ClientInstance,Asura_GeneralPurposeFunctors::LessThan<Asura_ContainerIdentifier_ClientInstance> > Asura_Container_System::s_xClientInstanceTicks(1024u);
// data: 0x01BA5ABC
Asura_Collection_MultiMap<float,Asura_ContainerIdentifier_ClientInstance> Asura_Container_System::s_xClientInstanceTimers(1024u);
// data: 0x01BA5AD4
Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > Asura_Container_System::s_xClientEntityEvents(32u);
// data: 0x01BA5AE8
Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > Asura_Container_System::s_xServerEntityEvents(32u);

// data: 0x01BA4A32
bool Asura_Container_System::s_bDebugRenderOffInstances = false;
// data: 0x01A2E008
unsigned int Asura_Container_System::s_uClientEntityDebugRenderGuid = 999u;
// data: 0x01A2E00C
unsigned int Asura_Container_System::s_uServerEntityDebugRenderGuid = 999u;
// data: 0x01BA4A38
unsigned int Asura_Container_System::s_uPrimitiveRenderCategory = 0u;
// data: 0x01BA4A33
bool Asura_Container_System::s_bDebugRenderInstanceStates = false;
// data: 0x01BA4A3C
bool Asura_Container_System::s_bDebugRenderLinearForceVolumes = false;
// data: 0x01BA4A40
float Asura_Container_System::s_fRenderLinearImpulseDuration = 0.0f;
// data: 0x01BA4A4C
unsigned int Asura_Container_System::s_uMaxClientInstancesTimers = 0u;
// data: 0x01BA4A48
unsigned int Asura_Container_System::s_uMaxClientInstancesTicks = 0u;
// data: 0x01BA4A44
unsigned int Asura_Container_System::s_uMaxClientInstancesExternalMovements = 0u;











// match: 0x00EEBD30
// Asura_ContainerHeuristic_Base::Asura_ContainerHeuristic_Base
Asura_ContainerHeuristic_Base::Asura_ContainerHeuristic_Base() : m_xObjectCentre(Asura_Maths::ZeroVector3), m_fObjectRadius(0.0f), m_uLastFrameRendered(0u)
{
    m_xObjectAABB.SetToPoint(m_xObjectCentre);
}











// match: 0x00EEBE80
// Asura_ContainerHeuristic_CurrentCameraVisibility::Asura_ContainerHeuristic_CurrentCameraVisibility
Asura_ContainerHeuristic_CurrentCameraVisibility::Asura_ContainerHeuristic_CurrentCameraVisibility()
    : m_xCameraPosition(Asura_Maths::ZeroVector3), m_xCameraForwards(0.0f, 0.0f, 1.0f)
{
}


// match: 0x00EEBFE0
// Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateObjectNearFarValue

float Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateObjectNearFarValue() const
{
    const float fFarDistance = 1000.0f;
    const float fNearDistance = 0.0f;

    Asura_Vector_3 xDistance;
    float fNormalisedDistance;
    float fDistanceOverRadius;
    float fClampedDistance;
    float fDistance;


    xDistance = m_xObjectCentre - m_xCameraPosition;
    fDistance = xDistance.Magnitude();
    fDistanceOverRadius = fDistance / m_fObjectRadius;
    fClampedDistance = Asura_Maths::ClampToRange(fDistanceOverRadius, fNearDistance, fFarDistance);


    fNormalisedDistance = (fClampedDistance - fNearDistance) / (fFarDistance - fNearDistance);


    return fNormalisedDistance;
}


// match: 0x00EEC310
// Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateObjectLookAtValue

float Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateObjectLookAtValue() const
{
    Asura_Vector_3 xDirection = m_xObjectCentre - m_xCameraPosition;



    xDirection.Normalise();
    float fDotProduct = xDirection * m_xCameraForwards;


    if (fDotProduct <= 0.0f) {

        return 1.0f;

    } else {

        return 1.0f - fDotProduct;
    }
}
// match: 0x00EEC3F0
float Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateObjectLastFrameRenderedValue() const
{
    const int iFramesSinceRendered = Asura_Timers::GetFrameNumber() - m_uLastFrameRendered;
    const float fFramesSinceRendered = static_cast<float>(iFramesSinceRendered);
    const float fClampedFramesSinceRendered = Asura_Maths::ClampToRange(fFramesSinceRendered, 0.0f, 50.0f);
    const float fNormalisedFramesSinceRendered = fClampedFramesSinceRendered / 50.0f;

    return fNormalisedFramesSinceRendered;
}


// match: 0x00EEC510
// Asura_ContainerHeuristic_CurrentCameraVisibility::BeginScoring
void Asura_ContainerHeuristic_CurrentCameraVisibility::BeginScoring()
{
    m_xCameraPosition = *Asura_Camera::GetPosition();
    Asura_Camera::GetForwardVector(m_xCameraForwards, false);
}


// match: 0x00EEC580
// Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateScore
bool Asura_ContainerHeuristic_CurrentCameraVisibility::CalculateScore(const unsigned int uOwnerGuid, const Asura_Container_PhysicsBlock &xPhysicsBlock, unsigned int &uScore, bool &bAlwaysCull) const
{
    const Asura_Physics_Object *pxPhysicsObject = xPhysicsBlock.GetPhysics();
    if (pxPhysicsObject == NULL) {

        return false;
    }

    const Asura_ClientEntity_Container *pxClientEntity = Asura_ClientEntity_Container::FindEntity(uOwnerGuid);
    const Asura_ClientContainerInstance *pxClientInstance = (pxClientEntity == NULL) ? NULL : pxClientEntity->FindFromUniqueID(xPhysicsBlock.m_uUniqueID);
    const unsigned int uLastFrameRendered = (pxClientInstance == NULL) ? 0u : pxClientInstance->GetLastFrameRendered();


    m_xObjectAABB = pxPhysicsObject->GetBoundingBox();
    m_xObjectCentre = m_xObjectAABB.CalculateCentre();
    m_fObjectRadius = m_xObjectAABB.CalculateRadius();
    m_uLastFrameRendered = uLastFrameRendered;

    {

        const float fLastFrameRendered = CalculateObjectLastFrameRenderedValue();
        const float fDistanceValue = CalculateObjectNearFarValue();
        const float fLookAtValue = CalculateObjectLookAtValue();


        uScore = 0u;
        uScore += Asura_Maths::FloatToInt_Chop(fLookAtValue * 100.0f);
        uScore += Asura_Maths::FloatToInt_Chop(fDistanceValue * 200.0f);
        uScore += Asura_Maths::FloatToInt_Chop(fLastFrameRendered * 300.0f);
    }

    return true;
}


// match: 0x00EEC8B0
// Asura_ContainerHeuristic_CurrentCameraVisibility::EndScoring
void Asura_ContainerHeuristic_CurrentCameraVisibility::EndScoring()
{

}










// match: 0x00EEC8F0
// Asura_Container_System::Initialise
void Asura_Container_System::Initialise()
{
    s_bDoingStateChange = false;
    s_bDoingActivate = false;
    s_bDoingDeactivate = false;
    s_bDoingCreate = false;
    s_bDoingDamageOverrideChange = false;



    Asura_CommandConsole::AddVar(L"Containers.MaxPhysicsBlocks", &s_uMaxPhysicsBlocksBeforeCulling, 1u, 0xFFFFu);



    Asura_CommandConsole::AddCmd(L"Containers.DumpExternalMovementData", ConsoleCommand_DumpExternalMovementData);
    Asura_CommandConsole::AddCmd(L"Containers.DumpTickData", ConsoleCommand_DumpTickData);
    Asura_CommandConsole::AddCmd(L"Containers.DumpTimersData", ConsoleCommand_DumpTimerData);





    s_uPrimitiveRenderCategory = Asura_Primitive_Render::RegisterCategory("Containers", true);


    Asura_CommandConsole::AddVar(L"Containers.Render.RenderOffInstances", &s_bDebugRenderOffInstances);
    Asura_CommandConsole::AddVar(L"Containers.Render.ClientEntityGuid", &s_uClientEntityDebugRenderGuid, 0u, 0x7FFFFFFFu);
    Asura_CommandConsole::AddVar(L"Containers.Render.ServerEntityGuid", &s_uServerEntityDebugRenderGuid, 0u, 0x7FFFFFFFu);
    Asura_CommandConsole::AddVar(L"Containers.Render.RenderStates", &s_bDebugRenderInstanceStates);
    Asura_CommandConsole::AddVar(L"Containers.Render.RenderLinearForceVolumes", &s_bDebugRenderLinearForceVolumes);
    Asura_CommandConsole::AddVar(L"Containers.Render.RenderLinearImpulseDuration", &s_fRenderLinearImpulseDuration, 0.0f, 60.0f);


}


// match: 0x00EECA90
// Asura_Container_System::Shutdown
void Asura_Container_System::Shutdown()
{
    s_xClientEntityEvents.Clear();
}


// match: 0x00EECAE0
// Asura_Container_System::Reset
void Asura_Container_System::Reset()
{

    s_xClientInstanceExternalMovements.Clear();
    s_xClientInstanceTicks.Clear();
    s_xClientInstanceTimers.Clear();

    s_xClientEntityEvents.Clear();
}


// match: 0x00EECB50
// Asura_Container_System::Update
void Asura_Container_System::Update()
{
    ASURA_CPU_PROFILE_START(ASURA_CPU_PROFILE__ENGINE_GREY_GREEN, "Container Update");
    UpdateCulling();
    UpdateTimers();
    UpdateTicks();
    UpdateExternalMovement();
    UpdateClientEvents();
    UpdateServerEvents();
    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_GREY_GREEN);
}



// match: 0x00EECBE0
// Asura_Container_System::DebugRender
void Asura_Container_System::DebugRender()
{

    Asura_Vector_2 xTextPosition(0.0f, 140.0f);

    DebugRenderExternalMovements(xTextPosition);
    DebugRenderTicks(xTextPosition);
    DebugRenderTimers(xTextPosition);
    DebugRenderCulling(xTextPosition);


    DebugRenderClientInterfaces();
}


































// match: 0x00EECCC0
// Asura_Container_System::FindContainer
Asura_Container *Asura_Container_System::FindContainer(unsigned int uContainerHash)
{
    Asura_Container *pxContainer = s_xContainerSet.GetResource(uContainerHash);
    return pxContainer;
}





// match: 0x00EECD20
// Asura_Container_System::CreateClientInstance
Asura_ClientContainerInstance *Asura_Container_System::CreateClientInstance(unsigned int uContainerHash, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
{
    if (uContainerHash == 0u) { return NULL; }

    Asura_Container *pxContainer = FindContainer(uContainerHash);
    if (pxContainer == NULL) { return NULL; }

    Asura_ClientContainerInstance *pxClientInstance = Asura_ContainerRegistry::CreateClientInstance(*pxContainer, xInterface, pxParent);
    if (pxClientInstance != NULL) {

        pxContainer->m_usNumClientInstances++;
    }
    return pxClientInstance;
}






// match: 0x00EECDD0
// Asura_Container_System::CreateClientInstanceBase
Asura_ClientContainerInstance *Asura_Container_System::CreateClientInstanceBase(unsigned int uContainerHash, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
{
    if (uContainerHash == 0u) { return NULL; }

    Asura_Container *pxContainer = FindContainer(uContainerHash);
    if (pxContainer == NULL) { return NULL; }

    unsigned int uClass = pxContainer->GetClassification();


    if (uClass == AsuraContainerClass_Attachment) {

        const Asura_Container_Attachment *const pxAttachment = static_cast<const Asura_Container_Attachment *>(pxContainer);
        uClass = pxAttachment->GetChildClassification();
    }

    if (!IsBaseClassification(uClass, xInterface)) {

        return NULL;
    }

    Asura_ClientContainerInstance *pxClientInstance = Asura_ContainerRegistry::CreateClientInstance(*pxContainer, xInterface, pxParent);
    if (pxClientInstance != NULL) {

        pxContainer->m_usNumClientInstances++;
    }
    return pxClientInstance;
}






// match: 0x00EECED0
// Asura_Container_System::IsBaseClassification
bool Asura_Container_System::IsBaseClassification(const unsigned int uClassification, const Asura_ContainerInterface_ClientInstance &xInterface)
{
















    return (uClassification == AsuraContainerClass_Collection) || (uClassification == AsuraContainerClass_Health) || (uClassification == AsuraContainerClass_WaypointBlocker);
}



// match: 0x00EECF40
// Asura_Container_System::DestroyClientInstance
void Asura_Container_System::DestroyClientInstance(Asura_ClientContainerInstance *pxInstance)
{
    if (pxInstance == NULL) return;

    const unsigned int uContainerHash = pxInstance->GetContainerHash();
    Asura_Container *pxContainer = FindContainer(uContainerHash);
    if (pxContainer != NULL) {

        if (pxContainer->m_usNumClientInstances > 0) {

            pxContainer->m_usNumClientInstances--;

        } else {

            ASURA_ASSERTF(0, "Instance count wrong for container (hash 0x%08x)", uContainerHash);
        }
    }

    Asura_ContainerIdentifier_ClientInstance xIdentifier(*pxInstance, 0u);


    UnregisterTick(xIdentifier);
    UnregisterTimer(xIdentifier);
    UnregisterExternalMovement(xIdentifier);

    delete pxInstance;
}





// match: 0x00EED140
// Asura_Container_System::CreateServerInstance
Asura_ServerContainerInstance *Asura_Container_System::CreateServerInstance(unsigned int uContainerHash, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
{
    if (uContainerHash == 0u) { return NULL; }

    Asura_Container *pxContainer = FindContainer(uContainerHash);
    if (pxContainer == NULL) { return NULL; }


    if (pxContainer->GetClassification() == AsuraContainerClass_Attachment) {

        const Asura_Container_Attachment *pxAttachment = static_cast<const Asura_Container_Attachment *>(pxContainer);
        return CreateServerInstance(pxAttachment->GetChildContainerHash(), xInterface, pxParent);
    }

    return Asura_ContainerRegistry::CreateServerInstance(*pxContainer, xInterface, pxParent);
}


// match: 0x00EED200
// Asura_Container_System::DestroyServerInstance
void Asura_Container_System::DestroyServerInstance(Asura_ServerContainerInstance *pxInstance)
{
    delete pxInstance;
}





// match: 0x00EED2A0
// Asura_Container_System::AddContainer
bool Asura_Container_System::AddContainer(Asura_Container *pxContainer)
{
    if (pxContainer == NULL) return false;

    const unsigned int uContainerHash = pxContainer->GetHash();
    ASURA_ASSERT(uContainerHash != ASURA_HASH_ID_UNSET, "Hash not set for Asura_Container!");



    Asura_Container **ppxOldContainer = s_xContainerSet.GetResourceAddress(uContainerHash);


    if (ppxOldContainer == NULL || (ppxOldContainer != NULL && *ppxOldContainer == NULL)) {

        bool bAdded = s_xContainerSet.AddResource(uContainerHash, *pxContainer, true);
        ASURA_ASSERTF(bAdded, "Failed to add container (hash 0x%08x) to resource set.", uContainerHash);
        return bAdded;
    }



    if (*ppxOldContainer != NULL) {


        const unsigned short usNewVersionNumber = pxContainer->GetVersionNumber();
        const unsigned short usOldVersionNumber = (*ppxOldContainer != NULL) ? (*ppxOldContainer)->GetVersionNumber() : 0;
        if (usNewVersionNumber > usOldVersionNumber) {


            delete *ppxOldContainer;
            *ppxOldContainer = pxContainer;
            return true;
        }




        ASURA_ASSERTF(usNewVersionNumber != usOldVersionNumber || usNewVersionNumber != 1, "Tried to add container (hash 0x%08x) to resource set twice", uContainerHash);
        return false;
    }


    ASURA_ASSERTF(false, "Found a null container by hash, how?");

    return false;
}

// match: 0x00EED660
// stop: reloc CRC only: bytes equal; ucIgnore scope 30 vs 31 and $LN base +2 (no source shape found)
// Asura_Container_System::UpdateCulling
void Asura_Container_System::UpdateCulling()
{

    if (!Asura_Network::IsServer()) {

        return;
    }


    s_xPhysicsBlockCullingHeuristicScores.Clear();


    if (s_pxPhysicsBlockCullingHeuristic != NULL) {

        PhysicsBlockStorageCollection &xPhysicsBlockStorageCollection = Asura_Container_PhysicsBlock_Storage::GetPhysicsBlockStorageCollection();
        Asura_ContainerHeuristic_Base &xHeuristic = *s_pxPhysicsBlockCullingHeuristic;


        xHeuristic.BeginScoring();


        for (Asura_ConstIterator_BinaryTree<PhysicsBlockStorageCollection, Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> > xStorageIterator(xPhysicsBlockStorageCollection.GetBegin()); xStorageIterator.IsIterating(); xStorageIterator.Next()) {

            const Asura_Container_PhysicsBlock_Storage &xPhysicsBlockStorage = xStorageIterator.GetData();
            const PhysicsBlockCollection &xPhysicsBlockCollection = xPhysicsBlockStorage.GetPhysicsBlockCollection();
            const unsigned int uGuid = xPhysicsBlockStorage.GetOwner();


            for (Asura_ConstIterator_BinaryTree<PhysicsBlockCollection, Asura_Container_PhysicsBlock> xBlockIterator = xPhysicsBlockCollection.GetBegin(); xBlockIterator.IsIterating(); xBlockIterator.Next()) {

                const Asura_Container_PhysicsBlock &xPhysicsBlock = xBlockIterator.GetData();
                if (xPhysicsBlock.IsPhysicsObjectCullingAllowed()) {

                    unsigned int uScore = 0u;
                    bool bAlwaysCull = false;
                    if (xHeuristic.CalculateScore(uGuid, xPhysicsBlock, uScore, bAlwaysCull)) {

                        const unsigned int uUniqueID = xPhysicsBlock.m_uUniqueID;
                        Asura_ContainerInstance_HeuristicScore xNewScore(uGuid, uUniqueID, uScore, bAlwaysCull);


                        s_xPhysicsBlockCullingHeuristicScores.PushBack(xNewScore);
                    }
                }
            }
        }

        xHeuristic.EndScoring();


        if (s_xPhysicsBlockCullingHeuristicScores.GetSize() > 0) {

            const unsigned int uLastScore = s_xPhysicsBlockCullingHeuristicScores.GetSize() - 1;


            Asura_CollectionHelper_Algorithms::Sort(s_xPhysicsBlockCullingHeuristicScores.GetBegin(), s_xPhysicsBlockCullingHeuristicScores.GetEnd());


            unsigned int uNumActiveBlocks = s_xPhysicsBlockCullingHeuristicScores.GetSize();
            for (unsigned int u = uLastScore; ; --u) {

                const Asura_ContainerInstance_HeuristicScore &xScore = s_xPhysicsBlockCullingHeuristicScores[u];


                if (!xScore.ShouldAlwaysCull() && uNumActiveBlocks < s_uMaxPhysicsBlocksBeforeCulling) {

                    return;
                }

                const unsigned int uGuid = xScore.GetGuid();
                Asura_ServerEntity_Container *pxServer = Asura_ServerEntity_Container::FindEntity(uGuid, true);

                if (pxServer == NULL) {

                    ASURA_ASSERTF(false, "Failed to find server-entity %d for Container", uGuid);

                } else {

                    const unsigned int uUniqueID = xScore.GetUniqueID();

                    pxServer->ForceOff(uUniqueID, true);
                }








                --uNumActiveBlocks;

                if (u == 0u) {

                    return;
                }
            }
        }
    }
}

// match: 0x00EEDD90
// stop: Asura_Collection_BinaryTree takes the Asura_Container_Handle key (and data) by value; the target passes them by const reference
// Asura_Container_System::RegisterClientInstanceInterface
Asura_Container_Handle Asura_Container_System::RegisterClientInstanceInterface(Asura_ContainerInterface_ClientInstance &xInterface)
{

    s_xCurrentClientInstanceInterfaceHandle++;


    while (!s_xClientInstanceInterfaces.Insert(s_xCurrentClientInstanceInterfaceHandle, Asura_ReferenceWrapper<Asura_ContainerInterface_ClientInstance>(xInterface))) {

        s_xCurrentClientInstanceInterfaceHandle++;
    }


    return s_xCurrentClientInstanceInterfaceHandle;
}

// match: 0x00EEDF10
// stop: Asura_Collection_BinaryTree takes the Asura_Container_Handle key (and data) by value; the target passes them by const reference
// Asura_Container_System::UnregisterClientInstanceInterface
bool Asura_Container_System::UnregisterClientInstanceInterface(Asura_Container_Handle xInstanceHandle)
{
    return s_xClientInstanceInterfaces.Erase(xInstanceHandle);
}

// match: 0x00EEDF60
// stop: Asura_Collection_BinaryTree takes the Asura_Container_Handle key (and data) by value; the target passes them by const reference
// Asura_Container_System::FindClientInstanceInterface
Asura_ContainerInterface_ClientInstance *Asura_Container_System::FindClientInstanceInterface(const Asura_Container_Handle &xHandle)
{
    Asura_Iterator_BinaryTree<ClientInstanceInterfaceCollection, Asura_ReferenceWrapper<Asura_ContainerInterface_ClientInstance> > xIterator = s_xClientInstanceInterfaces.FindIterator(xHandle);

    if (xIterator.IsValid()) {

        Asura_ContainerInterface_ClientInstance &xInterface = xIterator.GetData();

        return &xInterface;

    } else {

        return NULL;
    }
}



// match: 0x00EEE040
// Asura_Container_System::RegisterTimer
bool Asura_Container_System::RegisterTimer(const float fDuration, const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    const float fCurrentTime = Asura_Timers::GetLocalScaledTime();
    const float fEndTime = fCurrentTime + fDuration;


    return s_xClientInstanceTimers.Insert(fEndTime, xIdentifier);
}



// match: 0x00EEE0C0
// Asura_Container_System::UnregisterTimer
bool Asura_Container_System::UnregisterTimer(const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    bool bRemoved = false;

    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<float,Asura_ContainerIdentifier_ClientInstance> > >,Asura_ContainerIdentifier_ClientInstance> xIterator = s_xClientInstanceTimers.GetBegin();
    while (xIterator.IsIterating()) {

        const Asura_ContainerIdentifier_ClientInstance &xData = xIterator.GetData();



        if (xData.GetHandle() == xIdentifier.GetHandle() && xData.GetUniqueID() == xIdentifier.GetUniqueID()) {

            s_xClientInstanceTimers.Erase(xIterator);
            bRemoved = true;

        } else {

            xIterator.Next();
        }
    }

    return bRemoved;
}


// match: 0x00EEE2E0
// Asura_Container_System::UpdateTimers
void Asura_Container_System::UpdateTimers()
{
    const float fCurrentTime = Asura_Timers::GetLocalScaledTime();
    Asura_IteratorAdapter_KeyDataPair<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<float,Asura_ContainerIdentifier_ClientInstance> > >,Asura_ContainerIdentifier_ClientInstance> xIterator = s_xClientInstanceTimers.GetBegin();

    {

        const unsigned int uNumTimers = s_xClientInstanceTimers.GetSize();


        if (s_uMaxClientInstancesTimers < uNumTimers) {

            s_uMaxClientInstancesTimers = uNumTimers;
        }
    }



    while (xIterator.IsIterating() && fCurrentTime >= xIterator.GetKey()) {

        const Asura_ContainerIdentifier_ClientInstance &xIdentifier = xIterator.GetData();
        Asura_ClientContainerInstance *pxInstance = xIdentifier.GetInstance();


        if (pxInstance == NULL) {




            s_xClientInstanceTimers.Erase(xIterator);

        } else {

            const unsigned int uContextHash = xIdentifier.GetContextHash();



            s_xClientInstanceTimers.Erase(xIterator);

            pxInstance->OnTimerExpired(uContextHash);
        }
    }
}



// match: 0x00EEE490
// Asura_Container_System::RegisterTick
bool Asura_Container_System::RegisterTick(const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    if (s_xClientInstanceTicks.Contains(xIdentifier)) {

        return true;

    } else {


        if (s_xClientInstanceTicks.IsFull()) {

            ConsoleCommand_DumpTickData(false);
        }

        return s_xClientInstanceTicks.Insert(xIdentifier);
    }
}


// match: 0x00EEE530
// Asura_Container_System::UnregisterTick
bool Asura_Container_System::UnregisterTick(const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    return s_xClientInstanceTicks.Erase(xIdentifier);
}


// match: 0x00EEE580
// Asura_Container_System::IsInTickRegister
bool Asura_Container_System::IsInTickRegister(const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    return s_xClientInstanceTicks.Contains(xIdentifier);
}


// match: 0x00EEE5D0
// Asura_Container_System::UpdateTicks
void Asura_Container_System::UpdateTicks()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ContainerIdentifier_ClientInstance> > xIterator = s_xClientInstanceTicks.GetBegin();

    {

        const unsigned int uNumTicks = s_xClientInstanceTicks.GetSize();


        if (s_uMaxClientInstancesTicks < uNumTicks) {

            s_uMaxClientInstancesTicks = uNumTicks;
        }
    }



    while (xIterator.IsIterating()) {

        const Asura_ContainerIdentifier_ClientInstance &xIdentifier = xIterator.GetData();
        Asura_ClientContainerInstance *pxInstance = xIdentifier.GetInstance();

        if (pxInstance == NULL) {


            s_xClientInstanceTicks.Erase(xIterator);

        } else {


            pxInstance->OnTick();
            xIterator.Next();
        }
    }
}



// match: 0x00EEE700
// Asura_Container_System::RegisterExternalMovement
bool Asura_Container_System::RegisterExternalMovement(const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    if (s_xClientInstanceExternalMovements.Contains(xIdentifier)) {

        return true;

    } else {


        if (s_xClientInstanceExternalMovements.IsFull()) {

            ConsoleCommand_DumpExternalMovementData(false);
        }

        return s_xClientInstanceExternalMovements.Insert(xIdentifier);
    }
}


// match: 0x00EEE7A0
// Asura_Container_System::UnregisterExternalMovement
bool Asura_Container_System::UnregisterExternalMovement(const Asura_ContainerIdentifier_ClientInstance &xIdentifier)
{
    return s_xClientInstanceExternalMovements.Erase(xIdentifier);
}


// match: 0x00EEE7F0
// Asura_Container_System::UpdateExternalMovement
void Asura_Container_System::UpdateExternalMovement()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ContainerIdentifier_ClientInstance> > xIterator = s_xClientInstanceExternalMovements.GetBegin();

    {

        const unsigned int uNumExternalMovements = s_xClientInstanceExternalMovements.GetSize();


        if (s_uMaxClientInstancesExternalMovements < uNumExternalMovements) {

            s_uMaxClientInstancesExternalMovements = uNumExternalMovements;
        }
    }



    while (xIterator.IsIterating()) {

        const Asura_ContainerIdentifier_ClientInstance &xIdentifier = xIterator.GetData();
        Asura_ClientContainerInstance *pxInstance = xIdentifier.GetInstance();

        if (pxInstance == NULL) {


            s_xClientInstanceExternalMovements.Erase(xIterator);

        } else {


            pxInstance->OnExternalMovement();
            xIterator.Next();
        }
    }
}




// match: 0x00EEE920
// Asura_Container_System::RegisterClientEntityForHandleEvents
bool Asura_Container_System::RegisterClientEntityForHandleEvents(unsigned int uGuid)
{

    return s_xClientEntityEvents.Insert(uGuid, uGuid);
}


// match: 0x00EEE980
// Asura_Container_System::UpdateClientEvents
void Asura_Container_System::UpdateClientEvents()
{
    if (s_xClientEntityEvents.IsEmpty()) {


        return;
    }




    for (Asura_ConstIterator_HashTable<EntityGuidHashTable, unsigned int, Asura_CollectionNode_HashTable<unsigned int, unsigned int> > xIter(s_xClientEntityEvents.BeginIteration());
         xIter.IsIterating();
         xIter.Next()) {

        const unsigned int uGuid = xIter.GetData();
        Asura_ClientEntity_Container *pxClientEntity = Asura_ClientEntity_Container::FindEntity(uGuid);
        if (pxClientEntity != NULL) {

            pxClientEntity->HandleEvents();
        }
    }


    s_xClientEntityEvents.Clear();
}



// match: 0x00EEEA90
// Asura_Container_System::RegisterServerEntityForHandleEvents
bool Asura_Container_System::RegisterServerEntityForHandleEvents(unsigned int uGuid)
{

    return s_xServerEntityEvents.Insert(uGuid, uGuid);
}


// match: 0x00EEEAF0
// Asura_Container_System::UpdateServerEvents
void Asura_Container_System::UpdateServerEvents()
{
    if (s_xServerEntityEvents.IsEmpty()) {


        return;
    }




    for (Asura_ConstIterator_HashTable<EntityGuidHashTable, unsigned int, Asura_CollectionNode_HashTable<unsigned int, unsigned int> > xIter(s_xServerEntityEvents.BeginIteration());
         xIter.IsIterating();
         xIter.Next()) {

        const unsigned int uGuid = xIter.GetData();
        Asura_ServerEntity_Container *pxServerEntity = Asura_ServerEntity_Container::FindEntity(uGuid, true);
        if (pxServerEntity != NULL && pxServerEntity->IsEntityActive()) {

            pxServerEntity->HandleEvents();
        }
    }


    s_xServerEntityEvents.Clear();
}



// match: 0x00EEEC20
// Asura_Container_System::ConsoleCommand_DumpExternalMovementData
bool Asura_Container_System::ConsoleCommand_DumpExternalMovementData(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Dumps the current state of all container-instances with \"OnExternalMovement()\" events to the output window.");
        return true;

    } else {

        Asura_CommandConsole::Printf(L"Dumping client-instances registered for \"OnExternalMovement()\" event...");
        __Asura_OutputToDebugger("\nDumping client-instances registered for \"OnExternalMovement()\" event...\n");

        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ContainerIdentifier_ClientInstance> > xIterator(s_xClientInstanceExternalMovements.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {

            const Asura_ContainerIdentifier_ClientInstance &xIdentifier = xIterator.GetData();
            const Asura_ClientContainerInstance *pxInstance = xIdentifier.GetInstance();

            if (pxInstance == NULL) {

                __Asura_OutputToDebugger("- Interface %d, unique-ID %08X (context-hash = %08X)\n", xIdentifier.GetHandle().GetValue(), xIdentifier.GetUniqueID(), xIdentifier.GetContextHash());

            } else {

                __Asura_OutputToDebugger("- Interface %d, unique-ID %08X, container %08X, classification %d (context-hash = %08X)\n", xIdentifier.GetHandle().GetValue(), xIdentifier.GetUniqueID(), pxInstance->GetContainerHash(), pxInstance->GetClassification(), xIdentifier.GetContextHash());
            }
        }

        __Asura_OutputToDebugger("...done.\n\n");
        return true;
    }
}
// match: 0x00EEEE10
bool Asura_Container_System::ConsoleCommand_DumpTickData(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Dumps the current state of all container-instances with \"OnTick()\" events to the output window.");
        return true;

    } else {

        Asura_CommandConsole::Printf(L"Dumping client-instances registered for \"OnTick()\" event...");
        __Asura_OutputToDebugger("\nDumping client-instances registered for \"OnTick()\" event...\n");

        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ContainerIdentifier_ClientInstance> > xIterator(s_xClientInstanceTicks.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {

            const Asura_ContainerIdentifier_ClientInstance &xIdentifier = xIterator.GetData();
            const Asura_ClientContainerInstance *pxInstance = xIdentifier.GetInstance();

            if (pxInstance == NULL) {

                __Asura_OutputToDebugger("- Interface %d, unique-ID %08X (context-hash = %08X)\n", xIdentifier.GetHandle().GetValue(), xIdentifier.GetUniqueID(), xIdentifier.GetContextHash());

            } else {

                __Asura_OutputToDebugger("- Interface %d, unique-ID %08X, container %08X, classification %d (context-hash = %08X)\n", xIdentifier.GetHandle().GetValue(), xIdentifier.GetUniqueID(), pxInstance->GetContainerHash(), pxInstance->GetClassification(), xIdentifier.GetContextHash());
            }
        }

        __Asura_OutputToDebugger("...done.\n\n");
        return true;
    }
}
// match: 0x00EEF000
bool Asura_Container_System::ConsoleCommand_DumpTimerData(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"Dumps the current state of all container-instances with \"OnTimerExpired()\" events to the output window.");
        return true;

    } else {

        const float fCurrentTime = Asura_Timers::GetLocalScaledTime();

        Asura_CommandConsole::Printf(L"Dumping client-instances registered for \"OnTimerExpired()\" event...");
        __Asura_OutputToDebugger("\nDumping client-instances registered for \"OnTimerExpired()\" event...\n");

        for (Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<float,Asura_ContainerIdentifier_ClientInstance> > >,const Asura_ContainerIdentifier_ClientInstance> xIterator(s_xClientInstanceTimers.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {

            const float fExpiryTime = xIterator.GetKey();
            const float fDuration = fExpiryTime - fCurrentTime;
            const Asura_ContainerIdentifier_ClientInstance &xIdentifier = xIterator.GetData();
            const Asura_ClientContainerInstance *pxInstance = xIdentifier.GetInstance();

            if (pxInstance == NULL) {

                __Asura_OutputToDebugger("- Expires in %.3fs, Interface %d, unique-ID %08X (context-hash = %08X)\n", fDuration, xIdentifier.GetHandle().GetValue(), xIdentifier.GetUniqueID(), xIdentifier.GetContextHash());

            } else {

                __Asura_OutputToDebugger("- Expires in %.3fs, Interface %d, unique-ID %08X, container %08X, classification %d (context-hash = %08X)\n", fDuration, xIdentifier.GetHandle().GetValue(), xIdentifier.GetUniqueID(), pxInstance->GetContainerHash(), pxInstance->GetClassification(), xIdentifier.GetContextHash());
            }
        }

        __Asura_OutputToDebugger("...done.\n\n");
        return true;
    }
}




// match: 0x00EEF240
// Asura_Container_System::DebugRenderClientInterfaces
void Asura_Container_System::DebugRenderClientInterfaces()
{

    for (Asura_ConstIterator_BinaryTree<ClientInstanceInterfaceCollection, Asura_ReferenceWrapper<Asura_ContainerInterface_ClientInstance> > xIterator(s_xClientInstanceInterfaces.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ContainerInterface_ClientInstance &xInterface = xIterator.GetData();

        xInterface.DebugRender(); }

}
// match: 0x00EEF340
// Asura_Container_System::DebugRenderCulling
void Asura_Container_System::DebugRenderCulling(Asura_Vector_2 &xTextPosition)
{
    const unsigned int uColour = 0xFFFFFFFF;


    Asura_CollectionHelper_Algorithms::Sort(s_xPhysicsBlockCullingHeuristicScores.GetBegin(), s_xPhysicsBlockCullingHeuristicScores.GetEnd());


    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "%d instances scored (max = %d):", s_xPhysicsBlockCullingHeuristicScores.GetSize(), s_uMaxPhysicsBlocksBeforeCulling);
    xTextPosition[1] += 14.0f;


    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ContainerInstance_HeuristicScore> > xIterator(s_xPhysicsBlockCullingHeuristicScores.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ContainerInstance_HeuristicScore &xScore = xIterator.GetData();
        const unsigned int uGuid = xScore.GetGuid();
        const unsigned int uUniqueID = xScore.GetUniqueID();
        const unsigned int uScore = xScore.GetScore();
        const Asura_ClientEntity_Container *pxClientContainer = Asura_ClientEntity_Container::FindEntity(uGuid);


        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "- GUID = %d (ID = %08X), Score = %d", uGuid, uUniqueID, uScore);
        xTextPosition[1] += 14.0f;


        if (pxClientContainer != NULL) {

            const Asura_Container_PhysicsBlock *pxPhysicsBlock = pxClientContainer->GetStoredPhysicsData(uUniqueID);
            const Asura_Physics_Object *pxPhysicsObject = (pxPhysicsBlock == NULL) ? NULL : pxPhysicsBlock->GetPhysics();

            if (pxPhysicsObject != NULL) {

                const Asura_Bounding_Box &xAABB = pxPhysicsObject->GetBoundingBox();
                Asura_Vector_3 xCentre = xAABB.CalculateCentre();
                const float fRadius = xAABB.CalculateRadius();
                const unsigned int uSphereColour = 0x40FFFFFF;


                Asura_Primitive_Render::DrawSphereWorld(xCentre, fRadius, uSphereColour, 16u, 8u);
                Asura_Primitive_Render::DrawTextWorld(xCentre, uColour, "GUID = %d (ID = %08X)\nScore = %d", uGuid, uUniqueID, uScore);
            }
        } }

}
// match: 0x00EEF690
void Asura_Container_System::DebugRenderExternalMovements(Asura_Vector_2 &xTextPosition)
{
    const unsigned int uColour = 0xFFFFFFFF;
    const unsigned int uNumInstances = s_xClientInstanceExternalMovements.GetSize();


    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "OnExternalMovement(): %d instances (max = %d):", uNumInstances, s_uMaxClientInstancesExternalMovements);
    xTextPosition[1] += 14.0f;
}
// match: 0x00EEF750
void Asura_Container_System::DebugRenderTicks(Asura_Vector_2 &xTextPosition)
{
    const unsigned int uColour = 0xFFFFFFFF;
    const unsigned int uNumInstances = s_xClientInstanceTicks.GetSize();


    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "OnTick(): %d instances (max = %d):", uNumInstances, s_uMaxClientInstancesTicks);
    xTextPosition[1] += 14.0f;
}
// match: 0x00EEF810
void Asura_Container_System::DebugRenderTimers(Asura_Vector_2 &xTextPosition)
{
    const unsigned int uColour = 0xFFFFFFFF;
    const unsigned int uNumInstances = s_xClientInstanceTimers.GetSize();


    Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uColour, "OnTimerExpired(): %d instances (max = %d):", uNumInstances, s_uMaxClientInstancesTimers);
    xTextPosition[1] += 14.0f;
}

#include "Entity/Container/Asura_ContainerEvent.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Events/Asura_EventContext.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/Container/Asura_ContainerEventContext.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Entity/Container/Asura_Container_Messages.h"

// data: 0x0195FB58
const unsigned int Asura_EventCondition_ContainerCollectionStateChangedTo::s_uChunkVersion = 1;
// data: 0x0195FB5C
const unsigned int Asura_EventCondition_ContainerCollectionParentStateChangedTo::s_uChunkVersion = 1;
// data: 0x0195FB60
const unsigned int Asura_EventCondition_ContainerCollectionChildStateChangedTo::s_uChunkVersion = 1;
// data: 0x0195FB64
const unsigned int Asura_EventCondition_ContainerMeshAnimFinished::s_uChunkVersion = 1;
// data: 0x0195FB68
const unsigned int Asura_EventAction_ContainerCollectionApplyDamageTo::s_uChunkVersion = 1;
// data: 0x0195FB6C
const unsigned int Asura_EventAction_ContainerCollectionApplyDamageToParent::s_uChunkVersion = 1;
// data: 0x0195FB70
const unsigned int Asura_EventAction_ContainerCollectionApplyDamageToChild::s_uChunkVersion = 2;
// data: 0x0195FB74
const unsigned int Asura_EventAction_ContainerAttachmentPlayOneshotPFX::s_uChunkVersion = 1;
// data: 0x0195FB78
const unsigned int Asura_EventAction_ContainerEntitySendMessages::s_uChunkVersion = 1;
// data: 0x0195FB7C
const unsigned int Asura_EventAction_ContainerCollectionChangeInputState::s_uChunkVersion = 2;


















namespace Asura_ContainerEvent_Helper {

// match: 0x00EFD3A0
bool HasStateChangedOnClient(const Asura_EventContextCollection &xContexts, const unsigned int uUniqueID, const unsigned int uStateHash, Asura_Collection_Vector<unsigned int> &xCurrentStates)
{
    const Asura_EventContext_ClientEntityContainer *pxContext = NULL;
    if (!xContexts.Find(pxContext)) {


        return false;
    }

    const Asura_ClientContainerInstance *pxInstance = pxContext->FindInstanceFromUniqueID(uUniqueID);
    if (pxInstance != NULL && pxInstance->GetClassification() == AsuraContainerClass_Collection) {

        const Asura_ClientContainerInstance_Collection *pxInstanceCollection = static_cast<const Asura_ClientContainerInstance_Collection *>(pxInstance);
        const Asura_Container_InputState &xInputState = pxInstanceCollection->GetCurrentState();
        const unsigned int uNumInputs = xInputState.GetNumInputs();

        const Asura_ClientContainerInstance_Health *pxInstanceHealth = pxInstanceCollection->FindHealth(false);
        const float fHealthPercentage = (pxInstanceHealth == NULL) ? 100.0f : pxInstanceHealth->GetHealthPercent();

        const Asura_Container_Collection &xCollection = pxInstanceCollection->GetContainer();
        const Asura_ContainerStateMachine &xStateMachine = xCollection.GetStateMachine();


        for (unsigned int u = 0; u < uNumInputs; ++u) {

            const unsigned int uNewStateHash = xStateMachine.GetDamageOverrideState(xInputState, fHealthPercentage, u);


            if (xCurrentStates[u] != uNewStateHash) {


                xCurrentStates[u] = uNewStateHash;

                if (uNewStateHash == uStateHash) {


                    return true;
                }
            }
        }


        return false;
    }


    return false;
}






// match: 0x00EFD5F0
bool HasStateChangedOnServer(const Asura_EventContextCollection &xContexts, const unsigned int uUniqueID, const unsigned int uStateHash, Asura_Collection_Vector<unsigned int> &xCurrentStates)
{
    const Asura_EventContext_ServerContainerInstance_Collection *pxConstContext = NULL;
    if (!xContexts.Find(pxConstContext)) {


        return false;
    }

    Asura_EventContext_ServerContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ServerContainerInstance_Collection *>(pxConstContext);
    Asura_ServerContainerInstance *pxInstance = pxContext->FindInstanceFromUniqueID(uUniqueID);

    if (pxInstance != NULL && pxInstance->GetClassification() == AsuraContainerClass_Collection) {

        Asura_ServerContainerInstance_Collection *pxInstanceCollection = static_cast<Asura_ServerContainerInstance_Collection *>(pxInstance);

        const Asura_Container_InputState &xInputState = pxInstanceCollection->GetInputState();
        const unsigned int uNumInputs = xInputState.GetNumInputs();

        const Asura_ServerContainerInstance_Health *pxInstanceHealth = pxInstanceCollection->FindHealth(false);
        const float fHealthPercentage = (pxInstanceHealth == NULL) ? 100.0f : pxInstanceHealth->GetHealthPercent();

        const Asura_Container_Collection &xCollection = pxInstanceCollection->GetContainer();
        const Asura_ContainerStateMachine &xStateMachine = xCollection.GetStateMachine();


        for (unsigned int u = 0; u < uNumInputs; ++u) {

            const unsigned int uNewStateHash = xStateMachine.GetDamageOverrideState(xInputState, fHealthPercentage, u);


            if (xCurrentStates[u] != uNewStateHash) {


                xCurrentStates[u] = uNewStateHash;

                if (uNewStateHash == uStateHash) {


                    return true;
                }
            }
        }


        return false;
    }


    return false;
}
}







// data: 0x01BA5EBC
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerCollectionStateChangedTo::Cache> g_xAsura_AbstractClassFactory_Registration174;










// match: 0x00EFD850
Asura_EventCondition_ContainerCollectionStateChangedTo::Cache::Cache(const Asura_EventCondition_ContainerCollectionStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts)
    : Asura_EventCondition::Cache(xCondition, xContexts), m_uUniqueID(0xFFFFFFFFu), m_uStateHash(xCondition.GetStateHash())
{
}









// match: 0x00EFDA90
void Asura_EventCondition_ContainerCollectionStateChangedTo::Cache::InitialiseClient(const Asura_EventContextCollection &xContexts)
{
    const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID)) {

        m_uUniqueID = pxContext_UniqueID->GetUniqueID();
    }

    if (m_uUniqueID == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Couldn't find unique ID for event condition");
        return;
    }

    const Asura_EventContext_ClientContainerInstance_Collection *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {

        Asura_EventContext_ClientContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ClientContainerInstance_Collection *>(pxConstContext);

        Asura_ClientContainerInstance *pxInstanceRoot = pxContext->GetInstance();
        if (pxInstanceRoot != NULL) {

            const Asura_ClientContainerInstance_Collection *pxInstanceCollection = pxInstanceRoot->FindFromUniqueID_Collection(m_uUniqueID);
            if (pxInstanceCollection == NULL) {

                ASURA_ASSERTF(false, "Failed to find collection-instance with unique ID 0x%08X", m_uUniqueID);

                return;
            }
            const Asura_Container_InputState &xInputState = pxInstanceCollection->GetCurrentState();
            const unsigned int uNumInputs = xInputState.GetNumInputs();


            m_xCurrentStates.Reserve(uNumInputs);
            for (unsigned int u = 0; u < uNumInputs; ++u) {

                if (m_xCurrentStates.PushBack(0)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later scopes and labels need it
            }
        }
    }

}









// match: 0x00EFDDB0
void Asura_EventCondition_ContainerCollectionStateChangedTo::Cache::InitialiseServer(const Asura_EventContextCollection &xContexts)
{
    const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID)) {

        m_uUniqueID = pxContext_UniqueID->GetUniqueID();
    }

    if (m_uUniqueID == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Couldn't find unique ID for event condition");
        return;
    }

    const Asura_EventContext_ServerContainerInstance_Collection *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {

        Asura_EventContext_ServerContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ServerContainerInstance_Collection *>(pxConstContext);

        Asura_ServerContainerInstance *pxInstanceRoot = pxContext->GetInstance();
        if (pxInstanceRoot != NULL) {

            const Asura_ServerContainerInstance_Collection *pxInstanceCollection = pxInstanceRoot->FindFromUniqueID_Collection(m_uUniqueID);
            if (pxInstanceCollection == NULL) {

                ASURA_ASSERTF(false, "Failed to find collection-instance with unique ID 0x%08X", m_uUniqueID);

                return;
            }
            const Asura_Container_InputState &xInputState = pxInstanceCollection->GetInputState();
            const unsigned int uNumInputs = xInputState.GetNumInputs();


            m_xCurrentStates.Reserve(uNumInputs);
            for (unsigned int u = 0; u < uNumInputs; ++u) {

                if (m_xCurrentStates.PushBack(0)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later scopes and labels need it
            }
        }
    }

}









// match: 0x00EFE0A0
bool Asura_EventCondition_ContainerCollectionStateChangedTo::Cache::IsConditionMet(const Asura_EventContextCollection &xContexts) const
{
    const bool bNeedsInitialising = (m_uUniqueID == 0xFFFFFFFFu);
    Asura_EventCondition_ContainerCollectionStateChangedTo::Cache *pxNonConstThis = const_cast<Asura_EventCondition_ContainerCollectionStateChangedTo::Cache *>(this);

    const unsigned int uFlags = xContexts.GetFlags();
    if (uFlags & 1) {

        if (bNeedsInitialising) {

            pxNonConstThis->InitialiseServer(xContexts);
        }
        return IsConditionMetOnServer(xContexts);

    } else if (uFlags & 2) {

        if (bNeedsInitialising) {

            pxNonConstThis->InitialiseClient(xContexts);
        }
        return IsConditionMetOnClient(xContexts);

    } else {

        return false;
    }
}









// match: 0x00EFE180
bool Asura_EventCondition_ContainerCollectionStateChangedTo::Cache::IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const
{
    return Asura_ContainerEvent_Helper::HasStateChangedOnClient(xContexts, m_uUniqueID, m_uStateHash, m_xCurrentStates);
}









// match: 0x00EFE1F0
bool Asura_EventCondition_ContainerCollectionStateChangedTo::Cache::IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const
{
    return Asura_ContainerEvent_Helper::HasStateChangedOnServer(xContexts, m_uUniqueID, m_uStateHash, m_xCurrentStates);
}


















// data: 0x01BA5EC0
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerCollectionStateChangedTo> g_xAsura_AbstractClassFactory_Registration378;









// match: 0x00EFE260
Asura_EventCondition_ContainerCollectionStateChangedTo::Asura_EventCondition_ContainerCollectionStateChangedTo(const Asura_EventCondition_ContainerCollectionStateChangedTo &xOther)
    : Asura_EventCondition(xOther), m_uHash(xOther.m_uHash), m_uStateHash(xOther.m_uStateHash)
{
}









// match: 0x00EFE4F0
Asura_EventCondition_ContainerCollectionStateChangedTo &Asura_EventCondition_ContainerCollectionStateChangedTo::operator=(const Asura_EventCondition_ContainerCollectionStateChangedTo &xOther)
{
    Asura_EventCondition::operator=(xOther);
    m_uHash = xOther.m_uHash;
    m_uStateHash = xOther.m_uStateHash;
    return *this;
}









// match: 0x00EFE5B0
bool Asura_EventCondition_ContainerCollectionStateChangedTo::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 2) || (uFlags & 1);
}









// match: 0x00EFE640
bool Asura_EventCondition_ContainerCollectionStateChangedTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_uHash;
        xStream >> m_uStateHash;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventCondition_ContainerCollectionStateChangedTo\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}









// match: 0x00EFE7A0
bool Asura_EventCondition_ContainerCollectionStateChangedTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uHash;
    xStream << m_uStateHash;
    return true;
}











// data: 0x01BA5EC4
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache> g_xAsura_AbstractClassFactory_Registration488;









// match: 0x00EFE820
Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache::Cache(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts)
    : Asura_EventCondition::Cache(xCondition, xContexts), m_uUniqueID(0xFFFFFFFFu), m_uStateHash(xCondition.GetStateHash())
{
}




// match: 0x00EFEA70
void Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache::InitialiseClient(const Asura_EventContextCollection &xContexts)
{
    const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID)) {

        const unsigned int uUniqueIDThis = pxContext_UniqueID->GetUniqueID();
        const unsigned int uUniqueIDParent = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueIDThis);
        m_uUniqueID = uUniqueIDParent;
    }

    if (m_uUniqueID == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Failed to find parent container-instance's unique ID");
        return;
    }

    const Asura_EventContext_ClientContainerInstance_Collection *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {

        Asura_EventContext_ClientContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ClientContainerInstance_Collection *>(pxConstContext);

        Asura_ClientContainerInstance *pxInstanceRoot = pxContext->GetInstance();
        if (pxInstanceRoot != NULL) {

            const Asura_ClientContainerInstance_Collection *pxInstanceCollection = pxInstanceRoot->FindFromUniqueID_Collection(m_uUniqueID);
            if (pxInstanceCollection == NULL) {

                ASURA_ASSERTF(false, "Failed to find collection-instance with unique ID 0x%08X", m_uUniqueID);

                return;
            }
            const Asura_Container_InputState &xInputState = pxInstanceCollection->GetCurrentState();
            const unsigned int uNumInputs = xInputState.GetNumInputs();


            m_xCurrentStates.Reserve(uNumInputs);
            for (unsigned int u = 0; u < uNumInputs; ++u) {

                if (m_xCurrentStates.PushBack(0)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later scopes and labels need it
            }
        }
    }

}





// match: 0x00EFED40
void Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache::InitialiseServer(const Asura_EventContextCollection &xContexts)
{
    const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID)) {

        const unsigned int uUniqueIDThis = pxContext_UniqueID->GetUniqueID();
        const unsigned int uUniqueIDParent = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueIDThis);
        m_uUniqueID = uUniqueIDParent;
    }

    if (m_uUniqueID == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Failed to find parent container-instance's unique ID");
        return;
    }

    const Asura_EventContext_ServerContainerInstance_Collection *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {

        Asura_EventContext_ServerContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ServerContainerInstance_Collection *>(pxConstContext);

        Asura_ServerContainerInstance *pxInstanceRoot = pxContext->GetInstance();
        if (pxInstanceRoot != NULL) {

            const Asura_ServerContainerInstance_Collection *pxInstanceCollection = pxInstanceRoot->FindFromUniqueID_Collection(m_uUniqueID);
            if (pxInstanceCollection == NULL) {

                ASURA_ASSERTF(false, "Failed to find collection-instance with unique ID 0x%08X", m_uUniqueID);

                return;
            }
            const Asura_Container_InputState &xInputState = pxInstanceCollection->GetInputState();
            const unsigned int uNumInputs = xInputState.GetNumInputs();


            m_xCurrentStates.Reserve(uNumInputs);
            for (unsigned int u = 0; u < uNumInputs; ++u) {

                if (m_xCurrentStates.PushBack(0)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later scopes and labels need it
            }
        }
    }

}




// match: 0x00EFF020
bool Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache::IsConditionMet(const Asura_EventContextCollection &xContexts) const
{
    const bool bNeedsInitialising = (m_uUniqueID == 0xFFFFFFFFu);

    Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache *pxNonConstThis = const_cast<Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache *>(this);

    const unsigned int uFlags = xContexts.GetFlags();
    if (uFlags & 1) {

        if (bNeedsInitialising) {

            pxNonConstThis->InitialiseServer(xContexts);
        }
        return IsConditionMetOnServer(xContexts);

    } else if (uFlags & 2) {

        if (bNeedsInitialising) {

            pxNonConstThis->InitialiseClient(xContexts);
        }
        return IsConditionMetOnClient(xContexts);
    }

    return false;
}




// match: 0x00EFF100
bool Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache::IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const
{
    return Asura_ContainerEvent_Helper::HasStateChangedOnClient(xContexts, m_uUniqueID, m_uStateHash, m_xCurrentStates);
}




// match: 0x00EFF170
bool Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache::IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const
{
    return Asura_ContainerEvent_Helper::HasStateChangedOnServer(xContexts, m_uUniqueID, m_uStateHash, m_xCurrentStates);
}














// data: 0x01BA5EC8
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerCollectionParentStateChangedTo> g_xAsura_AbstractClassFactory_Registration666;








// match: 0x00EFF1E0
Asura_EventCondition_ContainerCollectionParentStateChangedTo::Asura_EventCondition_ContainerCollectionParentStateChangedTo(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xOther)
    : Asura_EventCondition(xOther), m_uStateHash(xOther.m_uStateHash), m_uParentCollectionHash(xOther.m_uParentCollectionHash)
{
}





// match: 0x00EFF480
Asura_EventCondition_ContainerCollectionParentStateChangedTo &Asura_EventCondition_ContainerCollectionParentStateChangedTo::operator=(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xOther)
{
    Asura_EventCondition::operator=(xOther);
    m_uStateHash = xOther.m_uStateHash;
    m_uParentCollectionHash = xOther.m_uParentCollectionHash;

    return *this;
}




// match: 0x00EFF500
bool Asura_EventCondition_ContainerCollectionParentStateChangedTo::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 2) || (uFlags & 1);
}




// match: 0x00EFF590
bool Asura_EventCondition_ContainerCollectionParentStateChangedTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_uStateHash;
        xStream >> m_uParentCollectionHash;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(0, "Unexpected chunk version found when reading \"Asura_EventCondition_ContainerCollectionParentStateChangedTo\" (found %d, current %d).", uVersion, s_uChunkVersion);
    }
    }


    return false;
}




// match: 0x00EFF6F0
bool Asura_EventCondition_ContainerCollectionParentStateChangedTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uStateHash;
    xStream << m_uParentCollectionHash;
    return true;
}








// data: 0x01BA5ECC
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache> g_xAsura_AbstractClassFactory_Registration756;










// match: 0x00EFF770
Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache::Cache(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts)
    : Asura_EventCondition::Cache(xCondition, xContexts), m_uChildUniqueID(0xFFFFFFFFu), m_uStateHash(xCondition.GetStateHash())
{
}









// match: 0x00EFF9B0
void Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache::InitialiseClient(const Asura_EventContextCollection &xContexts)
{

    unsigned int uUniqueIDThis = 0xFFFFFFFFu;
    const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID)) {

        uUniqueIDThis = pxContext_UniqueID->GetUniqueID();
    }

    if (uUniqueIDThis == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Couldn't find unique ID for event condition");
        return;
    }

    const Asura_EventContext_ClientContainerInstance_Collection *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {

        Asura_EventContext_ClientContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ClientContainerInstance_Collection *>(pxConstContext);
        const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xCondition = static_cast<const Asura_EventCondition_ContainerCollectionChildStateChangedTo &>(GetCondition());
        const unsigned int uChildHash = xCondition.GetChildHash();

        Asura_ClientContainerInstance *pxInstanceRoot = pxContext->GetInstance();
        if (pxInstanceRoot == NULL) {

            ASURA_ASSERT(0, "Null instance root pointer");
            return;
        }
        Asura_ClientContainerInstance_Collection *pxInstanceThisCollection = pxInstanceRoot->FindFromUniqueID_Collection(uUniqueIDThis);
        if (pxInstanceThisCollection == NULL) {

            ASURA_ASSERTF(false, "Failed to find container-instance parent for child-hash %08X", uChildHash);
            return;
        }



        const Asura_ClientContainerInstance *pxInstance = pxInstanceThisCollection->FindFromHash(uChildHash);
        if (pxInstance == NULL) {

            ASURA_ASSERTF(false, "Failed to find container-instance for child-hash %08X", uChildHash);

            return;
        }
        if (pxInstance->GetClassification() == AsuraContainerClass_Collection) {

            const Asura_ClientContainerInstance_Collection *pxInstanceCollection = static_cast<const Asura_ClientContainerInstance_Collection *>(pxInstance);
            const Asura_Container_InputState &xInputState = pxInstanceCollection->GetCurrentState();
            const unsigned int uNumInputs = xInputState.GetNumInputs();


            m_uChildUniqueID = pxInstance->GetUniqueID();


            m_xCurrentStates.Reserve(uNumInputs);
            for (unsigned int u = 0; u < uNumInputs; ++u) {

                if (m_xCurrentStates.PushBack(0)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later scopes and labels need it
            }

        } else

            ASURA_ASSERTF(false, "Child-instance is not a container-collection (child-hash %08X)", uChildHash);


    }
}









// match: 0x00EFFEE0
void Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache::InitialiseServer(const Asura_EventContextCollection &xContexts)
{

    unsigned int uUniqueIDThis = 0xFFFFFFFFu;
    const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find(pxContext_UniqueID)) {

        uUniqueIDThis = pxContext_UniqueID->GetUniqueID();
    }

    if (uUniqueIDThis == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Couldn't find unique ID for event condition");
        return;
    }

    const Asura_EventContext_ServerContainerInstance_Collection *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {

        Asura_EventContext_ServerContainerInstance_Collection *pxContext = const_cast<Asura_EventContext_ServerContainerInstance_Collection *>(pxConstContext);
        const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xCondition = static_cast<const Asura_EventCondition_ContainerCollectionChildStateChangedTo &>(GetCondition());
        const unsigned int uChildHash = xCondition.GetChildHash();

        Asura_ServerContainerInstance *pxInstanceRoot = pxContext->GetInstance();
        if (pxInstanceRoot == NULL) {

            ASURA_ASSERT(0, "Null instance root pointer");
            return;
        }
        Asura_ServerContainerInstance_Collection *pxInstanceThisCollection = pxInstanceRoot->FindFromUniqueID_Collection(uUniqueIDThis);
        if (pxInstanceThisCollection == NULL) {

            ASURA_ASSERTF(false, "Failed to find container-instance parent for child-hash %08X", uChildHash);
            return;
        }



        const Asura_ServerContainerInstance *pxInstance = pxInstanceThisCollection->FindFromHash(uChildHash);
        if (pxInstance == NULL) {


            ASURA_ASSERTF(false, "Failed to find container-instance for child-hash 0x%08X of container 0x%08X, entity %u", uChildHash, pxInstanceThisCollection->GetContainerHash(), pxInstanceThisCollection->GetOwnerGuid());

            return;
        }
        if (pxInstance->GetClassification() == AsuraContainerClass_Collection) {

            const Asura_ServerContainerInstance_Collection *pxInstanceCollection = static_cast<const Asura_ServerContainerInstance_Collection *>(pxInstance);
            const Asura_Container_InputState &xInputState = pxInstanceCollection->GetInputState();
            const unsigned int uNumInputs = xInputState.GetNumInputs();


            m_uChildUniqueID = pxInstance->GetUniqueID();


            m_xCurrentStates.Reserve(uNumInputs);
            for (unsigned int u = 0; u < uNumInputs; ++u) {

                if (m_xCurrentStates.PushBack(0)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later scopes and labels need it
            }

        } else

            ASURA_ASSERTF(false, "Child-instance is not a container-collection (child-hash %08X)", uChildHash);


    }
}









// match: 0x00F003F0
bool Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache::IsConditionMet(const Asura_EventContextCollection &xContexts) const
{
    const bool bNeedsInitialising = (m_uChildUniqueID == 0xFFFFFFFFu);
    Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache *pxNonConstThis = const_cast<Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache *>(this);

    const unsigned int uFlags = xContexts.GetFlags();
    if (uFlags & 1) {

        if (bNeedsInitialising) {

            pxNonConstThis->InitialiseServer(xContexts);
        }
        return IsConditionMetOnServer(xContexts);

    } else if (uFlags & 2) {

        if (bNeedsInitialising) {

            pxNonConstThis->InitialiseClient(xContexts);
        }
        return IsConditionMetOnClient(xContexts);

    } else {

        return false;
    }
}









// match: 0x00F004D0
bool Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache::IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const
{
    return Asura_ContainerEvent_Helper::HasStateChangedOnClient(xContexts, m_uChildUniqueID, m_uStateHash, m_xCurrentStates);
}









// match: 0x00F00540
bool Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache::IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const
{
    return Asura_ContainerEvent_Helper::HasStateChangedOnServer(xContexts, m_uChildUniqueID, m_uStateHash, m_xCurrentStates);
}


















// data: 0x01BA5ED0
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerCollectionChildStateChangedTo> g_xAsura_AbstractClassFactory_Registration1013;









// match: 0x00F005B0
Asura_EventCondition_ContainerCollectionChildStateChangedTo::Asura_EventCondition_ContainerCollectionChildStateChangedTo(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xOther)
    : Asura_EventCondition(xOther), m_uChildHash(xOther.m_uChildHash), m_uStateHash(xOther.m_uStateHash)
{
}









// match: 0x00F00840
Asura_EventCondition_ContainerCollectionChildStateChangedTo &Asura_EventCondition_ContainerCollectionChildStateChangedTo::operator=(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xOther)
{
    Asura_EventCondition::operator=(xOther);
    m_uChildHash = xOther.m_uChildHash;
    m_uStateHash = xOther.m_uStateHash;
    return *this;
}









// match: 0x00F008C0
bool Asura_EventCondition_ContainerCollectionChildStateChangedTo::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 2) || (uFlags & 1);
}









// match: 0x00F00950
bool Asura_EventCondition_ContainerCollectionChildStateChangedTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_uChildHash;
        xStream >> m_uStateHash;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventCondition_ContainerCollectionChildStateChangedTo\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}









// match: 0x00F00AB0
bool Asura_EventCondition_ContainerCollectionChildStateChangedTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uChildHash;
    xStream << m_uStateHash;
    return true;
}












// data: 0x01BA5ED4
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerMeshAnimFinished::Cache> g_xAsura_AbstractClassFactory_Registration1124;








// match: 0x00F00B30
Asura_EventCondition_ContainerMeshAnimFinished::Cache::Cache(const Asura_EventCondition_ContainerMeshAnimFinished &xCondition, const Asura_EventContextCollection &xContexts)
    : Asura_EventCondition::Cache(xCondition, xContexts)
{
}



// match: 0x00F00D00
bool Asura_EventCondition_ContainerMeshAnimFinished::Cache::IsConditionMet(const Asura_EventContextCollection &xContexts) const
{

    const Asura_EventContext_Container_MeshAnimFinished *pxConstContext = NULL;
    if (xContexts.Find(pxConstContext)) {


        const unsigned int uContextHash = pxConstContext->GetMeshContainerHash();
        if (uContextHash == 0) {


            return false;
        }


        const Asura_EventCondition_ContainerMeshAnimFinished *pxCondition = static_cast<const Asura_EventCondition_ContainerMeshAnimFinished *>(&GetCondition());


        const unsigned int uChildHash = (pxCondition != NULL) ? pxCondition->GetChildHash() : 0;


        return uChildHash == uContextHash;
    }

    return false;
}














// data: 0x01BA5ED8
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_ContainerMeshAnimFinished> g_xAsura_AbstractClassFactory_Registration1183;



// match: 0x00F00EA0
Asura_EventCondition_ContainerMeshAnimFinished::Asura_EventCondition_ContainerMeshAnimFinished(const Asura_EventCondition_ContainerMeshAnimFinished &xOther)
    : Asura_EventCondition(xOther), m_uChildHash(xOther.m_uChildHash)
{
}

// match: 0x00F01130
Asura_EventCondition_ContainerMeshAnimFinished &Asura_EventCondition_ContainerMeshAnimFinished::operator=(const Asura_EventCondition_ContainerMeshAnimFinished &xOther)
{
    Asura_EventCondition::operator=(xOther);
    m_uChildHash = xOther.m_uChildHash;
    return *this;
}



// match: 0x00F011A0
bool Asura_EventCondition_ContainerMeshAnimFinished::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 2) || (uFlags & 1);
}



// match: 0x00F01230
bool Asura_EventCondition_ContainerMeshAnimFinished::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_uChildHash;
        return true;
    }


    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version for Asura_EventCondition_ContainerMeshAnimFinished (found %d, current %d).", uVersion, s_uChunkVersion);
    }
    }


    return false;
}



// match: 0x00F01380
bool Asura_EventCondition_ContainerMeshAnimFinished::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uChildHash;
    return true;
}







// data: 0x01BA5EDC
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionApplyDamageTo::Cache> g_xAsura_AbstractClassFactory_Registration1255;









// match: 0x00F013F0
Asura_EventAction_ContainerCollectionApplyDamageTo::Cache::Cache(const Asura_EventAction_ContainerCollectionApplyDamageTo &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts), m_uUniqueID(0xFFFFFFFFu)
{
}









// match: 0x00F015C0
void Asura_EventAction_ContainerCollectionApplyDamageTo::Cache::Execute(Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    if (!(uFlags & 1)) {

        return;
    }


    Asura_EventContext_ServerEntityContainer *pxContext_ServerEntityContainer;
    if (xContexts.Find(pxContext_ServerEntityContainer)) {

        Asura_ServerEntity_Container *pxEntity = pxContext_ServerEntityContainer->GetEntity();

        if (m_uUniqueID == 0xFFFFFFFFu) {

            Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
            const bool bFound = xContexts.Find(pxContext_UniqueID);
            if (!bFound) {

                ASURA_ASSERT(0, "Couldn't find unique ID for ApplyDamageTo event action");
                return;
            }

            m_uUniqueID = pxContext_UniqueID->GetUniqueID();
        }

        if (pxEntity != NULL) {

            const Asura_EventAction_ContainerCollectionApplyDamageTo &xAction = static_cast<const Asura_EventAction_ContainerCollectionApplyDamageTo &>(GetAction());
            const float fMinDamage = xAction.GetMinDamage();
            const float fMaxDamage = xAction.GetMaxDamage();
            const float fDamage = Asura_Random::GetFloat(fMinDamage, fMaxDamage);
            const Asura_Vector_3 &xPosition = pxEntity->GetPosition(m_uUniqueID);
            const Asura_Container_ApplyDamageInput xDamageInput(fDamage, xPosition);
            Asura_Container_ApplyDamageOutput xDamageOutput;


            pxEntity->ApplyDamage(xDamageOutput, xDamageInput, m_uUniqueID, true, NULL, NULL, NULL);
        }
    }
}


















// data: 0x01BA5EE0
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionApplyDamageTo> g_xAsura_AbstractClassFactory_Registration1342;










// match: 0x00F019B0
Asura_EventAction_ContainerCollectionApplyDamageTo::Asura_EventAction_ContainerCollectionApplyDamageTo(const Asura_EventAction_ContainerCollectionApplyDamageTo &xOther)
    : Asura_EventAction(xOther), m_uHash(xOther.m_uHash), m_fMinDamage(xOther.m_fMinDamage), m_fMaxDamage(xOther.m_fMaxDamage)
{
}









// match: 0x00F01C50
Asura_EventAction_ContainerCollectionApplyDamageTo &Asura_EventAction_ContainerCollectionApplyDamageTo::operator=(const Asura_EventAction_ContainerCollectionApplyDamageTo &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_uHash = xOther.m_uHash;
    m_fMinDamage = xOther.m_fMinDamage;
    m_fMaxDamage = xOther.m_fMaxDamage;
    return *this;
}









// match: 0x00F01CE0
bool Asura_EventAction_ContainerCollectionApplyDamageTo::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 1) != 0;
}









// match: 0x00F01D50
bool Asura_EventAction_ContainerCollectionApplyDamageTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_uHash;
        xStream >> m_fMinDamage;
        xStream >> m_fMaxDamage;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_ContainerCollectionApplyDamageTo\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}









// match: 0x00F01EC0
bool Asura_EventAction_ContainerCollectionApplyDamageTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uHash;
    xStream << m_fMinDamage;
    xStream << m_fMaxDamage;
    return true;
}










// data: 0x01BA5EE4
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache> g_xAsura_AbstractClassFactory_Registration1455;




// match: 0x00F01F60
Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache::Cache(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts)
{
}



// match: 0x00F02120
void Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache::Execute(Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    if (!(uFlags & 1)) {

        return;
    }

    Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    const bool bFound = xContexts.Find(pxContext_UniqueID);
    if (!bFound) {

        ASURA_ASSERT(0, "Couldn't find unique ID for ApplyDamageToParent event action");
        return;
    }

    const unsigned int uUniqueIDThis = pxContext_UniqueID->GetUniqueID();
    const unsigned int uUniqueIDParent = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueIDThis);
    if (uUniqueIDParent == 0xFFFFFFFFu) {

        ASURA_ASSERT(0, "Failed to find parent container-instance");
        return;
    }

    Asura_EventContext_ServerEntityContainer *pxContext_ServerEntityContainer = NULL;
    if (xContexts.Find(pxContext_ServerEntityContainer)) {

        Asura_ServerEntity_Container *pxEntity = pxContext_ServerEntityContainer->GetEntity();
        if (pxEntity != NULL) {


            const Asura_EventAction_ContainerCollectionApplyDamageToParent &xAction = static_cast<const Asura_EventAction_ContainerCollectionApplyDamageToParent &>(GetAction());

            const float fMinDamage = xAction.GetMinDamage();
            const float fMaxDamage = xAction.GetMaxDamage();
            const float fDamage = Asura_Random::GetFloat(fMinDamage, fMaxDamage);

            const Asura_Vector_3 &xPosition = pxEntity->GetPosition(uUniqueIDParent);
            const Asura_Container_ApplyDamageInput xDamageInput(fDamage, xPosition);
            Asura_Container_ApplyDamageOutput xDamageOutput;


            pxEntity->ApplyDamage(xDamageOutput, xDamageInput, uUniqueIDParent, true, NULL, NULL, NULL);
        }
    }
}
















// data: 0x01BA5EE8
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionApplyDamageToParent> g_xAsura_AbstractClassFactory_Registration1533;







// match: 0x00F024E0
Asura_EventAction_ContainerCollectionApplyDamageToParent::Asura_EventAction_ContainerCollectionApplyDamageToParent(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xOther)
    : Asura_EventAction(xOther), m_fMinDamage(xOther.m_fMinDamage), m_fMaxDamage(xOther.m_fMaxDamage)
{
}




// match: 0x00F02770
Asura_EventAction_ContainerCollectionApplyDamageToParent &Asura_EventAction_ContainerCollectionApplyDamageToParent::operator=(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_fMinDamage = xOther.m_fMinDamage;
    m_fMaxDamage = xOther.m_fMaxDamage;
    return *this;
}



// match: 0x00F027F0
bool Asura_EventAction_ContainerCollectionApplyDamageToParent::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 1) != 0;
}




// match: 0x00F02860
bool Asura_EventAction_ContainerCollectionApplyDamageToParent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_fMinDamage;
        xStream >> m_fMaxDamage;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_ContainerCollectionApplyDamageToParent\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}



// match: 0x00F029C0
bool Asura_EventAction_ContainerCollectionApplyDamageToParent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_fMinDamage;
    xStream << m_fMaxDamage;
    return true;
}








// data: 0x01BA5EEC
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache> g_xAsura_AbstractClassFactory_Registration1616;








// match: 0x00F02A50
Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache::Cache(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts)
{
}









// match: 0x00F02C30
void Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache::Execute(Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    if (!(uFlags & 1)) {

        return;
    }


    if (m_xChildUniqueIDs.GetSize() == 0) {

        Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
        if (!xContexts.Find(pxContext_UniqueID)) {

            ASURA_ASSERT(0, "Couldn't find unique ID for ApplyDamageToChild event action");
            return;
        }

        Asura_EventContext_ServerContainerInstance_Collection *pxContext = NULL;
        if (xContexts.Find(pxContext)) {


            const Asura_EventAction_ContainerCollectionApplyDamageToChild &xAction = static_cast<const Asura_EventAction_ContainerCollectionApplyDamageToChild &>(GetAction());

            Asura_ServerContainerInstance *pxInstanceRoot = pxContext->GetInstance();
            if (pxInstanceRoot == NULL) {

                ASURA_ASSERT(0, "Null instance root pointer");
                return;
            }

            const unsigned int uUniqueIDThis = pxContext_UniqueID->GetUniqueID();
            Asura_ServerContainerInstance_Collection *pxInstanceThisCollection = pxInstanceRoot->FindFromUniqueID_Collection(uUniqueIDThis);
            if (pxInstanceThisCollection == NULL) {

                ASURA_ASSERTF(false, "Failed to find container-instance parent with unique ID %08X", uUniqueIDThis);
                return;
            }


            const Asura_Collection_Vector<unsigned int> &xChildHashes = xAction.GetChildHashVector();
            const unsigned int uNumChildren = xChildHashes.GetSize();
            if (uNumChildren > 0) {

                m_xChildUniqueIDs.Reserve(uNumChildren);
            }




            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIt = xChildHashes.BeginIteration();
                 !xIt.IsDone();
                 xIt.Next()) {

                const unsigned int uChildHash = xIt.GetData();
                const Asura_ServerContainerInstance *pxInstance = pxInstanceThisCollection->FindFromHash(uChildHash);
                ASURA_ASSERTF(pxInstance, "Failed to find container-instance for child-hash %08X", uChildHash);
                if (pxInstance != NULL) {

                    m_xChildUniqueIDs.PushBack(pxInstance->GetUniqueID());
                }
            }
        }
    }

    if (m_xChildUniqueIDs.GetSize() == 0) {

        return;
    }

    Asura_EventContext_ServerEntityContainer *pxContext_ServerEntityContainer = NULL;
    if (!xContexts.Find(pxContext_ServerEntityContainer)) {

        ASURA_ASSERT(0, "Couldn't find server entity context for ApplyDamageToChild event action");
        return;
    }

    Asura_ServerEntity_Container *pxEntity = pxContext_ServerEntityContainer->GetEntity();
    if (pxEntity == NULL) {

        ASURA_ASSERT(0, "Couldn't find server entity for ApplyDamageToChild event action");
        return;
    }


    const Asura_EventAction_ContainerCollectionApplyDamageToChild &xAction = static_cast<const Asura_EventAction_ContainerCollectionApplyDamageToChild &>(GetAction());

    const float fMinDamage = xAction.GetMinDamage();
    const float fMaxDamage = xAction.GetMaxDamage();

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIt = m_xChildUniqueIDs.BeginIteration();
         !xIt.IsDone();
         xIt.Next()) {

        const float fDamage = Asura_Random::GetFloat(fMinDamage, fMaxDamage);
        const unsigned int uUniqueID = xIt.GetData();
        const Asura_Vector_3 &xPosition = pxEntity->GetPosition(uUniqueID);
        const Asura_Container_ApplyDamageInput xDamageInput(fDamage, xPosition);
        Asura_Container_ApplyDamageOutput xDamageOutput;


        pxEntity->ApplyDamage(xDamageOutput, xDamageInput, uUniqueID, true, NULL, NULL, NULL);
    }
}



















// data: 0x01BA5EF0
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionApplyDamageToChild> g_xAsura_AbstractClassFactory_Registration1765;










// match: 0x00F03440
Asura_EventAction_ContainerCollectionApplyDamageToChild::Asura_EventAction_ContainerCollectionApplyDamageToChild(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xOther)
    : Asura_EventAction(xOther), m_xChildHashes(xOther.m_xChildHashes), m_fMinDamage(xOther.m_fMinDamage), m_fMaxDamage(xOther.m_fMaxDamage)
{
}









// match: 0x00F036F0
Asura_EventAction_ContainerCollectionApplyDamageToChild &Asura_EventAction_ContainerCollectionApplyDamageToChild::operator=(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_xChildHashes = xOther.m_xChildHashes;
    m_fMinDamage = xOther.m_fMinDamage;
    m_fMaxDamage = xOther.m_fMaxDamage;
    return *this;
}









// match: 0x00F03780
bool Asura_EventAction_ContainerCollectionApplyDamageToChild::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 1) != 0;
}









// match: 0x00F037F0
bool Asura_EventAction_ContainerCollectionApplyDamageToChild::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {

    case 2:
    {
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xChildHashes, xStream);
        xStream >> m_fMinDamage;
        xStream >> m_fMaxDamage;
        return true;
    }

    case 1:
    {
        unsigned int uChildHash = 0;
        xStream >> uChildHash;
        xStream >> m_fMinDamage;
        xStream >> m_fMaxDamage;


        m_xChildHashes.Clear();
        m_xChildHashes.Reserve(1);
        m_xChildHashes.PushBack(uChildHash);
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_ContainerCollectionApplyDamageToChild\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}









// match: 0x00F03A10
bool Asura_EventAction_ContainerCollectionApplyDamageToChild::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xChildHashes, xStream);
    xStream << m_fMinDamage;
    xStream << m_fMaxDamage;
    return true;
}











// data: 0x01BA5EF4
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache> g_xAsura_AbstractClassFactory_Registration1893;










// match: 0x00F03AB0
Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache::Cache(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts), m_uParentCollectionUniqueID(0xFFFFFFFFu), m_uAttachmentIndex(0)
{
}









// match: 0x00F03C90
void Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache::Execute(Asura_EventContextCollection &xContexts) const
{
    const Asura_EventContext_ClientContainerInstance_Collection *pxConstContext = NULL;
    if (!xContexts.Find(pxConstContext)) {

        ASURA_ASSERT(false, "Failed to find collection from event-context.");
        return;
    }

    Asura_EventContext_ClientContainerInstance_Collection *pxCollectionContext = const_cast<Asura_EventContext_ClientContainerInstance_Collection *>(pxConstContext);

    Asura_ClientContainerInstance *pxInstanceRoot = pxCollectionContext->GetInstance();
    if (pxInstanceRoot == NULL) {

        ASURA_ASSERT(pxInstanceRoot, "Couldn't find root instance");
        return;
    }

    const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xAction = static_cast<const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &>(GetAction());


    if (m_uParentCollectionUniqueID == 0xFFFFFFFFu) {


        unsigned int uUniqueID = 0xFFFFFFFFu;
        const Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
        if (xContexts.Find(pxContext_UniqueID)) {

            uUniqueID = pxContext_UniqueID->GetUniqueID();
        }

        if (uUniqueID == 0xFFFFFFFFu) {

            ASURA_ASSERT(0, "Couldn't find unique ID for event action");
            return;
        }

        Asura_ClientContainerInstance_Collection *pxInstanceCollection = pxInstanceRoot->FindFromUniqueID_Collection(uUniqueID);
        if (pxInstanceCollection == NULL) {

            ASURA_ASSERT(0, "Failed to find collection-instance");
            return;
        }


        const unsigned int uAttachmentHash = xAction.GetAttachmentHash();
        const Asura_ClientContainerInstance *pxInstance = pxInstanceCollection->FindFromHash(uAttachmentHash);
        if (pxInstance != NULL && pxInstance->GetClassification() == AsuraContainerClass_Attachment) {


            const unsigned int uAttachmentUniqueID = pxInstance->GetUniqueID();
            m_uParentCollectionUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uAttachmentUniqueID);
            m_uAttachmentIndex = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uAttachmentUniqueID);

        } else {










            ASURA_ASSERTF(0, "Failed to find container-instance for attachment-hash %08X. Owner guid '%d'", uAttachmentHash, pxInstanceRoot->GetOwnerGuid());


            return;
        }
    }

    if (m_uParentCollectionUniqueID == 0xFFFFFFFFu) {

        return;
    }


    const Asura_ClientContainerInstance_Collection *pxParentCollectionInstance = pxInstanceRoot->FindFromUniqueID_Collection(m_uParentCollectionUniqueID);
    if (pxParentCollectionInstance == NULL) {


        m_uParentCollectionUniqueID = 0xFFFFFFFFu;
        return;
    }

    const Asura_ClientContainerInstance *pxChildInstance = pxParentCollectionInstance->GetChild(m_uAttachmentIndex);
    if (pxChildInstance != NULL && pxChildInstance->GetClassification() == AsuraContainerClass_Attachment) {

        const Asura_ClientContainerInstance_Attachment *pxAttachmentInstance = static_cast<const Asura_ClientContainerInstance_Attachment *>(pxChildInstance);


        ASURA_ASSERT(pxChildInstance->GetContainerHash() == xAction.GetAttachmentHash(), "Mismatched hashes, picked wrong attachment!");

        const unsigned int uPFXHash = xAction.GetPFXHash();
        Asura_Vector_3 xPosition;
        Asura_Matrix_3x3 xOrientation;


        if (pxAttachmentInstance->GetCachedData(xPosition, xOrientation)) {

            if (xAction.CanCreatePFXUp()) {

                const Asura_Vector_3 xUp(0.0f, -1.0f, 0.0f);

                Asura_PFX_Effect::Create(xPosition, xUp, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);

            } else {

                Asura_PFX_Effect::Create(xPosition, xOrientation, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
            }

        } else {


            ASURA_ASSERTF(false, "Failed to play one-shot PFX since we couldn't get the pos/ori from the attachment %08X. Owner guid '%d'.", pxAttachmentInstance->GetContainerHash(), pxInstanceRoot->GetOwnerGuid());
        }

    } else {

        ASURA_ASSERT(0, "Failed to find attachment instance.");
    }
}


















// data: 0x01BA5EF8
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerAttachmentPlayOneshotPFX> g_xAsura_AbstractClassFactory_Registration2061;










// match: 0x00F044D0
Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Asura_EventAction_ContainerAttachmentPlayOneshotPFX(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xOther)
    : Asura_EventAction(xOther), m_uAttachmentHash(xOther.m_uAttachmentHash), m_uPFXHash(xOther.m_uPFXHash), m_bCreatePFXUp(xOther.m_bCreatePFXUp)
{
}









// match: 0x00F04770
Asura_EventAction_ContainerAttachmentPlayOneshotPFX &Asura_EventAction_ContainerAttachmentPlayOneshotPFX::operator=(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_uAttachmentHash = xOther.m_uAttachmentHash;
    m_uPFXHash = xOther.m_uPFXHash;
    m_bCreatePFXUp = xOther.m_bCreatePFXUp;
    return *this;
}









// match: 0x00F04800
bool Asura_EventAction_ContainerAttachmentPlayOneshotPFX::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{
    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 2) != 0;
}









// match: 0x00F04870
bool Asura_EventAction_ContainerAttachmentPlayOneshotPFX::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_uAttachmentHash;
        xStream >> m_uPFXHash;
        xStream >> m_bCreatePFXUp;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_ContainerAttachmentPlayOneshotPFX\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}









// match: 0x00F049E0
bool Asura_EventAction_ContainerAttachmentPlayOneshotPFX::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_uAttachmentHash;
    xStream << m_uPFXHash;
    xStream << m_bCreatePFXUp;
    return true;
}











// data: 0x01BA5EFC
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerEntitySendMessages::Cache> g_xAsura_AbstractClassFactory_Registration2174;




// match: 0x00F04A70
Asura_EventAction_ContainerEntitySendMessages::Cache::Cache(const Asura_EventAction_ContainerEntitySendMessages &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts)
{
}



// match: 0x00F04C30
void Asura_EventAction_ContainerEntitySendMessages::Cache::Execute(Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    if (!(uFlags & 1)) {

        return;
    }

    Asura_EventContext_ServerEntityContainer *pxContext_ServerEntityContainer = NULL;
    if (xContexts.Find(pxContext_ServerEntityContainer)) {

        Asura_ServerEntity_Container *pxEntity = pxContext_ServerEntityContainer->GetEntity();
        ASURA_ASSERT(pxEntity, "Failed to find server entity for SendMessages event action.");
        if (pxEntity != NULL) {


            const Asura_EventAction_ContainerEntitySendMessages &xAction = static_cast<const Asura_EventAction_ContainerEntitySendMessages &>(GetAction());

            const int iEventID = xAction.GetEntityEventID();
            pxEntity->SendMessagesForEvent(iEventID);
        }
    }
}















// data: 0x01BA5F00
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerEntitySendMessages> g_xAsura_AbstractClassFactory_Registration2228;






// match: 0x00F04DF0
Asura_EventAction_ContainerEntitySendMessages::Asura_EventAction_ContainerEntitySendMessages(const Asura_EventAction_ContainerEntitySendMessages &xOther)
    : Asura_EventAction(xOther), m_iEventID(xOther.m_iEventID)
{
}




// match: 0x00F05070
Asura_EventAction_ContainerEntitySendMessages &Asura_EventAction_ContainerEntitySendMessages::operator=(const Asura_EventAction_ContainerEntitySendMessages &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_iEventID = xOther.m_iEventID;
    return *this;
}



// match: 0x00F050E0
bool Asura_EventAction_ContainerEntitySendMessages::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 1) != 0;
}



// match: 0x00F05150
bool Asura_EventAction_ContainerEntitySendMessages::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:

    {
        xStream >> m_iEventID;
        return true;
    }

    default:
    {
        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_ContainerEntitySendMessages\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
    }
    }
}



// match: 0x00F052A0
bool Asura_EventAction_ContainerEntitySendMessages::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_iEventID;
    return true;
}











// data: 0x01BA5F04
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionChangeInputState::Cache> g_xAsura_AbstractClassFactory_Registration2309;





// match: 0x00F05310
Asura_EventAction_ContainerCollectionChangeInputState::Cache::Cache(const Asura_EventAction_ContainerCollectionChangeInputState &xAction, const Asura_EventContextCollection &xContexts)
    : Asura_EventAction::Cache(xAction, xContexts), m_uUniqueID(0xFFFFFFFFu)
{
}




// match: 0x00F054E0
void Asura_EventAction_ContainerCollectionChangeInputState::Cache::Execute(Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    if (!(uFlags & 1)) {

        return;
    }

    Asura_EventContext_ServerEntityContainer *pxContext_ServerEntityContainer = NULL;
    if (xContexts.Find(pxContext_ServerEntityContainer)) {

        Asura_ServerEntity_Container *pxEntity = pxContext_ServerEntityContainer->GetEntity();
        ASURA_ASSERT(pxEntity, "Failed to find server entity for ChangeInputState event action.");
        if (pxEntity != NULL) {

            if (m_uUniqueID == 0xFFFFFFFFu) {

                Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
                const bool bFound = xContexts.Find(pxContext_UniqueID);
                if (!bFound) {

                    ASURA_ASSERT(0, "Couldn't find unique ID for ChangeInputState event action");
                    return;
                }

                m_uUniqueID = pxContext_UniqueID->GetUniqueID();
            }


            const Asura_EventAction_ContainerCollectionChangeInputState &xAction = static_cast<const Asura_EventAction_ContainerCollectionChangeInputState &>(GetAction());

            const Asura_Container_InputState &xInputState = xAction.GetInputState();
            const bool bPermanentOverride = xAction.IsPermanentOverride();

            pxEntity->OverrideInputState(m_uUniqueID, xInputState, bPermanentOverride);
        }
    }
}















// data: 0x01BA5F08
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventAction_ContainerCollectionChangeInputState> g_xAsura_AbstractClassFactory_Registration2380;





// match: 0x00F057D0
Asura_EventAction_ContainerCollectionChangeInputState::Asura_EventAction_ContainerCollectionChangeInputState(const Asura_EventAction_ContainerCollectionChangeInputState &xOther)
    : Asura_EventAction(xOther)
{
    m_xInputState.Reset();
    m_xInputState = xOther.m_xInputState;
    m_bPermanentOverride = xOther.m_bPermanentOverride;
}




// match: 0x00F05A90
Asura_EventAction_ContainerCollectionChangeInputState &Asura_EventAction_ContainerCollectionChangeInputState::operator=(const Asura_EventAction_ContainerCollectionChangeInputState &xOther)
{
    Asura_EventAction::operator=(xOther);
    m_xInputState.Reset();
    m_xInputState = xOther.m_xInputState;
    m_bPermanentOverride = xOther.m_bPermanentOverride;
    return *this;
}




// match: 0x00F05B20
bool Asura_EventAction_ContainerCollectionChangeInputState::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{

    const unsigned int uFlags = xContexts.GetFlags();
    return (uFlags & 1) != 0;
}



// match: 0x00F05B90
bool Asura_EventAction_ContainerCollectionChangeInputState::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {


    case 1:

        m_xInputState.ReadFromChunkStream(xStream);
        return true;


    case 2:
    {

        m_xInputState.ReadFromChunkStream(xStream);


        unsigned int uFlags;
        xStream >> uFlags;
        m_bPermanentOverride = (uFlags & 1) != 0;

        return true;
    }


    default:
    {

        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_ContainerCollectionChangeInputState\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false; } }
}



// match: 0x00F05D40
bool Asura_EventAction_ContainerCollectionChangeInputState::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;


    m_xInputState.WriteToChunkStream(xStream);


    unsigned int uFlags = m_bPermanentOverride ? 1 : 0;
    xStream << uFlags;

    return true;
}

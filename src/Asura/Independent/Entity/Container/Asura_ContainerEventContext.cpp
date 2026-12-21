#include "Entity/Container/Asura_ContainerEventContext.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_System.h"





























// data: 0x01BA5F50
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ContainerCollection> g_xAsura_AbstractClassFactory_Registration38;






// match: 0x00F0C050
// Asura_EventContext_ContainerCollection::GetAsuraContainerCollection
Asura_Container_Collection *Asura_EventContext_ContainerCollection::GetAsuraContainerCollection() const
{
    Asura_Container *pxContainer = Asura_Container_System::FindContainer(m_uCollectionHash);

    if (pxContainer != NULL && pxContainer->GetClassification() == AsuraContainerClass_Collection) {

        return static_cast<Asura_Container_Collection *>(pxContainer);

    } else {

        return NULL;
    }
}











// data: 0x01BA5F54
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ClientEntityContainer> g_xAsura_AbstractClassFactory_Registration72;






// match: 0x00F0C0D0
// Asura_EventContext_ClientEntityContainer::SetEntity
void Asura_EventContext_ClientEntityContainer::SetEntity(Asura_ClientEntity_Container &xEntity)
{
    m_uGuid = xEntity.GetGuid();
}








// match: 0x00F0C140
// Asura_EventContext_ClientEntityContainer::GetEntity
Asura_ClientEntity_Container *Asura_EventContext_ClientEntityContainer::GetEntity()
{
    return Asura_ClientEntity_Container::FindEntity(m_uGuid);
}








// match: 0x00F0C1A0
// Asura_EventContext_ClientEntityContainer::FindInstanceFromUniqueID
Asura_ClientContainerInstance *Asura_EventContext_ClientEntityContainer::FindInstanceFromUniqueID(const unsigned int uUniqueID)
{
    Asura_ClientEntity_Container *pxEntity = GetEntity();

    if (pxEntity == NULL) {

        return NULL;

    } else {

        Asura_ClientContainerInstance *pxInstance = pxEntity->FindFromUniqueID(uUniqueID);

        return pxInstance;
    }
}











// data: 0x01BA5F58
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ServerEntityContainer> g_xAsura_AbstractClassFactory_Registration136;






// match: 0x00F0C220
// Asura_EventContext_ServerEntityContainer::SetEntity
void Asura_EventContext_ServerEntityContainer::SetEntity(Asura_ServerEntity_Container &xEntity)
{
    m_uGuid = xEntity.GetGuid();
}








// match: 0x00F0C280
// Asura_EventContext_ServerEntityContainer::GetEntity
Asura_ServerEntity_Container *Asura_EventContext_ServerEntityContainer::GetEntity()
{
    return Asura_ServerEntity_Container::FindEntity(m_uGuid, true);
}











// data: 0x01BA5F5C
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ClientContainerInstance> g_xAsura_AbstractClassFactory_Registration175;









// data: 0x01BA5F60
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ServerContainerInstance> g_xAsura_AbstractClassFactory_Registration186;









// data: 0x01BA5F64
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ClientContainerInstance_Collection> g_xAsura_AbstractClassFactory_Registration197;






// match: 0x00F0C2E0
// Asura_EventContext_ClientContainerInstance_Collection::FindInstanceFromHash
Asura_ClientContainerInstance *Asura_EventContext_ClientContainerInstance_Collection::FindInstanceFromHash(const unsigned int uHash)
{
    if (m_pxInstance == NULL) {

        return NULL;

    } else {

        Asura_ClientContainerInstance_Collection *pxCollectionInstance = static_cast<Asura_ClientContainerInstance_Collection *>(m_pxInstance);

        return pxCollectionInstance->FindFromHash(uHash);
    }
}











// data: 0x01BA5F68
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ServerContainerInstance_Collection> g_xAsura_AbstractClassFactory_Registration231;






// match: 0x00F0C370
// Asura_EventContext_ServerContainerInstance_Collection::FindInstanceFromHash
Asura_ServerContainerInstance *Asura_EventContext_ServerContainerInstance_Collection::FindInstanceFromHash(const unsigned int uHash)
{
    if (m_pxInstance == NULL) {

        return NULL;

    } else {

        Asura_ServerContainerInstance_Collection *pxCollectionInstance = static_cast<Asura_ServerContainerInstance_Collection *>(m_pxInstance);

        return pxCollectionInstance->FindFromHash(uHash);
    }
}








// match: 0x00F0C3F0
// Asura_EventContext_ServerContainerInstance_Collection::FindInstanceFromUniqueID
Asura_ServerContainerInstance *Asura_EventContext_ServerContainerInstance_Collection::FindInstanceFromUniqueID(const unsigned int uUniqueID)
{
    if (m_pxInstance == NULL) {

        return NULL;

    } else {

        Asura_ServerContainerInstance_Collection *pxCollectionInstance = static_cast<Asura_ServerContainerInstance_Collection *>(m_pxInstance);

        return pxCollectionInstance->FindFromUniqueID(uUniqueID);
    }
}











// data: 0x01BA5F6C
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_ContainerInstance_UniqueID> g_xAsura_AbstractClassFactory_Registration288;






// data: 0x01BA5F70
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventContext_Container_MeshAnimFinished> g_xAsura_AbstractClassFactory_Registration296;

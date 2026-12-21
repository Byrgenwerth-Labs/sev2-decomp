#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_Classification.h"























// match: 0x00F0F700
// Asura_ContainerRegistry::MapClassificationToIndex
int Asura_ContainerRegistry::MapClassificationToIndex(unsigned int uClassification)
{
    int iIndex = -1;
    if ((uClassification > AsuraContainerClass_NotSet) && (uClassification < AsuraContainerClass_LastEngineClassification))
    {
        iIndex = uClassification - 1;
    }
    else if (uClassification >= AsuraContainerClass_ProjectSpecific)
    {
        iIndex = uClassification - (AsuraContainerClass_ProjectSpecific - (AsuraContainerClass_LastEngineClassification - 1));
    }

    if (iIndex >= iCONTAINER_TYPES_MAX_NUMBER)
    {
        ASURA_ASSERTF(0, "Index too large (%d), may need to increase iCONTAINER_TYPES_MAX_NUMBER.", iIndex);
        iIndex = -1;
    }

    ASURA_ASSERTF(iIndex != -1 || uClassification == 0, "Unknown ASURA_CONTAINER_CLASSIFICATION (%u)", uClassification);

    return iIndex;
}





// match: 0x00F0F890
// Asura_ContainerRegistry::AddAsuraContainer
void Asura_ContainerRegistry::AddAsuraContainer(unsigned int uClassification, PFN_ASURA_CONTAINER_CREATE pfnFunction, bool bProjectOverride)
{
    const int iIndex = MapClassificationToIndex(uClassification);
    if (iIndex < 0)
    {
        ASURA_ASSERTF(0, "Failed to add Asura container (class = %u) to registry.", uClassification);
        return;
    }

    ASURA_ASSERT(iIndex>=0 && iIndex<iCONTAINER_TYPES_MAX_NUMBER, "Invalid index.");

    if (m_axRegistry[iIndex].m_pfnAsuraContainerCreateFn != NULL && !bProjectOverride)
    {

        return;
    }

    m_axRegistry[iIndex].m_pfnAsuraContainerCreateFn = pfnFunction;
}





// match: 0x00F0FA10
// Asura_ContainerRegistry::AddClientInstance
void Asura_ContainerRegistry::AddClientInstance(unsigned int uClassification, PFN_CLIENT_INSTANCE_CREATE pfnFunction, bool bProjectOverride)
{
    const int iIndex = MapClassificationToIndex(uClassification);
    if (iIndex < 0)
    {
        ASURA_ASSERTF(0, "Failed to add container client instance (class = %u) to registry.", uClassification);
        return;
    }

    ASURA_ASSERT(iIndex>=0 && iIndex<iCONTAINER_TYPES_MAX_NUMBER, "Invalid index.");

    if (m_axRegistry[iIndex].m_pfnClientInstanceCreateFn != NULL && !bProjectOverride)
    {

        return;
    }

    m_axRegistry[iIndex].m_pfnClientInstanceCreateFn = pfnFunction;
}






// match: 0x00F0FB90
// Asura_ContainerRegistry::AddServerInstance
void Asura_ContainerRegistry::AddServerInstance(unsigned int uClassification, PFN_SERVER_INSTANCE_CREATE pfnFunction, bool bProjectOverride)
{
    const int iIndex = MapClassificationToIndex(uClassification);
    if (iIndex < 0)
    {
        ASURA_ASSERTF(0, "Failed to add container server instance (class = %u) to registry.", uClassification);
        return;
    }

    ASURA_ASSERT(iIndex>=0 && iIndex<iCONTAINER_TYPES_MAX_NUMBER, "Invalid index.");

    if (m_axRegistry[iIndex].m_pfnServerInstanceCreateFn != NULL && !bProjectOverride)
    {

        return;
    }

    m_axRegistry[iIndex].m_pfnServerInstanceCreateFn = pfnFunction;
}



// match: 0x00F0FD10
// Asura_ContainerRegistry::AddClientEntity
void Asura_ContainerRegistry::AddClientEntity(PFN_CLIENT_ENTITY_CREATE pfnFunction, bool bProjectOverride)
{
    if (m_pfnClientEntityCreateFn != NULL && !bProjectOverride)
    {

        return;
    }

    m_pfnClientEntityCreateFn = pfnFunction;
}



// match: 0x00F0FD80
// Asura_ContainerRegistry::AddServerEntity
void Asura_ContainerRegistry::AddServerEntity(PFN_SERVER_ENTITY_CREATE pfnFunction, bool bProjectOverride)
{
    if (m_pfnServerEntityCreateFn != NULL && !bProjectOverride)
    {

        return;
    }

    m_pfnServerEntityCreateFn = pfnFunction;
}


// match: 0x00F0FDF0
// Asura_ContainerRegistry::CreateAsuraClass
Asura_Container *Asura_ContainerRegistry::CreateAsuraClass(unsigned int uClassification)
{
    Asura_Container *pxContainer = NULL;

    const int iIndex = MapClassificationToIndex(uClassification);
    if (iIndex >= 0 && iIndex < iCONTAINER_TYPES_MAX_NUMBER)
    {
        PFN_ASURA_CONTAINER_CREATE pfnFunction = GetInstance().m_axRegistry[iIndex].m_pfnAsuraContainerCreateFn;
        if (pfnFunction != NULL)
        {
            pxContainer = pfnFunction();
            if (pxContainer != NULL)
            {
                pxContainer->m_uClassification = uClassification;
            }
        }
    }

    ASURA_ASSERTF(pxContainer, "Failed to create Asura_Container (classification = %u).", uClassification);
    return pxContainer;
}




// match: 0x00F0FF20
// Asura_ContainerRegistry::CreateClientInstance
Asura_ClientContainerInstance *Asura_ContainerRegistry::CreateClientInstance(const Asura_Container &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
{
    const unsigned int uClassification = xContainer.GetClassification();
    Asura_ClientContainerInstance *pxInstance = NULL;

    const int iIndex = MapClassificationToIndex(uClassification);
    if (iIndex >= 0 && iIndex < iCONTAINER_TYPES_MAX_NUMBER)
    {
        PFN_CLIENT_INSTANCE_CREATE pfnFunction = GetInstance().m_axRegistry[iIndex].m_pfnClientInstanceCreateFn;
        if (pfnFunction != NULL)
        {
            pxInstance = pfnFunction(xContainer, xInterface, pxParent);
            ASURA_ASSERTF(pxInstance, "Failed to create Asura_ClientContainerInstance (classification = %u).", uClassification);
        }
    }

    return pxInstance;
}




// match: 0x00F10070
// Asura_ContainerRegistry::CreateServerInstance
Asura_ServerContainerInstance *Asura_ContainerRegistry::CreateServerInstance(const Asura_Container &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
{
    const unsigned int uClassification = xContainer.GetClassification();

    const int iIndex = MapClassificationToIndex(uClassification);
    if (iIndex >= 0 && iIndex < iCONTAINER_TYPES_MAX_NUMBER)
    {
        PFN_SERVER_INSTANCE_CREATE pfnFunction = GetInstance().m_axRegistry[iIndex].m_pfnServerInstanceCreateFn;
        if (pfnFunction != NULL)
        {
            return pfnFunction(xContainer, xInterface, pxParent);
        }
    }

    return NULL;
}


// match: 0x00F10130
// Asura_ContainerRegistry::CreateClientEntity
Asura_ClientEntity_Container *Asura_ContainerRegistry::CreateClientEntity()
{
    PFN_CLIENT_ENTITY_CREATE pfnFunction = GetInstance().m_pfnClientEntityCreateFn;
    if (pfnFunction != NULL)
    {
        return pfnFunction();
    }
    ASURA_ASSERT(0, "Container client entity creation function is null!");
    return NULL;
}


// match: 0x00F10200
// Asura_ContainerRegistry::CreateServerEntity
Asura_ServerEntity_Container *Asura_ContainerRegistry::CreateServerEntity(unsigned int uGuid)
{
    PFN_SERVER_ENTITY_CREATE pfnFunction = GetInstance().m_pfnServerEntityCreateFn;
    if (pfnFunction != NULL)
    {
        return pfnFunction(uGuid);
    }
    ASURA_ASSERT(0, "Container server entity creation function is null!");
    return NULL;
}

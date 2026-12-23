#include "Rendering/Asura_Module.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Mesh/Asura_Env.h"
#include "Core/Asura_LBAABB_Tree.h"




































































// match: 0x0115BC80
Asura_Module_Handler::Asura_Module_Handler()
    : m_pxModuleStorage(NULL), m_iNumberOfModules(0), m_bModuleStorageAllocated(false), m_bModuleLinkingLoaded(false), m_bInitialised(false), m_pxEnv(NULL)
{

}
// match: 0x0115BD00
Asura_Module_Handler::~Asura_Module_Handler()
{











    if (m_bModuleStorageAllocated) {

        delete[] m_pxModuleStorage;
        m_pxModuleStorage = NULL;
    }
}
// match: 0x0115BE70
void Asura_Module_Handler::AllocateModuleStorage(Asura_Environment &xEnvironment)
{
    if (m_bModuleStorageAllocated) {

        ASURA_ASSERT(xEnvironment.m_iNumberOfModules == m_iNumberOfModules, "Module count changed.");

        return;
    }
    m_iNumberOfModules = xEnvironment.m_iNumberOfModules;
    m_bModuleStorageAllocated = true;

    m_pxModuleStorage = (m_iNumberOfModules > 0) ? new Asura_Module[m_iNumberOfModules] : NULL;

}
// match: 0x0115C050
void Asura_Module_Handler::Reset()
{

    m_pxEnv = NULL;













    if (m_bModuleStorageAllocated) {

        delete[] m_pxModuleStorage;
        m_pxModuleStorage = NULL;
    }


    m_iNumberOfModules = 0;
    m_bModuleStorageAllocated = false;
    m_bModuleLinkingLoaded = false;
    m_bInitialised = false;
}
// match: 0x0115C130
const Asura_Module *Asura_Module_Handler::GetModuleData(int moduleIndex) const
{
    ASURA_ASSERT(moduleIndex>=0 && moduleIndex<m_iNumberOfModules, "Module number is out of bounds");

    return m_pxModuleStorage + moduleIndex;
}
// match: 0x0115C1F0
Asura_Module *Asura_Module_Handler::GetModuleData(int moduleIndex)
{
    ASURA_ASSERT(moduleIndex>=0 && moduleIndex<m_iNumberOfModules, "Module number is out of bounds");

    return m_pxModuleStorage + moduleIndex;
}









// data: 0x01BD1E68
Asura_Module_Handler Asura_Module_System::s_xHandler;





// match: 0x0115C2B0
void Asura_Module_System::Initialise()
{
}

// match: 0x0115C2E0
void Asura_Module_System::Shutdown()
{
    Asura_Module_System::Reset();
}

// match: 0x0115C330
void Asura_Module_System::Reset()
{
    Asura_Module_Handler &xHandler = Asura_Module_System::GetCurrentHandler();


    xHandler.Reset();
}




// match: 0x0115C390
Asura_Module::Asura_Module()
{
    m_pxCollisionMesh = NULL;





}
// match: 0x0115C400
Asura_Module::~Asura_Module()
{
    delete m_pxCollisionMesh;
}

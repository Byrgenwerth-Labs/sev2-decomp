#include "Mesh/Asura_Env_System.h"
#include "Mesh/Asura_Env.h"

// data: 0x01BAEC9C
Asura_Environment *Asura_Environment_System::s_pxCurrentEnvironment = NULL;
// data: 0x01BAECA4
Asura_TemplateHashTree<Asura_Environment> Asura_Environment_System::s_xEnvironmentTree;

// match: 0x01030A30
Asura_Environment *Asura_Environment_System::GetEnvironment(const char *szName)
{
    const unsigned int uHash = Asura_GetHashID(szName);
    Asura_Environment *pxEnvironment = GetEnvironment(uHash);
    if (pxEnvironment == NULL) {
        return CreateEnvironment(szName);
    } else {
        return pxEnvironment;
    }
}

// match: 0x01030B20
void Asura_Environment_System::Initialise()
{
    Platform_Initialise();
}

// match: 0x01030B70
void Asura_Environment_System::Reset()
{
    Platform_Reset();
    s_xEnvironmentTree.Reset();
    s_pxCurrentEnvironment = NULL;
}

// match: 0x01030BD0
void Asura_Environment_System::Shutdown()
{
    Platform_Shutdown();
    s_xEnvironmentTree.Reset();
    s_pxCurrentEnvironment = NULL;
}

// match: 0x01030C30
void Asura_Environment_System::Update()
{
    Platform_Update();
    if (s_pxCurrentEnvironment != NULL) {
        s_pxCurrentEnvironment->ResetReqdAndVisRgnsForThisFrame();
    }
}










































// match: 0x01030CE0
Asura_Environment *Asura_Environment_System::CreateEnvironment(const char *szName)
{
    const unsigned int uHash = Asura_GetHashID(szName);
    Asura_Environment *pxEnvironment = s_xEnvironmentTree.GetDataByHash(uHash, true);
    if (pxEnvironment == NULL) {
        pxEnvironment = s_xEnvironmentTree.AddNode(uHash);
        pxEnvironment->Name = szName;
    } else {







        ASURA_ASSERT(false, "Already have an environment-system with this hash-ID.");
    }

    if (s_pxCurrentEnvironment == NULL) {
        s_pxCurrentEnvironment = pxEnvironment;
    }

    return pxEnvironment;
}

// match: 0x01030DF0
bool Asura_Environment_System::DestroyEnvironment(const unsigned int uHash)
{
    return s_xEnvironmentTree.DeleteNodeByHash(uHash);
}

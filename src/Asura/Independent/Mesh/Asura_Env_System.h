#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Mesh/Asura_Env.h"

class Asura_String;

// pdbx: 0x1411C, 1 bytes
class Asura_Environment_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static bool EnvironmentExists();
    static Asura_Environment *CreateEnvironment(const char *);
    static bool DestroyEnvironment(const unsigned int);
    static void CreateAndSetEnvironment(const char *);
    static void SetCurrentEnvironment(const unsigned int);
    // match: 0x00C27D20
    static void SetCurrentEnvironment(Asura_Environment *pxEnvironment) { s_pxCurrentEnvironment = pxEnvironment; }
    // match: 0x00C5C730
    static Asura_Environment &GetCurrentEnvironment() { return *s_pxCurrentEnvironment; }
    // match: 0x00C5C6E0
    static Asura_Environment *GetEnvironment() { return &GetCurrentEnvironment(); }
    static Asura_Environment *GetEnvironment(const Asura_String &);
    static Asura_Environment *GetEnvironment(const char *);
    // match: 0x01030AC0
    static Asura_Environment *GetEnvironment(const unsigned int uHash)
    {
        return s_xEnvironmentTree.GetDataByHash(uHash, true);
    }
    // match: 0x00C27D60
    static unsigned int GetNumEnvironments() { return s_xEnvironmentTree.GetNumberOfNodes(); }
private:
    static Asura_Environment *s_pxCurrentEnvironment;
    static Asura_TemplateHashTree<Asura_Environment> s_xEnvironmentTree;
    static void Platform_Initialise();
    static void Platform_Update();
    static void Platform_Reset();
    static void Platform_Shutdown();
};

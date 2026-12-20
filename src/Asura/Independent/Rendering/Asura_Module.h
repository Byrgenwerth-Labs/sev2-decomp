#pragma once

class Asura_CollisionMesh;
class Asura_Environment;
class Asura_Module;
class Asura_Module_Handler;

// pdbx: 0x24D68, 1 bytes
class Asura_Module_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static bool IsInitialised();
    static int GetNumberOfModules();
    static const Asura_Module *GetModuleData(int);
    // match: 0x00C27DB0
    static Asura_Module_Handler &GetCurrentHandler() { return s_xHandler; }
private:
    static Asura_Module_Handler s_xHandler;
};

// guess: Asura_Module: out-of-line functions in Asura_Module.cpp (2)
// pdbx: 0x147F8, 32 bytes
class Asura_Module {
public:
    Asura_Module();
    ~Asura_Module();
    /* 0x0000 */ bool m_bCollisionMeshInvalid;
    /* 0x0004 */ Asura_CollisionMesh *m_pxCollisionMesh;
    /* 0x0008 */ Asura_Vector_3 Centre;
    /* 0x0014 */ Asura_Vector_3 Position;
};

// guess: Asura_Module_Handler: out-of-line functions in Asura_Module.cpp (6)
// pdbx: 0x24D66, 16 bytes
class Asura_Module_Handler {
    friend class Asura_Chunk_Environment_ModuleList; // guess: Asura_Chunk_Environment_ModuleList::Process (0x00C27380 +0x0258) indexes the private m_pxModuleStorage directly, not through GetModuleData
public:
    Asura_Module_Handler();
    ~Asura_Module_Handler();
    void AllocateModuleStorage(Asura_Environment &xEnvironment);
    void Reset();
    int GetNumberOfModules() const;
    const Asura_Module *GetModuleData(int moduleIndex) const;
    Asura_Module *GetModuleData(int moduleIndex);
private:
    /* 0x0000 */ Asura_Module *m_pxModuleStorage;
    /* 0x0004 */ int m_iNumberOfModules;
    /* 0x0008 */ bool m_bModuleStorageAllocated;
    /* 0x0009 */ bool m_bModuleLinkingLoaded;
    /* 0x000A */ bool m_bInitialised;
    /* 0x000C */ Asura_Environment *m_pxEnv;
};

#pragma once

// pdbx: 0x147D8, 1 bytes
class Asura_NetAPIManager {
public:
    class InstanceHelper {
    };
    static bool Initialise(int &iType);
    static void Shutdown();
    static void Update();
    static unsigned int GetAPI(int &iType);
    static unsigned int GetActiveAPI();
    static const char *GetAPIName(unsigned int uAPI);
    static const char *GetAPIName(int iNetlinkType);
    static void AddConsoleCmdsAndVars();
    static bool ConsoleCmd_CurrentAPI(bool bHelp);
private:
    static unsigned int ChooseAPI(int &iRequestedNetLinkType);
    static unsigned int Platform_ChooseAPI(int &iRequestedNetLink);
    static bool s_bInitialised;
    static bool s_bCreatedFullClasses;
    static unsigned int s_uActiveAPI;
};

// pdbx: class template (9 instances in PDB)
template <typename T>
class Asura_NetAPIManager_Instance {
public:
    static bool CreateAPI(unsigned int);
    static bool ReleaseAPI();
    static T *GetAPI();
private:
    static T *s_pxAPI;
};

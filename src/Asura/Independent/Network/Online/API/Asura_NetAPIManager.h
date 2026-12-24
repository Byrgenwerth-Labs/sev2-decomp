#pragma once

#include "Core/Asura_ClassFactory.h"





































class Asura_NetAPIManager {
public:
    static bool Initialise(int &);
    static void Shutdown();
    static void Update();
    // match: 0x010BF8D0
    static unsigned int GetAPI(int &iType) { return ChooseAPI(iType); }
    static unsigned int GetActiveAPI();
    template <class T>
    static T *GetAPI();
    static const char *GetAPIName(unsigned int);
    static const char *GetAPIName(int);
    class InstanceHelper {
    public:
        // match: 0x0104FCA0
        template <class T>
        static void Set(T *&pxInstance, T *pxAPI)
        {
            ASURA_ASSERT(!pxInstance, "Instance already assigned");
            pxInstance = pxAPI;
        }
        // match: 0x0104FD40
        template <class T>
        static void Clear(T *&pxInstance)
        {
            ASURA_ASSERT(pxInstance, "No instance to clear");
            pxInstance = NULL;
        }
    };
    static void AddConsoleCmdsAndVars();
    static bool ConsoleCmd_CurrentAPI(bool);

private:
    static unsigned int ChooseAPI(int &);
    static unsigned int Platform_ChooseAPI(int &);
    static bool s_bInitialised;
    static bool s_bCreatedFullClasses;
    static unsigned int s_uActiveAPI;
};
template <class T>
class Asura_NetAPIManager_Instance {
public:
    static bool CreateAPI(unsigned int uAPI);
    static bool ReleaseAPI();
    // match: 0x010B5B10
    static T *GetAPI() { return s_pxAPI; }
private:
    static T *s_pxAPI;
};
template <class T>
T *Asura_NetAPIManager_Instance<T>::s_pxAPI = NULL; // data: 0x01BCF518, 0x01BCF51C, 0x01BCF520, 0x01BCF524, 0x01BCF528, 0x01BCF52C, 0x01BCF530, 0x01BCF534, 0x01BCF538
// match: 0x010BFB20
template <class T>
bool Asura_NetAPIManager_Instance<T>::CreateAPI(unsigned int uAPI)
{
    bool bResult = false;

    ASURA_ASSERT(!s_pxAPI, "API already created");
    if (s_pxAPI == NULL) {
        Asura_AbstractClassFactory<T> &xFactory = T::GetClassFactory();
        bResult = xFactory.Create(uAPI, s_pxAPI, true);



        ASURA_ASSERTF(bResult && s_pxAPI, "Couldn't create a %s API", Asura_NetAPIManager::GetAPIName(uAPI));
    }

    return (bResult && s_pxAPI != NULL);
}

// match: 0x010BFCC0
template <class T>
bool Asura_NetAPIManager_Instance<T>::ReleaseAPI()
{
    if (s_pxAPI != NULL) {
        Asura_AbstractClassFactory<T> &xFactory = T::GetClassFactory();
        xFactory.Destroy(s_pxAPI);



        ASURA_ASSERT(!s_pxAPI, "Couldn't release API");
    }

    return (s_pxAPI == NULL);
}

// match: 0x010B4180
template <class T>
inline T *Asura_NetAPIManager::GetAPI()
{
    return Asura_NetAPIManager_Instance<T>::GetAPI();
}

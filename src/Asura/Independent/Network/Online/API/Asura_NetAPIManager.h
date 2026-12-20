#pragma once

#include "Core/Asura_ClassFactory.h"








































class Asura_NetAPIManager {
public:
    static bool Initialise(int &);
    static void Shutdown();
    static void Update();
    static unsigned int GetAPI(int &iType);
    static unsigned int GetActiveAPI();
    static const char *GetAPIName(unsigned int);
    static const char *GetAPIName(int);

    class InstanceHelper {
    public:
        template <class T>
        static void Set(T *&pxInstance, T *pxAPI)
        {
            ASURA_ASSERT(!pxInstance, "Instance already assigned");
            pxInstance = pxAPI;
        }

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

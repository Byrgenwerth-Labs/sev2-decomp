#pragma once

#include "Collections/Deprecated/Asura_List.h"

class Asura_ControlMap;
template <typename T> class Asura_List;
template <typename T> class Asura_TemplateHashTree;

// pdbx: 0x11CE1, 1 bytes
class Asura_ControlManager {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
private:
    static void Reset(Asura_List<Asura_ControlMap> &xStack);
public:
    static void Update();
private:
    static void Update(Asura_List<Asura_ControlMap> &xStack);
public:
    static void ResetAllControlMapValues();
    static void DoDebugOverlay(void *const pxIgnore);
    static bool AddDefaultControls(const unsigned int uDefaultControlMapHash, Asura_ControlMap *pxGameControlMap);
    static void AddDefaultControls(Asura_ControlMap *pxGameControlMap);
    static bool RemoveDefaultControls(const unsigned int uDefaultControlMapHash);
    static void RemoveDefaultControls(Asura_ControlMap *pxGameControlMap);
    static Asura_ControlMap *PushDefaultControls(const unsigned int uDefaultControlMapHash, Asura_ControlMap *pxControlMap);
    static Asura_ControlMap *PopDefaultControls(const unsigned int uDefaultControlMapHash);
    static Asura_ControlMap *PushOverrideControls(Asura_ControlMap *pxControlMap);
    static Asura_ControlMap *PopOverrideControls(Asura_ControlMap *pxControlMap);
    static bool RemoveOverrideControls(Asura_ControlMap *pxControlMap);
    static const Asura_ControlMap *GetCurrentControlMap(const unsigned int uDefaultControlMapHash);
    static const Asura_ControlMap *GetCurrentOverrideControlMap();
    // match: 0x00C13460
    static bool HasOverrideControls() { return !s_xOverrideControlMapStack.IsEmpty(); }
    typedef Asura_List<Asura_ControlMap> ControlMapStack;
    typedef Asura_TemplateHashTree<Asura_List<Asura_ControlMap> > StackTree;
private:
    static unsigned int s_uDefaultControlsUniqueHash;
    static Asura_TemplateHashTree<Asura_List<Asura_ControlMap> > s_xDefaultStackTree;
    static Asura_List<Asura_ControlMap> s_xOverrideControlMapStack;
    static Asura_ControlMap *s_pxControlMapToFind;
    static unsigned int s_uFoundStackHash;
    static void Traverse_FindControlMap(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack);
    static void Traverse_Reset(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack);
    static void Traverse_Activate(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack);
    static void Traverse_Update(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack);
    static void Traverse_Deactivate(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack);
    static void Activate(Asura_List<Asura_ControlMap> &xStack);
    static void Deactivate(Asura_List<Asura_ControlMap> &xStack);
};

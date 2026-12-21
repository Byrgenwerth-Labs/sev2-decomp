#pragma once

template <typename T1, typename T2, int N1> class Asura_ResourceSet;
class Asura_Sound_Event;
class Asura_Sound_Sample;
#include "Sound/Asura_Sound_Event.h"
// guess: Asura_Sound_Event_Mapping: out-of-line functions in Asura_Sound_Event_Storage.cpp (1)
// pdbx: 0x86D9, 4 bytes
class Asura_Sound_Event_Mapping {
public:
    ~Asura_Sound_Event_Mapping();
    /* 0x0000 */ Asura_Sound_Event *m_pxEvent;
};

// guess: Asura_Sound_Event_Storage: out-of-line functions in Asura_Sound_Event_Storage.cpp (7)
// pdbx: 0x86AB, 1 bytes
class Asura_Sound_Event_Storage {
public:
    static void Reset();
    static void Shutdown();
    static const Asura_Sound_Event *FindEvent(unsigned int uHashID);
    static const Asura_Sound_Sample *FindSample(unsigned int uHashID);
    static Asura_Sound_Sample *CreateSample(const char *szName, bool &bAlreadyExists);
    static Asura_Sound_Event *CreateEventA(const char *szName, bool &bAlreadyExists, unsigned int uEventHash);
    static void AddEventMapping(unsigned int uNewHashID, unsigned int uExistingHashID);
private:
    static Asura_ResourceSet<Asura_Sound_Event_Mapping,unsigned int,10> s_xEventMappingContainer;
    static Asura_ResourceSet<Asura_Sound_Sample,unsigned int,10> s_xSampleContainer;
};

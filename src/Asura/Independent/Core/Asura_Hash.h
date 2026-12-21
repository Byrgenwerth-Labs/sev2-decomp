#pragma once

#define ASURA_HASH_ID_UNSET 0

typedef unsigned __int64 Asura_Hash64_ID;

unsigned int Asura_ConcatenateHashID(const unsigned int uInitialHash, const char *szString);
unsigned __int64 Asura_ConcatenateHash64ID(const unsigned __int64 uInitialHash, const char *szString);
unsigned int Asura_GetHashID(const char *szString);
unsigned __int64 Asura_GetHash64ID(const char *szString);
unsigned int Asura_GetHashID_IgnoreExtension(const char *szString);
unsigned int Asura_ConcatenateHashID_Binary(const unsigned int uInitialHash, const void *pvData, unsigned int uNumBytes);
unsigned int Asura_GetHashID_Binary(const void *pvData, unsigned int uNumBytes);

enum Asura_HashID_ResourceType {
    ASURA_HASH_RT_UNSET = 0,
    ASURA_HASH_RT_SOUNDEVENT = -336856341,
    ASURA_HASH_RT_SOUNDSAMPLE = -1470957703,
    ASURA_HASH_RT_DIALOGUEEVENT = -1051918398,
    ASURA_HASH_RT_DIALOGUELINE = 1351736780,
    ASURA_HASH_RT_DIALOGUEEVENTTEMPLATE = -319493572,
    ASURA_HASH_RT_DIALOGUELINETEMPLATE = 455614022,
    ASURA_HASH_RT_ANIM = 2998801,
    ASURA_HASH_RT_SKIN = 3532157,
    ASURA_HASH_RT_MARKERPOINT = 243750294
};

struct Asura_Hash_ID_Wrapper {
    unsigned int m_uHashID;
    Asura_HashID_ResourceType m_uResourceType;
    Asura_Hash_ID_Wrapper(const unsigned int, const Asura_HashID_ResourceType);
    // addr: 0x00C05850
    Asura_Hash_ID_Wrapper(const unsigned int);
    Asura_Hash_ID_Wrapper();
    bool IsSet() const;
    void Clear();
    operator unsigned int() const;
};

extern const Asura_Hash_ID_Wrapper xASURA_HASH_ID_WRAPPER_UNSET;

class Asura_HashedFilename_System {
public:
    static const char *GetFilename(unsigned int, bool) { return NULL; }





































































    // match: 0x00C906E0
    static void Initialise() { }
    // match: 0x00C90E10
    static void Shutdown() { }  // pdbx: line 116
};

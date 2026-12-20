#pragma once

class Asura_Chunk_Stream;
class Asura_ContainerStateEntry;
class Asura_ContainerState_DamageOverride;

const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS = 8;

// pdbx: 0x583E, 20 bytes
class Asura_ContainerState {
public:
    Asura_ContainerState();
    Asura_ContainerState(unsigned int);
    ~Asura_ContainerState();
    unsigned int GetStateHash() const;
    unsigned int GetChildState(unsigned int, unsigned int) const;
    unsigned int GetDamageOverrideState(float) const;
    bool HasDamageOverrideChanged(float, float) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    bool IsInvariant() const;
    static unsigned int GetOnStateHash();
    static unsigned int GetOffStateHash();
    static bool IsOff(const unsigned int);
protected:
    void FreeAll();
    /* 0x0000 */ unsigned int m_uStateHash;
    /* 0x0004 */ unsigned int m_uNumChildStates;
    /* 0x0008 */ Asura_ContainerStateEntry *m_pxChildState;
    /* 0x000C */ unsigned int m_uNumDamageOverrides;
    /* 0x0010 */ Asura_ContainerState_DamageOverride *m_pxDamageOverride;
};

#pragma once

#include "Collections/Deprecated/Asura_FixedArray.h"

class Asura_Chunk_Stream;
class Asura_ContainerStateEntry;
class Asura_ContainerStateMachine;
class Asura_ContainerState_DamageOverride;
class Asura_Container_InputState_Index;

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
    // match: 0x00F10BE0
    static unsigned int GetOnStateHash() { return 3551u; }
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

// pdbx: 0x587F, 36 bytes
class Asura_Container_InputState {
public:
    Asura_Container_InputState(const Asura_Container_InputState &xOther);
    Asura_Container_InputState();
private:
    Asura_Container_InputState(unsigned int uStateHash);
public:
    void Reset();
    void SetNumInputs(const unsigned int uNumInputs);
    void SetStateHash(unsigned int uIndex, unsigned int uStateHash);
    void Set(const Asura_Container_InputState_Index &xIndex, const Asura_ContainerStateMachine *pxMachine);
    void Set(const unsigned int uNumInputs, const unsigned int *puStateHashes);
    void SetSingleInputState(unsigned int uStateHash);
    void SetOff();
    void SetMultipleStateHashes(const unsigned int *puStateHashes, unsigned int uNumInputs);
    unsigned int GetNumInputs() const;
    unsigned int GetStateHash(unsigned int uIndex) const;
    unsigned int *GetStateHashArray();
    const unsigned int *GetStateHashArray() const;
    Asura_Container_InputState &operator=(const Asura_Container_InputState &xOther);
    bool operator==(const Asura_Container_InputState &xOther) const;
    bool operator!=(const Asura_Container_InputState &xOther) const;
    bool IsOff() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    /* 0x0000 */ unsigned int m_uNumInputs;
    /* 0x0004 */ Asura_FixedArray<unsigned int, uASURA_MAX_NUM_CONTAINER_INPUTS> m_auStateHash;
public:
    static const Asura_Container_InputState &Off();
    static const Asura_Container_InputState &On();
private:
    static const Asura_Container_InputState s_xOffState;
    static const Asura_Container_InputState s_xOnState;
};

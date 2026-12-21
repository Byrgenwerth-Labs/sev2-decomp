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

// pdbx: 0x5823, 12 bytes
class Asura_ContainerStateEntry {
public:
    Asura_ContainerStateEntry();
    /* 0x0000 */ unsigned int m_uContainerHash;
    /* 0x0004 */ unsigned int m_uStateHash;
    /* 0x0008 */ unsigned int m_uInputIndex;
};

// pdbx: 0x5828, 8 bytes
class Asura_ContainerState_DamageOverride {
public:
    Asura_ContainerState_DamageOverride();
    /* 0x0000 */ unsigned int m_uOverrideStateHash;
    /* 0x0004 */ float m_fMaxHealthPercent;
};

class Asura_Container_OutputState;

// pdbx: 0x5859, 12 bytes
class Asura_ContainerStateMachine {
public:
    Asura_ContainerStateMachine();
    ~Asura_ContainerStateMachine();
    unsigned int GetNumStates() const;
    unsigned int GetNumInputs() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetDamageOverrideState(const Asura_Container_InputState &xInputState, float fHealthPercent, unsigned int uInputIndex) const;
    bool HasDamageOverrideChanged(const Asura_Container_InputState &xInputState, float fOldHealthPercent, float fNewHealthPercent) const;
    void ConvertState(const Asura_Container_InputState &xInputState, float fHealthPercent, Asura_Container_OutputState &xOutputState) const;
    unsigned int FindIndexFromStateHash(unsigned int uStateHash) const;
    unsigned int FindStateHashFromIndex(unsigned int uIndex) const;
protected:
    void FreeAll();
    const Asura_ContainerState &FindState(unsigned int uStateHash) const;
    /* 0x0000 */ unsigned int m_uNumStates;
    /* 0x0004 */ Asura_ContainerState *m_pxState;
    /* 0x0008 */ unsigned int m_uNumInputs;
};

// pdbx: 0x5890, 36 bytes
class Asura_Container_OutputState {
    Asura_Container_OutputState(const Asura_Container_OutputState &);
public:
    Asura_Container_OutputState();
    void GetChildInputState(const unsigned int uChildContainerHash, Asura_Container_InputState &xInput) const;
private:
    Asura_Container_OutputState &operator=(const Asura_Container_OutputState &);
    void SetNumInputs(unsigned int uNumInputs);
    /* 0x0000 */ unsigned int m_uNumInputs;
    /* 0x0004 */ Asura_FixedArray<const Asura_ContainerState *, uASURA_MAX_NUM_CONTAINER_INPUTS> m_apxState;
};

// pdbx: 0x589D, 36 bytes
class Asura_Container_InputState_Index {
public:
    Asura_Container_InputState_Index(unsigned int, const unsigned char *, unsigned int);
    Asura_Container_InputState_Index(const Asura_Container_InputState &, const Asura_ContainerStateMachine *);
    unsigned int GetNumInputs() const;
    unsigned int GetStateIndex(unsigned int uIndex) const;
private:
    /* 0x0000 */ unsigned int m_uNumInputs;
    /* 0x0004 */ Asura_FixedArray<unsigned int, uASURA_MAX_NUM_CONTAINER_INPUTS> m_auStateIndex;
};

// pdbx: 0x58C2, 4 bytes
class Asura_Container_OverrideFlags {
public:
    Asura_Container_OverrideFlags(unsigned int);
    Asura_Container_OverrideFlags();
    void Reset();
    bool HasOverrides() const;
    bool HasPermanentOverrides() const;
    bool IsOverridden(unsigned int uSlot) const;
    bool GetOverride(unsigned int uSlot, bool bPermanentOverride) const;
    void SetOverride(unsigned int uSlot, bool bPermanentOverride);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    unsigned int GetFlags() const;
    static unsigned int GetFlagMask(bool bPermanentOverride);
    static unsigned int GetStickyMask();
    void SetSticky();
    void ResetSticky();
    bool GetSticky() const;
private:
    void SetBit(unsigned int uBit);
    void ResetBit(unsigned int uBit);
    bool GetBit(unsigned int uBit) const;
    /* 0x0000 */ unsigned int m_uStateOverrideFlags;
    static const unsigned int s_uFLAG_STICKY_BIT;
};

// pdbx: 0x58D9, 40 bytes
class Asura_Container_InputStateWithOverride {
public:
    Asura_Container_InputStateWithOverride(const Asura_Container_InputState &xInput, const Asura_Container_OverrideFlags &xOverrideFlags);
    bool MergeOverride(const Asura_Container_InputState &xInputOverride, const Asura_Container_OverrideFlags &xFlagMask);
    const Asura_Container_InputState &GetState() const;
    const Asura_Container_OverrideFlags &GetFlags() const;
    static bool ChangeState(Asura_Container_InputState &xState, Asura_Container_OverrideFlags &xOverrideFlags, const Asura_Container_InputState &xAppliedState);
private:
    /* 0x0000 */ Asura_Container_InputState m_xInputState;
    /* 0x0024 */ Asura_Container_OverrideFlags m_xStateOverrideFlags;
};

#pragma once

#include "Collections/Deprecated/Asura_FixedArray.h"

class Asura_Chunk_Stream;
class Asura_Container_InputState;
class Asura_Container_InputState_Index;
class Asura_Container_OutputState;


const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS = 8;
































class Asura_ContainerStateEntry {
public:
    // match: 0x00F108C0

    Asura_ContainerStateEntry() : m_uContainerHash(0), m_uStateHash(0), m_uInputIndex(0) { }
    /* 0x0000 */ unsigned int m_uContainerHash;
    /* 0x0004 */ unsigned int m_uStateHash;
    /* 0x0008 */ unsigned int m_uInputIndex;
};











class Asura_ContainerState_DamageOverride {
public:
    // match: 0x00F10920

    Asura_ContainerState_DamageOverride() : m_uOverrideStateHash(0), m_fMaxHealthPercent(0.0f) { }
    /* 0x0000 */ unsigned int m_uOverrideStateHash;
    /* 0x0004 */ float m_fMaxHealthPercent;
};








class Asura_ContainerState {
public:
    Asura_ContainerState(unsigned int);
    Asura_ContainerState();
    ~Asura_ContainerState();
    // match: 0x00F11670

    unsigned int GetStateHash() const { return m_uStateHash; }
    unsigned int GetChildState(unsigned int, unsigned int) const;
    unsigned int GetDamageOverrideState(float) const;
    bool HasDamageOverrideChanged(float, float) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;










    // match: 0x00F10B50
    bool IsInvariant() const
    {
        return m_uStateHash == GetOnStateHash() || m_uStateHash == GetOffStateHash();
    }

    // match: 0x00F10BE0

    static unsigned int GetOnStateHash() { return 0x00000DDF; }
    // match: 0x00B9F9F0

    static unsigned int GetOffStateHash() { return 0x0001AD6F; }
    // match: 0x00B9F970

    static bool IsOff(const unsigned int uStateHash)
    {
        return uStateHash == GetOffStateHash() || uStateHash == 0;
    }
protected:
    void FreeAll();
    /* 0x0000 */ unsigned int m_uStateHash;
    /* 0x0004 */ unsigned int m_uNumChildStates;
    /* 0x0008 */ Asura_ContainerStateEntry *m_pxChildState;
    /* 0x000C */ unsigned int m_uNumDamageOverrides;
    /* 0x0010 */ Asura_ContainerState_DamageOverride *m_pxDamageOverride;
};





















class Asura_ContainerStateMachine {
public:
    Asura_ContainerStateMachine();
    ~Asura_ContainerStateMachine();
    unsigned int GetNumStates() const;
    // match: 0x00EDD0C0

    unsigned int GetNumInputs() const { return m_uNumInputs; }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    unsigned int GetDamageOverrideState(const Asura_Container_InputState &, float, unsigned int) const;
    bool HasDamageOverrideChanged(const Asura_Container_InputState &, float, float) const;
    void ConvertState(const Asura_Container_InputState &, float, Asura_Container_OutputState &) const;
    unsigned int FindIndexFromStateHash(unsigned int) const;
    unsigned int FindStateHashFromIndex(unsigned int) const;
protected:
    void FreeAll();
    const Asura_ContainerState &FindState(unsigned int) const;
    /* 0x0000 */ unsigned int m_uNumStates;
    /* 0x0004 */ Asura_ContainerState *m_pxState;
    /* 0x0008 */ unsigned int m_uNumInputs;
};








































class Asura_Container_InputState {
public:

    // match: 0x00D38690
    Asura_Container_InputState() : m_uNumInputs(1) { m_auStateHash[0] = 0; }
    Asura_Container_InputState(unsigned int uStateHash) : m_uNumInputs(1) { m_auStateHash[0] = uStateHash; } // match: 0x00F13310
    // match: 0x00B9E3C0
    Asura_Container_InputState(const Asura_Container_InputState &xOther) { *this = xOther; }

    // match: 0x00E1B340
    void Reset()
    {
        for (unsigned int u = 0; u < uASURA_MAX_NUM_CONTAINER_INPUTS; ++u)
        {
            m_auStateHash[u] = 0;
        }
    }



    // match: 0x00C1DBE0
    void SetNumInputs(const unsigned int uNumber)
    {
        m_uNumInputs = Asura_Maths::ClampToRange<unsigned int>(uNumber, 1, uASURA_MAX_NUM_CONTAINER_INPUTS);
    }

    // match: 0x00C1DC60
    void SetStateHash(unsigned int uIndex, unsigned int uStateHash) { m_auStateHash[uIndex] = uStateHash; }
    void Set(const unsigned int, const unsigned int *);
    void Set(const Asura_Container_InputState_Index &, const Asura_ContainerStateMachine *);













    // match: 0x00E1B2C0
    void SetSingleInputState(unsigned int uStateHash)
    {
        Reset();
        m_uNumInputs = 1;
        m_auStateHash[0] = uStateHash;
    }

    // match: 0x00E1F230
    void SetOff()
    {
        for (unsigned int u = 0; u < m_uNumInputs; ++u)
        {
            m_auStateHash[u] = Asura_ContainerState::GetOffStateHash();
        }
    }
    void SetMultipleStateHashes(const unsigned int *, unsigned int);



    // match: 0x00E1FCD0
    unsigned int GetNumInputs() const { return m_uNumInputs; }
    unsigned int GetStateHash(unsigned int uIndex) const { return m_auStateHash[uIndex]; } // match: 0x00EACE10
    const unsigned int *GetStateHashArray() const;
    unsigned int *GetStateHashArray();


    // match: 0x00B9E430
    Asura_Container_InputState &operator=(const Asura_Container_InputState &xOther)

    {
        m_uNumInputs = xOther.m_uNumInputs;

        for (unsigned int u = 0; u < m_uNumInputs; ++u)
        {
            m_auStateHash[u] = xOther.m_auStateHash[u];
        }
        return *this;
    }
    // match: 0x00B9E9B0
    bool operator==(const Asura_Container_InputState &xOther) const
    {
        if (m_uNumInputs != xOther.m_uNumInputs) return false;

        for (unsigned int u = 0; u < m_uNumInputs; ++u)
        {
            if (m_auStateHash[u] != xOther.m_auStateHash[u])
            {
                return false;
            }
        }
        return true;
    }
    // match: 0x00B9E940
    bool operator!=(const Asura_Container_InputState &xOther) const { return !(*this == xOther); }

    // match: 0x00B9F8D0
    bool IsOff() const
    {
        for (unsigned int u = 0; u < m_uNumInputs; ++u)
        {
            if (!Asura_ContainerState::IsOff(m_auStateHash[u]))
            {
                return false;
            }
        }
        return true;
    }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
private:
    /* 0x0000 */ unsigned int m_uNumInputs;
    /* 0x0004 */ Asura_FixedArray<unsigned int, uASURA_MAX_NUM_CONTAINER_INPUTS> m_auStateHash;
public:





    // match: 0x00F12700
    static const Asura_Container_InputState &Off() { return s_xOffState; }
    static const Asura_Container_InputState &On() { return s_xOnState; } // match: 0x00E1B040


private:
    static const Asura_Container_InputState s_xOffState;
    static const Asura_Container_InputState s_xOnState;
};







class Asura_Container_OverrideFlags {
public:
    // match: 0x00EA66A0

    Asura_Container_OverrideFlags() : m_uStateOverrideFlags(0) { }

    // match: 0x00ECE330

    Asura_Container_OverrideFlags(unsigned int uFlags) : m_uStateOverrideFlags(uFlags) { }
    // match: 0x00ECF250

    void Reset() { m_uStateOverrideFlags = 0; }
    // match: 0x00ECF2F0

    bool HasOverrides() const { return (m_uStateOverrideFlags & 0x7FFF7FFF) != 0; }
    // match: 0x00F12E80

    bool HasPermanentOverrides() const { return (m_uStateOverrideFlags & 0x00007FFF) != 0; }

    // match: 0x00F12ED0
    bool IsOverridden(unsigned int uSlot) const
    {
        ASURA_ASSERTF(uSlot < uASURA_MAX_NUM_CONTAINER_INPUTS && uSlot<15, "Error: Invalid slot number (%u)", uSlot);
        return (m_uStateOverrideFlags & (0x00010001 << uSlot)) != 0;
    }

    // match: 0x00F12950
    bool GetOverride(unsigned int uSlot, bool bPermanentOverride) const
    {
        ASURA_ASSERTF(uSlot < uASURA_MAX_NUM_CONTAINER_INPUTS && uSlot<15, "Error: Invalid slot number (%u)", uSlot);
        return bPermanentOverride ? GetBit(uSlot) : GetBit(uSlot + 16);
    }

    // match: 0x00F12A60
    void SetOverride(unsigned int uSlot, bool bPermanentOverride)
    {
        ASURA_ASSERTF(uSlot < uASURA_MAX_NUM_CONTAINER_INPUTS && uSlot<15, "Error: Invalid slot number (%u)", uSlot);
        if (bPermanentOverride)
        {

            SetBit(uSlot);
            ResetBit(uSlot + 16);
        }
        else
        {

            ResetBit(uSlot);
            SetBit(uSlot + 16);
        }
    }
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);

    // match: 0x00F19BB0
    unsigned int GetFlags() const { return m_uStateOverrideFlags; }
    // match: 0x00F26560
    static unsigned int GetFlagMask(bool bPermanentOverride) { return bPermanentOverride ? 0x00007FFF : 0x7FFF0000; }
    static unsigned int GetStickyMask() { return 0x80000000; } // match: 0x00F265B0

    // match: 0x00ECE380
    void SetSticky() { SetBit(s_uFLAG_STICKY_BIT); }
    void ResetSticky() { ResetBit(s_uFLAG_STICKY_BIT); } // match: 0x00F12FB0
    bool GetSticky() const { return GetBit(s_uFLAG_STICKY_BIT); } // match: 0x00F12B80
private:
    // match: 0x00ECE3E0
    void SetBit(unsigned int uBit) { m_uStateOverrideFlags |= (1 << uBit); }
    void ResetBit(unsigned int uBit) { m_uStateOverrideFlags &= ~(1 << uBit); } // match: 0x00F12BE0
    bool GetBit(unsigned int uBit) const { return (m_uStateOverrideFlags & (1 << uBit)) != 0; } // match: 0x00F12C40
    /* 0x0000 */ unsigned int m_uStateOverrideFlags;
    static const unsigned int s_uFLAG_STICKY_BIT = 31;
};















class Asura_Container_InputStateWithOverride {
public:

    // match: 0x00ECE7E0
    Asura_Container_InputStateWithOverride(const Asura_Container_InputState &xInput, const Asura_Container_OverrideFlags &xOverrideFlags) : m_xStateOverrideFlags(xOverrideFlags)
    {
        m_xInputState.Reset();
        m_xInputState = xInput;
    }
    bool MergeOverride(const Asura_Container_InputState &, const Asura_Container_OverrideFlags &);





    // match: 0x00EA73E0
    const Asura_Container_InputState &GetState() const { return m_xInputState; }
    const Asura_Container_OverrideFlags &GetFlags() const { return m_xStateOverrideFlags; } // match: 0x00EA7420


    static bool ChangeState(Asura_Container_InputState &, Asura_Container_OverrideFlags &, const Asura_Container_InputState &);
private:
    /* 0x0000 */ Asura_Container_InputState m_xInputState;
    /* 0x0024 */ Asura_Container_OverrideFlags m_xStateOverrideFlags;
};















class Asura_Container_InputState_Index {
public:
    Asura_Container_InputState_Index(const Asura_Container_InputState &, const Asura_ContainerStateMachine *);
    Asura_Container_InputState_Index(unsigned int, const unsigned char *, unsigned int);

    // match: 0x00F11ED0
    unsigned int GetNumInputs() const { return m_uNumInputs; }
    unsigned int GetStateIndex(unsigned int uIndex) const { return m_auStateIndex[uIndex]; } // match: 0x00EEA420


private:
    /* 0x0000 */ unsigned int m_uNumInputs;
    /* 0x0004 */ Asura_FixedArray<unsigned int, uASURA_MAX_NUM_CONTAINER_INPUTS> m_auStateIndex;
};


class Asura_Container_OutputState {
    friend class Asura_ContainerStateMachine; // guess: Asura_ContainerStateMachine::ConvertState (0x00F118A0 +0x0035, +0x0096) calls the private SetNumInputs and indexes the private m_apxState; the PDB records no friends
public:
    // match: 0x00EA7190

    Asura_Container_OutputState() : m_uNumInputs(1) { m_apxState[0] = NULL; }
private:
    Asura_Container_OutputState(const Asura_Container_OutputState &);
public:
    void GetChildInputState(const unsigned int, Asura_Container_InputState &) const;
private:
    Asura_Container_OutputState &operator=(const Asura_Container_OutputState &);
    void SetNumInputs(unsigned int);
    /* 0x0000 */ unsigned int m_uNumInputs;
    /* 0x0004 */ Asura_FixedArray<const Asura_ContainerState *, uASURA_MAX_NUM_CONTAINER_INPUTS> m_apxState;
};

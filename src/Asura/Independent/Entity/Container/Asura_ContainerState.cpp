#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Animation/Asura_AnimationBlend.h"


















// data: 0x01BA5FB8
static Asura_ContainerState s_xInvariantOn(Asura_ContainerState::GetOnStateHash());
// data: 0x01BA5FCC
static Asura_ContainerState s_xInvariantOff(Asura_ContainerState::GetOffStateHash());





// match: 0x00F102E0
// Asura_ContainerState::Asura_ContainerState
Asura_ContainerState::Asura_ContainerState(unsigned int uStateHash)
    : m_uStateHash(uStateHash), m_uNumChildStates(0u), m_pxChildState(NULL), m_uNumDamageOverrides(0u), m_pxDamageOverride(NULL)
{
}



// match: 0x00F10360
// Asura_ContainerState::Asura_ContainerState
Asura_ContainerState::Asura_ContainerState()
    : m_uStateHash(0u), m_uNumChildStates(0u), m_pxChildState(NULL), m_uNumDamageOverrides(0u), m_pxDamageOverride(NULL)
{
}
// match: 0x00F103E0
Asura_ContainerState::~Asura_ContainerState()
{
    FreeAll();
}
// match: 0x00F10430
void Asura_ContainerState::FreeAll()
{
    delete[] m_pxChildState;
    m_pxChildState = NULL;
    m_uNumChildStates = 0u;

    delete[] m_pxDamageOverride;
    m_pxDamageOverride = NULL;
    m_uNumDamageOverrides = 0u;
}


// match: 0x00F104F0
// Asura_ContainerState::ReadFromChunkStream
void Asura_ContainerState::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    FreeAll();

    int iVersion = -1;
    xStream >> iVersion;

    if (iVersion < 0 || iVersion > 2)
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_ContainerState", iVersion);
        return;
    }

    xStream >> m_uStateHash;
    xStream >> m_uNumChildStates;

    if (m_uNumChildStates > 0u)
    {
        m_pxChildState = new Asura_ContainerStateEntry[m_uNumChildStates];

        for (unsigned int u = 0; u < m_uNumChildStates; ++u)
        {
            Asura_ContainerStateEntry &xEntry = m_pxChildState[u];
            xStream >> xEntry.m_uContainerHash;
            xStream >> xEntry.m_uStateHash;

            if (iVersion >= 2)
            {
                xStream >> xEntry.m_uInputIndex;
            }
        }
    }

    if (iVersion >= 1)
    {
        xStream >> m_uNumDamageOverrides;

        if (m_uNumDamageOverrides > 0u)
        {
            m_pxDamageOverride = new Asura_ContainerState_DamageOverride[m_uNumDamageOverrides];

            for (unsigned int u = 0; u < m_uNumDamageOverrides; ++u)
            {
                Asura_ContainerState_DamageOverride &xEntry = m_pxDamageOverride[u];
                xStream >> xEntry.m_uOverrideStateHash;
                xStream >> xEntry.m_fMaxHealthPercent;
            }
        }
    }
}
// match: 0x00F10980
void Asura_ContainerState::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    ASURA_ASSERT(!IsInvariant(), "Writing an invariant state");

    xStream << 2;
    xStream << m_uStateHash;
    xStream << m_uNumChildStates;

    for (unsigned int u = 0; u < m_uNumChildStates; ++u)
    {
        const Asura_ContainerStateEntry &xEntry = m_pxChildState[u];
        xStream << xEntry.m_uContainerHash;
        xStream << xEntry.m_uStateHash;
        xStream << xEntry.m_uInputIndex;
    }

    xStream << m_uNumDamageOverrides;
    for (unsigned int u = 0; u < m_uNumDamageOverrides; ++u)
    {
        const Asura_ContainerState_DamageOverride &xEntry = m_pxDamageOverride[u];
        xStream << xEntry.m_uOverrideStateHash;
        xStream << xEntry.m_fMaxHealthPercent;
    }
}






// match: 0x00F10C20
// Asura_ContainerState::GetChildState
unsigned int Asura_ContainerState::GetChildState(unsigned int uInputIndex, unsigned int uChildContainerHash) const
{

    if (IsInvariant()) return m_uStateHash;

    if (m_pxChildState != NULL)
    {
        for (unsigned int u = 0; u < m_uNumChildStates; ++u)
        {

            if (m_pxChildState[u].m_uContainerHash == uChildContainerHash && m_pxChildState[u].m_uInputIndex == uInputIndex)
            {

                return m_pxChildState[u].m_uStateHash;
            }
        }
    }
    return Asura_ContainerState::GetOffStateHash();
}



// match: 0x00F10D10
// Asura_ContainerState::GetDamageOverrideState
unsigned int Asura_ContainerState::GetDamageOverrideState(float fHealthPercent) const
{

    if (IsInvariant()) return m_uStateHash;

    ASURA_ASSERTF(fHealthPercent >= 0.0f && fHealthPercent <= 100.0f, "Out-of-range health percentage (%f)", fHealthPercent);


    if (m_pxDamageOverride != NULL && 100.0f > fHealthPercent)
    {
        for (unsigned int u = 0; u < m_uNumDamageOverrides; ++u)
        {
            if (m_pxDamageOverride[u].m_fMaxHealthPercent >= fHealthPercent)
            {
                return m_pxDamageOverride[u].m_uOverrideStateHash;
            }
        }
    }

    return m_uStateHash;
}



// match: 0x00F10E90
// Asura_ContainerState::HasDamageOverrideChanged
bool Asura_ContainerState::HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const
{
    if (IsInvariant()) return false;
    if (m_pxDamageOverride == NULL) return false;

    return GetDamageOverrideState(fOldHealthPercent) != GetDamageOverrideState(fNewHealthPercent);
}





















































// match: 0x00F10F40
// Asura_ContainerStateMachine::Asura_ContainerStateMachine
Asura_ContainerStateMachine::Asura_ContainerStateMachine()
    : m_uNumStates(0u), m_pxState(NULL), m_uNumInputs(1u)
{
}
// match: 0x00F10FA0
Asura_ContainerStateMachine::~Asura_ContainerStateMachine()
{
    FreeAll();
}


// match: 0x00F10FF0
// Asura_ContainerStateMachine::FreeAll
void Asura_ContainerStateMachine::FreeAll()
{
    delete[] m_pxState;
    m_pxState = NULL;
    m_uNumStates = 0u;
}


// match: 0x00F11160
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_ContainerStateMachine::ReadFromChunkStream
void Asura_ContainerStateMachine::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    FreeAll();

    int iVersion = -1;
    xStream >> iVersion;

    if (iVersion < 0 || iVersion > 1)
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_ContainerStateMachine", iVersion);
        return;
    }

    xStream >> m_uNumStates;

    if (iVersion >= 1)
    {
        xStream >> m_uNumInputs;
    }

    if (m_uNumStates > 0u)
    {
        m_pxState = new Asura_ContainerState[m_uNumStates];
        ASURA_ASSERT(m_pxState, "Null pointer");
        if (m_pxState == NULL)
        {
            m_uNumStates = 0u;
            return;
        }

        for (unsigned int u = 0; u < m_uNumStates; ++u)
        {
            m_pxState[u].ReadFromChunkStream(xStream);
        }
    }
}
// match: 0x00F11460
void Asura_ContainerStateMachine::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    xStream << m_uNumStates;
    xStream << m_uNumInputs;

    for (unsigned int u = 0; u < m_uNumStates; ++u)
    {
        m_pxState[u].WriteToChunkStream(xStream);
    }
}




// match: 0x00F11520
// Asura_ContainerStateMachine::FindState
const Asura_ContainerState &Asura_ContainerStateMachine::FindState(unsigned int uStateHash) const
{

    if (uStateHash == Asura_ContainerState::GetOffStateHash())
    {
        return s_xInvariantOff;
    }

    if (uStateHash == Asura_ContainerState::GetOnStateHash())
    {
        return s_xInvariantOn;
    }


    for (unsigned int u = 0; u < m_uNumStates; ++u)
    {
        if (m_pxState[u].GetStateHash() == uStateHash)
        {
            return m_pxState[u];
        }
    }







    ASURA_ASSERTF(0, "Container state (0x%08x) not found. Please use the Verify option on the 'Container File Overlay' to find and fix the error. If the state has been renamed then going in to object mode and saving out the entity file will automatically fix the problem.", uStateHash);



    return s_xInvariantOff;
}




// match: 0x00F116B0
// Asura_ContainerStateMachine::GetDamageOverrideState
unsigned int Asura_ContainerStateMachine::GetDamageOverrideState(const Asura_Container_InputState &xInputState, float fHealthPercent, unsigned int uInputIndex) const
{
    const unsigned int uNumInputs = xInputState.GetNumInputs();

    if (uInputIndex < uNumInputs)
    {
        const unsigned int uInputStateHash = xInputState.GetStateHash(uInputIndex);
        const Asura_ContainerState &xState = FindState(uInputStateHash);

        return xState.GetDamageOverrideState(fHealthPercent);
    }
    else
    {
        ASURA_ASSERTF(false, "Input index is out of range (using %d, num-inputs %d)", uInputIndex, uNumInputs);
        return 0;
    }
}





// match: 0x00F117D0
// Asura_ContainerStateMachine::HasDamageOverrideChanged
bool Asura_ContainerStateMachine::HasDamageOverrideChanged(const Asura_Container_InputState &xInputState, float fOldHealthPercent, float fNewHealthPercent) const
{

    for (unsigned int u = 0; u < xInputState.GetNumInputs(); ++u)
    {
        const unsigned int uInputStateHash = xInputState.GetStateHash(u);
        const Asura_ContainerState &xState = FindState(uInputStateHash);
        if (xState.HasDamageOverrideChanged(fOldHealthPercent, fNewHealthPercent))
        {
            return true;
        }
    }
    return false;
}





// match: 0x00F118A0
// Asura_ContainerStateMachine::ConvertState
void Asura_ContainerStateMachine::ConvertState(const Asura_Container_InputState &xInputState, float fHealthPercent, Asura_Container_OutputState &xOutputState) const
{
    const unsigned int uNumInputs = xInputState.GetNumInputs();
    xOutputState.SetNumInputs(uNumInputs);

    for (unsigned int u = 0; u < uNumInputs; ++u)
    {
        const unsigned int uInputStateHash = xInputState.GetStateHash(u);
        const Asura_ContainerState &xState = FindState(uInputStateHash);
        const unsigned int uDamageOverrideStateHash = xState.GetDamageOverrideState(fHealthPercent);

        if (uDamageOverrideStateHash == uInputStateHash)
        {

            xOutputState.m_apxState[u] = &xState;
        }
        else
        {

            xOutputState.m_apxState[u] = &FindState(uDamageOverrideStateHash);
        }
    }
}







// match: 0x00F119B0
// Asura_ContainerStateMachine::FindIndexFromStateHash
unsigned int Asura_ContainerStateMachine::FindIndexFromStateHash(unsigned int uStateHash) const
{

    if (uStateHash == 0u || uStateHash == Asura_ContainerState::GetOffStateHash())
    {
        return 0u;
    }
    else if (uStateHash == Asura_ContainerState::GetOnStateHash())
    {
        return 1u;
    }

    for (unsigned int u = 0; u < m_uNumStates; ++u)
    {
        if (m_pxState[u].GetStateHash() == uStateHash)
        {
            return u + 2;
        }
    }

    ASURA_ASSERTF(0, "Container state not found (0x%08x)", uStateHash);
    return 0u;
}






// match: 0x00F11B00
// Asura_ContainerStateMachine::FindStateHashFromIndex
unsigned int Asura_ContainerStateMachine::FindStateHashFromIndex(unsigned int uIndex) const
{
    if (uIndex == 0u)
    {
        return Asura_ContainerState::GetOffStateHash();
    }
    else if (uIndex == 1u)
    {
        return Asura_ContainerState::GetOnStateHash();
    }

    const unsigned int uMappedIndex = uIndex - 2;
    if (uMappedIndex < m_uNumStates)
    {
        return m_pxState[uMappedIndex].GetStateHash();
    }

    ASURA_ASSERTF(0, "Container index %u invalid, num states is %u.", uMappedIndex, m_uNumStates);
    return Asura_ContainerState::GetOffStateHash();
}
































































// data: 0x01BA5FE0
const Asura_Container_InputState Asura_Container_InputState::s_xOffState(Asura_ContainerState::GetOffStateHash());
// data: 0x01BA6004
const Asura_Container_InputState Asura_Container_InputState::s_xOnState(Asura_ContainerState::GetOnStateHash());
// match: 0x00F11C30
void Asura_Container_InputState::SetMultipleStateHashes(const unsigned int *puArrayStateHashes, unsigned int uArraySize)
{
    ASURA_ASSERT(uArraySize > 0, "Zero array size");
    ASURA_ASSERT(puArrayStateHashes, "Null pointer");
    if (puArrayStateHashes == NULL) return;

    for (unsigned int u = 0; u < m_uNumInputs && u < uArraySize; ++u)
    {
        if (puArrayStateHashes[u] != 0)
        {
            m_auStateHash[u] = puArrayStateHashes[u];
        }
    }
}

// match: 0x00F11DA0
// Asura_Container_InputState::Set
void Asura_Container_InputState::Set(const Asura_Container_InputState_Index &xInputIndex, const Asura_ContainerStateMachine *pxStateMachine)
{
    ASURA_ASSERT(pxStateMachine, "Null container state machine");
    SetNumInputs(xInputIndex.GetNumInputs());

    if (pxStateMachine != NULL)
    {
        for (unsigned int u = 0; u < m_uNumInputs; ++u)
        {
            const unsigned int uStateIndex = xInputIndex.GetStateIndex(u);
            m_auStateHash[u] = pxStateMachine->FindStateHashFromIndex(uStateIndex);
        }
    }
    else
    {
        SetOff();
    }
}

// match: 0x00F11F10
// Asura_Container_InputState::ReadFromChunkStream
void Asura_Container_InputState::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uNumInputs = 1;
    xStream >> uNumInputs;
    SetNumInputs(uNumInputs);

    for (unsigned int u = 0; u < uNumInputs; ++u)
    {
        unsigned int uStateHash = 0;
        xStream >> uStateHash;

        if (u < GetNumInputs())
        {
            SetStateHash(u, uStateHash);
        }
    }
}
// match: 0x00F12040
// Asura_Container_InputState::WriteToChunkStream
void Asura_Container_InputState::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uNumInputs = GetNumInputs();
    xStream << uNumInputs;

    for (unsigned int u = 0; u < uNumInputs; ++u)
    {
        const unsigned int uStateHash = GetStateHash(u);
        xStream << uStateHash;
    }
}



// match: 0x00F120F0
// Asura_Container_InputState_Index::Asura_Container_InputState_Index
Asura_Container_InputState_Index::Asura_Container_InputState_Index(const Asura_Container_InputState &xInputState, const Asura_ContainerStateMachine *pxStateMachine)
    : m_uNumInputs(xInputState.GetNumInputs())
{
    for (unsigned int u = 0; u < uASURA_MAX_NUM_CONTAINER_INPUTS; ++u)
    {
        m_auStateIndex[u] = 0;
    }

    ASURA_ASSERT(pxStateMachine, "Null container state machine");
    if (pxStateMachine != NULL)
    {
        for (unsigned int u = 0; u < m_uNumInputs; ++u)
        {
            m_auStateIndex[u] = pxStateMachine->FindIndexFromStateHash(xInputState.GetStateHash(u));
        }
    }
}

// match: 0x00F12250
// Asura_Container_InputState_Index::Asura_Container_InputState_Index
Asura_Container_InputState_Index::Asura_Container_InputState_Index(unsigned int uNumInputs, const unsigned char *pucArray, unsigned int uArraySize)
    : m_uNumInputs(uNumInputs)
{
    ASURA_ASSERT(pucArray, "Null array!");
    for (unsigned int u = 0; u < uASURA_MAX_NUM_CONTAINER_INPUTS; ++u)
    {
        if (u < uArraySize && pucArray != NULL)
        {
            m_auStateIndex[u] = pucArray[u];
        }
        else
        {
            m_auStateIndex[u] = 0;
        }
    }
}



// match: 0x00F12380
// Asura_Container_OutputState::SetNumInputs
void Asura_Container_OutputState::SetNumInputs(unsigned int uNumInputs)
{
    m_uNumInputs = uNumInputs;
    for (unsigned int u = 0; u < m_uNumInputs; ++u)
    {
        m_apxState[u] = NULL;
    }
}
// match: 0x00F12420
// Asura_Container_OutputState::GetChildInputState
void Asura_Container_OutputState::GetChildInputState(const unsigned int uChildContainerHash, Asura_Container_InputState &xInput) const
{
    const Asura_Container *const pxContainer = Asura_Container_System::FindContainer(uChildContainerHash);
    ASURA_ASSERTF(pxContainer, "Container (0x%08x) not found", uChildContainerHash);
    if (pxContainer == NULL)
    {
        xInput = Asura_Container_InputState::Off();
        return;
    }


    const unsigned int uNumChildInputs = pxContainer->GetNumInputs();
    xInput.SetNumInputs(uNumChildInputs);
    xInput.SetOff();




    for (unsigned int u = 0; u < m_uNumInputs; ++u)
    {
        const Asura_ContainerState *pxState = m_apxState[u];
        ASURA_ASSERT(pxState, "Null state pointer");
        if (pxState != NULL)
        {
            for (unsigned int v = 0; v < uNumChildInputs; ++v)
            {

                const unsigned int uChildStateHash = pxState->GetChildState(v, uChildContainerHash);

                if (Asura_ContainerState::GetOffStateHash() != uChildStateHash)
                {

                    const unsigned int uPreviousStateHash = xInput.GetStateHash(v);
                    if (uPreviousStateHash != Asura_ContainerState::GetOnStateHash())
                    {






                        ASURA_ASSERT(uPreviousStateHash == Asura_ContainerState::GetOffStateHash() || uPreviousStateHash == uChildStateHash || uChildStateHash == Asura_ContainerState::GetOnStateHash(), "Tried to write two different states to container child input. Result is undefined.");


                        xInput.SetStateHash(v, uChildStateHash);
                    }
                }
            }
        }
    }
}






// match: 0x00F12740
// Asura_Container_InputStateWithOverride::MergeOverride
bool Asura_Container_InputStateWithOverride::MergeOverride(const Asura_Container_InputState &xInputOverride, const Asura_Container_OverrideFlags &xFlagMask)
{
    bool bStateChanged = false;

    const unsigned int uNumInputs = m_xInputState.GetNumInputs();
    const unsigned int uNumOverrideInputs = xInputOverride.GetNumInputs();

    for (unsigned int u = 0; u < uNumInputs && u < uNumOverrideInputs; ++u)
    {

        if (xInputOverride.GetStateHash(u))
        {
            const bool bPermanentOverride = xFlagMask.GetOverride(u, true);
            const bool bTemporaryOverride = xFlagMask.GetOverride(u, false);

            if (!bPermanentOverride && !bTemporaryOverride)
            {
                ASURA_ASSERT(0, "Expected an override flag to be set.");
                continue;
            }


            if (m_xInputState.GetStateHash(u) != xInputOverride.GetStateHash(u) || !m_xStateOverrideFlags.GetOverride(u, bPermanentOverride))
            {

                m_xStateOverrideFlags.SetOverride(u, bPermanentOverride);


                m_xInputState.SetStateHash(u, xInputOverride.GetStateHash(u));
                bStateChanged = true;
            }
        }
    }


    if (xFlagMask.GetSticky())
    {
        m_xStateOverrideFlags.SetSticky();
    }

    return bStateChanged;
}






// match: 0x00F12CA0
// Asura_Container_InputStateWithOverride::ChangeState
bool Asura_Container_InputStateWithOverride::ChangeState(Asura_Container_InputState &xState, Asura_Container_OverrideFlags &xOverrideFlags, const Asura_Container_InputState &xAppliedState)
{
    bool bStateChanged = false;




    const bool bFirst = xOverrideFlags.GetSticky();
    if (bFirst)
    {
        xOverrideFlags.ResetSticky();
    }

    const bool bHasOverrides = bFirst ? xOverrideFlags.HasOverrides() : xOverrideFlags.HasPermanentOverrides();
    if (!bHasOverrides)
    {


        bStateChanged = xState != xAppliedState;
        xState = xAppliedState;
        return bStateChanged;
    }


    const unsigned int uOldNumInputs = xState.GetNumInputs();
    const unsigned int uNewNumInputs = xAppliedState.GetNumInputs();
    if (uOldNumInputs != uNewNumInputs)
    {
        bStateChanged = true;
        xState.SetNumInputs(uNewNumInputs);
    }


    for (unsigned int u = 0; u < uNewNumInputs; ++u)
    {

        const bool bIsOverridden = bFirst ? xOverrideFlags.IsOverridden(u) : xOverrideFlags.GetOverride(u, true);
        if (!bIsOverridden)
        {

            if (xState.GetStateHash(u) != xAppliedState.GetStateHash(u))
            {
                bStateChanged = true;
            }
            xState.SetStateHash(u, xAppliedState.GetStateHash(u));
        }
    }

    return bStateChanged;
}


// match: 0x00F13010
// Asura_Container_OverrideFlags::WriteToChunkStream
void Asura_Container_OverrideFlags::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_uStateOverrideFlags;
}
// match: 0x00F13070
void Asura_Container_OverrideFlags::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream >> m_uStateOverrideFlags;


    SetSticky();
}

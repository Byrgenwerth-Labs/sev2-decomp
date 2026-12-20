#pragma once

#include "Collections/Asura_Collection_Vector.h"

// pdbx: 0x13B49, 12 bytes
class Asura_PFX_Group_Entry {
public:
    Asura_PFX_Group_Entry();
    unsigned int GetEffectID() const;
    void SetEffectID(const unsigned int uEffectID);
    float GetTimeAdded() const;
    void SetTimeAdded(const float fTimeAdded);
    bool IsStopped() const;
    void SetStopped(const bool bStopped);
    Asura_PFX_Group_Entry &operator=(const Asura_PFX_Group_Entry &xOther);
private:
    /* 0x0000 */ unsigned int m_uEffectID;
    /* 0x0004 */ float m_fTimeAdded;
    /* 0x0008 */ bool m_bAlreadyStopped;
};

// guess: Asura_PFX_Group: out-of-line functions in Asura_PFX_Group.cpp (9)
// pdbx: 0x13B5D, 32 bytes
class Asura_PFX_Group {
public:
    void Add(const unsigned int uEffectID);
    void Remove(const unsigned int uEffectID);
    static void Initialise();
    static void Shutdown();
    static void Reset();
private:
    Asura_PFX_Group(const unsigned int uLowThreshold, const unsigned int uMaxMembers);
    Asura_PFX_Group();
    ~Asura_PFX_Group();
    void RemoveLowestPriorityEffect(const bool bStopImmediate);
    /* 0x0000 */ Asura_PFX_Group_Entry *m_axPFXInGroup;
    /* 0x0004 */ Asura_Collection_Vector<unsigned int> m_xEffectTemplates;
    /* 0x0014 */ unsigned int m_uLowThreshold;
    /* 0x0018 */ unsigned int m_uMaxMembers;
    /* 0x001C */ unsigned int m_uCurrentEntries;
    static Asura_PFX_Group *CreateGroup(const unsigned int uLowThreshold, const unsigned int uMaxMembers);
    static Asura_Collection_Vector<Asura_PFX_Group *> s_xPFXGroups;
};

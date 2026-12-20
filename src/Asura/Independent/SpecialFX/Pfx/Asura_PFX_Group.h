#pragma once

#include "Collections/Asura_Collection_Vector.h"

// pdbx: 0x13B49, 12 bytes
class Asura_PFX_Group_Entry {
public:
    // match: 0x011F8560
    Asura_PFX_Group_Entry() : m_uEffectID(0), m_fTimeAdded(0.0f), m_bAlreadyStopped(false) {}
    // match: 0x011F8FD0
    unsigned int GetEffectID() const { return m_uEffectID; }
    // match: 0x011F8E10
    void SetEffectID(const unsigned int uEffectID) { m_uEffectID = uEffectID; }
    // match: 0x011F9270
    float GetTimeAdded() const { return m_fTimeAdded; }
    // match: 0x011F8E60
    void SetTimeAdded(const float fTimeAdded) { m_fTimeAdded = fTimeAdded; }
    // match: 0x011F92B0
    bool IsStopped() const { return m_bAlreadyStopped; }
    // match: 0x011F8EB0
    void SetStopped(const bool bStopped) { m_bAlreadyStopped = bStopped; }
    // match: 0x011F9010
    Asura_PFX_Group_Entry &operator=(const Asura_PFX_Group_Entry &xOther)
    {
        m_uEffectID = xOther.m_uEffectID;
        m_fTimeAdded = xOther.m_fTimeAdded;
        m_bAlreadyStopped = xOther.m_bAlreadyStopped;
        return *this;
    }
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

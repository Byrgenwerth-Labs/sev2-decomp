#pragma once

#include "Core/Resources/Asura_ResourceSet.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_List.h"
template <typename T, int N> class Asura_ResourceSetWithOverride_ResourceIterator;
template <typename T, int N> class Asura_ResourceSetWithOverride_ConstResourceIterator;
template <typename T> class Asura_ResourceSetWithOverride_OverrideMapIterator;
template <typename T> class Asura_ResourceSetWithOverride_ConstOverrideMapIterator;

template <typename T>
class Asura_ResourceSetOverride {
    unsigned int m_uHash;
public:
    // match: 0x00C2D190
    Asura_ResourceSetOverride() {}
    Asura_ResourceSetOverride(const Asura_ResourceSetOverride &);
    Asura_ResourceSetOverride &operator=(const Asura_ResourceSetOverride &);
    void SetHash(const unsigned int uHash);
    // match: 0x0120A7C0
    unsigned int GetHash() const { return m_uHash; }
};
template <typename T>
class Asura_ResourceSetOverrideMap {
    typedef Asura_TemplateHashTree<Asura_ResourceSetOverride<T> > HashTree;
    Asura_TemplateHashTree<Asura_ResourceSetOverride<T> > m_xHashTree;
public:
    Asura_ResourceSetOverrideMap() {} // match: 0x00C2BD20
    // match: 0x00C2BB10
    ~Asura_ResourceSetOverrideMap() {}
    unsigned int GetOverride(unsigned int uHash) const;
    Asura_ResourceSetOverride<T> *GetOverrideEntry(unsigned int);
    // match: 0x0120A760
    const Asura_ResourceSetOverride<T> *GetOverrideEntry(unsigned int uHash) const { return m_xHashTree.GetDataByHash(uHash, true); }
    void CreateOverride(unsigned int uHashFrom, unsigned int uHashTo);
    void RemoveOverride(unsigned int);
};
// vtable: 0x01967EF8
// vtable: 0x019A31A8
// vtable: 0x019A31E4
// vtable: 0x019A3224
// vtable: 0x019A3260
template <typename T, int N>
class Asura_ResourceSetWithOverride {
    typedef Asura_ResourceSet<T, unsigned int, N> ResourceSet;
    typedef Asura_ResourceSetWithOverride_ConstResourceIterator<T, N> ConstIterator;
    typedef Asura_ResourceSetWithOverride_ResourceIterator<T, N> Iterator;
    typedef Asura_ResourceSetWithOverride_ConstOverrideMapIterator<T> ConstOverrideMapIterator;
    typedef Asura_ResourceSetWithOverride_OverrideMapIterator<T> OverrideMapIterator;
public:
    // match: 0x0120AA20
    Asura_ResourceSetWithOverride(const char *szName) : m_xResourceSet(szName) {}
    // match: 0x0120AB10
    virtual ~Asura_ResourceSetWithOverride() { FreeAllOverrideMaps(); }
    // match: 0x01206F30
    void Reset() { m_xResourceSet.Reset(); FreeAllOverrideMaps(); }
    void ResetBank(const unsigned int);
    const Asura_String &GetName() const;
    unsigned int GetHash() const;
    // match: 0x00C49D70
    bool AddResource(const unsigned int uResourceHash, T &xData, bool bAssertIfAlreadyInBank = true) { return m_xResourceSet.AddResource(uResourceHash, xData, bAssertIfAlreadyInBank); }
    // match: 0x0120A2C0
    T *GetResource(const unsigned int uResourceHash) { return m_xResourceSet.GetResource(GetOverride(uResourceHash)); }
    const T *GetResource(const unsigned int) const;
    // match: 0x00C49FF0
    T *GetResourceWithoutOverride(const unsigned int uResourceHash) { return m_xResourceSet.GetResource(uResourceHash); }
    const T *GetResourceWithoutOverride(const unsigned int) const;
    unsigned int GetNumResources() const;
    void EnableOverrideMap(unsigned int, bool);
    void DisableOverrideMap(unsigned int);
    bool IsOverrideMapEnabled(unsigned int);
    void DisableAllOverrideMaps();
    // match: 0x00C2B370
    Asura_ResourceSetOverrideMap<T> *AllocateOverrideMap(unsigned int uHash) { return m_xOverrideMaps.AddOrFindNode(uHash, NULL, true); }
    // match: 0x00C2B3E0
    Asura_ResourceSetOverrideMap<T> *GetOverrideMapByHash(unsigned int uHash) { return m_xOverrideMaps.GetDataByHash(uHash, true); }
    void FreeOverrideMap(unsigned int);
    // match: 0x01207750
    void FreeAllOverrideMaps() { m_uOverrideMapEnabled = 0; m_xOverrideMaps.Reset(); }
    unsigned int GetNumOverrideMaps() const;
    unsigned int GetNumEnabledOverrideMaps() const;
    unsigned int GetOverride(unsigned int uHash) const;
    typedef Asura_TemplateHashTree<Asura_ResourceSetOverrideMap<T> > HashTree;
private:
    Asura_ResourceSet<T, unsigned int, N> m_xResourceSet;
    unsigned int m_uOverrideMapEnabled;
    Asura_TemplateHashTree<Asura_ResourceSetOverrideMap<T> > m_xOverrideMaps;
};
// match: 0x00C2DA70
template <typename T>
void Asura_ResourceSetOverride<T>::SetHash(const unsigned int uHash)
{
    m_uHash = uHash;
}
// match: 0x0120A6D0
template <typename T>
unsigned int Asura_ResourceSetOverrideMap<T>::GetOverride(unsigned int uHash) const
{
    const Asura_ResourceSetOverride<T> *pxEntry = GetOverrideEntry(uHash);
    return (pxEntry != NULL) ? pxEntry->GetHash() : uHash;
}
// match: 0x00C2CAA0
template <typename T>
void Asura_ResourceSetOverrideMap<T>::CreateOverride(unsigned int uHashFrom, unsigned int uHashTo)
{
    Asura_ResourceSetOverride<T> *pOverride = m_xHashTree.AddNode(uHashFrom);
    if (pOverride != NULL)
    {
        pOverride->SetHash(uHashTo);
    }
}
// match: 0x0120A3F0
template <typename T, int N>
unsigned int Asura_ResourceSetWithOverride<T, N>::GetOverride(unsigned int uHash) const
{
    Asura_ResourceSetOverrideMap<T> *pxMap = (m_uOverrideMapEnabled != 0) ? m_xOverrideMaps.GetDataByHash(m_uOverrideMapEnabled, true) : NULL;
    if (pxMap != NULL)
    {
        uHash = pxMap->GetOverride(uHash);
    }
    return uHash;
}
// match: 0x0177B030
template <typename T, int N>
void Asura_ResourceSetWithOverride<T, N>::DisableAllOverrideMaps() { m_uOverrideMapEnabled = 0; }















































































































































































































































































































































































































// match: 0x0177B0E0
template <typename T, int N>
void Asura_ResourceSetWithOverride<T, N>::EnableOverrideMap(unsigned int uHash, bool bDisableAllPreviouslyEnabledMaps) {
    if (bDisableAllPreviouslyEnabledMaps)
    {
        DisableAllOverrideMaps();
    }
    else { ASURA_ASSERT(0, "Multiple enabled override maps not currently supported"); }

    m_uOverrideMapEnabled = uHash;

}

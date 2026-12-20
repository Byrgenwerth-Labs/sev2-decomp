#pragma once

#include "Core/Resources/Asura_ResourceSet.h"
#include "Collections/Deprecated/Asura_HashTree.h"

template <typename T, int N> class Asura_ResourceSetWithOverride_ResourceIterator;
template <typename T, int N> class Asura_ResourceSetWithOverride_ConstResourceIterator;
template <typename T> class Asura_ResourceSetWithOverride_OverrideMapIterator;
template <typename T> class Asura_ResourceSetWithOverride_ConstOverrideMapIterator;

template <typename T>
class Asura_ResourceSetOverride {
    unsigned int m_uHash;
public:
    Asura_ResourceSetOverride() {}
    Asura_ResourceSetOverride(const Asura_ResourceSetOverride &);
    Asura_ResourceSetOverride &operator=(const Asura_ResourceSetOverride &);
    void SetHash(const unsigned int uHash);
    unsigned int GetHash() const { return m_uHash; }
};

template <typename T>
class Asura_ResourceSetOverrideMap {
    typedef Asura_TemplateHashTree<Asura_ResourceSetOverride<T> > HashTree;
    Asura_TemplateHashTree<Asura_ResourceSetOverride<T> > m_xHashTree;
public:
    Asura_ResourceSetOverrideMap() {}
    ~Asura_ResourceSetOverrideMap() {}
    unsigned int GetOverride(unsigned int uHash) const;
    Asura_ResourceSetOverride<T> *GetOverrideEntry(unsigned int);
    const Asura_ResourceSetOverride<T> *GetOverrideEntry(unsigned int uHash) const { return m_xHashTree.GetDataByHash(uHash, true); }
    void CreateOverride(unsigned int uHashFrom, unsigned int uHashTo);
    void RemoveOverride(unsigned int);
};

template <typename T, int N>
class Asura_ResourceSetWithOverride {
    typedef Asura_ResourceSet<T, unsigned int, N> ResourceSet;
    typedef Asura_ResourceSetWithOverride_ConstResourceIterator<T, N> ConstIterator;
    typedef Asura_ResourceSetWithOverride_ResourceIterator<T, N> Iterator;
    typedef Asura_ResourceSetWithOverride_ConstOverrideMapIterator<T> ConstOverrideMapIterator;
    typedef Asura_ResourceSetWithOverride_OverrideMapIterator<T> OverrideMapIterator;
public:
    Asura_ResourceSetWithOverride(const char *szName);
    virtual ~Asura_ResourceSetWithOverride();
    void Reset();
    void ResetBank(const unsigned int);
    const Asura_String &GetName() const;
    unsigned int GetHash() const;
    bool AddResource(const unsigned int uResourceHash, T &xData, bool bAssertIfAlreadyInBank);
    T *GetResource(const unsigned int uResourceHash);
    const T *GetResource(const unsigned int) const;
    T *GetResourceWithoutOverride(const unsigned int);
    const T *GetResourceWithoutOverride(const unsigned int) const;
    unsigned int GetNumResources() const;
    void EnableOverrideMap(unsigned int, bool);
    void DisableOverrideMap(unsigned int);
    bool IsOverrideMapEnabled(unsigned int);
    void DisableAllOverrideMaps();
    Asura_ResourceSetOverrideMap<T> *AllocateOverrideMap(unsigned int uHash) { return m_xOverrideMaps.AddOrFindNode(uHash, NULL, true); }
    Asura_ResourceSetOverrideMap<T> *GetOverrideMapByHash(unsigned int uHash) { return m_xOverrideMaps.GetDataByHash(uHash, true); }
    void FreeOverrideMap(unsigned int);
    void FreeAllOverrideMaps();
    unsigned int GetNumOverrideMaps() const;
    unsigned int GetNumEnabledOverrideMaps() const;
    unsigned int GetOverride(unsigned int uHash) const;
    typedef Asura_TemplateHashTree<Asura_ResourceSetOverrideMap<T> > HashTree;
private:
    Asura_ResourceSet<T, unsigned int, N> m_xResourceSet;
    unsigned int m_uOverrideMapEnabled;
    Asura_TemplateHashTree<Asura_ResourceSetOverrideMap<T> > m_xOverrideMaps;
};

template <typename T>
void Asura_ResourceSetOverride<T>::SetHash(const unsigned int uHash)
{
    m_uHash = uHash;
}

template <typename T>
unsigned int Asura_ResourceSetOverrideMap<T>::GetOverride(unsigned int uHash) const
{
    const Asura_ResourceSetOverride<T> *pxEntry = GetOverrideEntry(uHash);
    return (pxEntry != NULL) ? pxEntry->GetHash() : uHash;
}

template <typename T>
void Asura_ResourceSetOverrideMap<T>::CreateOverride(unsigned int uHashFrom, unsigned int uHashTo)
{
    Asura_ResourceSetOverride<T> *pOverride = m_xHashTree.AddNode(uHashFrom);
    if (pOverride != NULL)
    {
        pOverride->SetHash(uHashTo);
    }
}

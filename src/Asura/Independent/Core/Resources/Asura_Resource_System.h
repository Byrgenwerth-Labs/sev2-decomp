#pragma once

class Asura_ResourceSet_Base;
struct Asura_ResourceSet_EfficencyReport;
class Asura_String;






// pdbx: 0x6793, 1 bytes
class Asura_Resource_System {
public:
    struct ResourceBankNode {
        /* 0x0000 */ unsigned int m_xHash;
        /* 0x0004 */ unsigned int m_uTextureResetGroup;
        /* 0x0008 */ const char *m_szBankName;
    };
    static void Initialise();
    static void CreateCommandConsoleCommands();
    static void Shutdown();
    static unsigned int GetCurrentResourceBank();
    static int GetCurrentResourceBankIndex();


















































    // match: 0x00F59960
    static void SetCurrentResourceBank(unsigned int xBankHash)
    {
        int index = FindResourceBankIndex(xBankHash);
        ASURA_ASSERT(index >= 0, "Tried to SetCurrentResourceBank() to non existant bank");
        if (index >= 0) {
            s_iCurrentResourceBankIndex = index;
        }
    }
    static void SetCurrentResourceBankIndex(int);
    static bool CreateResourceBank(const unsigned int uBankHash, const char *szBankName, const unsigned int uTextureResetGroup);
    static bool DestroyResourceBank(const unsigned int uBankHash);
    // match: 0x00F59A20
    static bool HasResourceBank(const unsigned int uBankHash) { return FindResourceBankIndex(uBankHash) >= 0; }
    static void DestroyAllResourceBanks();
    static void AssertOnRemainingProjectResourceBanks();
private:
    static void AddResourceSet(Asura_ResourceSet_Base &xSet);
    static void RemoveResourceSet(Asura_ResourceSet_Base &xResourceSet);
public:
private:
    static Asura_Resource_System::ResourceBankNode s_axResourceBanks[32];
    static int s_iCurrentResourceBankIndex;
    static Asura_ResourceSet_Base *s_axResourceSets[32];
    static unsigned int s_uNumResourceSets;
    static int FindResourceBankIndex(const unsigned int uBankHash);
    static int FindResourceSetIndex(Asura_ResourceSet_Base *pxSet);
    static Asura_ResourceSet_Base *GetResourceSetByIndex(unsigned int uIndex);
    static bool ConsoleCmd_OutputEfficiencyReport(bool bHelp);
    static bool ConsoleCmd_Verify(bool bHelp);
    static bool ConsoleCmd_ResourceSetVerify(bool bHelp, unsigned int uResourceSetIndex);
    static bool ConsoleCmd_ResourceSetOutputEfficencyReport(bool bHelp, unsigned int uResourceSetIndex);
};

// pdbx: 0x67A8, 20 bytes, vtable 0x0191EDC4
class Asura_ResourceSet_Base {
public:
    const Asura_String &GetName() const;
    unsigned int GetNumResources() const;
    virtual void CreateEfficiencyReport(Asura_ResourceSet_EfficencyReport &) const = 0; // vtable +0x00
    virtual void Verify() const = 0; // vtable +0x04
    virtual void DestroyResourceBank(const unsigned int) = 0; // vtable +0x08
    virtual void DestroyAllResourceBanks() = 0; // vtable +0x0C
    /* 0x0004 */ unsigned int m_uNumResources;
protected:
    Asura_ResourceSet_Base(const char *szName);
private:
    Asura_ResourceSet_Base(const Asura_ResourceSet_Base &);
protected:
    virtual ~Asura_ResourceSet_Base(); // vtable +0x10
private:
    /* 0x0008 */ Asura_String m_xName;
    Asura_ResourceSet_Base &operator=(const Asura_ResourceSet_Base &);
};

// match: 0x00CFC7F0
inline int Asura_Resource_System::FindResourceBankIndex(const unsigned int uBankHash)
{
    for (int i = 0; i < 32; i++)
    {
        if (s_axResourceBanks[i].m_xHash == uBankHash)
        {
            return i;
        }
    }
    return -1;
}

// match: 0x00CFCD20
inline int Asura_Resource_System::FindResourceSetIndex(Asura_ResourceSet_Base *pxSet)
{
    for (int i = 0; i < (int)s_uNumResourceSets; i++)
    {
        if (s_axResourceSets[i] == pxSet)
        {
            return i;
        }
    }
    return -1;
}

// match: 0x00CFBF70
inline Asura_ResourceSet_Base *Asura_Resource_System::GetResourceSetByIndex(unsigned int uIndex)
{
    return s_axResourceSets[uIndex];
}

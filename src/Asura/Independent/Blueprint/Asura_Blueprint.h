#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Mempool.h"

class Asura_Any_Type;
class Asura_BPP_Enumerator;
class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_Vector;
class Asura_String;

// guess: Asura_Blueprint_Override_Type: read by 522 modules; narrowest common header (522 readers)
// pdbx: 0x109D, 4 bytes
enum Asura_Blueprint_Override_Type {
    ABOT_NONE = 0,
    ABOT_SCALE = 1,
    ABOT_OFFSET = 2,
    ABOT_FIXED = 3,
    ABOT_END_OVERRIDE_TYPES = 4,
};

// pdbx: 0x1998, 8 bytes
class Asura_Value {
public:
    enum VALUE_TYPE {
        VT_INT = 0,
        VT_FLOAT = 1,
        VT_BOOL = 2,
        VT_HASH = 3,
        VT_STRING = 4,
        VT_END_VALUE_TYPES = 5,
    };
    union Value {
        /* 0x0000 */ int m_iValue;
        /* 0x0000 */ float m_fValue;
        /* 0x0000 */ bool m_bValue;
        /* 0x0000 */ unsigned int m_uValue;
        /* 0x0000 */ Asura_String *m_pxStringValue;
    };












































    // match: 0x00C00240
    Asura_Value() : m_eValueType(VT_INT), m_xValue()
    {
        m_xValue.m_iValue = 0;
    }
    Asura_Value(const Asura_Value &);

    // match: 0x00C002A0
    ~Asura_Value()
    {
        if (m_eValueType == VT_STRING) {
            delete m_xValue.m_pxStringValue;
        }
    }

    bool operator==(const Asura_Value &) const;

    // match: 0x00BFF950
    Asura_Value &operator=(const Asura_Value &xRhs)
    {
        if (this != &xRhs) {
            SetValue(xRhs);
        }
        return *this;
    }

    void SetValue(const int iValue, const char *szString);
    void SetValue(const float fValue, const char *szString);
    void SetValue(const bool bValue, const char *szString);
    void SetValue(const Asura_String &xString);
    void SetValue(const unsigned int uHashID, const char *szString);
    void SetValue(const Asura_Value &xValue);

    // match: 0x00BFEEC0
    Asura_Value::VALUE_TYPE GetValueType() const { return m_eValueType; }
    // match: 0x00BFEF00
    int GetIntValue() const { return m_xValue.m_iValue; }
    // match: 0x00BFEF40
    float GetFloatValue() const { return m_xValue.m_fValue; }
    // match: 0x00BFEF80
    bool GetBoolValue() const { return m_xValue.m_bValue; }
    // match: 0x00BFEFC0
    unsigned int GetHashIDValue() const { return m_xValue.m_uValue; }
    // match: 0x00C008B0
    const char *GetStringValue() const { return (m_eValueType == VT_STRING && m_xValue.m_pxStringValue != NULL) ? m_xValue.m_pxStringValue->GetString() : NULL; }

    bool ConvertToAnyType(Asura_Any_Type &xAnyType) const;
    void ApplyOverride(Asura_Blueprint_Override_Type eOverrideType, const Asura_Value &xValue);

private:
    /* 0x0000 */ Asura_Value::VALUE_TYPE m_eValueType;
    /* 0x0004 */ Asura_Value::Value m_xValue;
























    // match: 0x00BFE940
    void SetValueType(Asura_Value::VALUE_TYPE eValueType)
    {
        if (m_eValueType == VT_STRING) {
            delete m_xValue.m_pxStringValue;
            m_xValue.m_pxStringValue = NULL;
        }
        m_eValueType = eValueType;
    }
};






















// pdbx: 0x19B2, 20 bytes
class Asura_Parameter {
public:
    // match: 0x00C00E90
    Asura_Parameter() : m_uHashID(0), m_eOverrideType(ABOT_NONE), m_uTemplate(0) {}
    Asura_Parameter(const Asura_Parameter &);

    // match: 0x00C02D70
    void SetValue(const Asura_Value &xValue) { m_xValue = xValue; }
    // match: 0x00C02DD0
    void SetOverrideType(Asura_Blueprint_Override_Type eOverrideType) { m_eOverrideType = eOverrideType; }
    // match: 0x00C02E20
    void SetTemplate(const unsigned int uTemplate) { m_uTemplate = uTemplate; }

    // match: 0x00BFFBB0
    unsigned int GetHashID() const { return m_uHashID; }
    // match: 0x00BFF9C0
    Asura_Value &GetValue() { return m_xValue; }
    // match: 0x00BFFBF0
    const Asura_Value &GetValue() const { return m_xValue; }
    // match: 0x00BFFA00
    Asura_Blueprint_Override_Type GetOverrideType() const { return m_eOverrideType; }
    // match: 0x018955E0
    unsigned int GetTemplate() const { return m_uTemplate; }
    // match: 0x00C043A0
    Asura_Parameter &operator=(const Asura_Parameter &xRhs)
    {
        if (this != &xRhs) {
            m_uHashID = xRhs.m_uHashID;
            m_eOverrideType = xRhs.m_eOverrideType;
            m_uTemplate = xRhs.m_uTemplate;
            m_xValue = xRhs.m_xValue;
        }
        return *this;
    }

private:
    friend class Asura_Blueprint;






















    // match: 0x00C02E70
    void SetHashID(const unsigned int uHashID) { m_uHashID = uHashID; }
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ Asura_Blueprint_Override_Type m_eOverrideType;
    /* 0x0008 */ unsigned int m_uTemplate;
    /* 0x000C */ Asura_Value m_xValue;
};


























template <typename T> T Asura_Blueprint_ReadValue(const Asura_Value &xValue);


// match: 0x00E26670
template <>
inline int Asura_Blueprint_ReadValue<int>(const Asura_Value &xValue) { return xValue.GetIntValue(); }
// match: 0x00E1C830
template <>
inline unsigned int Asura_Blueprint_ReadValue<unsigned int>(const Asura_Value &xValue) { return xValue.GetHashIDValue(); }















// vtable: 0x01924A28
// pdbx: 0x19C5, 4 bytes, vtable 0x01924A28
class Asura_Blueprint_ParameterEnumerator {
public:
    // match: 0x00C03400
    virtual ~Asura_Blueprint_ParameterEnumerator() {} // vtable +0x00
    virtual void BeginEnumeration() = 0; // vtable +0x04
    virtual bool Enumerate(const unsigned int, const char *const, const Asura_Value &) = 0; // vtable +0x08
    virtual void EndEnumeration(const bool) = 0; // vtable +0x0C
    // match: 0x00C03300
    virtual const char *GetParameterFormat() const { return "%s%0*d"; } // vtable +0x10
protected:
    // match: 0x00C03340
    Asura_Blueprint_ParameterEnumerator() {}
private:
    Asura_Blueprint_ParameterEnumerator(const Asura_Blueprint_ParameterEnumerator &);
    Asura_Blueprint_ParameterEnumerator &operator=(const Asura_Blueprint_ParameterEnumerator &);
};















// vtable: 0x01924A08
// pdbx: 0x19D5, 4 bytes, vtable 0x01924A08
class Asura_Blueprint_DummyParameterEnumerator : public Asura_Blueprint_ParameterEnumerator {
public:
    // match: 0x00C032A0
    Asura_Blueprint_DummyParameterEnumerator() {}
    // match: 0x00C03440
    virtual ~Asura_Blueprint_DummyParameterEnumerator() {}
    // match: 0x00C034A0
    virtual void BeginEnumeration() {}
    // match: 0x00C034E0
    virtual bool Enumerate(const unsigned int uIndex, const char *const szName, const Asura_Value &xValue) { return true; }
    // match: 0x00C03520
    virtual void EndEnumeration(const bool bSuccess) {}
};










// vtable: 0x01924A54
// pdbx: 0x19E8, 4 bytes, vtable 0x01924A54
class Asura_Blueprint_ParameterEnumerator_ByHash {
public:
    // match: 0x00C037C0
    virtual ~Asura_Blueprint_ParameterEnumerator_ByHash() {} // vtable +0x00
    virtual void BeginEnumeration() = 0; // vtable +0x04
    virtual bool Enumerate(const unsigned int, const unsigned int, const Asura_Value &) = 0; // vtable +0x08
    virtual void EndEnumeration(const bool) = 0; // vtable +0x0C
protected:
    // match: 0x00C03700
    Asura_Blueprint_ParameterEnumerator_ByHash() {}
private:
    Asura_Blueprint_ParameterEnumerator_ByHash(const Asura_Blueprint_ParameterEnumerator_ByHash &);
    Asura_Blueprint_ParameterEnumerator_ByHash &operator=(const Asura_Blueprint_ParameterEnumerator_ByHash &);
};















// vtable: 0x01924A40
// pdbx: 0x19F8, 4 bytes, vtable 0x01924A40
class Asura_Blueprint_DummyParameterEnumerator_ByHash : public Asura_Blueprint_ParameterEnumerator_ByHash {
public:
    // match: 0x00C036A0
    Asura_Blueprint_DummyParameterEnumerator_ByHash() {}
    // match: 0x00C03800
    virtual ~Asura_Blueprint_DummyParameterEnumerator_ByHash() {}
    // match: 0x00C03860
    virtual void BeginEnumeration() {}
    // match: 0x00C038A0
    virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue) { return true; }
    // match: 0x00C038E0
    virtual void EndEnumeration(const bool bSuccess) {}
};
// vtable: 0x019519F8
// vtable: 0x01951FE4
template <typename T> class Asura_Blueprint_ParameterEnumerator_FillCollectionVector : public Asura_Blueprint_ParameterEnumerator_ByHash { public:
    // match: 0x00E1C670
    Asura_Blueprint_ParameterEnumerator_FillCollectionVector(Asura_Collection_Vector<T> &xCollection) : m_xCollection(xCollection)
    {
    }
    virtual ~Asura_Blueprint_ParameterEnumerator_FillCollectionVector() {} // match: 0x00E1C6E0
    // match: 0x00E1C740
    virtual void BeginEnumeration() {}
    // match: 0x00E1C780
    virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue) {
        T tValue = Asura_Blueprint_ReadValue<T>(xValue);
        if (m_xCollection.IsIndexValid(uIndex))
        {
            T &tData = m_xCollection[uIndex];
            tData = tValue;
            return true;
        }
        else
        {

            return m_xCollection.PushBack(tValue);
        }
    }
    virtual void EndEnumeration(const bool bSuccess) {} // match: 0x00E1C880
private:
    Asura_Collection_Vector<T> &m_xCollection;
};


// pdbx: 0x1A07, 4 bytes
class Asura_BPP_Enumerator {
public:
    virtual ~Asura_BPP_Enumerator() {}
    virtual void BeginEnumeration() = 0;
    virtual void Enumerate(const Asura_Parameter &xParam) = 0;
    virtual void EndEnumeration() = 0;
};































































template <typename T, int N>
class Asura_Blueprint_SmallHashedList {
public:
    Asura_Blueprint_SmallHashedList();
    // match: 0x00C0B8E0
    ~Asura_Blueprint_SmallHashedList() { Clear(); }
    void Clear();
    // match: 0x00C03D70
    unsigned int GetNumEntries() const { return m_usNumEntries; }
    T *GetByHash(unsigned int uHashID) const;
    T *GetByIndex(unsigned int uIdx) const;
    // match: 0x00C03DB0
    const T *GetList() const { return m_pxList; }
    bool Preallocate(unsigned int uCount);
    void AddEntryWithPreallocation(const T &xValue);
    bool AddEntry(const T &);
    bool RemoveEntry(unsigned int);
private:
    unsigned short m_ausBinOffsets[N + 1];
    unsigned short m_usNumEntries;
    T *m_pxList;
};



















class Asura_Blueprint {
public:
    enum {
        CURRENT_CHUNK_VERSION = 10,
    };
    enum {
        HASH_SIZE = 8,
    };
    Asura_Blueprint();
    Asura_Blueprint(const Asura_Blueprint &xRhs);
    // match: 0x00C00C70
    unsigned int GetHashID() const { return m_uHashID; }
    const char *GetIdentifierString() const;
    // match: 0x00C06AA0
    unsigned int GetParentHashID() const { return m_uParentHashID; }
    // match: 0x00C000A0
    Asura_Blueprint *GetParent() const { return m_pxParent; }
    bool GetParameterValueByHashID(const unsigned int uParameterHashID, Asura_Value &xValue) const;
    bool GetParameterValueByIndex(const int iParameterIndex, Asura_Value &xValue) const;
    float GetParameterAsFloat(unsigned int uParameterID, float fDefaultValue) const;
    int GetParameterAsInt(unsigned int uParameterID, int iDefaultValue) const;
    unsigned int GetParameterAsUInt(unsigned int uParameterID, unsigned int uDefaultValue) const;
    bool GetParameterAsBool(unsigned int uParameterID, bool bDefaultValue) const;
    unsigned int GetParameterAsHash(unsigned int uParameterID, unsigned int uDefaultValue) const;
    Asura_String GetParameterAsString(unsigned int uParameterID, const char *szDefaultValue) const;
    int GetNumParameters(const bool bLookUpHierarchy) const;
    Asura_Parameter *GetParameterByIndex(const int iParameterIndex, const bool bLookUpHierarchy) const;
    Asura_Parameter *GetParameterByHashID(const unsigned int uParameterHashID, const bool bLookUpHierarchy) const;
    void EstablishLinkage(const unsigned int uTypeHashID);
    bool IsChildOf(const unsigned int uBlueprintTypeHashID, const unsigned int uParentBlueprintHashID, const bool bOnlyDirectChild) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const bool bHasToolsData);
    Asura_Blueprint &operator=(const Asura_Blueprint &xRhs);
    void AppendName(Asura_String &xName, const bool bFullName) const;
    unsigned int EnumerateParameters(const char *szBaseText, const unsigned int uNumDigits, Asura_Blueprint_ParameterEnumerator &xEnumerator) const;
    unsigned int EnumerateParameters(const unsigned int uBaseHash, const unsigned int uNumDigits, Asura_Blueprint_ParameterEnumerator_ByHash &xEnumerator) const;
    void EnumerateParameters(Asura_BPP_Enumerator &xEnumerator) const;
    unsigned int CountEnumeratedParameters(const char *szBaseText, const unsigned int uNumDigits) const;
    unsigned int CountEnumeratedParameters(const unsigned int uBaseHash, const unsigned int uNumDigits) const;
    // match: 0x011F9880
    template <typename T>
    unsigned int EnumerateParamsIntoCollection(const char *szBaseText, const unsigned int uNumDigits, Asura_Collection_Vector<T> &xCollection) const
    {
        return EnumerateParamsIntoCollection<T>(Asura_GetHashID(szBaseText), uNumDigits, xCollection);
    }
    template <typename T>
    unsigned int EnumerateParamsIntoCollection(const unsigned int uBaseHash, const unsigned int uNumDigits, Asura_Collection_Vector<T> &xCollection) const;
private:
    void ReadParameterFromStream(const int iChunkVersion, Asura_Chunk_Stream &xStream, Asura_Parameter &xParameter, const bool bHasToolsData);
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ unsigned int m_uParentHashID;
    /* 0x0008 */ Asura_Blueprint *m_pxParent;
    /* 0x000C */ Asura_Blueprint_SmallHashedList<Asura_Parameter, HASH_SIZE> m_xParameters;
};




















































































// match: 0x00E1C4D0
template <typename T>
unsigned int Asura_Blueprint::EnumerateParamsIntoCollection(const unsigned int uBaseHash, const unsigned int uNumDigits, Asura_Collection_Vector<T> &xCollection) const
{

    unsigned int uNumValues = CountEnumeratedParameters(uBaseHash, uNumDigits);
    if (uNumValues > 0)
    {
        xCollection.Reserve(uNumValues);
        Asura_Blueprint_ParameterEnumerator_FillCollectionVector<T> xEnumerator(xCollection);
        uNumValues = EnumerateParameters(uBaseHash, uNumDigits, xEnumerator);
    }
    return uNumValues;
}












// match: 0x00C03E50
template <typename T, int N>
void Asura_Blueprint_SmallHashedList<T, N>::Clear()
{
    delete[] m_pxList;
    m_pxList = NULL;
    m_usNumEntries = 0;
    for (unsigned int u = 0; u <= N; ++u) {
        m_ausBinOffsets[u] = 0;
    }
}

// match: 0x00C03DF0
template <typename T, int N>
Asura_Blueprint_SmallHashedList<T, N>::Asura_Blueprint_SmallHashedList()
{
    m_pxList = NULL;
    Clear();
}




// match: 0x00C03F30
template <typename T, int N>
T *Asura_Blueprint_SmallHashedList<T, N>::GetByHash(unsigned int uHashID) const
{
    unsigned int uBinIdx = uHashID & (N - 1);
    unsigned int uBinStart = m_ausBinOffsets[uBinIdx];
    unsigned int uBinEnd = m_ausBinOffsets[uBinIdx + 1];

    for (unsigned int u = uBinStart; u < uBinEnd; ++u) {
        if (m_pxList[u].GetHashID() == uHashID) {
            return &m_pxList[u];
        }
    }

    return NULL;
}


// match: 0x00C04000
template <typename T, int N>
T *Asura_Blueprint_SmallHashedList<T, N>::GetByIndex(unsigned int uIdx) const
{
    if (uIdx < m_usNumEntries) {
        return &m_pxList[uIdx];
    } else {
        ASURA_ASSERT(false, "Asura_Blueprint_SmallHashedList::GetByIndex - bad index");
        return NULL;
    }
}

// match: 0x00C040D0
template <typename T, int N>
bool Asura_Blueprint_SmallHashedList<T, N>::Preallocate(unsigned int uCount)
{
    if (uCount > 65535u) {
        ASURA_ASSERT(false, "Asura_Blueprint_SmallHashedList::Preallocate - count is too large");
        return false;
    }

    Clear();
    m_pxList = new T[uCount];
    return m_pxList != NULL;
}

// match: 0x00C04270
template <typename T, int N>
void Asura_Blueprint_SmallHashedList<T, N>::AddEntryWithPreallocation(const T &xValue)
{
    unsigned int uBinIdx = xValue.GetHashID() & (N - 1);
    unsigned int uListIdx = m_ausBinOffsets[uBinIdx + 1];

    for (unsigned int u = uBinIdx + 1; u <= N; ++u) {
        ++m_ausBinOffsets[u];
    }

    for (unsigned int u = m_usNumEntries; u > uListIdx; --u) {
        m_pxList[u] = m_pxList[u - 1];
    }

    m_pxList[uListIdx] = xValue;
    ++m_usNumEntries;
}

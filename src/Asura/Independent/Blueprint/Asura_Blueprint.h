#pragma once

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
    Asura_Value();
    Asura_Value(const Asura_Value &);
    ~Asura_Value();
    bool operator==(const Asura_Value &) const;
    Asura_Value &operator=(const Asura_Value &xRhs);
    void SetValue(const int iValue, const char *szString);
    void SetValue(const float fValue, const char *szString);
    void SetValue(const bool bValue, const char *szString);
    void SetValue(const Asura_String &xString);
    void SetValue(const unsigned int uHashID, const char *szString);
    void SetValue(const Asura_Value &xValue);
    Asura_Value::VALUE_TYPE GetValueType() const;
    int GetIntValue() const;
    float GetFloatValue() const;
    bool GetBoolValue() const;
    unsigned int GetHashIDValue() const;
    const char *GetStringValue() const;
    bool ConvertToAnyType(Asura_Any_Type &xAnyType) const;
    void ApplyOverride(Asura_Blueprint_Override_Type eOverrideType, const Asura_Value &xValue);
private:
    /* 0x0000 */ Asura_Value::VALUE_TYPE m_eValueType;
    /* 0x0004 */ Asura_Value::Value m_xValue;
    void SetValueType(Asura_Value::VALUE_TYPE eValueType);
};

// pdbx: 0x19B2, 20 bytes
class Asura_Parameter {
public:
    Asura_Parameter();
    Asura_Parameter(const Asura_Parameter &);
    void SetValue(const Asura_Value &xValue);
    void SetOverrideType(Asura_Blueprint_Override_Type eOverrideType);
    void SetTemplate(const unsigned int uTemplate);
    unsigned int GetHashID() const;
    Asura_Value &GetValue();
    const Asura_Value &GetValue() const;
    Asura_Blueprint_Override_Type GetOverrideType() const;
    unsigned int GetTemplate() const;
    Asura_Parameter &operator=(const Asura_Parameter &xRhs);
private:
    void SetHashID(const unsigned int uHashID);
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ Asura_Blueprint_Override_Type m_eOverrideType;
    /* 0x0008 */ unsigned int m_uTemplate;
    /* 0x000C */ Asura_Value m_xValue;
};

// pdbx: 0x19C5, 4 bytes, vtable 0x01924A28
class Asura_Blueprint_ParameterEnumerator {
public:
    virtual ~Asura_Blueprint_ParameterEnumerator(); // vtable +0x00
    virtual void BeginEnumeration() = 0; // vtable +0x04
    virtual bool Enumerate(const unsigned int, const char *const, const Asura_Value &) = 0; // vtable +0x08
    virtual void EndEnumeration(const bool) = 0; // vtable +0x0C
    virtual const char *GetParameterFormat() const; // vtable +0x10
protected:
    Asura_Blueprint_ParameterEnumerator();
private:
    Asura_Blueprint_ParameterEnumerator(const Asura_Blueprint_ParameterEnumerator &);
    Asura_Blueprint_ParameterEnumerator &operator=(const Asura_Blueprint_ParameterEnumerator &);
};

// pdbx: 0x19D5, 4 bytes, vtable 0x01924A08
class Asura_Blueprint_DummyParameterEnumerator : public Asura_Blueprint_ParameterEnumerator {
public:
    Asura_Blueprint_DummyParameterEnumerator();
    virtual ~Asura_Blueprint_DummyParameterEnumerator();
    virtual void BeginEnumeration();
    virtual bool Enumerate(const unsigned int uIndex, const char *const szName, const Asura_Value &xValue);
    virtual void EndEnumeration(const bool bSuccess);
};

// pdbx: 0x19E8, 4 bytes, vtable 0x01924A54
class Asura_Blueprint_ParameterEnumerator_ByHash {
public:
    virtual ~Asura_Blueprint_ParameterEnumerator_ByHash(); // vtable +0x00
    virtual void BeginEnumeration() = 0; // vtable +0x04
    virtual bool Enumerate(const unsigned int, const unsigned int, const Asura_Value &) = 0; // vtable +0x08
    virtual void EndEnumeration(const bool) = 0; // vtable +0x0C
protected:
    Asura_Blueprint_ParameterEnumerator_ByHash();
private:
    Asura_Blueprint_ParameterEnumerator_ByHash(const Asura_Blueprint_ParameterEnumerator_ByHash &);
    Asura_Blueprint_ParameterEnumerator_ByHash &operator=(const Asura_Blueprint_ParameterEnumerator_ByHash &);
};

// pdbx: 0x19F8, 4 bytes, vtable 0x01924A40
class Asura_Blueprint_DummyParameterEnumerator_ByHash : public Asura_Blueprint_ParameterEnumerator_ByHash {
public:
    Asura_Blueprint_DummyParameterEnumerator_ByHash();
    virtual ~Asura_Blueprint_DummyParameterEnumerator_ByHash();
    virtual void BeginEnumeration();
    virtual bool Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue);
    virtual void EndEnumeration(const bool bSuccess);
};

template <typename T, int N>
class Asura_Blueprint_SmallHashedList {
public:
    Asura_Blueprint_SmallHashedList();
    ~Asura_Blueprint_SmallHashedList() { Clear(); }
    void Clear();
    unsigned int GetNumEntries() const;
    T *GetByHash(unsigned int) const;
    T *GetByIndex(unsigned int) const;
    const T *GetList() const;
    bool Preallocate(unsigned int);
    void AddEntryWithPreallocation(const T &);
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
    unsigned int GetHashID() const;
    const char *GetIdentifierString() const;
    // match: 0x00C06AA0
    unsigned int GetParentHashID() const { return m_uParentHashID; }
    Asura_Blueprint *GetParent() const;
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

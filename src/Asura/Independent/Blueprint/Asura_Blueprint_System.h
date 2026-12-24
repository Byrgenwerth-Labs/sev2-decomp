#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_Graph_Store.h"
#include "Blueprint/Asura_Blueprint.h"
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Parameter;
class Asura_String;

struct Asura_BlueprintType {
    typedef Asura_Collection_HashTable<unsigned int, Asura_Blueprint *, Asura_Default_Hash<unsigned int> > BlueprintCollection;
    Asura_Collection_HashTable<unsigned int, Asura_Blueprint *, Asura_Default_Hash<unsigned int> > m_xBlueprints;
    Asura_Graph_Store m_xGraphStore;
    Asura_BlueprintType();
    ~Asura_BlueprintType();
};

// pdbx: 0x1400, 8 bytes
struct Asura_Blueprint_Reference {
    /* 0x0000 */ unsigned int m_uBPTypeHashID;
    /* 0x0004 */ unsigned int m_uBPHashID;
    Asura_Blueprint_Reference();
    Asura_Blueprint_Reference(const Asura_Blueprint_Reference &xRef);
    Asura_Blueprint_Reference(unsigned int uBPTypeHashID, unsigned int uBPHashID);
    bool IsSet() const;
    void Reset();
    bool operator==(const Asura_Blueprint_Reference &xRHS) const;
    bool operator!=(const Asura_Blueprint_Reference &) const;
};

// pdbx: 0x1011, 12 bytes
struct Asura_Blueprint_Param_Reference {
    /* 0x0000 */ unsigned int m_uBPTypeHashID;
    /* 0x0004 */ unsigned int m_uBPHashID;
    /* 0x0008 */ unsigned int m_uBPParamHashID;
    Asura_Blueprint_Param_Reference();
    Asura_Blueprint_Param_Reference(const Asura_Blueprint_Param_Reference &xRef);
    Asura_Blueprint_Param_Reference(unsigned int uBPTypeHashID, unsigned int uBPHashID, unsigned int uBPParamHashID);
    bool IsSet() const;
    void Reset();
    bool operator==(const Asura_Blueprint_Param_Reference &xRHS) const;
    bool operator!=(const Asura_Blueprint_Param_Reference &) const;
};










// match: 0x00C834C0
inline Asura_Blueprint_Reference::Asura_Blueprint_Reference() : m_uBPTypeHashID(0u), m_uBPHashID(0u) {
}


// match: 0x00C83C40
inline Asura_Blueprint_Reference::Asura_Blueprint_Reference(const Asura_Blueprint_Reference &xRef) : m_uBPTypeHashID(xRef.m_uBPTypeHashID), m_uBPHashID(xRef.m_uBPHashID) {
}


// match: 0x00C0DD30
inline Asura_Blueprint_Reference::Asura_Blueprint_Reference(unsigned int uBPTypeHashID, unsigned int uBPHashID) : m_uBPTypeHashID(uBPTypeHashID), m_uBPHashID(uBPHashID) {
}
inline bool Asura_Blueprint_Reference::IsSet() const { return m_uBPTypeHashID != 0u && m_uBPHashID != 0u; } // match: 0x00C84A60





// match: 0x00C86470
inline bool Asura_Blueprint_Reference::operator==(const Asura_Blueprint_Reference &xRHS) const {
    return m_uBPTypeHashID == xRHS.m_uBPTypeHashID && m_uBPHashID == xRHS.m_uBPHashID;
}
















// match: 0x00C80F50
inline Asura_Blueprint_Param_Reference::Asura_Blueprint_Param_Reference() : m_uBPTypeHashID(0u), m_uBPHashID(0u), m_uBPParamHashID(0u) {
}



// match: 0x00C82040
inline Asura_Blueprint_Param_Reference::Asura_Blueprint_Param_Reference(const Asura_Blueprint_Param_Reference &xRef) : m_uBPTypeHashID(xRef.m_uBPTypeHashID), m_uBPHashID(xRef.m_uBPHashID), m_uBPParamHashID(xRef.m_uBPParamHashID) {
}



// match: 0x00C0DD80
inline Asura_Blueprint_Param_Reference::Asura_Blueprint_Param_Reference(unsigned int uBPTypeHashID, unsigned int uBPHashID, unsigned int uBPParamHashID) : m_uBPTypeHashID(uBPTypeHashID), m_uBPHashID(uBPHashID), m_uBPParamHashID(uBPParamHashID) {
}
inline bool Asura_Blueprint_Param_Reference::IsSet() const { return m_uBPTypeHashID != 0u && m_uBPHashID != 0u && m_uBPParamHashID != 0u; } // match: 0x00C81320
// match: 0x00D6ECA0
inline void Asura_Blueprint_Param_Reference::Reset() {
    m_uBPTypeHashID = 0u;
    m_uBPHashID = 0u;
    m_uBPParamHashID = 0u;
}
// match: 0x00C82320
inline bool Asura_Blueprint_Param_Reference::operator==(const Asura_Blueprint_Param_Reference &xRHS) const {



    return m_uBPTypeHashID == xRHS.m_uBPTypeHashID && m_uBPHashID == xRHS.m_uBPHashID && m_uBPParamHashID == xRHS.m_uBPParamHashID;
}

extern const Asura_Blueprint_Reference xASURA_BP_REF_UNSET;
extern const Asura_Blueprint_Param_Reference xASURA_BP_PARAM_REF_UNSET;











































































































































// pdbx: 0x1DDF, 1 bytes
class Asura_Blueprint_System {
    friend class Asura_Blueprint_Type_Iterator;
    friend class Asura_Blueprint_Type_ConstIterator;
    friend class Asura_Blueprint_Iterator;
    friend class Asura_Blueprint_ConstIterator;
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static Asura_Blueprint *GetBlueprintByHashID(const unsigned int uTypeHashID, const unsigned int uBlueprintHashID);
    static Asura_Blueprint *GetBlueprintByReference(const Asura_Blueprint_Reference &);
    static unsigned int GetNumTypes();
    static bool TypeExists(const unsigned int uTypeHashID);
    static unsigned int GetNumBlueprintsInType(const unsigned int uTypeHashID);
    static unsigned int GetNumRootBlueprintsInType(const unsigned int uTypeHashID);
    static Asura_Blueprint *GetRootBlueprint(const unsigned int uTypeHashID, const unsigned int uIndex);
    static unsigned int GetNumChildBlueprints(const unsigned int uTypeHashID, const unsigned int uParentBlueprintHashID, const bool bOnlyDirectChildren);
    static Asura_Blueprint *GetChildBlueprint(const unsigned int uTypeHashID, const unsigned int uParentBlueprintHashID, const bool bOnlyDirectChildren, const unsigned int uIndex);
    static unsigned int GetTypeByIndex(unsigned int uIndex);
    static Asura_Blueprint *GetBlueprintByIndex(const unsigned int uTypeHashID, unsigned int uIndex);
    static int GetGraphDataType(const unsigned int uTypeHashID, const unsigned int uGraphHashID);
    // match: 0x00FFB430
    template <typename T>
    static Asura_Graph<T> *GetGraph(const unsigned int uTypeHashID, const unsigned int uGraphHashID)
    {
        Asura_BlueprintType *pxType = GetType(uTypeHashID);
        if (pxType != NULL)
        {
            return pxType->m_xGraphStore.GetGraph<T>(uGraphHashID);
        }

        return NULL;
    }
    static void EstablishAllLinkage(const unsigned int uTypeHashID);
    static bool AppendTypeName(Asura_String &xString, const unsigned int uTypeHashID);
    static bool AppendBlueprintName(Asura_String &xString, const unsigned int uTypeHashID, const unsigned int uBPHashID, const bool bFullName);
    static void ReadFromChunkStream(Asura_Chunk_Stream &xStream, const bool bHasToolsData);
private:
    static Asura_BlueprintType *GetType(const unsigned int uTypeHashID);
public:
    typedef Asura_Collection_HashTable<unsigned int, Asura_BlueprintType *, Asura_Default_Hash<unsigned int> > TypeCollection;
private:
    static Asura_Collection_HashTable<unsigned int, Asura_BlueprintType *, Asura_Default_Hash<unsigned int> > s_xBlueprintTypes;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};






















































class Asura_Blueprint_Type_Iterator {
public:
    // match: 0x00C07760
    Asura_Blueprint_Type_Iterator() : m_xIter(Asura_Blueprint_System::s_xBlueprintTypes.GetBegin()) {}
    void Restart();
    // match: 0x00C077C0
    Asura_BlueprintType *GetCurrent() const { return m_xIter.GetData(); }
    // match: 0x00C07820
    bool Done() const { return m_xIter.IsDone(); }
    // match: 0x00C07BA0
    void Next() { m_xIter.Next(); }
    // match: 0x00C07870
    unsigned int GetCurrentHash() const { return m_xIter.GetKey(); }
private:
    Asura_Blueprint_System::TypeCollection::Iterator m_xIter;
};

class Asura_Blueprint_Type_ConstIterator {
public:
    // match: 0x00C06E10
    Asura_Blueprint_Type_ConstIterator() : m_xIter(Asura_Blueprint_System::s_xBlueprintTypes.GetBegin()) {}
    void Restart();
    // match: 0x00C06E80
    const Asura_BlueprintType *GetCurrent() const { return m_xIter.GetData(); }
    // match: 0x00C06EE0
    bool Done() const { return m_xIter.IsDone(); }
    // match: 0x00C07260
    void Next() { m_xIter.Next(); }
    // match: 0x00C06F30
    unsigned int GetCurrentHash() const { return m_xIter.GetKey(); }
private:
    Asura_Blueprint_System::TypeCollection::ConstIterator m_xIter;
};













class Asura_Blueprint_Iterator {
    Asura_Blueprint_Iterator(const Asura_Blueprint_Iterator &);
    Asura_Blueprint_Iterator &operator=(const Asura_Blueprint_Iterator &);
public:
    // match: 0x00C07430
    Asura_Blueprint_Iterator(const unsigned int uTypeHash = 0)
        : m_uBlueprintTypeHash(uTypeHash), m_uCurrentBlueprintTypeHash(0), m_pxCurrentBlueprintType(NULL), m_pxBPTypeIter(NULL), m_pxBPIter(NULL)
    {
        Restart();
    }
    // match: 0x00C074D0
    ~Asura_Blueprint_Iterator()
    {
        delete m_pxBPTypeIter;
        delete m_pxBPIter;
    }
    void Restart(unsigned int uTypeHash);

    // match: 0x00C07560
    void Restart() {
        delete m_pxBPTypeIter;
        m_pxBPTypeIter = NULL;
        delete m_pxBPIter;
        m_pxBPIter = NULL;

        if (m_uBlueprintTypeHash == 0) {
            m_pxBPTypeIter = new Asura_Blueprint_Type_Iterator;
            if (!m_pxBPTypeIter->Done()) {
                m_uCurrentBlueprintTypeHash = m_pxBPTypeIter->GetCurrentHash();
                m_pxCurrentBlueprintType = m_pxBPTypeIter->GetCurrent();
            }
        } else {
            m_pxBPTypeIter = NULL;
            m_uCurrentBlueprintTypeHash = m_uBlueprintTypeHash;
            m_pxCurrentBlueprintType = Asura_Blueprint_System::GetType(m_uBlueprintTypeHash);
        }


        if (m_pxCurrentBlueprintType != NULL) {



            m_pxBPIter = new Asura_BlueprintType::BlueprintCollection::Iterator(m_pxCurrentBlueprintType->m_xBlueprints.GetBegin());
        }
    }






    // match: 0x00C078C0
    Asura_Blueprint *GetCurrent() const
    {
        return (m_pxBPIter != NULL) ? m_pxBPIter->GetData() : NULL;
    }
    // match: 0x00C07940
    bool Done() const
    {
        return (m_pxBPIter != NULL) ? m_pxBPIter->IsDone() : true;
    }
    // match: 0x00C079C0
    void Next()
    {
        if (m_pxBPIter == NULL) {
            return;
        }
        m_pxBPIter->Next();
        while (m_pxBPIter != NULL && m_pxBPIter->IsDone()) {
            delete m_pxBPIter;
            m_pxBPIter = NULL;
            m_uCurrentBlueprintTypeHash = 0;
            m_pxCurrentBlueprintType = NULL;

            if (m_pxBPTypeIter != NULL && !m_pxBPTypeIter->Done()) {
                m_pxBPTypeIter->Next();
                if (!m_pxBPTypeIter->Done()) {
                    m_uCurrentBlueprintTypeHash = m_pxBPTypeIter->GetCurrentHash();
                    m_pxCurrentBlueprintType = m_pxBPTypeIter->GetCurrent();
                    if (m_pxCurrentBlueprintType != NULL) {






                        m_pxBPIter = new Asura_BlueprintType::BlueprintCollection::Iterator(m_pxCurrentBlueprintType->m_xBlueprints.GetBegin());
                    }
                }
            }
        }
    }
    unsigned int GetCurrentBlueprintTypeHash() const;
    unsigned int GetBlueprintTypeHash() const;
protected:
    unsigned int m_uBlueprintTypeHash;
    unsigned int m_uCurrentBlueprintTypeHash;
    Asura_BlueprintType *m_pxCurrentBlueprintType;
    Asura_Blueprint_Type_Iterator *m_pxBPTypeIter;
    Asura_BlueprintType::BlueprintCollection::Iterator *m_pxBPIter;
};












class Asura_Blueprint_ConstIterator {
    Asura_Blueprint_ConstIterator(const Asura_Blueprint_ConstIterator &);
    Asura_Blueprint_ConstIterator &operator=(const Asura_Blueprint_ConstIterator &);
public:
    // match: 0x00C06AE0
    Asura_Blueprint_ConstIterator(const unsigned int uTypeHash = 0)
        : m_uBlueprintTypeHash(uTypeHash), m_uCurrentBlueprintTypeHash(0), m_pxCurrentBlueprintType(NULL), m_pxBPTypeIter(NULL), m_pxBPIter(NULL)
    {
        Restart();
    }
    // match: 0x00C06B80
    ~Asura_Blueprint_ConstIterator()
    {
        delete m_pxBPTypeIter;
        delete m_pxBPIter;
    }
    // match: 0x00C06C10
    void Restart()
    {
        delete m_pxBPTypeIter;
        m_pxBPTypeIter = NULL;
        delete m_pxBPIter;
        m_pxBPIter = NULL;

        if (m_uBlueprintTypeHash == 0) {
            m_pxBPTypeIter = new Asura_Blueprint_Type_ConstIterator;
            if (!m_pxBPTypeIter->Done()) {
                m_uCurrentBlueprintTypeHash = m_pxBPTypeIter->GetCurrentHash();
                m_pxCurrentBlueprintType = m_pxBPTypeIter->GetCurrent();
            }
        } else {
            m_pxBPTypeIter = NULL;
            m_uCurrentBlueprintTypeHash = m_uBlueprintTypeHash;
            m_pxCurrentBlueprintType = Asura_Blueprint_System::GetType(m_uBlueprintTypeHash);
        }



        if (m_pxCurrentBlueprintType != NULL) {


            m_pxBPIter = new Asura_BlueprintType::BlueprintCollection::ConstIterator(m_pxCurrentBlueprintType->m_xBlueprints.GetBegin());
        }
    }
    // match: 0x00C06F80
    const Asura_Blueprint *GetCurrent() const
    {
        return (m_pxBPIter != NULL) ? m_pxBPIter->GetData() : NULL;
    }
    // match: 0x00C07000
    bool Done() const
    {
        return (m_pxBPIter != NULL) ? m_pxBPIter->IsDone() : true;
    }

    // match: 0x00C07080
    void Next() {
        if (m_pxBPIter == NULL) {
            return;
        }
        m_pxBPIter->Next();
        while (m_pxBPIter != NULL && m_pxBPIter->IsDone()) {
            delete m_pxBPIter;
            m_pxBPIter = NULL;
            m_uCurrentBlueprintTypeHash = 0;
            m_pxCurrentBlueprintType = NULL;

            if (m_pxBPTypeIter != NULL && !m_pxBPTypeIter->Done()) {
                m_pxBPTypeIter->Next();
                if (!m_pxBPTypeIter->Done()) {
                    m_uCurrentBlueprintTypeHash = m_pxBPTypeIter->GetCurrentHash();
                    m_pxCurrentBlueprintType = m_pxBPTypeIter->GetCurrent();
                    if (m_pxCurrentBlueprintType != NULL) {






                        m_pxBPIter = new Asura_BlueprintType::BlueprintCollection::ConstIterator(m_pxCurrentBlueprintType->m_xBlueprints.GetBegin());
                    }
                }
            }
        }
    }
    unsigned int GetCurrentBlueprintTypeHash() const;
    unsigned int GetBlueprintTypeHash() const;
protected:
    unsigned int m_uBlueprintTypeHash;
    unsigned int m_uCurrentBlueprintTypeHash;
    const Asura_BlueprintType *m_pxCurrentBlueprintType;
    Asura_Blueprint_Type_ConstIterator *m_pxBPTypeIter;
    Asura_BlueprintType::BlueprintCollection::ConstIterator *m_pxBPIter;
};

// guess: the four iterators below belong to this header: in the PDB their type records directly follow
// that of Asura_Blueprint_ConstIterator, the class above
class Asura_Value;
// pdbx: 0x1FA6, 32 bytes
class Asura_Blueprint_Parameter_Iterator {
    Asura_Blueprint_Parameter_Iterator(const Asura_Blueprint_Parameter_Iterator &);
public:
    Asura_Blueprint_Parameter_Iterator(const unsigned int, const unsigned int);
    void Restart();
    Asura_Parameter *GetCurrent() const;
    bool Done() const;
    void Next();
    Asura_Blueprint *GetCurrentBlueprint() const;
    unsigned int GetCurrentBlueprintHash() const;
    unsigned int GetCurrentBlueprintTypeHash() const;
    unsigned int GetBlueprintTypeHash() const;
    unsigned int GetBlueprintHash() const;
protected:
    /* 0x0000 */ Asura_Blueprint_Iterator m_xBlueprintIterator;
    /* 0x0014 */ unsigned int m_uBlueprintHash;
    /* 0x0018 */ Asura_Blueprint *m_pxCurrentBlueprint;
    /* 0x001C */ int m_iCurrentParameterIndex;
private:
    Asura_Blueprint_Parameter_Iterator &operator=(const Asura_Blueprint_Parameter_Iterator &);
};

// pdbx: 0x1FBB, 32 bytes
class Asura_Blueprint_Parameter_ConstIterator {
    Asura_Blueprint_Parameter_ConstIterator(const Asura_Blueprint_Parameter_ConstIterator &);
public:
    Asura_Blueprint_Parameter_ConstIterator(const Asura_Blueprint *);
    Asura_Blueprint_Parameter_ConstIterator(const unsigned int, const unsigned int);
    void Restart();
    const Asura_Parameter *GetCurrent() const;
    bool Done() const;
    void Next();
    const Asura_Blueprint *GetCurrentBlueprint() const;
    unsigned int GetCurrentBlueprintHash() const;
    unsigned int GetCurrentBlueprintTypeHash() const;
    unsigned int GetBlueprintTypeHash() const;
    unsigned int GetBlueprintHash() const;
protected:
    /* 0x0000 */ Asura_Blueprint_ConstIterator m_xBlueprintIterator;
    /* 0x0014 */ unsigned int m_uBlueprintHash;
    /* 0x0018 */ const Asura_Blueprint *m_pxCurrentBlueprint;
    /* 0x001C */ int m_iCurrentParameterIndex;
private:
    Asura_Blueprint_Parameter_ConstIterator &operator=(const Asura_Blueprint_Parameter_ConstIterator &);
};

// pdbx: 0x1FD1, 16 bytes
class Asura_Blueprint_UniqueParam_Iterator {
    Asura_Blueprint_UniqueParam_Iterator(const Asura_Blueprint_UniqueParam_Iterator &);
public:
    Asura_Blueprint_UniqueParam_Iterator(Asura_Blueprint *);
    Asura_Blueprint_UniqueParam_Iterator(const unsigned int, const unsigned int);
    void Restart();
    Asura_Parameter *GetCurrent() const;
    unsigned int GetCurrentParameterHash() const;
    bool GetCurrentParameterValue(Asura_Value &) const;
    Asura_Blueprint *GetCurrentBlueprint() const;
    unsigned int GetCurrentBlueprintHash() const;
    bool Done() const;
    void Next();
protected:
    /* 0x0000 */ Asura_Blueprint *m_pxStartBlueprint;
    /* 0x0004 */ Asura_Blueprint *m_pxCurrentBlueprint;
    /* 0x0008 */ int m_iCurrentParameterIndex;
    /* 0x000C */ unsigned int m_uCurrentParamHashID;
private:
    Asura_Blueprint_UniqueParam_Iterator &operator=(const Asura_Blueprint_UniqueParam_Iterator &);
};

// pdbx: 0x1FE5, 16 bytes
class Asura_Blueprint_UniqueParam_ConstIterator {
    Asura_Blueprint_UniqueParam_ConstIterator(const Asura_Blueprint_UniqueParam_ConstIterator &);
public:
    Asura_Blueprint_UniqueParam_ConstIterator(const Asura_Blueprint *);
    Asura_Blueprint_UniqueParam_ConstIterator(const unsigned int, const unsigned int);
    void Restart();
    const Asura_Parameter *GetCurrent() const;
    unsigned int GetCurrentParameterHash() const;
    bool GetCurrentParameterValue(Asura_Value &) const;
    const Asura_Blueprint *GetCurrentBlueprint() const;
    unsigned int GetCurrentBlueprintHash() const;
    bool Done() const;
    void Next();
protected:
    /* 0x0000 */ const Asura_Blueprint *m_pxStartBlueprint;
    /* 0x0004 */ const Asura_Blueprint *m_pxCurrentBlueprint;
    /* 0x0008 */ int m_iCurrentParameterIndex;
    /* 0x000C */ unsigned int m_uCurrentParamHashID;
private:
    Asura_Blueprint_UniqueParam_ConstIterator &operator=(const Asura_Blueprint_UniqueParam_ConstIterator &);
};

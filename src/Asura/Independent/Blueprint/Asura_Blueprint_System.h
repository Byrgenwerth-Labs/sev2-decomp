#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_Graph_Store.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_String;

struct Asura_BlueprintType {
    typedef Asura_Collection_HashTable<unsigned int, Asura_Blueprint *, Asura_Default_Hash<unsigned int> > BlueprintCollection;
    Asura_Collection_HashTable<unsigned int, Asura_Blueprint *, Asura_Default_Hash<unsigned int> > m_xBlueprints;
    Asura_Graph_Store m_xGraphStore;
    Asura_BlueprintType();
    ~Asura_BlueprintType();
};

#include "Collections/Asura_Collection_HashTable.h"

class Asura_Blueprint;
struct Asura_BlueprintType;
class Asura_Chunk_Stream;
class Asura_Parameter;
class Asura_String;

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

// pdbx: 0x1DDF, 1 bytes
class Asura_Blueprint_System {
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
    template <typename T>
    static Asura_Graph<T> *GetGraph(const unsigned int uTypeHashID, const unsigned int uGraphHashID)
    {
        Asura_BlueprintType *pxType = GetType(uTypeHashID);
        if (pxType != NULL) {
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
    typedef Asura_Collection_HashTable<unsigned int,Asura_BlueprintType *,Asura_Default_Hash<unsigned int> > TypeCollection;
private:
    static Asura_Collection_HashTable<unsigned int,Asura_BlueprintType *,Asura_Default_Hash<unsigned int> > s_xBlueprintTypes;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

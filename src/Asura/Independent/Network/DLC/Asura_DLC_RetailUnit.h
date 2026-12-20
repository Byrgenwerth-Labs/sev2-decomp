#pragma once

#include "Network/DLC/Asura_Platform_DLC_RetailUnit.h"
#include "Collections/Asura_Collection_LinkedList.h"

class Asura_Chunk_Stream;

// vtable: 0x01991CDC
class Asura_DLC_RetailUnit : public Asura_Platform_DLC_RetailUnit {
    typedef Asura_Platform_DLC_RetailUnit PARENT;

public:
    Asura_DLC_RetailUnit();
    virtual ~Asura_DLC_RetailUnit();

    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);

    // match: 0x010CD640
    // Asura_DLC_RetailUnit::GetBlueprintTypeHash
    unsigned int GetBlueprintTypeHash() const { return m_uBPTypeHash; }

    // match: 0x014E3110
    // Asura_DLC_RetailUnit::IsOwned
    bool IsOwned() const { return Platform_IsOwned(); }

    static void DestroyDLCRetailUnits();
    static const Asura_DLC_RetailUnit *GetRetailUnitByHash(unsigned int uHash);
    static void LoadStringTables();
    static void PostLoadInitialise();
    static bool AddRetailUnitToList(Asura_DLC_RetailUnit *pxRetailUnit);

    bool operator==(const Asura_DLC_RetailUnit &xOther) const;
    bool operator!=(const Asura_DLC_RetailUnit &xOther) const;

    enum {
        CURRENT_CHUNK_VERSION = 0
    };

private:
    unsigned int m_uBPTypeHash;

    static Asura_Collection_LinkedList<Asura_DLC_RetailUnit *> s_xDLCRetailUnitList;
};

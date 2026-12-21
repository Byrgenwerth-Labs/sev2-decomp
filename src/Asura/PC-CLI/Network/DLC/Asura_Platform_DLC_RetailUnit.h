#pragma once

#include "Network/DLC/Asura_DLC_NamedObject.h"
// vtable: 0x01991CE8
class Asura_Platform_DLC_RetailUnit : public Asura_DLC_NamedObject {
    typedef Asura_DLC_NamedObject PARENT;
public:
    // match: 0x010CD150
    Asura_Platform_DLC_RetailUnit() {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    bool Platform_IsOwned() const;
    void Platform_SetIDFromBlueprint(unsigned int);
};

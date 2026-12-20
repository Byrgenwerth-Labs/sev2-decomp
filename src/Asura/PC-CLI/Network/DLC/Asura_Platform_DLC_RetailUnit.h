#pragma once

#include "Network/DLC/Asura_DLC_NamedObject.h"

class Asura_Platform_DLC_RetailUnit : public Asura_DLC_NamedObject {
    typedef Asura_DLC_NamedObject PARENT;
public:
    Asura_Platform_DLC_RetailUnit() {}
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    bool Platform_IsOwned() const;
    void Platform_SetIDFromBlueprint(unsigned int);
};

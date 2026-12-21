#pragma once

#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_Container.h"

class Asura_Chunk_Stream;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;

// pdbx: 0x24D8F, 76 bytes, vtable 0x019EB154
class Sniper2_Container_Mesh : public Asura_Container_Mesh {
public:
    Sniper2_Container_Mesh();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsIgnoreForAIVisionLOS() const;
protected:
    /* 0x0048 */ bool m_bIgnoreForAIVisionLOS;
    static const int iCURRENT_VERSION;
public:
    typedef Asura_Container_Mesh PARENT;
};

// pdbx: 0x23968, 148 bytes, vtable 0x019EB180
class Sniper2_ClientContainerInstance_Mesh : public Asura_ClientContainerInstance_Mesh {
public:
    typedef Asura_ClientContainerInstance_Mesh PARENT;
    typedef Sniper2_Container_Mesh ContainerType;
    virtual bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const;
    const Sniper2_Container_Mesh &GetContainer() const;
protected:
    Sniper2_ClientContainerInstance_Mesh(const Sniper2_Container_Mesh &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
};

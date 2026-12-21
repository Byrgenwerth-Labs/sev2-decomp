#pragma once

#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_Container.h"

class Asura_Chunk_Stream;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;

template <typename T> class Asura_ContainerRegisterClientInstance;
























// vtable: 0x019EB154
// pdbx: 0x24D8F, 76 bytes
class Sniper2_Container_Mesh : public Asura_Container_Mesh {
public:
    typedef Asura_Container_Mesh PARENT;

    Sniper2_Container_Mesh();

    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

    // match: 0x01601E20
    bool IsIgnoreForAIVisionLOS() const { return m_bIgnoreForAIVisionLOS; }

protected:
    /* 0x0048 */ bool m_bIgnoreForAIVisionLOS;
    static const int iCURRENT_VERSION = 1000;
};

















// vtable: 0x019EB180
// pdbx: 0x23968, 148 bytes
class Sniper2_ClientContainerInstance_Mesh : public Asura_ClientContainerInstance_Mesh {
public:
    typedef Asura_ClientContainerInstance_Mesh PARENT;
    typedef Sniper2_Container_Mesh ContainerType;

    virtual bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const;

    friend class Asura_ContainerRegisterClientInstance<Sniper2_ClientContainerInstance_Mesh>; // guess: its CreateInstance (0x01601640) calls the protected constructor
    // match: 0x01601E60
    const Sniper2_Container_Mesh &GetContainer() const { return static_cast<const Sniper2_Container_Mesh &>(m_xContainer); }

protected:
    Sniper2_ClientContainerInstance_Mesh(const Sniper2_Container_Mesh &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
};

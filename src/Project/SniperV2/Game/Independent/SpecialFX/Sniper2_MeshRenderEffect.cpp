#include "SpecialFX/Sniper2_Platform_MeshRenderEffect_XRay.h"













// The target stringizes a literal 0 in the default assertion.
#pragma warning(push)
#pragma warning(disable : 4127)


// data: 0x01E67060
unsigned int Sniper2_MeshRenderEffect::m_auInstanceCounts[SNIPER2_MESHRENDEREFFECT_TYPE_COUNT];

// match: 0x016955C0
void Sniper2_MeshRenderEffect::Initialise()
{
    Sniper2_MeshRenderEffect_XRay::Initialise();
}
// match: 0x01695610
void Sniper2_MeshRenderEffect::Shutdown() {
    Sniper2_MeshRenderEffect_XRay::Shutdown();
}
// match: 0x01695660
// stop: MATCH? ucIgnore embeds SAPAV2 in its decorated name, but data_address looks for Create with SAPAV1.
Sniper2_MeshRenderEffect *Sniper2_MeshRenderEffect::Create(SNIPER2_MESHRENDEREFFECT_TYPE xType)
{
    switch (xType) {

    case SNIPER2_MESHRENDEREFFECT_XRAY:
        return new (__FILE__, __LINE__, 0) Sniper2_Platform_MeshRenderEffect_XRay;
    default:
        ASURA_ASSERTF(0, "Unknown MeshRenderEffect Type %d", xType);
        return NULL;
    }
}
// match: 0x016957A0
void Sniper2_MeshRenderEffect::Release()
{
    delete this;
}

// match: 0x01695850
Sniper2_MeshRenderEffect::Sniper2_MeshRenderEffect()
    : m_bEnabled(false), m_bVisible(true)
{

}

#pragma warning(pop)

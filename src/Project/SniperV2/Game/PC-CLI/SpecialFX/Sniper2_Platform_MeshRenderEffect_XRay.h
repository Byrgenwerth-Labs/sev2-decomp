#pragma once

#include "SpecialFX/Sniper2_MeshRenderEffect_XRay.h"

// vtable: 0x01A11A34
class Sniper2_Platform_MeshRenderEffect_XRay : public Sniper2_MeshRenderEffect_XRay {
public:
    Sniper2_Platform_MeshRenderEffect_XRay();
    virtual ~Sniper2_Platform_MeshRenderEffect_XRay();
    static void Initialise();
    static void Shutdown();
    virtual void Render(const Asura_Animation &, unsigned int, unsigned int) const;
};

#pragma once

#include "SpecialFX/EffectVolume/Asura_EffectVolume_Camera.h"

class Asura_ClientEntity_EffectVolume;
class Asura_EffectVolume_Effect;

class Asura_EffectVolume_System {
    typedef Asura_TemplateHashTree<Asura_EffectVolume_Camera *> CameraContainer;
    typedef Asura_TemplateHashTree<Asura_ClientEntity_EffectVolume *> ClientEntityEffectVolumeContainer;

public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render();
    static Asura_EffectVolume_Effect *CreateEffect(unsigned int);

private:
    static Asura_EffectVolume_Camera s_xCamera;
};

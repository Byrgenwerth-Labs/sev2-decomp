#include "SpecialFX/EffectVolume/Asura_EffectVolume_System.h"
#include "Camera/Asura_Camera.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Rendering/Asura_Fog.h"




































// data: 0x01BF1BE4
Asura_EffectVolume_Camera Asura_EffectVolume_System::s_xCamera;


// match: 0x0121FB50
void Asura_EffectVolume_System::Initialise()
{
    Reset();

    s_xCamera.Reset();
}

// match: 0x0121FBB0
void Asura_EffectVolume_System::Reset()
{
    s_xCamera.Reset();
}

// match: 0x0121FC00
void Asura_EffectVolume_System::Shutdown()
{
    s_xCamera.Shutdown();
}

// match: 0x0121FC50
void Asura_EffectVolume_System::Update()
{

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX())
    {
        ASURA_CPU_PROFILE_START(3, "SpecialFX - Effect Volumes");
    }

    Asura_Fog::SetFog(Asura_Fog::GetInitialFog());

    const Asura_Vector_3 *pxPosition = Asura_Camera::GetPosition();

    if (pxPosition)
    {
        unsigned int uCameraIndex = Asura_Camera::GetCameraIndex();

        s_xCamera.Update(*pxPosition, uCameraIndex);
    }

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX())
    {
        Asura_CPUProfile_Renderer::StopProfile(3);
    }

}

// match: 0x0121FD60
void Asura_EffectVolume_System::Render()
{

}

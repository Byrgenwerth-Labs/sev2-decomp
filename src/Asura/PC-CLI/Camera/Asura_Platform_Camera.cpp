#include "Camera/Asura_Camera.h"



















// match: 0x013E45A0
void Asura_CameraData::Platform_InitialiseNearFarClip()
{
    m_fFarClip = 10.0f;
    m_fNearClip = 0.01f;
}

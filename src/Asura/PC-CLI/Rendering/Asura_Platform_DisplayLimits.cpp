#include "Rendering/Asura_DisplayLimits.h"
#include "Rendering/Asura_Viewport.h"






















// match: 0x013E9290
Asura_Bounding_Rectangle Asura_DisplayLimits::Platform_GetPrimaryDisplayBounds()
{





    return Asura_Bounding_Rectangle(0.0f, 0.0f, static_cast<float>(Asura_Viewport::GetWidth()),
                                    static_cast<float>(Asura_Viewport::GetHeight()));
}
// match: 0x013E9310
Asura_Bounding_Rectangle Asura_DisplayLimits::Platform_GetBoundingRectangle()
{
    return Platform_GetPrimaryDisplayBounds();
}

#pragma once

#include "Core/Asura_Maths.h"

class Asura_DisplayLimits {
public:
    static Asura_Bounding_Rectangle Platform_GetBoundingRectangle();
    static Asura_Bounding_Rectangle Platform_GetPrimaryDisplayBounds();
};

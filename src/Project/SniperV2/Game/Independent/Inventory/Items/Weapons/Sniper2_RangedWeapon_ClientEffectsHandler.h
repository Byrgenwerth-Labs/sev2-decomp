#pragma once

#include "Core/Asura_Maths.h"

class Sniper2_BulletTrail_Data {
public:
    unsigned int m_uPoints;
    unsigned int m_uRicochet;
    Asura_Vector_3 m_xDirection;
    Asura_Vector_3 m_axPos[20];
    unsigned int m_uPFXHash;
    unsigned int m_uRicochetPFXHash;
};

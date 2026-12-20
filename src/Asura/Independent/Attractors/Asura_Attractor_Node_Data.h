#pragma once

#include "Core/Asura_Maths.h"

class Asura_Attractor_Node_Data {
public:
    Asura_Attractor_Node_Data();
    ~Asura_Attractor_Node_Data();

    // match: 0x013B2C50
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }

    // match: 0x00C158F0
    void SetPosition(const Asura_Vector_3 xPosition) { m_xPosition = xPosition; }

private:
    Asura_Vector_3 m_xPosition;
};

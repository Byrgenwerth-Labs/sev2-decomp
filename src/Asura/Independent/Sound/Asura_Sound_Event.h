#pragma once

class Asura_SurroundPan {
public:
    Asura_SurroundPan()
    {
        m_fPan = 0.0f;
        m_fFade = 0.0f;
    }

    Asura_SurroundPan &operator+=(const Asura_SurroundPan &xOther);

    float m_fPan;
    float m_fFade;
};

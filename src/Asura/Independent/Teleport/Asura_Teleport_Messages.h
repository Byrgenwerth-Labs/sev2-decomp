#pragma once

// pdbx: 0x10969, 72 bytes
class Asura_Message_BeginPlayerTeleport {
public:
    // match: 0x00DD16D0
    void Reset() { m_uDestinationDataPresentBits = 0u; }
    // match: 0x00DD1710
    void SetFadeInDuration(const float fDuration) { m_fFadeInDuration = fDuration; }
    float GetFadeInDuration() const;
    // match: 0x00DD1760
    void SetFadeOutDuration(const float fDuration) { m_fFadeOutDuration = fDuration; }
    float GetFadeOutDuration() const;
    // match: 0x00DD17B0
    void SetFadeColour(const unsigned int uColour) { m_uFadeColour = uColour; }
    unsigned int GetFadeColour() const;
    // match: 0x00DD1800
    void SetDestinationData(const unsigned int uIndex, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation)
    {
        m_uDestinationDataPresentBits |= (1 << uIndex);
        m_axPositions[uIndex] = xPosition;
        m_axOrientations[uIndex] = xOrientation;
    }
    void SetDestinationData(const unsigned int, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    bool GetDestinationData(const unsigned int, Asura_Vector_3 &, Asura_Quat &) const;
private:
    /* 0x0000 */ unsigned int m_uDestinationDataPresentBits;
    /* 0x0004 */ Asura_Vector_3 m_axPositions[2];
    /* 0x001C */ Asura_Quat m_axOrientations[2];
    /* 0x003C */ float m_fFadeInDuration;
    /* 0x0040 */ float m_fFadeOutDuration;
    /* 0x0044 */ unsigned int m_uFadeColour;
};

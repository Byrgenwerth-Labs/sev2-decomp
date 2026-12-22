#pragma once
#include "Teleport/Asura_Teleport_System.h"
class Asura_Euler_3;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x10950, 28 bytes
class Asura_Message_Teleport {
public:
    // match: 0x00E3D2D0
    void SetPosition(const Asura_Vector_3 &xPosition) { m_xPosition = xPosition; }
    // match: 0x00E12D00
    void GetPosition(Asura_Vector_3 &xPosition) const { xPosition = m_xPosition; }
    void SetOrientation(const Asura_Euler_3 &);
    // match: 0x00E3D330
    void SetOrientation(const Asura_Matrix_3x3 &xOrientation) { m_xOrientation.FromMatrix(xOrientation); }
    // match: 0x01541460
    void SetOrientation(const Asura_Quat &xOrientation) { m_xOrientation = xOrientation; }
    void GetOrientation(Asura_Quat &) const;
    // match: 0x00E12D60
    void GetOrientation(Asura_Matrix_3x3 &xOrientation) const { m_xOrientation.ToMatrix(xOrientation); }
private:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrientation;
};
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



































// match: 0x01220660
inline float Asura_Message_BeginPlayerTeleport::GetFadeInDuration() const { return m_fFadeInDuration; }

// match: 0x012206A0
inline float Asura_Message_BeginPlayerTeleport::GetFadeOutDuration() const { return m_fFadeOutDuration; }

// match: 0x012206E0
inline unsigned int Asura_Message_BeginPlayerTeleport::GetFadeColour() const { return m_uFadeColour; }














// match: 0x01220720
inline bool Asura_Message_BeginPlayerTeleport::GetDestinationData(const unsigned int uIndex, Asura_Vector_3 &xPosition, Asura_Quat &xOrientation) const
{
    if ((m_uDestinationDataPresentBits & (1 << uIndex)) == 0) {
        return false;
    } else {
        xPosition = m_axPositions[uIndex];
        xOrientation = m_axOrientations[uIndex];
        return true;
    }
}

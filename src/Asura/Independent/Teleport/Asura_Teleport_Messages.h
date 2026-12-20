#pragma once

class Asura_Euler_3;
class Asura_Matrix_3x3;
class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x10950, 28 bytes
class Asura_Message_Teleport {
public:
    void SetPosition(const Asura_Vector_3 &xPosition);
    void GetPosition(Asura_Vector_3 &xPosition) const;
    void SetOrientation(const Asura_Euler_3 &);
    void SetOrientation(const Asura_Matrix_3x3 &xOrientation);
    void SetOrientation(const Asura_Quat &xOrientation);
    void GetOrientation(Asura_Quat &) const;
    void GetOrientation(Asura_Matrix_3x3 &xOrientation) const;
private:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrientation;
};

// pdbx: 0x10969, 72 bytes
class Asura_Message_BeginPlayerTeleport {
public:
    void Reset();
    void SetFadeInDuration(const float fDuration);
    float GetFadeInDuration() const;
    void SetFadeOutDuration(const float fDuration);
    float GetFadeOutDuration() const;
    void SetFadeColour(const unsigned int uColour);
    unsigned int GetFadeColour() const;
    void SetDestinationData(const unsigned int, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void SetDestinationData(const unsigned int uIndex, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation);
    bool GetDestinationData(const unsigned int uIndex, Asura_Vector_3 &xPosition, Asura_Quat &xOrientation) const;
private:
    /* 0x0000 */ unsigned int m_uDestinationDataPresentBits;
    /* 0x0004 */ Asura_Vector_3 m_axPositions[2];
    /* 0x001C */ Asura_Quat m_axOrientations[2];
    /* 0x003C */ float m_fFadeInDuration;
    /* 0x0040 */ float m_fFadeOutDuration;
    /* 0x0044 */ unsigned int m_uFadeColour;
};

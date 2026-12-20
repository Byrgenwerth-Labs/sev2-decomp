#pragma once

class Asura_OrientedVolume {
public:
    Asura_Bounding_Box m_xBox;
    Asura_Quat m_xOrient;
    bool Contains(const Asura_Vector_3 &) const;
    float GetSqdMinDistFromPoint(const Asura_Vector_3 &) const;
    // match: 0x00E6DC30
    Asura_Vector_3 CalculateCentre() const { return m_xBox.CalculateCentre(); }
    void CalcMinVectorIntoVolume(const Asura_Vector_3 &, Asura_Vector_3 &) const;
    bool Overlaps(const Asura_Bounding_Box &) const;
    static bool Overlaps(const Asura_Quat &, const Asura_Bounding_Box, const Asura_Bounding_Box &);
};

class Asura_OBB_AdjustedForIntersectionTest {
public:
    Asura_Vector_3 xCentre;
    Asura_Vector_3 axOrientationUnitVectors[3];
    Asura_Vector_3 xHalfLengths;
};

bool Asura_OBBIntersectTest(const Asura_Vector_3 &xHalfLengthsForA, const Asura_OBB_AdjustedForIntersectionTest &xB);

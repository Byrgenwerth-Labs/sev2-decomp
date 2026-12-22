#pragma once


namespace Asura_GeneralPurposeFunctors {































template <typename T>
struct LessThan {
    // match: 0x00D04A80
    bool operator()(const T &xLHS, const T &xRHS) const
    {
        return xLHS < xRHS;
    }
};







template <typename T>
struct Equal {
    // match: 0x00BC3430
    bool operator()(const T &xLHS, const T &xRHS) const
    {
        return xLHS == xRHS;
    }
};
























template <typename T, bool bIgnoreCase>
class String_LessThan {
public:
    // match: 0x012CACD0
    bool operator()(T xLHS, T xRHS) const
    {
        return Asura_StringUtil::Compare(xLHS, xRHS, bIgnoreCase) < 0;
    }
};









template <typename T, bool bIgnoreCase>
class String_Equal {
public:
    // match: 0x012B2F50
    bool operator()(T xLHS, T xRHS) const
    {
        return Asura_StringUtil::Compare(xLHS, xRHS, bIgnoreCase) == 0;
    }
};
}

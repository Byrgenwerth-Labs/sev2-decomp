#pragma once

#include "Core/Asura_String.h"






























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
    bool operator()(const T &xLHS, const T &xRHS) const { return xLHS == xRHS; }
};

































template <typename T, bool bIGNORE_CASE>
class String_LessThan {
public:

    // match: 0x012CACD0
    bool operator()(const T xLHS, const T xRHS) const
    {
        return Asura_StringUtil::Compare(xLHS, xRHS, bIGNORE_CASE) < 0;
    }
};








template <typename T, bool bIGNORE_CASE>
class String_Equal {
public:

    // match: 0x012B2F50
    bool operator()(const T xLHS, const T xRHS) const
    {
        return Asura_StringUtil::Compare(xLHS, xRHS, bIGNORE_CASE) == 0;
    }
};
}

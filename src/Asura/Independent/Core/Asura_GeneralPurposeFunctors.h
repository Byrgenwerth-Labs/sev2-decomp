#pragma once

namespace Asura_GeneralPurposeFunctors {

template <class T>
struct LessThan {
    bool operator()(const T &xLHS, const T &xRHS) const
    {
        return xLHS < xRHS;
    }
};

template <class T>
struct Equal {
    bool operator()(const T &xLHS, const T &xRHS) const
    {
        return xLHS == xRHS;
    }
};

}

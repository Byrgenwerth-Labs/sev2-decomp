#pragma once

// pdbx: class template (11 instances in PDB)
namespace Asura_GeneralPurposeFunctors {
template <typename T>
struct LessThan {
    // match: 0x00D04A80
    bool operator()(const T &xLHS, const T &xRHS) const { return xLHS < xRHS; }
};

template <typename T>
struct Equal {
    bool operator()(const T &xLHS, const T &xRHS) const { return xLHS == xRHS; }
};
}

// pdbx: class templates owned here that were not generalised:
//   Asura_GeneralPurposeFunctors::Equal (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_GeneralPurposeFunctors::String_Equal (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_GeneralPurposeFunctors::String_LessThan (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))

#pragma once

// pdbx: class template (2 instances in PDB)
namespace Asura_CollectionHelper_Algorithms { namespace Implementation {
template <typename T1, typename T2, typename T3>
struct InsertDataHeldByIterator {
    bool operator()(T2 &, const T3 &);
};
} }

// pdbx: class templates owned here that were not generalised:
//   Asura_CollectionHelper_Algorithms::CompareIterators_LessThan (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
//   Asura_CollectionHelper_Algorithms::CompareIterators_Comparitor (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))

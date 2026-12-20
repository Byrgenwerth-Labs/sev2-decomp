#pragma once

// pdbx: class template (25 instances in PDB)
namespace Asura_CollectionHelper_Serialisation { namespace Implementation {
template <typename T1, typename T2, typename T3>
struct ReadFromChunkStream {
    bool operator()(T1 &, T3 &);
};
} }

// pdbx: class template (23 instances in PDB)
namespace Asura_CollectionHelper_Serialisation { namespace Implementation {
template <typename T1, typename T2, typename T3>
struct WriteToChunkStream {
    bool operator()(const T1 &, T3 &);
};
} }

// pdbx: class templates owned here that were not generalised:
//   Asura_CollectionHelper_Serialisation::Implementation::BeginWritingCollection (23 instances: base or data member count differs across instances (partial specialization))
//   Asura_CollectionHelper_Serialisation::Implementation::InsertReadDataIntoCollection (25 instances: base or data member count differs across instances (partial specialization))
//   Asura_CollectionHelper_Serialisation::Implementation::EndReadingCollection (25 instances: base or data member count differs across instances (partial specialization))
//   Asura_CollectionHelper_Serialisation::Implementation::BeginReadingCollection (25 instances: base or data member count differs across instances (partial specialization))
//   Asura_CollectionHelper_Serialisation::Implementation::EndWritingCollection (23 instances: base or data member count differs across instances (partial specialization))
//   Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy (17 instances: base or data member count differs across instances (partial specialization))

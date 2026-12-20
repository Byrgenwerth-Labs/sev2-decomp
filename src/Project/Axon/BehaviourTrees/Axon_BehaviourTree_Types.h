#pragma once

#include "Core/Asura_Any_Type.h"

struct Asura_Blueprint_Param_Reference;
class Asura_Chunk_Stream;
class Asura_GuidAndUserData;
class Axon_Behaviour;

// pdbx: 0x1CD8, 32 bytes
class Axon_MetaValue {
public:
    enum MetaType {
        METATYPE_BLACKBOARD_VAR_REF = 0,
        METATYPE_BLUEPRINT_PARAM_REF = 1,
        METATYPE_OWNER = 2,
        METATYPE_CONSTANT = 3,
        METATYPE_NUM_TYPES = 4,
    };
    enum Mode {
        MODE_READ = 0,
        MODE_WRITE = 1,
        MODE_NUM_MODES = 2,
    };
    Axon_MetaValue();
    Axon_MetaValue(const Asura_Any_Type &xDefaultValue, Axon_MetaValue::MetaType eInitialType = METATYPE_BLACKBOARD_VAR_REF);
    Axon_MetaValue(const Axon_MetaValue &xRHS);
    Axon_MetaValue &operator=(const Axon_MetaValue &xRHS);
    template <typename T>
    Axon_MetaValue &operator=(const T &xRHS);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool ResolveToValue(const Axon_Behaviour &xOwnerBehaviour, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    bool SetValue(Axon_Behaviour &xOwnerBehaviour, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    const Asura_Any_Type &GetMetaValue() const;
    void ForceValue(const Asura_Any_Type &xValue);
    int GetMetaType() const;
    void ForceMetaType(const int iMetaType);
    static const unsigned int uMAX_INDIRECTIONS = 3;
    unsigned int GetPropertyHashID(const unsigned int uIndex);
    void SetPropertyHashID(const unsigned int uIndex, const unsigned int uHashID);
private:
    bool ResolvePropertiesToValue(const unsigned int uIndex, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    bool ResolveBPParamsToValue(const Axon_Behaviour &xOwnerBehaviour, const unsigned int uIndex, const Asura_Blueprint_Param_Reference &xBPParamRef, Asura_Any_Type &xValue) const;
    bool SetPropertyValue(const unsigned int uIndex, const Asura_GuidAndUserData &xGnT, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    /* 0x0000 */ int m_iMetaType;
    /* 0x0004 */ Asura_Any_Type m_xMetaValue;
    /* 0x0008 */ unsigned int m_auAdditionalHashID[3];
    /* 0x0014 */ unsigned int m_auBPTypeHashID[3];
    static const unsigned int uCURRENT_CHUNK_VERSION = 7;
};

// addr: 0x018957D0
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Axon_MetaValue &xValue);
// addr: 0x01895770
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Axon_MetaValue &xValue);

// addr: 0x01E6B32C
extern const Asura_GuidAndUserData xASURA_GUID_AND_USERDATA_UNSET;











































































































































































































// match: 0x00B6B130
template <typename T>
inline Axon_MetaValue &Axon_MetaValue::operator=(const T &xRHS)
{
    m_xMetaValue = xRHS;
    m_iMetaType = METATYPE_CONSTANT;
    return *this;
}















// match: 0x018630E0
inline const Asura_Any_Type &Axon_MetaValue::GetMetaValue() const { return m_xMetaValue; }
// match: 0x01863120
inline int Axon_MetaValue::GetMetaType() const { return m_iMetaType; }

// match: 0x0185D3E0
// Axon_MetaValue::GetPropertyHashID
inline unsigned int Axon_MetaValue::GetPropertyHashID(const unsigned int uIndex)
{
    if (uIndex < 3) {
        return m_auAdditionalHashID[uIndex];
    } else {
        return 0;
    }
}

// match: 0x0185D440
// Axon_MetaValue::SetPropertyHashID
inline void Axon_MetaValue::SetPropertyHashID(const unsigned int uIndex, const unsigned int uHashID)
{
    m_auAdditionalHashID[uIndex] = uHashID;
    for (unsigned int u = uIndex + 1; u < 3; ++u) {
        m_auAdditionalHashID[u] = 0;
    }
}
// match: 0x014B26E0
inline void Axon_MetaValue::ForceValue(const Asura_Any_Type &xValue) { m_xMetaValue = xValue; }
// match: 0x014B2740
inline void Axon_MetaValue::ForceMetaType(const int iMetaType) { m_iMetaType = iMetaType; }

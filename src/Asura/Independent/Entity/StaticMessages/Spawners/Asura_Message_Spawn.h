#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x2390B, 20 bytes
class Asura_Message_Spawn : public Asura_StaticMessage_Base {
public:
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    bool IsBlueprintSet() const;
    unsigned int GetBlueprintHashID() const;
    unsigned int GetBlueprintTypeHashID() const;
    unsigned int GetBTHash() const;
    unsigned int GetSpawnPointGuid() const;
    bool AllowMaxInPlayOverload() const;
    bool AllowSpawnWhenInactive() const;
    void SetBlueprintHashID(const unsigned int);
    void SetBlueprintTypeHashID(const unsigned int);
    void SetBTHash(const unsigned int);
    void SetSpawnPointGuid(const unsigned int);
    void SetAllowMaxInPlayOverload(const bool);
    void SetAllowSpawnWhenInactive(const bool);
private:
    /* 0x0000 */ unsigned int m_uBPHashID;
    /* 0x0004 */ unsigned int m_uBPTypeHashID;
    /* 0x0008 */ unsigned int m_uBTHashID;
    /* 0x000C */ unsigned int m_uSpawnPointGuid;
    /* 0x0010 */ bool m_bAllowMaxInPlayOverload;
    /* 0x0011 */ bool m_bAllowSpawnWhenInactive;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};












// match: 0x00DEDBD0
inline bool Asura_Message_Spawn::IsBlueprintSet() const { return m_uBPTypeHashID != 0u && m_uBPHashID != 0u; }
// match: 0x00DEDC40
inline unsigned int Asura_Message_Spawn::GetBlueprintHashID() const { return m_uBPHashID; }
// match: 0x00DEDC80
inline unsigned int Asura_Message_Spawn::GetBlueprintTypeHashID() const { return m_uBPTypeHashID; }
// match: 0x00DEDCC0
inline unsigned int Asura_Message_Spawn::GetBTHash() const { return m_uBTHashID; }
// match: 0x00DEC4D0
inline bool Asura_Message_Spawn::AllowMaxInPlayOverload() const { return m_bAllowMaxInPlayOverload; }
// match: 0x00DFDBE0
inline unsigned int Asura_Message_Spawn::GetSpawnPointGuid() const { return m_uSpawnPointGuid; }
// match: 0x00DFC5C0
inline bool Asura_Message_Spawn::AllowSpawnWhenInactive() const { return m_bAllowSpawnWhenInactive; }

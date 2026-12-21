#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F56, 8 bytes
class Asura_Message_Change_ConsoleVar : public Asura_StaticMessage_Base {
public:
    enum FLAGS {
        FLAG_OPERATION_SET = 0,
        FLAG_OPERATION_ADD = 1,
        FLAG_OPERATION_MULTIPLY = 2,
        FLAG_OPERATION_TOGGLE_BOOLEAN = 3,
        FLAG_OPERATION_MASK = 255,
    };
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    int GetFlags() const { return m_iFlags; }
    // match: 0x00DC9180
    void SetFlags(int iFlags) { m_iFlags = iFlags; }
    float GetData() const { return m_fData; }
    // match: 0x00DC91D0
    void SetData(float fData) { m_fData = fData; }
private:
    /* 0x0000 */ int m_iFlags;
    /* 0x0004 */ float m_fData;
public:
};

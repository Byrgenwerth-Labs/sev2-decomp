#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Any_Type.h"

class Asura_Chunk_Stream;
class Asura_String;

// pdbx: 0x1261, 60 bytes
class Asura_Blackboard {
public:
    struct ValueAndName {
        /* 0x0000 */ Asura_Any_Type m_xValue;
        /* 0x0004 */ Asura_String m_xName;
    };
    Asura_Blackboard();
    void DeleteVariable(const unsigned int);
    int GetNumVariables() const;
    bool GetVariable(const unsigned int uHashID, Asura_Any_Type &xAnyType) const;
    const Asura_Any_Type *GetVariable(const unsigned int uHashID) const;
    const Asura_String *GetVariableName(const unsigned int uHashID) const;
    bool SetVariable(const unsigned int uHashID, const Asura_Any_Type &xAnyType);
    void SetRoot(const Asura_String &xRoot);
    const Asura_String &GetRoot() const;
    void SetName(const Asura_String &xName);
    const Asura_String &GetName() const;
    Asura_String GetFullName() const;
    void SetTemplateHashID(const unsigned int uHashID);
    // match: 0x00C964A0
    unsigned int GetTemplateHashID() const { return m_uTemplateHashID; }
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Blackboard &operator=(const Asura_Blackboard &xRHS);
    void RenderDebugInfo();
private:
    /* 0x0000 */ unsigned int m_uTemplateHashID;
    /* 0x0004 */ Asura_String m_xRoot;
    /* 0x0010 */ Asura_String m_xName;
    /* 0x001C */ Asura_TemplateHashTree<Asura_Blackboard::ValueAndName> m_xValues;
    static const unsigned int uCURRENT_CHUNK_VERSION = 7;
};

// guess: ValueAndName: read by 5 modules; narrowest common header (395 readers)
// pdbx: 0x1618B, 16 bytes
struct ValueAndName {
    /* 0x0000 */ unsigned int m_uValue;
    /* 0x0004 */ Asura_String m_xName;
};

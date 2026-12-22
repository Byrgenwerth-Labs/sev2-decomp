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

























// match: 0x013D2530
inline void Asura_Blackboard::SetRoot(const Asura_String &xRoot) { m_xRoot = xRoot; }
// match: 0x013D2590
inline void Asura_Blackboard::SetName(const Asura_String &xName) { m_xName = xName; }

// match: 0x013D25F0
inline void Asura_Blackboard::SetTemplateHashID(const unsigned int uHashID) { m_uTemplateHashID = uHashID; }
// match: 0x00C7BCB0
inline const Asura_String &Asura_Blackboard::GetName() const { return m_xName; }


// match: 0x013D27E0
inline Asura_Blackboard &Asura_Blackboard::operator=(const Asura_Blackboard &xRHS)
{
    if (this != &xRHS) {

        m_uTemplateHashID = xRHS.m_uTemplateHashID;
        m_xRoot = xRHS.m_xRoot;
        m_xName = xRHS.m_xName;
        m_xValues = xRHS.m_xValues;
    }




    return *this;
}






























































































































// match: 0x00C7B7F0
inline bool Asura_Blackboard::GetVariable(const unsigned int uHashID, Asura_Any_Type &xAnyType) const
{
    Asura_Blackboard::ValueAndName *pxVN = m_xValues.GetDataByHash(uHashID, true);
    if (pxVN != NULL)
    {
        xAnyType = pxVN->m_xValue;
        return true;
    }
    else
    {
        return false;
    }
}
















// match: 0x00C7BA30
inline bool Asura_Blackboard::SetVariable(const unsigned int uHashID, const Asura_Any_Type &xAnyType)
{
    Asura_Blackboard::ValueAndName *pxVN = m_xValues.GetDataByHash(uHashID, true);
    if (pxVN != NULL && pxVN->m_xValue.GetType() == xAnyType.GetType())
    {
        pxVN->m_xValue = xAnyType;
        return true;
    }
    else
    {
        return false;
    }
}

#pragma once

#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Graph.h"
#define ASURA_GUIMENU_CONSOLEVAR_NONE " *None* "
#define ASURA_GUIMENU_CONSOLEVAR_NONE_HASH 0x6bf01af8
class Asura_Chunk_Stream;
class Asura_String;
// guess: Asura_GUIMenu_Display_Condition: read by 113 modules; narrowest common header (113 readers)
// pdbx: 0xECC6, 4 bytes
enum Asura_GUIMenu_Display_Condition {
    ASURA_GUIMENU_CONDITION_NONE = 0,
    ASURA_GUIMENU_CONDITION_EQUAL = 1,
    ASURA_GUIMENU_CONDITION_GREATER = 2,
    ASURA_GUIMENU_CONDITION_GREATER_EQUAL = 3,
    ASURA_GUIMENU_CONDITION_LESS = 4,
    ASURA_GUIMENU_CONDITION_LESS_EQUAL = 5,
    ASURA_GUIMENU_CONDITION_NOT_EQUAL = 6,
    NUM_ASURA_GUIMENU_CONDITIONS = 7,
};
struct Asura_GUIMenu_Display_Condition_Params {
    int m_iDisplayConditionThreshold;
    Asura_GUIMenu_Display_Condition m_eConditionCompare;
};
// guess: Asura_GUIMenu_LogicalOperator: read by 113 modules; narrowest common header (113 readers)
// pdbx: 0xED56, 4 bytes
enum Asura_GUIMenu_LogicalOperator {
    ASURA_GUIMENU_LOGIC_AND = 0,
    ASURA_GUIMENU_LOGIC_OR = 1,
    ASURA_GUIMENU_LOGIC_XOR = 2,
    ASURA_GUIMENU_LOGIC_NUMTYPES = 3,
};
// vtable: 0x0193EB5C
class Asura_GUIMenu_ConsoleItem {
public:
    Asura_GUIMenu_ConsoleItem();
    Asura_GUIMenu_ConsoleItem(const Asura_String &xName);
    Asura_GUIMenu_ConsoleItem(const Asura_GUIMenu_ConsoleItem &xOther);
    // match: 0x00D40A20
    virtual ~Asura_GUIMenu_ConsoleItem() {}
    // match: 0x00D40B20
    const Asura_String &GetName() const { return m_xConsoleItemName; }
    bool IsBlank() const;
    // match: 0x00D40A80
    virtual void Update() {}
    // match: 0x00D40AC0
    virtual void Copy(const Asura_GUIMenu_ConsoleItem *pxItem) { m_xConsoleItemName = pxItem->GetName(); }
    // match: 0x00D40B60
    virtual void SetName(const Asura_String &xName) { m_xConsoleItemName = xName; }
    // match: 0x00D40BC0
    virtual bool IsConsoleVar() const { return false; }
protected:
    /* 0x0004 */ Asura_String m_xConsoleItemName;
};
// vtable: 0x01968C44
class Asura_GUIMenu_ConsoleCmd : public Asura_GUIMenu_ConsoleItem {
public:
    Asura_GUIMenu_ConsoleCmd();
    Asura_GUIMenu_ConsoleCmd(Asura_String &);
    // match: 0x00F76A90
    virtual ~Asura_GUIMenu_ConsoleCmd() {}
    bool Execute(const char *szArgumentOverride, void (__cdecl *pfnOutputCallback)(const wchar_t *)) const;
    virtual void Copy(const Asura_GUIMenu_ConsoleItem *pxItem);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    /* 0x0010 */ Asura_String m_xConsoleCmdArgs;
    typedef Asura_GUIMenu_ConsoleItem PARENT;
};
// vtable: 0x0193EB44
class Asura_GUIMenu_ConsoleVar : public Asura_GUIMenu_ConsoleItem {
public:
    Asura_GUIMenu_ConsoleVar();
    Asura_GUIMenu_ConsoleVar(const Asura_GUIMenu_ConsoleVar &xOther);
    Asura_GUIMenu_ConsoleVar(const Asura_String &xName);
    // match: 0x00D409C0
    virtual ~Asura_GUIMenu_ConsoleVar() {}
    // match: 0x00F72D60
    unsigned int GetHash() const { return m_uConsoleVarNameHash; }
    // match: 0x00D40F30
    Asura_CommandConsole_VarRepository::Var::TYPE GetType() const { return m_eConsoleVarType; }
    virtual void SetName(const Asura_String &xName);
    // match: 0x00F73950
    Asura_CommandConsole_VarRepository::Var *GetConsoleVar() const { return m_pxConsoleVar; }
    virtual void Update();
    // match: 0x00D40C70
    virtual bool IsConsoleVar() const { return true; }
    void UpdateConsoleVarPtr() const;
    void GetBoolValue(bool &bValue) const;
    void GetFloatValue(float &fValue) const;
    void GetIntValue(int &iValue) const;
    void GetStringValue(wchar_t *wszValue, unsigned int uMaxLength) const;
    void SetBoolValue(bool bValue) const;
    void SetFloatValue(float fValue) const;
    void SetIntValue(int iValue) const;
    void SetStringValue(const wchar_t *wszValue) const;
    unsigned int GetStringBufferSize() const;
    virtual void Copy(const Asura_GUIMenu_ConsoleItem *pxItem);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    int GetChunkSize() const;
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_String BuildDebugStr() const;
    typedef Asura_GUIMenu_ConsoleItem PARENT;
private:
    /* 0x0010 */ unsigned int m_uConsoleVarNameHash;
    /* 0x0014 */ mutable Asura_CommandConsole_VarRepository::Var::TYPE m_eConsoleVarType;
    /* 0x0018 */ mutable unsigned int m_uVersionCount;
    /* 0x001C */ mutable Asura_CommandConsole_VarRepository::Var *m_pxConsoleVar;
};
// pdbx: 0xED46, 88 bytes
class Asura_GUIMenu_ConditionVar {
public:
    Asura_GUIMenu_ConditionVar();
    const Asura_String &GetName() const;
    const Asura_String &GetVarName() const { return m_xVar.GetName(); } // match: 0x00FBB080
    const Asura_String &GetCmdName() const { return m_xCmd.GetName(); } // match: 0x00FBB0E0
    Asura_GUIMenu_Display_Condition GetCondition() const { return m_eCondition; } // match: 0x00FBB130
    void SetCondition(const Asura_GUIMenu_Display_Condition);
    bool IsConditionMet();
    bool IsCmdBlank() const;
    bool IsVarBlank() const;
    bool IsValueBlank() const;
    bool IsConditionBlank() const;
    void Copy(const Asura_GUIMenu_ConditionVar *pxCondVar);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static void CommandCallback(const wchar_t *pwszInput);
    // match: 0x00FBB170
    const char *GetValue() const { return m_xValue.GetString(); }
    template <typename T>
    bool IsConditionMet(T tVarVal, T tCompVal) const;
private:
    /* 0x0000 */ Asura_GUIMenu_ConsoleCmd m_xCmd;
    /* 0x001C */ Asura_GUIMenu_ConsoleVar m_xVar;
    /* 0x003C */ Asura_String m_xValue;
    /* 0x0048 */ Asura_GUIMenu_Display_Condition m_eCondition;
    static wchar_t s_awszCmdOutput[256];
    /* 0x004C */ bool m_bUseVar;
    /* 0x004D */ bool m_bUseCachedVar;
    union {
        /* 0x0050 */ bool m_bCachedValue;
        /* 0x0050 */ int m_iCachedValue;
        /* 0x0050 */ float m_fCachedValue;
    };
    /* 0x0054 */ bool m_bCachedResult;
};
// pdbx: 0xED59, 16 bytes
class Asura_GUIMenu_ConditionVarManager {
public:
    Asura_GUIMenu_ConditionVarManager();
    ~Asura_GUIMenu_ConditionVarManager();
    bool IsConditionMet() const;
    // match: 0x00FC4D00
    void SetForceHidden(bool bForceHidden) { m_bForcedHidden = bForceHidden; }
    // match: 0x00FDE110
    bool GetForceHidden() { return m_bForcedHidden; }
    void Copy(const Asura_GUIMenu_ConditionVarManager *pxManager);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    /* 0x0000 */ unsigned int m_uNumConditionVars;
    /* 0x0004 */ Asura_GUIMenu_ConditionVar *m_pxConditionVars;
    /* 0x0008 */ Asura_GUIMenu_LogicalOperator m_eOperator;
    /* 0x000C */ bool m_bForcedHidden;
};
// match: 0x00F79C80
// Asura_GUIMenu_ConsoleItem::Asura_GUIMenu_ConsoleItem
inline Asura_GUIMenu_ConsoleItem::Asura_GUIMenu_ConsoleItem()
    : m_xConsoleItemName("")
{
}

// match: 0x00F79EC0
// Asura_GUIMenu_ConsoleItem::Asura_GUIMenu_ConsoleItem
inline Asura_GUIMenu_ConsoleItem::Asura_GUIMenu_ConsoleItem(const Asura_String &xName)
    : m_xConsoleItemName(xName)
{
}

// match: 0x00F79DA0
// Asura_GUIMenu_ConsoleItem::Asura_GUIMenu_ConsoleItem
inline Asura_GUIMenu_ConsoleItem::Asura_GUIMenu_ConsoleItem(const Asura_GUIMenu_ConsoleItem &xOther)
    : m_xConsoleItemName(xOther.GetName())
{
}

// match: 0x00F7B270
// Asura_GUIMenu_ConsoleItem::IsBlank
inline bool Asura_GUIMenu_ConsoleItem::IsBlank() const
{
    if (m_xConsoleItemName.IsBlank()) {
        return true;
    }
    return false;
}

// match: 0x00F7B6C0
// Asura_GUIMenu_ConsoleCmd::Asura_GUIMenu_ConsoleCmd
inline Asura_GUIMenu_ConsoleCmd::Asura_GUIMenu_ConsoleCmd()
{
}

// match: 0x00F7CAF0
// Asura_GUIMenu_ConditionVar::IsCmdBlank
inline bool Asura_GUIMenu_ConditionVar::IsCmdBlank() const
{
    return m_xCmd.IsBlank();
}

// match: 0x00F7CB40
// Asura_GUIMenu_ConditionVar::IsVarBlank
inline bool Asura_GUIMenu_ConditionVar::IsVarBlank() const
{
    return m_xVar.IsBlank();
}

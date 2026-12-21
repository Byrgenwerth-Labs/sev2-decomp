#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Interface/Asura_CommandConsole.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Message_Change_ConsoleVar;










// vtable: 0x0194ABA8
// vtable: 0x0194AC18
class Asura_ClientEntity_ConsoleVar : public Asura_Entity_Client {
    typedef Asura_Entity_Client PARENT;

public:
    Asura_ClientEntity_ConsoleVar(unsigned short usClassification, unsigned int uGuid);
private:
    Asura_ClientEntity_ConsoleVar();
    Asura_ClientEntity_ConsoleVar(const Asura_ClientEntity_ConsoleVar &);
public:
    virtual ~Asura_ClientEntity_ConsoleVar();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void HandleMessage_Change(const Asura_Message_Change_ConsoleVar *pxData);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);

    enum TYPE {
        TYPE_INVALID = -1,
        TYPE_BOOLEAN = 0,
        TYPE_INT = 1,
        TYPE_FLOAT = 2,
    };
    Asura_ClientEntity_ConsoleVar::TYPE GetType() const;
    void ChangeVarName(const char *szVarName, const Asura_ClientEntity_ConsoleVar::TYPE eType);




















    // match: 0x00DC8330
    const char *GetVarName() const { return m_szVarName; }

    // match: 0x00DC2FF0
    Asura_CommandConsole_VarRepository::Var *GetVar()
    {
        return Asura_CommandConsole_VarRepository::Find(m_uVarNameHash);
    }
    // match: 0x00DC8BD0
    const Asura_CommandConsole_VarRepository::Var *GetVar() const {
        return Asura_CommandConsole_VarRepository::Find(m_uVarNameHash);
    }
    static Asura_ClientEntity_ConsoleVar::TYPE ConvertType(Asura_CommandConsole_VarRepository::Var::TYPE eVarType);
    static Asura_CommandConsole_VarRepository::Var::TYPE ConvertType(Asura_ClientEntity_ConsoleVar::TYPE eType);
    static bool GetNumberOfReferences(unsigned int uVarNameHash, int &iNumber);
    static bool RemoveOwnedVar(const wchar_t *wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE eType, const Asura_CommandConsole_VarRepository::Var::Data &xData, Asura_CommandConsole::REMOVE eRemove);
protected:
    void RemoveConsoleVar();
    void AddConsoleVar();
    void CopyValueToThis();
    static bool TransferConsoleVar(unsigned int uHash, int iData);
    Asura_CommandConsole_VarRepository::Var::Data GetDefaultData(Asura_ClientEntity_ConsoleVar::TYPE eNewType);
    static void DoSetOperation(Asura_CommandConsole_VarRepository::Var *pxVar, float fData);
    static void DoAddOperation(Asura_CommandConsole_VarRepository::Var *pxVar, float fData);
    static void DoMultiplyOperation(Asura_CommandConsole_VarRepository::Var *pxVar, float fData);
    static void DoToggleBoolean(Asura_CommandConsole_VarRepository::Var *pxVar);
    static void SetBoolean(Asura_CommandConsole_VarRepository::Var *pxVar, bool bNewValue);
    static void SetInteger(Asura_CommandConsole_VarRepository::Var *pxVar, int iNewValue);
    static void SetFloat(Asura_CommandConsole_VarRepository::Var *pxVar, float fNewValue);
private:
    Asura_ClientEntity_ConsoleVar &operator=(const Asura_ClientEntity_ConsoleVar &);
protected:
    /* 0x000C */ char *m_szVarName;
    /* 0x0010 */ unsigned int m_uVarNameHash;
    /* 0x0014 */ bool m_bOwnsConsoleVar;
    /* 0x0018 */ Asura_ClientEntity_ConsoleVar::TYPE m_eType;
    union {
        /* 0x001C */ bool m_bData;
        /* 0x001C */ int m_iData;
        /* 0x001C */ float m_fData;
    };
    /* 0x0020 */ unsigned int m_uFlags;
public:
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);












































    // match: 0x00DC8370
    static Asura_ClientEntity_ConsoleVar *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    // match: 0x00DC3050
    static const Asura_Hashed_List<Asura_ClientEntity_ConsoleVar> *GetList() { return &s_xList; }
private:
    static Asura_Hashed_List<Asura_ClientEntity_ConsoleVar> s_xList;
};

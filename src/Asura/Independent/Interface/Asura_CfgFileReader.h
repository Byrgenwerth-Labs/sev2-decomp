#pragma once

// identity-TODO: vtable 0x01973C0C has three _purecall slots through ILT 0x00B111B8.
// The gate splices the import thunk 0x01895F10 directly in those slots.
class Asura_CfgFileReader {
public:
    static bool ExecuteFile(const wchar_t *);

    enum GETRES {
        GETRES_OK = 0,
        GETRES_MISSING = 1,
        GETRES_INVALID_FORMAT = 2
    };

protected:
    virtual ~Asura_CfgFileReader();
    void ItBegin() const;
    bool ItDone() const;
    const wchar_t *ItGetRawLine() const;
    const wchar_t *ItGetName() const;
    const wchar_t *ItGetValue() const;
    unsigned int ItGetLineNum() const;
    bool ItHasBeenUsed() const;
    void ItNext() const;
    GETRES GetBool(const wchar_t *, bool *, unsigned int *) const;
    GETRES GetFloat(const wchar_t *, float *, unsigned int *) const;
    GETRES GetInt(const wchar_t *, int *, unsigned int *) const;
    GETRES GetStr(const wchar_t *, const wchar_t **, unsigned int *) const;

    enum READRES {
        READRES_OK = 0,
        READRES_EOF = 1,
        READRES_ERR = 2
    };

    Asura_CfgFileReader();
    virtual bool Open(const wchar_t *) = 0;
    virtual READRES ReadLine(wchar_t *, unsigned int) = 0;
    virtual void Close() = 0;
    virtual bool Parse();
    virtual bool Execute();

    class ListNode;

private:
    static Asura_CfgFileReader *Platform_Create();
    void DeallocateList();

    ListNode *m_pxListHead;
    mutable const ListNode *m_pxItNode;
};

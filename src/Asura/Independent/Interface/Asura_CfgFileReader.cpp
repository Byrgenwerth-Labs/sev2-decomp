#include "Interface/Asura_CfgFileReader.h"
#include "Interface/Asura_CommandConsole.h"
#include <string.h>

class Asura_CfgFileReader::ListNode {
public:
    ListNode(wchar_t *wszRawLine, wchar_t *wszName, wchar_t *wszValue, unsigned int uLineNum);
    ~ListNode();
    const ListNode *Find(const wchar_t *wszName) const;
    void InsertAtEnd(ListNode *pxNewNode);

    // match: 0x01000FD0
    // Asura_CfgFileReader::ListNode::GetRawLine
    const wchar_t *GetRawLine() const { return m_wszRawLine; }
    // match: 0x01000F30
    // Asura_CfgFileReader::ListNode::GetName
    const wchar_t *GetName() const { return m_wszName; }
    // match: 0x01001070
    // Asura_CfgFileReader::ListNode::GetValue
    const wchar_t *GetValue() const { return m_wszValue; }
    // match: 0x01000E90
    // Asura_CfgFileReader::ListNode::GetLineNum
    unsigned int GetLineNum() const { return m_uLineNum; }
    // match: 0x01001110
    // Asura_CfgFileReader::ListNode::IsUsed
    bool IsUsed() const { return m_bIsUsed; }
    // match: 0x010011B0
    // Asura_CfgFileReader::ListNode::GetNext
    const ListNode *GetNext() const { return m_pxNext; }

private:
    wchar_t *m_wszRawLine;
    wchar_t *m_wszName;
    wchar_t *m_wszValue;
    unsigned int m_uLineNum;
    mutable bool m_bIsUsed;
    ListNode *m_pxNext;
};

// match: 0x01000B60
Asura_CfgFileReader::Asura_CfgFileReader() { m_pxListHead = NULL; }
// match: 0x01000C20
Asura_CfgFileReader::~Asura_CfgFileReader() { DeallocateList(); }
// match: 0x01000C80
void Asura_CfgFileReader::DeallocateList() { delete m_pxListHead; }
// match: 0x01000D90
void Asura_CfgFileReader::ItBegin() const { m_pxItNode = m_pxListHead; }
// match: 0x01000DE0
bool Asura_CfgFileReader::ItDone() const { return m_pxItNode == NULL; }
// match: 0x01000E30
unsigned int Asura_CfgFileReader::ItGetLineNum() const { return m_pxItNode->GetLineNum(); }
// match: 0x01000ED0
const wchar_t *Asura_CfgFileReader::ItGetName() const { return m_pxItNode->GetName(); }
// match: 0x01000F70
const wchar_t *Asura_CfgFileReader::ItGetRawLine() const { return m_pxItNode->GetRawLine(); }
// match: 0x01001010
const wchar_t *Asura_CfgFileReader::ItGetValue() const { return m_pxItNode->GetValue(); }
// match: 0x010010B0
bool Asura_CfgFileReader::ItHasBeenUsed() const { return m_pxItNode->IsUsed(); }
// match: 0x01001150
void Asura_CfgFileReader::ItNext() const { m_pxItNode = m_pxItNode->GetNext(); }











































// match: 0x010011F0
// Asura_CfgFileReader::ExecuteFile
bool Asura_CfgFileReader::ExecuteFile(const wchar_t *wszFilename)
{
    Asura_CfgFileReader *pxRdr = Platform_Create();

    bool bOK = pxRdr && pxRdr->Open(wszFilename);

    if (bOK)
    {
        bOK = pxRdr->Parse();
        pxRdr->Close();

        if (!bOK)
        {
            Asura_CommandConsole::Printf(L"Failed to parse config '%s'", wszFilename);
        }
    }
    else
    {
        Asura_CommandConsole::Printf(L"Failed to load config '%s'", wszFilename);
    }

    if (bOK)
    {
        Asura_CommandConsole::Printf(L"Loaded and parsed config '%s'", wszFilename);
        pxRdr->Execute();
    }

    delete pxRdr;

    return bOK;
}







// match: 0x010013B0
// Asura_CfgFileReader::Parse
bool Asura_CfgFileReader::Parse()
{
    const unsigned int LINE_BFR_SIZE = 512;
    wchar_t wszLineBfr[LINE_BFR_SIZE];
    wchar_t wszNameAndValueBfr[LINE_BFR_SIZE];

    bool bError = false;
    READRES eRes;

    for (unsigned int uLineNum = 1; (eRes = ReadLine(wszLineBfr, LINE_BFR_SIZE)) == READRES_OK; uLineNum++)
    {
        wchar_t *wszStart = wszLineBfr;
        if (!*wszStart)
            continue;

        {
            wchar_t *wszComment = wcsstr(wszStart, L"//");
            if (wszComment)
                *wszComment = L'\0';
        }

        wszStart = Asura_StringUtil::StripWhitespace(wszStart, Asura_StringUtil::STRIP_BOTH_ENDS);
        if (!wszStart)
            continue;

        wcscpy(wszNameAndValueBfr, wszStart);
        wchar_t *wszName = wszNameAndValueBfr;
        wchar_t *wszValue;

        if (*wszName == L'"')
        {
            wszValue = wcschr(wszName + 1, L'"');
            if (wszValue)
            {
                wszValue++;
                if (!*wszValue || !iswspace(*wszValue))
                {
                    wszValue = NULL;
                }
            }
            else
            {
                continue;
            }
        }
        else
        {
            wszValue = wcschr(wszName, L' ');
            if (!wszValue)
                wszValue = wcschr(wszName, L'\t');
        }

        if (wszValue)
        {
            *wszValue++ = L'\0';
            wszValue = Asura_StringUtil::StripWhitespace(wszValue, Asura_StringUtil::STRIP_BOTH_ENDS);
            wszValue = Asura_StringUtil::StripQuotes(wszValue);
        }

        if (*wszName == L'"')
        {
            wszName = Asura_StringUtil::StripQuotes(wszName);
            wszName = Asura_StringUtil::StripWhitespace(wszName, Asura_StringUtil::STRIP_BOTH_ENDS);
            if (!wszName)
                continue;
        }


        ListNode *pxNode = new ListNode(wszLineBfr, wszName, wszValue, uLineNum);
        if (pxNode)
        {
            if (m_pxListHead)
            {
                m_pxListHead->InsertAtEnd(pxNode);
            }
            else
            {
                m_pxListHead = pxNode;
            }
        }
        else
        {
            bError = true;
            break;
        }
    }

    if (bError || eRes == READRES_ERR)
    {
        DeallocateList();
        return false;
    }
    else
    {
        return true;
    }
}

// match: 0x01001920
// Asura_CfgFileReader::Execute
bool Asura_CfgFileReader::Execute()
{
    for (ItBegin(); !ItDone(); ItNext())
    {
        if (!ItHasBeenUsed())
        {
            bool bReturnValue;
            const wchar_t *wszLine = ItGetRawLine();
            if (wcslen(wszLine) >= 128)
            {
                Asura_CommandConsole::Printf(L"Config file line too long. Max length %d. Ignoring command %s.", 128, wszLine);
            }
            else
            {
                Asura_CommandConsole::Execute(ItGetRawLine(), &bReturnValue);
            }
        }
    }

    return true;
}

// match: 0x01001A60
Asura_CfgFileReader::GETRES Asura_CfgFileReader::GetBool(const wchar_t *wszName, bool *pbValue, unsigned int *puLineNum) const
{
    if (!m_pxListHead) return GETRES_MISSING;
    const ListNode *pxNode = m_pxListHead->Find(wszName);
    if (!pxNode) return GETRES_MISSING;
    if (puLineNum) *puLineNum = pxNode->GetLineNum();
    if (!Asura_StringUtil::GetBoolValue(pxNode->GetValue(), pbValue)) return GETRES_INVALID_FORMAT;
    return GETRES_OK;
}
// match: 0x01001B30
Asura_CfgFileReader::GETRES Asura_CfgFileReader::GetFloat(const wchar_t *wszName, float *pfValue, unsigned int *puLineNum) const
{
    if (!m_pxListHead) return GETRES_MISSING;
    const ListNode *pxNode = m_pxListHead->Find(wszName);
    if (!pxNode) return GETRES_MISSING;
    if (puLineNum) *puLineNum = pxNode->GetLineNum();
    if (!Asura_StringUtil::GetFloatValue(pxNode->GetValue(), pfValue)) return GETRES_INVALID_FORMAT;
    return GETRES_OK;
}
// match: 0x01001C00
Asura_CfgFileReader::GETRES Asura_CfgFileReader::GetInt(const wchar_t *wszName, int *piValue, unsigned int *puLineNum) const
{
    if (!m_pxListHead) return GETRES_MISSING;
    const ListNode *pxNode = m_pxListHead->Find(wszName);
    if (!pxNode) return GETRES_MISSING;
    if (puLineNum) *puLineNum = pxNode->GetLineNum();
    if (!Asura_StringUtil::GetIntValue(pxNode->GetValue(), piValue)) return GETRES_INVALID_FORMAT;
    return GETRES_OK;
}
// match: 0x01001CD0
Asura_CfgFileReader::GETRES Asura_CfgFileReader::GetStr(const wchar_t *wszName, const wchar_t **pwszValue, unsigned int *puLineNum) const
{
    if (!m_pxListHead) return GETRES_MISSING;
    const ListNode *pxNode = m_pxListHead->Find(wszName);
    if (!pxNode) return GETRES_MISSING;
    if (puLineNum) *puLineNum = pxNode->GetLineNum();
    *pwszValue = pxNode->GetValue();
    return GETRES_OK;
}


















// match: 0x01001D80
// Asura_CfgFileReader::ListNode::ListNode
Asura_CfgFileReader::ListNode::ListNode(wchar_t *wszRawLine, wchar_t *wszName, wchar_t *wszValue, unsigned int uLineNum)
{
    ASURA_ASSERT(wszRawLine && wszName, "");

    m_wszRawLine = Asura_StringUtil::Duplicate(wszRawLine);
    m_wszName = Asura_StringUtil::Duplicate(wszName);
    m_wszValue = Asura_StringUtil::Duplicate(wszValue ? wszValue : L"");
    m_uLineNum = uLineNum;
    m_bIsUsed = false;
    m_pxNext = NULL;
}

// match: 0x01001EC0
// Asura_CfgFileReader::ListNode::~ListNode
Asura_CfgFileReader::ListNode::~ListNode()
{
    if (m_pxNext)
        delete m_pxNext;
    delete[] m_wszValue;
    delete[] m_wszName;
    delete[] m_wszRawLine;
}

// match: 0x01001FD0
// stop: REFERENT self-recursive call to own ILT thunk 0x00B235C0 (tool gap; data CRC matches)
// Asura_CfgFileReader::ListNode::Find
const Asura_CfgFileReader::ListNode *Asura_CfgFileReader::ListNode::Find(const wchar_t *wszName) const
{
    if (_wcsicmp(m_wszName, wszName) == 0)
    {
        m_bIsUsed = true;
        return this;
    }
    else
    {
        return m_pxNext ? m_pxNext->Find(wszName) : NULL;
    }
}

// match: 0x01002090
// stop: REFERENT self-recursive call to own ILT thunk 0x00AEC156 (tool gap; data and reloc CRCs match)
// Asura_CfgFileReader::ListNode::InsertAtEnd
void Asura_CfgFileReader::ListNode::InsertAtEnd(ListNode *pxNewNode)
{
    if (m_pxNext)
    {
        m_pxNext->InsertAtEnd(pxNewNode);
    }
    else
    {
        m_pxNext = pxNewNode;
    }
}

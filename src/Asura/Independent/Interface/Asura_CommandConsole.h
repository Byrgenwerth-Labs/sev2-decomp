#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Callback.h"


class Asura_CommandConsole_IO;
class Asura_ControlMap;
class Asura_CommandConsole_VarRepository;
class Asura_CommandConsole_CmdList;













































































































class Asura_CommandConsole {
public:
    class VarBase;
    class CmdBase;
    enum REMOVE {
        REMOVE_AT_SHUTDOWN = 0,
        REMOVE_AT_RESET = 1
    };
    static const unsigned int uARG_CLASS_NONE;
    static const unsigned int uARG_CLASS_BOOL;
    static const unsigned int uARG_CLASS_INT;
    static const unsigned int uARG_CLASS_UINT;
    static const unsigned int uARG_CLASS_FLOAT;
    static const unsigned int uARG_CLASS_STRING;

    static void EarlyInitialise();
    static void LateInitialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render();
    static void SetConsoleEnabled(bool);
    static bool IsConsoleEnabled();
    static bool IsConsoleDown();
    static bool IsHandlingInput();
    static bool Hide(bool, bool);
    static bool CanBeHidden();

    static CmdBase &AddCmd(const wchar_t *, const Asura_Callback_Base_1Arg<bool, bool> &);
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(bool, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(int, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(unsigned int, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(float, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(const char *, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(const wchar_t *, bool, bool));
    static bool RemoveCmd(const wchar_t *);
    static bool CmdExists(const wchar_t *);
    static bool CmdExists(const char *);

    static VarBase &AddVar(const wchar_t *, bool *);
    static VarBase &AddVar(const wchar_t *, int *, int, int);
    static VarBase &AddVar(const wchar_t *, unsigned int *, unsigned int, unsigned int);
    static VarBase &AddVar(const wchar_t *, float *, float, float);
    static VarBase &AddVar(const wchar_t *, wchar_t *, unsigned int);
    static bool RemoveVar(const wchar_t *, const bool);
    static bool VarExists(const wchar_t *);
    static bool VarExists(const char *);

    static void Printf(const char *, ...);
    static void Printf(const wchar_t *, ...);
    static void PrintRaw(const wchar_t *);
    static void TimedShowOutputLine(float);
    static void SetFontScale(float);
    static float GetFontScale();
    static void SetFont(const char *);
    static void SetFont(int);
    static void GetInputBfrInfo(const wchar_t **, unsigned int *);
    static void GetOutputBfrInfo(const wchar_t *const **, unsigned int *, unsigned int *, unsigned int *);
    static bool Execute(const wchar_t *, bool * = NULL, void (__cdecl *)(const wchar_t *) = DefaultExecuteOutputCallback);
    static float GetBottomY();
    static bool Project_CheckRestrictions(unsigned int, bool);
private:
    static void Platform_Initialise();
    static Asura_CommandConsole_IO *PlatformProject_CreateIO();
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void SetBorderX(float);
    static void SetTexture(int);
    static void SetBackgroundColour(unsigned int);
    static void SetDVSBorder(float);
    static bool ConsoleCmd_SetDVSBorder(float, bool, bool);
    static bool ConsoleCmd_SetBorder(float, bool, bool);
    static bool ConsoleCmd_SetFont(int, bool, bool);
    static bool Project_RequestQuit();
    static bool ConsoleCmd_Quit(bool);
    static bool Project_OnConsoleUp();
    static bool Project_OnConsoleDown();
    static void ProcessAsuraInput();
    static void KeyPressedCallback(wchar_t);
    static bool KeyPressOverride(wchar_t);
    static void DefaultExecuteOutputCallback(const wchar_t *);
    static bool Project_IsConsoleToggled();
    static void UpdateLineTimers();
    static void ResetLineTimers();
};













































class Asura_CommandConsole::CmdBase {
public:

    // match: 0x01008020
    ~CmdBase() { }


    // match: 0x01006930
    CmdBase &SetRemoveType(REMOVE eRemove)
    {
        m_eRemove = eRemove;
        return *this;
    }
    // match: 0x01006980
    CmdBase &SetRestrictions(unsigned int uRestrict)
    {
        m_uRestrictions = uRestrict;
        return *this;
    }


    // match: 0x00FA03B0
    CmdBase &SetArgumentClass(unsigned int uArgClass)
    {




        return *this;
    }
    bool IsValid();






    // match: 0x010069D0
    static CmdBase &GetDummy()
    {
        return s_xDummy;
    }
protected:






    // match: 0x01007EE0
    CmdBase(REMOVE eRemove, unsigned int uRestrictions, unsigned int uArgClass) : m_eRemove(eRemove), m_uRestrictions(uRestrictions) { }
private:
    CmdBase();
    CmdBase(CmdBase &);
protected:
    REMOVE m_eRemove;
    unsigned int m_uRestrictions;
private:
    const CmdBase &operator=(const CmdBase &);
    static CmdBase s_xDummy;
};










class Asura_CommandConsole::VarBase {
public:

    // match: 0x01008520
    ~VarBase() { }


    // match: 0x01660C70
    VarBase &SetPointerToModifiedFlag(bool *pbModified)
    {
        ASURA_ASSERT(pbModified, "NULL pointer to modified flag");

        m_pbModified = pbModified;
        return *this;
    }
    // match: 0x00CB2660
    VarBase &MakeReadOnly()
    {
        ASURA_ASSERT(!m_pbModified, "shouldn't have modified flag on read-only var");
        m_bReadOnly = true;
        return *this;
    }
    VarBase &SetHelpText(const char *);

    // match: 0x00BD7A00
    VarBase &SetRemoveType(REMOVE eRemove)
    {
        m_eRemove = eRemove;
        return *this;
    }
    VarBase &SetRestrictions(unsigned int);









    // match: 0x00DC3740
    bool IsValid()
    {
        return this != &s_xDummy;
    }


    // match: 0x01008AB0
    static VarBase &GetDummy()
    {
        return s_xDummy;
    }
protected:










    // match: 0x010083B0
    VarBase(bool *pbModified, bool bReadOnly, const char *szDesc, REMOVE eRemove, unsigned int uRestrictions) : m_pbModified(pbModified), m_bReadOnly(bReadOnly), m_szDesc(szDesc), m_eRemove(eRemove), m_uRestrictions(uRestrictions) { }
private:
    VarBase();
    VarBase(VarBase &);
protected:
    bool *m_pbModified;
    bool m_bReadOnly;
    const char *m_szDesc;
    REMOVE m_eRemove;
    unsigned int m_uRestrictions;
private:
    const VarBase &operator=(const VarBase &);
    static VarBase s_xDummy;
};






























































class Asura_CommandConsole_CmdList {
public:


    // vtable: 0x01974AB8
    class Node : public Asura_CommandConsole::CmdBase {
    public:



        virtual ~Node();
        virtual bool IsValid() const = 0;
        virtual bool Execute(const wchar_t *, bool) const = 0;

        // match: 0x01002BF0
        virtual bool IsAvailableFromDVS() const { return false; }
        virtual void AddDVSText(wchar_t *, const unsigned int) const;
        virtual void AddInterogateText(wchar_t *, const unsigned int) const;

        // match: 0x01006A10
        const wchar_t *GetName() const { return m_wszName; }
        // match: 0x01008140
        Asura_CommandConsole::REMOVE GetRemoveType() const { return m_eRemove; }
        // match: 0x0100B6D0
        unsigned int GetRestrictions() const { return m_uRestrictions; }
        // match: 0x01007CB0
        const Node *GetNext() const { return m_pxNext; }
        // match: 0x01006A50
        Node *GetNext() { return m_pxNext; }

        // match: 0x01006A90
        void SetNext(Asura_CommandConsole_CmdList::Node *pxNext) { m_pxNext = pxNext; }
    protected:
        Node(const wchar_t *, unsigned int);
    private:
        const Node &operator=(const Node &);
        Node *m_pxNext;
        wchar_t *m_wszName;
    };






    // vtable: 0x01973EC8
    class Node_NoParams : public Node {
    public:
        // match: 0x01002580
        Node_NoParams(const wchar_t *wszName, bool (__cdecl *pfnCallback)(bool)) : Node(wszName, 0x136A1328), m_xCallback(Asura_Callback_Void_1Arg<bool, bool>(pfnCallback)) { }
        // match: 0x01002250
        Node_NoParams(const wchar_t *wszName, const Asura_Callback_Base_1Arg<bool, bool> &xCallback) : Node(wszName, 0x136A1328), m_xCallback(&xCallback) { }
        // match: 0x010022D0
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        // match: 0x01002330
        virtual bool IsAvailableFromDVS() const { return true; }
        virtual bool Execute(const wchar_t *, bool) const;
        virtual void AddDVSText(wchar_t *, const unsigned int) const;
        virtual void AddInterogateText(wchar_t *, const unsigned int) const;
    private:
        Asura_Callback_Wrapper_1Arg<bool, bool> m_xCallback;
    };
    // vtable: 0x01973EE4
    class Node_ParamBool : public Node {
    public:
        // match: 0x010027B0
        Node_ParamBool(const wchar_t *wszName, bool (__cdecl *pfnCallback)(bool, bool, bool)) : Node(wszName, 0x13649EDA), m_xCallback(Asura_Callback_Void_3Arg<bool, bool, bool, bool>(pfnCallback)) { }
        Node_ParamBool(const wchar_t *, const Asura_Callback_Base_3Arg<bool, bool, bool, bool> &);
        // match: 0x01002850
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        virtual bool Execute(const wchar_t *, bool) const;
        // match: 0x010028B0
        virtual bool IsAvailableFromDVS() const { return true; }
        virtual void AddDVSText(wchar_t *, const unsigned int) const;
    private:
        Asura_Callback_Wrapper_3Arg<bool, bool, bool, bool> m_xCallback;
    };

    // vtable: 0x01973F00
    class Node_ParamInt : public Node {
    public:
        // match: 0x01002B50
        Node_ParamInt(const wchar_t *wszName, bool (__cdecl *pfnCallback)(int, bool, bool)) : Node(wszName, 0x5B76F5FF), m_xCallback(Asura_Callback_Void_3Arg<bool, int, bool, bool>(pfnCallback)) { }
        Node_ParamInt(const wchar_t *, const Asura_Callback_Base_3Arg<bool, int, bool, bool> &);
        // match: 0x01002C30
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        virtual bool Execute(const wchar_t *, bool) const;
    private:
        Asura_Callback_Wrapper_3Arg<bool, int, bool, bool> m_xCallback;
    };

    // vtable: 0x01973F1C
    class Node_ParamUInt : public Node {
    public:
        // match: 0x01002EF0
        Node_ParamUInt(const wchar_t *wszName, bool (__cdecl *pfnCallback)(unsigned int, bool, bool)) : Node(wszName, 0x136D2B4A), m_xCallback(Asura_Callback_Void_3Arg<bool, unsigned int, bool, bool>(pfnCallback)) { }
        Node_ParamUInt(const wchar_t *, const Asura_Callback_Base_3Arg<bool, unsigned int, bool, bool> &);
        // match: 0x01002F90
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        virtual bool Execute(const wchar_t *, bool) const;
    private:
        Asura_Callback_Wrapper_3Arg<bool, unsigned int, bool, bool> m_xCallback;
    };

    // vtable: 0x01973F38
    class Node_ParamFloat : public Node {
    public:
        // match: 0x01003250
        Node_ParamFloat(const wchar_t *wszName, bool (__cdecl *pfnCallback)(float, bool, bool)) : Node(wszName, 0x59663C6C), m_xCallback(Asura_Callback_Void_3Arg<bool, float, bool, bool>(pfnCallback)) { }
        Node_ParamFloat(const wchar_t *, const Asura_Callback_Base_3Arg<bool, float, bool, bool> &);
        // match: 0x010032F0
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        virtual bool Execute(const wchar_t *, bool) const;
    private:
        Asura_Callback_Wrapper_3Arg<bool, float, bool, bool> m_xCallback;
    };

    // vtable: 0x01973F54
    class Node_ParamString : public Node {
    public:
        // match: 0x010035B0
        Node_ParamString(const wchar_t *wszName, bool (__cdecl *pfnCallback)(const char *, bool, bool)) : Node(wszName, 0xEA028801), m_xCallback(Asura_Callback_Void_3Arg<bool, const char *, bool, bool>(pfnCallback)) { }
        Node_ParamString(const wchar_t *, const Asura_Callback_Base_3Arg<bool, const char *, bool, bool> &);
        // match: 0x01003650
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        virtual bool Execute(const wchar_t *, bool) const;
    private:
        Asura_Callback_Wrapper_3Arg<bool, const char *, bool, bool> m_xCallback;
    };

    // vtable: 0x01973F70
    class Node_ParamWString : public Node {
    public:
        // match: 0x01003910
        Node_ParamWString(const wchar_t *wszName, bool (__cdecl *pfnCallback)(const wchar_t *, bool, bool)) : Node(wszName, 0xEA028801), m_xCallback(Asura_Callback_Void_3Arg<bool, const wchar_t *, bool, bool>(pfnCallback)) { }
        Node_ParamWString(const wchar_t *, const Asura_Callback_Base_3Arg<bool, const wchar_t *, bool, bool> &);
        // match: 0x010039B0
        virtual bool IsValid() const { return m_xCallback.IsValid(); }
        virtual bool Execute(const wchar_t *, bool) const;
    private:
        Asura_Callback_Wrapper_3Arg<bool, const wchar_t *, bool, bool> m_xCallback;
    };

    static void Initialise();
    static void Reset();
    static void Shutdown();
    static Asura_CommandConsole::CmdBase &Add(const wchar_t *, Node *, Asura_CommandConsole::REMOVE, unsigned int);
    static bool Remove(const wchar_t *);
    static bool Remove(Node *const);
    static bool Exec(const wchar_t *, const wchar_t *, bool, bool *);
    static const Node *Find(const wchar_t *, bool);
    static const Node *Find(const char *, bool);



    // match: 0x0100B710
    static const Node *GetRootNode() { return s_pxRoot; }
private:
    static Node *s_pxRoot;
    static Asura_TemplateHashTree<Node *> s_xNodeTree;
};













class Asura_CommandConsole_VarRepository {
public:
    class Var : private Asura_CommandConsole::VarBase {
    public:



        enum TYPE {
            TYPE_INVALID = -1,
            TYPE_BOOLEAN = 0,
            TYPE_INT = 1,
            TYPE_FLOAT = 2,
            TYPE_STRING = 3
        };


        struct Data {

            // match: 0x00DC3950
            Data() : uPtrVal(0), iLowerLimit(0), iUpperLimit(0) { }
            union {
                unsigned int uPtrVal;
                bool *pbData;
                int *piData;
                float *pfData;
                wchar_t *wszData;
            };
            union {
                int iLowerLimit;
                float fLowerLimit;
            };
            union {
                int iUpperLimit;
                float fUpperLimit;
                unsigned int uBfrSize;
            };
        };






        ~Var();


        void SetData(bool *);
        void SetData(int *);
        void SetData(unsigned int *);
        void SetData(float *);
        void SetData(wchar_t *);

        // match: 0x00DC41B0
        void SetModified() { if (m_pbModified != NULL) { *m_pbModified = true; } }
        bool HasData();
        // match: 0x00DC3FB0
        unsigned int GetRestrictions() const { return m_uRestrictions; }
        // match: 0x01008FE0
        Var *GetNext() const { return m_pxNext; }
        // match: 0x00F7A1A0
        const wchar_t *GetName() const { return m_wszName; }
        // match: 0x0100BAE0
        const char *GetHelpText() const { return m_szDesc; }
        // match: 0x00DC3300
        TYPE GetType() const { return m_eType; }
        // match: 0x0100A960
        Asura_CommandConsole::REMOVE GetRemoveType() const { return m_eRemove; }
        // match: 0x00DC3FF0
        bool IsReadOnly() const { return m_bReadOnly; }
        Data m_xData;
        // match: 0x01008AF0
        static Var *Create(wchar_t *wszName, const char *szDesc, bool bReadOnly, bool *pbModified, TYPE eType, Asura_CommandConsole::REMOVE eRemove, const Data &xData, unsigned int uRestrictions, Asura_CommandConsole::VarBase *&pxVarBase)
        {
            Var *pxVar = new Var(wszName, szDesc, bReadOnly, pbModified, eType, eRemove, xData, uRestrictions);
            pxVarBase = pxVar;
            return pxVar;
        }
    protected:
        Var(wchar_t *, const char *, bool, bool *, TYPE, Asura_CommandConsole::REMOVE, const Data &, unsigned int);
    private:
        const Var &operator=(const Var &);
        const wchar_t *m_wszName;
        const TYPE m_eType;
        Var *m_pxNext;
    };








    static void Initialise();
    static void Reset();
    static void Shutdown();
    static Asura_CommandConsole::VarBase &Add(const wchar_t *, Var::TYPE, const Var::Data &, Asura_CommandConsole::REMOVE, bool);
    static bool Remove(const wchar_t *, const bool);
    static bool IsVarReadOnly(const wchar_t *);

    // match: 0x0100B750
    static const Var *GetRootNode() { return s_pxRoot; }

    static bool GetBoolValue(const char *);
    static bool GetBoolValue(const unsigned int);
    static int GetIntValue(const char *);
    static int GetIntValue(const wchar_t *);
    static int GetIntValue(const unsigned int);
    static float GetFloatValue(const char *);
    static float GetFloatValue(const unsigned int);
    static const wchar_t *GetUnicodeStringValue(const char *);
    static const wchar_t *GetUnicodeStringValue(const unsigned int);

    static bool SetBoolValue(const char *, bool);
    static bool SetIntValue(const char *, int);
    static bool SetFloatValue(const char *, float);
    static bool SetUnicodeStringValue(const char *, const wchar_t *);

    static bool ReportValue(const wchar_t *);
    static bool ReportRange(const wchar_t *);

    static bool SetValue(const wchar_t *, const wchar_t *, bool *);
    static bool SetValue(const char *, const wchar_t *, bool *);

    static Var *Find(const wchar_t *);
    static Var *Find(const char *);
    static Var *Find(const unsigned int);







    // match: 0x00F7B3A0
    static unsigned int GetVersionCount() { return s_uVersionCount; }
private:
    static void UnlinkVar(Var &);
    static Var *s_pxRoot;
    static Asura_TemplateHashTree<Var *> s_xVarTree;
    static unsigned int s_uVersionCount;
};








// vtable: 0x01976678
// vtable: 0x019766A8
template <typename T>
class Asura_CommandConsole_HelperObject {
public:
    Asura_CommandConsole_HelperObject(const T &, T &, Asura_CommandConsole_HelperObject<T> *&, unsigned int &, T);
    virtual ~Asura_CommandConsole_HelperObject();
private:
    Asura_CommandConsole_HelperObject<T> *m_pxParent;
    T m_xLocalValue;
    const T &m_xDefaultValue;
    T &m_xGlobalValue;
    Asura_CommandConsole_HelperObject<T> *&m_pxCurHelper;
    unsigned int &m_uNumHelpers;
};
















// vtable: 0x019356C4
class Asura_CommandConsole_Restrictions : public Asura_CommandConsole_HelperObject<unsigned int> {
    typedef Asura_CommandConsole_HelperObject<unsigned int> PARENT;
public:
    Asura_CommandConsole_Restrictions(unsigned int);

    // match: 0x00CB2710
    virtual ~Asura_CommandConsole_Restrictions() { }
    static bool IsAllowedInConsole(unsigned int);
    static bool IsAllowed(unsigned int, unsigned int);
    static bool IsAllowedInDVS(unsigned int);
    static void SetAllowDVSInConsole(bool);
    static bool GetAllowDVSInConsole();
    static void SetAllowGUIMenuInDVS(bool);
    static bool GetAllowGUIMenuInDVS();
};








// vtable: 0x019764E4
class Asura_CommandConsole_RemoveType : public Asura_CommandConsole_HelperObject<Asura_CommandConsole::REMOVE> {
    typedef Asura_CommandConsole_HelperObject<Asura_CommandConsole::REMOVE> PARENT;
public:
    Asura_CommandConsole_RemoveType(Asura_CommandConsole::REMOVE);

    // match: 0x01010B40
    virtual ~Asura_CommandConsole_RemoveType() { }
};
















class Asura_DebugVariableSystem {
public:
    enum KEYMAP {
        KEYMAP_MOVERIGHT = 0,
        KEYMAP_MOVELEFT = 1,
        KEYMAP_MOVEUP = 2,
        KEYMAP_MOVEDOWN = 3,
        KEYMAP_INCREASEVALUE = 4,
        KEYMAP_DECREASEVALUE = 5,
        KEYMAP_INCREASEVALUEINCREMENT = 6,
        KEYMAP_DECREASEVALUEINCREMENT = 7,
        KEYMAP_CLOSE = 8,
        KEYMAP_CURSOR_ACTION = 9,
        KEYMAP_NUMMAPPINGS = 10
    };

    class DVS_Item;


    static void EarlyInitialise();
    static void LateInitialise();
    static void Shutdown();

    static Asura_ControlMap &GetControlMap();

    static void Update();
    static void UpdatePostRender();


    static void SetOpen(const bool);

    // match: 0x00D83A90
    static bool IsOpen() { return s_bShowDVS; }
    // match: 0x0101C9D0
    static bool ShouldCollapse() { return s_bCollapseDVS; }
    // match: 0x00D83D00
    static const wchar_t *GetSelectedPath() { return s_wszSelectedPath; }
    // match: 0x0101CA10
    static void GetIncrementValues(unsigned int &uIntIncrement, float &fFloatIncrement) { uIntIncrement = s_uIntIncrement; fFloatIncrement = s_fFloatIncrement; }
    static void SetCurrentItem(const DVS_Item &, unsigned int);
    // match: 0x0101A350
    static void CursorPosOnIncreaseValue() { s_bCursorIsOnIncreaseValue = true; }
    // match: 0x0101A390
    static void CursorPosOnDecreaseValue() { s_bCursorIsOnDecreaseValue = true; }
    // match: 0x0101A3D0
    static void CursorPosOnIncreaseIncrement() { s_bCursorIsOnIncreaseIncrement = true; }
    // match: 0x0101A410
    static void CursorPosOnDecreaseIncrement() { s_bCursorIsOnDecreaseIncrement = true; }
    // match: 0x0101A450
    static void CursorPosOnScrollUp() { s_bCursorIsOnScrollUp = true; }
    // match: 0x0101A490
    static void CursorPosOnScrollDown() { s_bCursorIsOnScrollDown = true; }
    static unsigned int *GetDebugVarCategoryLevelScrollY();
    static float &GetDebugVarScrollX();
    static void OpenDisplayDVS();
    static void CloseDisplayDVS();
    static void AddVar(const wchar_t *, Asura_CommandConsole_VarRepository::Var *);
    static void AddCmd(const wchar_t *, Asura_CommandConsole_CmdList::Node *);
    static void DelVar(const wchar_t *);
    static void DelCmd(const wchar_t *);

    // match: 0x0100EF50
    static DVS_Item *RootItem() { return s_pxRootDVSItem; }
    static DVS_Item *FindItem(const wchar_t *);
    static DVS_Item *FindItem(const unsigned int);
    static wchar_t *ConvertName(const wchar_t *);
    static void GetVariableValue(const Asura_CommandConsole_VarRepository::Var *, wchar_t *, unsigned int);
private:
    static unsigned int s_auDebugVarCategoryLevelScrollY[];
    static float s_fDebugVarScrollX;
    static wchar_t s_wszSelectedPath[];
    static bool s_bShowDVS;
    static float s_fFloatIncrement;
    static int s_iFloatMagnitude;
    static unsigned int s_uIntIncrement;
    static Asura_ControlMap s_xControlMap;
    static float s_fRepeatDelayFirst;
    static float s_fRepeatDelay;
    static float s_fRepeatTimer;
    static bool s_bCollapseDVS;
    static KEYMAP s_eRepeatingKey;
    static KEYMAP s_eCurrentKey;
    static unsigned int s_uLastFrameKeys;
    static bool s_bCursorIsOnIncreaseValue;
    static bool s_bCursorIsOnDecreaseValue;
    static bool s_bCursorIsOnIncreaseIncrement;
    static bool s_bCursorIsOnDecreaseIncrement;
    static bool s_bCursorIsOnScrollUp;
    static bool s_bCursorIsOnScrollDown;
    static void Platform_InitialiseDefaultControlMapping();
    static bool Project_ShouldOpen();
    static bool Project_ShouldClose();
    static KEYMAP UpdateRepeatedKeys();
    static void MoveRight();
    static void MoveLeft();
    static void MoveUp();
    static void MoveDown();
    static void IncreaseValue();
    static void DecreaseValue();
    static void IncreaseValueIncrement();
    static void DecreaseValueIncrement();
    static DVS_Item *s_pxRootDVSItem;
    static Asura_TemplateHashTree<DVS_Item *> s_xItemTree;
};










class Asura_DebugVariableSystem::DVS_Item {
public:
    DVS_Item(wchar_t *, Asura_CommandConsole_VarRepository::Var *, Asura_CommandConsole_CmdList::Node *);
    ~DVS_Item();
    bool IsAllowed() const;
    wchar_t *m_wszName;
    Asura_CommandConsole_VarRepository::Var *m_pxVariable;
    Asura_CommandConsole_CmdList::Node *m_pxCommand;
    DVS_Item *m_pxNext;
};

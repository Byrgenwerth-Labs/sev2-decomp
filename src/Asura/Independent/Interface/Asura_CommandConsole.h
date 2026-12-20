#pragma once

class Asura_CommandConsole_IO;
class Asura_ControlMap;
class Asura_CommandConsole_VarRepository;
class Asura_CommandConsole_CmdList;
template <typename T> class Asura_TemplateHashTree;
template <class R, class A1> class Asura_Callback_Base_1Arg;

class Asura_CommandConsole {
public:
    enum REMOVE {
        REMOVE_AT_SHUTDOWN = 0,
        REMOVE_AT_RESET = 1
    };

    class CmdBase {
    public:
        ~CmdBase();
        CmdBase &SetRemoveType(REMOVE eRemove);
        CmdBase &SetRestrictions(unsigned int uRestrict);
        CmdBase &SetArgumentClass(unsigned int uArgClass);
        bool IsValid();
        static CmdBase &GetDummy();
    protected:
        CmdBase(REMOVE eRemove, unsigned int uRestrictions, unsigned int uArgClass);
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

    class VarBase {
    public:
        ~VarBase();
        VarBase &SetPointerToModifiedFlag(bool *pbModified);
        VarBase &MakeReadOnly();
        VarBase &SetHelpText(const char *);
        VarBase &SetRemoveType(REMOVE eRemove);
        VarBase &SetRestrictions(unsigned int);
        bool IsValid();
        static VarBase &GetDummy();
    protected:
        VarBase(bool *pbModified, bool bReadOnly, const char *szDesc, REMOVE eRemove, unsigned int uRestrictions);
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
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(const wchar_t *, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(const char *, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(float, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(unsigned int, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(int, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(bool, bool, bool));
    static CmdBase &AddCmd(const wchar_t *, bool (__cdecl *)(bool));
    static CmdBase &AddCmd(const wchar_t *, const Asura_Callback_Base_1Arg<bool, bool> &);
    static bool RemoveCmd(const wchar_t *);
    static bool CmdExists(const char *);
    static bool CmdExists(const wchar_t *);
    static VarBase &AddVar(const wchar_t *, wchar_t *, unsigned int);
    static VarBase &AddVar(const wchar_t *, float *, float, float);
    static VarBase &AddVar(const wchar_t *, unsigned int *, unsigned int, unsigned int);
    static VarBase &AddVar(const wchar_t *, int *, int, int);
    static VarBase &AddVar(const wchar_t *, bool *);
    static bool RemoveVar(const wchar_t *, const bool);
    static bool VarExists(const char *);
    static bool VarExists(const wchar_t *);
    static void Printf(const wchar_t *, ...);
    static void Printf(const char *, ...);
    static void PrintRaw(const wchar_t *);
    static void TimedShowOutputLine(float);
    static void SetFontScale(float);
    static float GetFontScale();
    static void SetFont(int);
    static void SetFont(const char *);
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
    static bool IsOpen();
    static bool ShouldCollapse();
    static const wchar_t *GetSelectedPath();
    static void GetIncrementValues(unsigned int &, float &);
    static void SetCurrentItem(const DVS_Item &, unsigned int);
    static void CursorPosOnIncreaseValue();
    static void CursorPosOnDecreaseValue();
    static void CursorPosOnIncreaseIncrement();
    static void CursorPosOnDecreaseIncrement();
    static void CursorPosOnScrollUp();
    static void CursorPosOnScrollDown();
    static unsigned int *GetDebugVarCategoryLevelScrollY();
    static float &GetDebugVarScrollX();
    static void OpenDisplayDVS();
    static void CloseDisplayDVS();
    static void DelVar(const wchar_t *);
    static void DelCmd(const wchar_t *);
    static DVS_Item *FindItem(const unsigned int);
    static DVS_Item *FindItem(const wchar_t *);
    static DVS_Item *RootItem();
    static wchar_t *ConvertName(const wchar_t *);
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

class Asura_CommandConsole_RemoveType : public Asura_CommandConsole_HelperObject<Asura_CommandConsole::REMOVE> {
    typedef Asura_CommandConsole_HelperObject<Asura_CommandConsole::REMOVE> PARENT;
public:
    Asura_CommandConsole_RemoveType(Asura_CommandConsole::REMOVE);
    virtual ~Asura_CommandConsole_RemoveType();
};

class Asura_CommandConsole_Restrictions : public Asura_CommandConsole_HelperObject<unsigned int> {
    typedef Asura_CommandConsole_HelperObject<unsigned int> PARENT;
public:
    Asura_CommandConsole_Restrictions(unsigned int);
    virtual ~Asura_CommandConsole_Restrictions();
    static bool IsAllowedInConsole(unsigned int);
    static bool IsAllowed(unsigned int, unsigned int);
    static bool IsAllowedInDVS(unsigned int);
    static void SetAllowDVSInConsole(bool);
    static bool GetAllowDVSInConsole();
    static void SetAllowGUIMenuInDVS(bool);
    static bool GetAllowGUIMenuInDVS();
};

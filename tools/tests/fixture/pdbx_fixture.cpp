/* The pdbx test fixture (tests/CMakeLists.txt): C++ compiled at -Od with /Zi, without a CRT, and linked incrementally
 * into an image that is never run. It gives the extractor and the type printer classes with a base, virtual
 * functions, bit fields, arrays, function and member function pointers, an enum, a static member, the primitive
 * types, nested blocks, a function-local static and the __stdcall, __fastcall and __thiscall conventions; its header
 * (included last, so that the lines above stay put), inline functions and templates. */
extern "C" int _fltused = 0;

typedef long HRESULT;

enum Colour { COLOUR_RED = 1, COLOUR_GREEN = 2, COLOUR_BIG = 0x7FFFFFFF };

struct Base {
    int m_iBase;
    virtual int Get() const;
    virtual void Set(int iValue);
};

class Shape : public Base {
public:
    Shape();
    virtual int Get() const;
    float Area(float fScale) const;
    static int s_iCount;
    unsigned int m_bVisible : 1;
    unsigned int m_uLayer : 3;
    unsigned char m_aucBytes[4];
    wchar_t m_wcLetter;
    __int64 m_iBig;
    bool m_bFlag;
    void (*m_pfnCallback)(int, const char *);
    int (Shape::*m_pmfGetter)() const;
    Colour m_eColour;
};

int Shape::s_iCount = 3;

int Base::Get() const
{
    return m_iBase;
}

void Base::Set(int iValue)
{
    m_iBase = iValue;
}

Shape::Shape()
{
    m_bVisible = 1;
    m_uLayer = 2;
    m_wcLetter = L'x';
    m_iBig = 0;
    m_bFlag = true;
    m_pfnCallback = 0;
    m_pmfGetter = &Shape::Get;
    m_eColour = COLOUR_GREEN;
}

int Shape::Get() const
{
    return m_uLayer;
}

float Shape::Area(float fScale) const
{
    float fResult = fScale;
    for (int i = 0; i < 2; i++) {
        float fStep = fScale;
        fResult = fResult * fStep;
    }
    return fResult;
}

static HRESULT __stdcall StdcallHelper(const char *const szName, Colour eColour)
{
    return szName[0] + eColour;
}

static int __fastcall FastHelper(int a, int b)
{
    return a + b;
}

extern "C" int fixture_entry(void)
{
    Shape xShape;
    static int s_iCalls = 0;
    s_iCalls++;
    return xShape.Get() + StdcallHelper("x", COLOUR_RED) + FastHelper(1, 2) + Shape::s_iCount;
}

#include "pdbx_fixture.h"

extern "C" int fixture_header_user(void)
{
    Counter xCounter;
    xCounter.Add(2);
    Box<int> xInts;
    xInts.m_x = 1;
    Box<char> xChars;
    xChars.m_x = 'a';
    float fTwice = Twice(1.5f);
    return xCounter.Get() + xInts.Value() + xChars.Value() + Twice(3) + (fTwice > 2.0f);
}

static int WideSink(const wchar_t *wszName)
{
    return (int)wszName[0];
}

extern "C" int fixture_wide_user(void)
{
    return WideSink(L"Network.DLC.OpenStore") + WideSink(L"A");
}

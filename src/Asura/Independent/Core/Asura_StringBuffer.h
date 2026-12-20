#pragma once

// guess: ASURA_FORMATSTRING_TYPE: read by 3 modules; narrowest common header (716 readers)
// pdbx: 0x27E0, 4 bytes
enum ASURA_FORMATSTRING_TYPE {
    ASURA_FORMATSTRING = 0,
};

// pdbx: class template (8 instances in PDB)
template <int N>
class Asura_StringBuffer {
public:
    Asura_StringBuffer();
    Asura_StringBuffer(const char *);
    Asura_StringBuffer(const char *const, ASURA_FORMATSTRING_TYPE, ...);
    char *GetString();
    const char *GetString() const;
    int GetLength() const;
    unsigned int GetMaxLength() const;
    unsigned int GetHash() const;
    unsigned int GetHash_IgnoreExtension() const;
    bool IsBlank() const;
    void MakeBlank();
    void operator=(const char *const szFrom);
    char &operator[](const int);
    char operator[](const int) const;
    void operator+=(const char *const);
    void operator+=(const int);
    void operator+=(const unsigned int);
    void operator+=(const float);
    int CompareIgnoringExtension(const char *const, const bool) const;
    bool EqualsIgnoringExtension(const char *const, const bool) const;
    bool LessThanIgnoringExtension(const char *const, const bool) const;
    bool GreaterThanIgnoringExtension(const char *const, const bool) const;
    int Compare(const char *, const bool) const;
    bool operator<(const char *const) const;
    bool operator>(const char *const) const;
    bool operator==(const char *const) const;
    bool operator!=(const char *const) const;
    bool StartsWith(const char *const, const bool) const;
    bool EndsWith(const char *const, const bool) const;
    bool Contains(const char *const, int *) const;
    void MakeLowercase();
    void MakeUppercase();
    bool SplitFilename(Asura_StringBuffer<N> *const, Asura_StringBuffer<N> *const, Asura_StringBuffer<N> *const) const;
    void RemovePrefix(const unsigned int);
    void Truncate(const unsigned int);
    void StripWhitespace(const unsigned int);
    void ReplaceAllChars(const char, const char);
    void Copy(const char *const);
    void NCopy(const char *const, const unsigned int);
    void Cat(const char *const);
    void Cat(const char);
    bool GetBoolValue(bool *const) const;
    bool GetFloatValue(float *const) const;
    bool GetIntValue(int *const, const bool) const;
    int FindChar(const char) const;
    int ReverseFindChar(const char) const;
    int VPrint(const char *const, char *&);
    int __cdecl Print(const char *const, ...);
    int __cdecl CatPrint(const char *const, ...);
private:
    /* 0x0000 */ char m_szData[N];
};












































































template <int N>
inline Asura_StringBuffer<N>::Asura_StringBuffer()
{
    m_szData[0] = '\0';
}























template <int N>
inline Asura_StringBuffer<N>::Asura_StringBuffer(const char *const szFormat, ASURA_FORMATSTRING_TYPE eFormatString, ...)
{
    va_list xArgs;
    va_start(xArgs, eFormatString);
    Asura_PrintfToBfr(m_szData, szFormat, xArgs, N, true);
    va_end(xArgs);
}


template <int N>
inline char *Asura_StringBuffer<N>::GetString()
{
    return m_szData;
}









































































template <int N>
inline void Asura_StringBuffer<N>::MakeBlank()
{
    m_szData[0] = '\0';
}































template <int N>
inline void Asura_StringBuffer<N>::operator=(const char *const szFrom)
{
    Asura_PrintfToBfr(m_szData, "%s", N, true, szFrom);

    m_szData[N - 1] = '\0';
}

























































































































































































































































































































































































































































































































































template <int N>
inline int Asura_StringBuffer<N>::VPrint(const char *const szFormat, va_list &xArgs)
{
    const int iLen = Asura_PrintfToBfr(m_szData, szFormat, xArgs, N, true);
    return iLen;
}

#pragma once

class Asura_Vector_3;

class Asura_String {
public:
    Asura_String(const char *, unsigned int);
    // addr: 0x00B8F9B0
    Asura_String(const char *);
    Asura_String(const Asura_String &);
    Asura_String();
    // addr: 0x00B8FA10
    ~Asura_String();
    const char *GetString() const;
    char *GetString();
    int *IntCopy(int *) const;
    int GetLength() const;
    int GetSizeInBytes() const;
    int GetSizeInInts() const;
    unsigned int GetHash() const;
    unsigned int GetHash_IgnoreExtension() const;
    bool IsNull() const;
    void MakeNull();
    bool IsBlank() const;
    void MakeBlank();
    bool IsValidIndex(const int) const;
    const char &operator[](int) const;
    char &operator[](int);
    Asura_String &operator=(const Asura_String &);
    Asura_String &operator=(const char *);
    void operator+=(const Asura_Vector_3 &);
    void operator+=(const float);
    void operator+=(const unsigned int);
    void operator+=(const int);
    void operator+=(const unsigned __int64);
    void operator+=(const __int64);
    void operator+=(const Asura_String &);
    void operator+=(const char *);
    void operator+=(const char);
    bool EqualsIgnoringExtension(const Asura_String &) const;
    bool EqualsIgnoringExtension(const char *) const;
    bool LessThanIgnoringExtension(const Asura_String &) const;
    bool LessThanIgnoringExtension(const char *) const;
    bool GreaterThanIgnoringExtension(const Asura_String &) const;
    bool GreaterThanIgnoringExtension(const char *) const;
    int Compare(const char *, bool) const;
    int Compare(const Asura_String &, bool) const;
    bool operator<(const Asura_String &) const;
    bool operator<(const char *) const;
    bool operator>(const Asura_String &) const;
    bool operator>(const char *) const;
    bool operator==(const Asura_String &) const;
    bool operator==(const char *) const;
    bool operator!=(const Asura_String &) const;
    bool operator!=(const char *) const;
    bool StartsWith(const char *, bool) const;
    bool EndsWith(const char *, bool) const;
    bool Contains(const char *, int *) const;
    void TidyFilename();
    bool SplitFilename(Asura_String *, Asura_String *, Asura_String *) const;
    void MakeLowercase();
    void MakeUppercase();
    void Reverse();
    void Replace(unsigned int, unsigned int, const char *);
    void Replace(const char *, const char *);
    void Truncate(int);
    void StripWhitespace(unsigned int);
    bool StripExtension();
    bool StripPath();
    void ReplaceAllChars(const char, const char);

private:
    void Append(const char);
public:
    void Append(const float, const char *);
    void Append(const unsigned int, const char *);
    void Append(const Asura_String &);
    void Append(const char *, unsigned int);
    void Prepend(const Asura_String &);
    void Prepend(const char *, unsigned int);
    Asura_String SubString(unsigned int, unsigned int) const;

private:
    bool ExpandBy(int);
    void AssignFrom(const Asura_String &);
    void AssignFrom(const char *);
    char *Buffer;
    int LengthInCharacters;
    int MemoryAllocatedInBytes;

    enum { NULL_STRING_CHUNK = 0x00FFFF00 };
};

class Asura_StringUtil {
public:
    enum {
        STRIP_LEADING = 1,
        STRIP_TRAILING = 2,
        STRIP_BOTH_ENDS = 3
    };

    static bool GetBoolValue(const wchar_t *, bool *);
    static bool GetFloatValue(const wchar_t *, float *);
    static bool GetIntValue(const wchar_t *, int *, bool = false);
    static wchar_t *StripWhitespace(wchar_t *, unsigned int);
    static wchar_t *Duplicate(const wchar_t *);
    static char *Duplicate(const char *);
    static wchar_t *StripQuotes(wchar_t *);
};

unsigned int Asura_PrintfToBfr(char *szBfr, const char *szFormat, char *xArgs, unsigned int uMaxChars, bool bForceNul);
unsigned int Asura_PrintfToBfr(wchar_t *wszBfr, const wchar_t *wszFormat, char *xArgs, unsigned int uMaxChars, bool bForceNul);
unsigned int Asura_PrintfToBfr(char *szBfr, const char *szFormat, unsigned int uMaxChars, bool bForceNul, ...);
unsigned int Asura_PrintfToBfr(wchar_t *wszBfr, const wchar_t *wszFormat, unsigned int uMaxChars, bool bForceNul, ...);

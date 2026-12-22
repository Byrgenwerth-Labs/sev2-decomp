#pragma once
#include "Core/Asura_Endian.h"
// vtable: 0x01943F6C
class Asura_Stream {
public:
    enum OpenType {
        READ_DATA = 0,
        WRITE_DATA = 1
    };
    virtual bool Open(const Asura_Stream::OpenType) = 0;
    virtual unsigned int ReadData(const unsigned int, void *) = 0;
    virtual unsigned int SkipData(const unsigned int) = 0;
    virtual unsigned int WriteData(const unsigned int, const void *) = 0;













































    // match: 0x00D68380
    virtual unsigned int GetCurrentPosition() const { return 0; }
    // match: 0x00D683C0
    virtual unsigned int GetFileSize() const { return 0; }
    virtual bool Close() = 0;

    // match: 0x00D68400
    virtual bool SetCurrentPosition(unsigned int) {
        ASURA_ASSERT(false, "SetCurrentPosition not implemented for this stream type.");
        return false;
    }
    Asura_Stream &operator<<(const char *);
    // match: 0x00D67A90
    Asura_Stream &operator<<(const int iValue)
    {
        int iTemp = m_bSwapEndian ? Asura_Endian::SwapBytes(iValue) : iValue;

        WriteData(sizeof(iTemp), &iTemp);
        return *this;
    }
    // match: 0x00D67B80
    Asura_Stream &operator<<(const unsigned int uValue)
    {
        unsigned int uTemp = m_bSwapEndian ? Asura_Endian::SwapBytes(uValue) : uValue;

        WriteData(sizeof(uTemp), &uTemp);
        return *this;
    }
    Asura_Stream &operator<<(const float);
    Asura_Stream &operator<<(char *);
    Asura_Stream &operator<<(const wchar_t);





    // match: 0x00D67C70
    Asura_Stream &operator<<(const short sValue)
    {
        short sTemp = m_bSwapEndian ? Asura_Endian::SwapBytes(sValue) : sValue;

        WriteData(sizeof(sTemp), &sTemp);
        return *this;
    }
    // match: 0x00D67D60
    Asura_Stream &operator<<(const unsigned short usValue)
    {
        unsigned short usTemp = m_bSwapEndian ? Asura_Endian::SwapBytes(usValue) : usValue;

        WriteData(sizeof(usTemp), &usTemp);
        return *this;
    }
    // match: 0x00D67E50
    Asura_Stream &operator<<(const char cValue)
    {
        char cTemp = m_bSwapEndian ? Asura_Endian::SwapBytes(cValue) : cValue;

        WriteData(sizeof(cTemp), &cTemp);
        return *this;
    }
    // match: 0x00D6B270
    Asura_Stream &operator<<(const unsigned char ucValue)
    {
        unsigned char ucTemp = m_bSwapEndian ? Asura_Endian::SwapBytes(ucValue) : ucValue;

        WriteData(sizeof(ucTemp), &ucTemp);
        return *this;
    }

































    // pdbx: line 162 (IsWriting on 163 needs its annotation on 162).
    // match: 0x013F1D10
    bool IsReading() const { return m_bIsOpen && m_eOpenType == READ_DATA; }
    // match: 0x013F1F40
    bool IsWriting() const { return m_bIsOpen && m_eOpenType == WRITE_DATA; }
    // match: 0x013F1E20
    bool IsOpen() const { return m_bIsOpen; }
    void SetSwapEndian(bool);
    bool IsSetSwapEndian() const;
protected:
    bool m_bIsOpen;
    bool m_bSwapEndian;
    Asura_Stream::OpenType m_eOpenType;
private:
    Asura_Stream(const Asura_Stream &);
protected:









    // match: 0x00D68320
    Asura_Stream() : m_bIsOpen(false), m_bSwapEndian(false) {}
    // match: 0x00D68520
    virtual ~Asura_Stream() {}
private:
    Asura_Stream &operator=(const Asura_Stream &);
};
// match: 0x00CB6E50
inline Asura_Stream &Asura_Stream::operator<<(char *szText)
{
    WriteData(Asura_StringUtil::GetLength(szText), szText);
    return *this;
}
// match: 0x00CB6ED0
inline Asura_Stream &Asura_Stream::operator<<(const char *szText)
{
    WriteData(Asura_StringUtil::GetLength(szText), szText);
    return *this;
}

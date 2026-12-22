#pragma once
class Asura_String;
struct Asura_Blueprint_Reference;
class Asura_SphericalHarmonics_Order2_RGB;
class Asura_Bounding_Rectangle;
class Asura_Bounding_Box;
class Asura_AMatrix3x3;
class Asura_Matrix_3x3;
class Asura_AVector4;
class Asura_AVector3;
class Asura_Vector_3;
class Asura_Vector_2;
class Asura_RGBA;
class Asura_Euler_3;
class Asura_Quat;
class Asura_Comp_Quat_Fast;
class Asura_Comp_Quat;
class Asura_HalfFloat;
class Asura_CompressedVector3_Base;
class Asura_SaveBlock_Base;
template<typename T>
class Asura_ReadFromStream_Bitfield_Wrapper {
    friend class Asura_Chunk_Stream;
public:
    // match: 0x00B35A10
    Asura_ReadFromStream_Bitfield_Wrapper(T &xValue) : m_xValue(xValue) {}
private:
    Asura_ReadFromStream_Bitfield_Wrapper &operator=(const Asura_ReadFromStream_Bitfield_Wrapper &);
    T &m_xValue;
};
template<typename T>
class Asura_WriteToStream_Bitfield_Wrapper {
    friend class Asura_Chunk_Stream;
public:
    // match: 0x00B35A60
    Asura_WriteToStream_Bitfield_Wrapper(const T &xValue) : m_xValue(xValue) {}
    // match: 0x00B35AB0
    void Add(const T xValue, const unsigned int uNumberOfBits) {}
private:
    Asura_WriteToStream_Bitfield_Wrapper &operator=(const Asura_WriteToStream_Bitfield_Wrapper &);
    const T &m_xValue;
};
template<typename T>
class Asura_ReadFromStream_Array_Wrapper {
    friend class Asura_Chunk_Stream;
public:
    Asura_ReadFromStream_Array_Wrapper(unsigned int uCount, T *pxArray) : m_uCount(uCount), m_pxArray(pxArray) {} // match: 0x00C16F80
private:
    unsigned int m_uCount;
    T *m_pxArray;
};
template<typename T> class Asura_ReadFromStream_Enum_Wrapper; template<typename T> class Asura_WriteToStream_Enum_Wrapper; template<typename T> class Asura_WriteToStream_Array_Wrapper;
class Asura_Chunk_Stream {
public:
    enum STREAM_STATE {
        STREAM_ERROR = -1,
        STREAM_READY = 0,
        STREAM_READ_END = 1,
        STREAM_READ_ID = 2,
        STREAM_READ_HEADER = 3,
        STREAM_WRITING_CHUNK = 4
    };
    bool ReadChunk_GetNextID(char *const);
    bool ReadChunk_GetNextHeader(char *const, const int);
    bool ReadChunk_End(bool);

    void WriteChunk_Start(int, int, int);
    void WriteChunk_End();
    void WriteResourceChunk_Start(unsigned int, unsigned int, int, int, const Asura_String &);
    void WriteResourceChunk_End();
    void WritePadding(const unsigned int, const unsigned char);
    void WritePadding(const unsigned int);
    void Write2BytePadding();
    void Write2BytePadding(const unsigned char);
    void Write4BytePadding();
    void Write4BytePadding(const unsigned char);
    void WriteAsuraTerminator();
    void SkipPadding(const unsigned int);
    void Skip2BytePadding();
    void Skip4BytePadding();
    // match: 0x00BDE3A0
    // Asura_Chunk_Stream::SkipString
    void SkipString() { ReadString(static_cast<Asura_String *>(NULL)); }
    unsigned int WriteString(const Asura_String &);
    unsigned int ReadString(char *, unsigned int);
    unsigned int ReadString(Asura_String *);
    Asura_Chunk_Stream &operator>>(__int64 &);
    Asura_Chunk_Stream &operator>>(unsigned __int64 &);
    Asura_Chunk_Stream &operator>>(int &);
    Asura_Chunk_Stream &operator>>(unsigned int &);
    Asura_Chunk_Stream &operator>>(float &);
    Asura_Chunk_Stream &operator>>(short &);
    Asura_Chunk_Stream &operator>>(unsigned short &);
    Asura_Chunk_Stream &operator>>(char &);
    Asura_Chunk_Stream &operator>>(unsigned char &);
    Asura_Chunk_Stream &operator>>(signed char &);
    Asura_Chunk_Stream &operator>>(bool &);
    Asura_Chunk_Stream &operator>>(wchar_t &);
    Asura_Chunk_Stream &operator>>(Asura_CompressedVector3_Base &);
    Asura_Chunk_Stream &operator>>(Asura_HalfFloat &);
    Asura_Chunk_Stream &operator>>(Asura_Comp_Quat &);
    Asura_Chunk_Stream &operator>>(Asura_Comp_Quat_Fast &);
    Asura_Chunk_Stream &operator>>(Asura_Quat &);
    Asura_Chunk_Stream &operator>>(Asura_Euler_3 &);
    Asura_Chunk_Stream &operator>>(Asura_RGBA &);
    // addr: 0x00BE28B0
    Asura_Chunk_Stream &operator>>(Asura_String &);
    Asura_Chunk_Stream &operator>>(Asura_Vector_2 &);
    Asura_Chunk_Stream &operator>>(Asura_Vector_3 &);
    Asura_Chunk_Stream &operator>>(Asura_AVector3 &);
    Asura_Chunk_Stream &operator>>(Asura_AVector4 &);
    Asura_Chunk_Stream &operator>>(Asura_Matrix_3x3 &);
    Asura_Chunk_Stream &operator>>(Asura_AMatrix3x3 &);
    Asura_Chunk_Stream &operator>>(Asura_Bounding_Box &);
    Asura_Chunk_Stream &operator>>(Asura_Bounding_Rectangle &);
    Asura_Chunk_Stream &operator>>(Asura_SphericalHarmonics_Order2_RGB &);
    Asura_Chunk_Stream &operator>>(Asura_Blueprint_Reference &);
    Asura_Chunk_Stream &operator<<(const __int64);
    Asura_Chunk_Stream &operator<<(const unsigned __int64);
    Asura_Chunk_Stream &operator<<(const int);
    Asura_Chunk_Stream &operator<<(const unsigned int);
    Asura_Chunk_Stream &operator<<(const float);
    Asura_Chunk_Stream &operator<<(const short);
    Asura_Chunk_Stream &operator<<(const unsigned short);
    Asura_Chunk_Stream &operator<<(const char);
    Asura_Chunk_Stream &operator<<(const unsigned char);
    Asura_Chunk_Stream &operator<<(const signed char);
    Asura_Chunk_Stream &operator<<(const bool);
    Asura_Chunk_Stream &operator<<(const wchar_t);
    Asura_Chunk_Stream &operator<<(const Asura_CompressedVector3_Base &);
    Asura_Chunk_Stream &operator<<(const Asura_HalfFloat &);
    Asura_Chunk_Stream &operator<<(const Asura_Comp_Quat &);
    Asura_Chunk_Stream &operator<<(const Asura_Comp_Quat_Fast &);
    Asura_Chunk_Stream &operator<<(const Asura_Quat &);
    Asura_Chunk_Stream &operator<<(const Asura_Euler_3 &);
    Asura_Chunk_Stream &operator<<(const Asura_RGBA &);
    Asura_Chunk_Stream &operator<<(const Asura_String &);
    Asura_Chunk_Stream &operator<<(const Asura_Vector_2 &);
    Asura_Chunk_Stream &operator<<(const Asura_Vector_3 &);
    Asura_Chunk_Stream &operator<<(const Asura_AVector3 &);
    Asura_Chunk_Stream &operator<<(const Asura_AVector4 &);
    Asura_Chunk_Stream &operator<<(const Asura_Matrix_3x3 &);
    Asura_Chunk_Stream &operator<<(const Asura_AMatrix3x3 &);
    Asura_Chunk_Stream &operator<<(const Asura_Bounding_Box &);
    Asura_Chunk_Stream &operator<<(const Asura_Bounding_Rectangle &);
    Asura_Chunk_Stream &operator<<(const Asura_SphericalHarmonics_Order2_RGB &);
    Asura_Chunk_Stream &operator<<(const Asura_Blueprint_Reference &);
    // match: 0x00B35B50
    template<typename T>
    Asura_Chunk_Stream &operator<<(const Asura_WriteToStream_Bitfield_Wrapper<T> &xBitfield)
    {
        return (*this) << xBitfield.m_xValue;
    }
    // match: 0x00B35AF0
    template<typename T>
    Asura_Chunk_Stream &operator>>(Asura_ReadFromStream_Bitfield_Wrapper<T> &xBitfield)
    {
        return (*this) >> xBitfield.m_xValue;
    }
    template<typename T>
    Asura_Chunk_Stream &operator>>(Asura_ReadFromStream_Array_Wrapper<T> &xArray);
    template<typename T> Asura_Chunk_Stream &operator<<(const Asura_WriteToStream_Enum_Wrapper<T> &xEnum);
    template<typename T> Asura_Chunk_Stream &operator>>(Asura_ReadFromStream_Enum_Wrapper<T> &xEnum);
    template<typename T> Asura_Chunk_Stream &operator<<(const Asura_WriteToStream_Array_Wrapper<T> &xArray);
protected:
    STREAM_STATE m_eState;
    union {
        int m_iChunkID;
        char m_acTextID[4];
    };
    int m_iExpectedEndPosition;
    unsigned int m_uChunkStartPosition;
    int m_iChunkSize;
    unsigned int m_uResourceFileSizeOffset;
    static unsigned char s_ucPaddingValue;







public:



    // match: 0x00C15B80
    Asura_Chunk_Stream() : m_eState(STREAM_READY), m_iChunkID(0), m_iExpectedEndPosition(-1), m_uChunkStartPosition(0u), m_iChunkSize(0), m_uResourceFileSizeOffset(0u) {}

    // match: 0x00C15CC0
    virtual ~Asura_Chunk_Stream() {
        ASURA_ASSERTF(m_eState != STREAM_READ_ID && m_eState != STREAM_READ_HEADER, "Didn't finish reading current chunk (%c%c%c%c)?", m_acTextID[0], m_acTextID[1], m_acTextID[2], m_acTextID[3]);
        ASURA_ASSERTF(m_eState != STREAM_WRITING_CHUNK, "Didn't finish writing current chunk (%c%c%c%c)?", m_acTextID[0], m_acTextID[1], m_acTextID[2], m_acTextID[3]);
    }
    virtual unsigned int Read(unsigned int, void *) = 0;
    virtual unsigned int Skip(unsigned int) = 0;
    virtual unsigned int Write(unsigned int, const void *) = 0;
    virtual unsigned int Write(unsigned int, const void *, unsigned int) = 0;
    virtual int PeekInt() = 0;


    // match: 0x01242890
    unsigned int PeekUInt() { return static_cast<unsigned int>(PeekInt()); }

    // match: 0x00C15C10
    virtual int GetFileHandle() const { return -1; }
    virtual unsigned int GetPosition() const = 0;







    // match: 0x00C3C550
    bool HasReadChunkHeader() const { return m_eState == STREAM_READ_HEADER; }
};










// match: 0x00C25E90
inline void Asura_Chunk_Stream::WritePadding(const unsigned int uNumBytes) { WritePadding(uNumBytes, s_ucPaddingValue); }
// match: 0x00C71C70
inline void Asura_Chunk_Stream::Write2BytePadding() { WritePadding((2 - m_iChunkSize) & 1); }
// match: 0x00C25E20
inline void Asura_Chunk_Stream::Write4BytePadding() { WritePadding((4 - m_iChunkSize) & 3); }
// match: 0x012416F0
inline void Asura_Chunk_Stream::Write2BytePadding(const unsigned char ucPad) { WritePadding((2 - m_iChunkSize) & 1, ucPad); }
// match: 0x01241760
inline void Asura_Chunk_Stream::Write4BytePadding(const unsigned char ucPad) { WritePadding((4 - m_iChunkSize) & 3, ucPad); }


inline void Asura_Chunk_Stream::Skip2BytePadding() { SkipPadding((2 - m_iChunkSize) & 1); } // match: 0x00C719A0
inline void Asura_Chunk_Stream::Skip4BytePadding() { SkipPadding((4 - m_iChunkSize) & 3); } // match: 0x00C02D00
// vtable: 0x0192E400
class Asura_Chunk_ChunkBuffer_Stream : public Asura_Chunk_Stream {
    Asura_Chunk_ChunkBuffer_Stream(const Asura_Chunk_ChunkBuffer_Stream &);
    Asura_Chunk_ChunkBuffer_Stream();
public:
    Asura_Chunk_ChunkBuffer_Stream(const char *&);
    Asura_Chunk_ChunkBuffer_Stream(char *&);
    virtual unsigned int Read(unsigned int, void *);
    virtual unsigned int Skip(unsigned int);
    virtual unsigned int Write(unsigned int, const void *, unsigned int);
    virtual unsigned int Write(unsigned int, const void *);
    // match: 0x00C619E0
    virtual unsigned int GetPosition() const { return m_uCurrentPosition; }
    virtual int PeekInt();
private:
    char *m_pcStartOfBlock;
    char *&m_pcMovingStartOfBlock;
    unsigned int m_uCurrentPosition;
    char *m_pcPrePeekMovingStartOfBlock;
    unsigned int m_uPrePeekCurrentPosition;
    int m_iPrePeekChunkSize;
    bool m_bPeekEnabled;
    bool m_bReadOnly;
    Asura_Chunk_ChunkBuffer_Stream &operator=(const Asura_Chunk_ChunkBuffer_Stream &);
    virtual void BeginPeek();
    virtual void EndPeek();
};
















































// match: 0x00BE28B0
inline Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_String &xString) { ReadString(&xString); return *this; }
// match: 0x00BE1E60
inline Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_String &xString) { WriteString(xString); return *this; }



























































// match: 0x00C17020
template<typename T>
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_ReadFromStream_Array_Wrapper<T> &xArray)
{
    for (unsigned int u = 0; u < xArray.m_uCount; ++u)
    {
        (*this) >> xArray.m_pxArray[u];
    }
    return *this;
}






















































































































































// vtable: 0x01926150
class Asura_Chunk_File_Stream : public Asura_Chunk_Stream {
public:

    // match: 0x00C15AF0
    Asura_Chunk_File_Stream(int iFileHandle) : m_iFileHandle(iFileHandle), m_pcPeekedDataPtr(NULL), m_uPeekedBytesRemaining(0u) {}
    // match: 0x00C15E60
    virtual ~Asura_Chunk_File_Stream() {}

    // match: 0x00C15EC0
    virtual int GetFileHandle() const { return m_iFileHandle; }
    virtual unsigned int Read(unsigned int, void *);
    virtual unsigned int Skip(unsigned int);
    virtual unsigned int Write(unsigned int, const void *);
    virtual unsigned int Write(unsigned int, const void *, unsigned int);
    virtual unsigned int GetPosition() const;
    virtual int PeekInt();
private:
    int m_iFileHandle;
    char m_acPeekedBytes[4];
    char *m_pcPeekedDataPtr;
    unsigned int m_uPeekedBytesRemaining;
};












// vtable: 0x019263D0
class Asura_Chunk_SaveBlock_Stream : public Asura_Chunk_Stream {
public:
    Asura_Chunk_SaveBlock_Stream(Asura_SaveBlock_Base *);
    // match: 0x00C16B00
    virtual ~Asura_Chunk_SaveBlock_Stream() {}

    virtual unsigned int Read(unsigned int, void *);
    virtual unsigned int Skip(unsigned int);
    virtual unsigned int Write(unsigned int, const void *);
    virtual unsigned int Write(unsigned int, const void *, unsigned int);
    virtual unsigned int GetPosition() const;


    // match: 0x00C16B60
    virtual int PeekInt() { ASURA_ASSERT(false, "CHUNK ERROR: Asura_Chunk_SaveBlock_Stream::PeekInt - Peeking not allowed on SaveBlock Streams"); return 0; }

private:
    Asura_SaveBlock_Base *m_pxSaveBlock;
};
// vtable: 0x0192E028
class Asura_Chunk_SaveBlockReader_Stream : public Asura_Chunk_Stream {
public:
    Asura_Chunk_SaveBlockReader_Stream(const Asura_SaveBlock_Base *);





    // match: 0x00C606C0
    virtual ~Asura_Chunk_SaveBlockReader_Stream() {}
    virtual unsigned int Read(unsigned int, void *);
    virtual unsigned int Skip(unsigned int);
    virtual unsigned int Write(unsigned int, const void *, unsigned int);
    virtual unsigned int Write(unsigned int, const void *);
    virtual unsigned int GetPosition() const;
    virtual int PeekInt();
private:
    /* 0x001C */ const Asura_SaveBlock_Base *m_pxSaveBlock;
    /* 0x0020 */ char m_acPeekedBytes[4];
    /* 0x0024 */ char *m_pcPeekedDataPtr;
    /* 0x0028 */ unsigned int m_uPeekedBytesRemaining;
};
// vtable: 0x019286E0
class Asura_Chunk_Memory_Stream : public Asura_Chunk_Stream {
    Asura_Chunk_Memory_Stream(const Asura_Chunk_Memory_Stream &);
public:
    virtual unsigned int Read(unsigned int, void *);
    virtual unsigned int Skip(unsigned int);
    virtual unsigned int Write(unsigned int, const void *, unsigned int);
    virtual unsigned int Write(unsigned int, const void *);
    virtual unsigned int GetPosition() const;
    virtual int PeekInt();
    void SetPosition(unsigned int);
    const void *GetAddress() const;


    void *GetEndAddress();
    // match: 0x00E031E0
    unsigned int GetMemorySize() const { return m_uSizeOfBlock; }
    unsigned char *TakeOwnershipOfMemory();
    // match: 0x00C72B30
    Asura_Chunk_Memory_Stream(const unsigned int uInitialSizeOfBlock, const bool bAllowResize) {

        m_pucStartOfBlock = new unsigned char[uInitialSizeOfBlock];
        m_uCurrentPosition = 0;
        m_uSizeOfBlock = uInitialSizeOfBlock;
        m_uPrePeekCurrentPosition = 0;
        m_iPrePeekChunkSize = 0;
        m_bPeekEnabled = false;
        m_bReadOnly = false;
        m_bOwnsBuffer = true;
        m_bCanResize = bAllowResize;
    }
    // match: 0x00C67620
    Asura_Chunk_Memory_Stream(const unsigned int uSizeOfBlock, void *pStartOfBlock) {

        m_pucStartOfBlock = static_cast<unsigned char *>(pStartOfBlock);
        m_uCurrentPosition = 0;
        m_uSizeOfBlock = uSizeOfBlock;
        m_uPrePeekCurrentPosition = 0;
        m_iPrePeekChunkSize = 0;
        m_bPeekEnabled = false;
        m_bReadOnly = false;
        m_bOwnsBuffer = false;
        m_bCanResize = false;
    }

    // match: 0x00C26AF0
    Asura_Chunk_Memory_Stream(const unsigned int uSizeOfBlock, const void *pStartOfBlock) {

        m_pucStartOfBlock = static_cast<unsigned char *>(const_cast<void *>(pStartOfBlock));
        m_uCurrentPosition = 0;
        m_uSizeOfBlock = uSizeOfBlock;
        m_uPrePeekCurrentPosition = 0;
        m_iPrePeekChunkSize = 0;
        m_bPeekEnabled = false;
        m_bReadOnly = true;
        m_bOwnsBuffer = false;
        m_bCanResize = false;
    }

    // match: 0x00C26BB0
    virtual ~Asura_Chunk_Memory_Stream()
    {

        if (m_bOwnsBuffer && !m_bReadOnly) {

            delete[] m_pucStartOfBlock;
        }
    }








    // match: 0x00C67B40
    void *GetAddress() { return m_pucStartOfBlock + m_uCurrentPosition; }
    const void *GetStartAddress() const;
    // match: 0x00DBA220
    void *GetStartAddress() { return m_pucStartOfBlock; }
    const void *GetEndAddress() const;
private:
    void BeginPeek();
    void EndPeek();
    void GrowBuffer(unsigned int);
    /* 0x001C */ unsigned char *m_pucStartOfBlock;
    /* 0x0020 */ unsigned int m_uCurrentPosition;
    /* 0x0024 */ unsigned int m_uSizeOfBlock;
    /* 0x0028 */ unsigned int m_uPrePeekCurrentPosition;
    /* 0x002C */ int m_iPrePeekChunkSize;
    /* 0x0030 */ bool m_bPeekEnabled;
    /* 0x0031 */ bool m_bReadOnly;
    /* 0x0032 */ bool m_bOwnsBuffer;
    /* 0x0033 */ bool m_bCanResize;
    Asura_Chunk_Memory_Stream &operator=(const Asura_Chunk_Memory_Stream &);
};


























































































// vtable: 0x019306BC
class Asura_Chunk_Dummy_Stream : public Asura_Chunk_Stream {
public:
    // match: 0x00C72C20
    Asura_Chunk_Dummy_Stream() : m_uCurrentPosition(0), m_bPeekEnabled(false), m_uPrePeekCurrentPosition(0) {

    }
    // match: 0x00C72CA0
    virtual ~Asura_Chunk_Dummy_Stream() {}
    // match: 0x00C72D00
    virtual unsigned int Read(unsigned int uNumberOfBytes, void *pData) { m_uCurrentPosition += uNumberOfBytes; m_iChunkSize += uNumberOfBytes; return uNumberOfBytes; }
    // match: 0x00C72D60
    virtual unsigned int Skip(unsigned int uNumberOfBytes) { m_uCurrentPosition += uNumberOfBytes; m_iChunkSize += uNumberOfBytes; return uNumberOfBytes; }
    // match: 0x00C72DC0
    virtual unsigned int Write(unsigned int uNumberOfBytes, const void *pData) { m_uCurrentPosition += uNumberOfBytes; m_iChunkSize += uNumberOfBytes; return uNumberOfBytes; }
    // match: 0x00C72E20
    virtual unsigned int Write(unsigned int uNumberOfBytes, const void *pData, unsigned int iPosition) { return uNumberOfBytes; }
    // match: 0x00C72E60
    virtual unsigned int GetPosition() const { return m_uCurrentPosition; }
    virtual int PeekInt();
private:
    /* 0x001C */ unsigned int m_uCurrentPosition;
    /* 0x0020 */ bool m_bPeekEnabled;
    /* 0x0024 */ unsigned int m_uPrePeekCurrentPosition;
    Asura_Chunk_Dummy_Stream(const Asura_Chunk_Dummy_Stream &);
    Asura_Chunk_Dummy_Stream &operator=(const Asura_Chunk_Dummy_Stream &);






    // match: 0x00C624A0
    void BeginPeek()
    {
        ASURA_ASSERT(!m_bPeekEnabled, "peek already enabled");
        m_bPeekEnabled = true;
        m_uPrePeekCurrentPosition = m_uCurrentPosition;
    }
    // match: 0x00C62560
    void EndPeek() {
        ASURA_ASSERT(m_bPeekEnabled, "peek was not already enabled");
        m_bPeekEnabled = false;
        m_uCurrentPosition = m_uPrePeekCurrentPosition;
    }
};












template<unsigned int uMinVersion>
class Asura_Chunk_Stream_MinVersionHelper {
public:
    // match: 0x00BE2A90
    static bool IsVersionGuaranteed(unsigned int uVersionChanged) { return uMinVersion >= uVersionChanged; }
    // match: 0x00BE21E0
    static bool IsVersionSupported(unsigned int uVersionRead) { return uVersionRead >= uMinVersion; }
};
template<>
class Asura_Chunk_Stream_MinVersionHelper<0> {
public:


    // match: 0x00B36E80
    static bool IsVersionGuaranteed(unsigned int uVersionChanged) { return false; }
    // match: 0x00B36CF0
    static bool IsVersionSupported(unsigned int uVersionRead) { return true; }
};









template<unsigned int uMinVersion>
class Asura_Chunk_Stream_ReadHelper {
    typedef Asura_Chunk_Stream_MinVersionHelper<uMinVersion> VersionHelper;
public:
    // match: 0x00BE1F90
    Asura_Chunk_Stream_ReadHelper(Asura_Chunk_Stream &xStream) : m_xStream(xStream), m_uReadVersion(0), m_uMaskedVersion(0) {}






    // match: 0x00BE1FF0
    bool SetAndCheckVersion(unsigned int uVersion, unsigned int uMaxVersion, unsigned int uVersionMask = 0xFFFFFFFF)
    {
        m_uReadVersion = uVersion;
        m_uMaskedVersion = uVersion & uVersionMask;
        return CheckVersion(uMaxVersion);
    }


    // match: 0x00C17ED0
    bool ReadAndCheckVersion(unsigned int uMaxVersion, unsigned int uVersionMask = 0xFFFFFFFF)
    {
        unsigned int uVersion;
        m_xStream >> uVersion;
        return SetAndCheckVersion(uVersion, uMaxVersion, uVersionMask);
    }
    // match: 0x00CDF8C0
    unsigned int GetVersion() const { return m_uReadVersion; }

    // match: 0x00BEE730
    template<typename T>
    bool Read(unsigned int uVersionIntroduced, T &xValue)
    {

        if (VersionHelper::IsVersionGuaranteed(uVersionIntroduced) || m_uMaskedVersion >= uVersionIntroduced) {
            m_xStream >> xValue;
            return true;
        }
        return false;
    }
    // match: 0x00C33AB0
    template<typename T>
    bool ReadArray(unsigned int uVersionIntroduced, unsigned int uValueCount, T *pxValues)
    {
        if (VersionHelper::IsVersionGuaranteed(uVersionIntroduced) || m_uMaskedVersion >= uVersionIntroduced) {
            Asura_ReadFromStream_Array_Wrapper<T> xArrayWrapper(uValueCount, pxValues);
            m_xStream >> xArrayWrapper;
            return true;
        }
        return false;
    }










    // match: 0x00BDEB70
    template<typename T>
    bool Read(unsigned int uVersionIntroduced, T &xValue, T xDefaultValue)
    {
        const bool bSuccess = Read(uVersionIntroduced, xValue);
        if (!bSuccess) {
            xValue = xDefaultValue;
        }
        return bSuccess;
    }




    // match: 0x00D22C10
    bool Skip(unsigned int uVersionIntroduced, unsigned int uBytesToSkip)
    {
        if (Asura_Chunk_Stream_MinVersionHelper<uMinVersion>::IsVersionGuaranteed(uVersionIntroduced) || m_uMaskedVersion >= uVersionIntroduced) {
            m_xStream.Skip(uBytesToSkip);
            return true;
        }
        return false;
    }



    // match: 0x00C816B0
    bool SkipString(unsigned int uVersionIntroduced)
    {
        if (Asura_Chunk_Stream_MinVersionHelper<uMinVersion>::IsVersionGuaranteed(uVersionIntroduced) || m_uMaskedVersion >= uVersionIntroduced) {

            m_xStream.SkipString();
            return true;
        }
        return false;
    }


    // match: 0x00CDF900
    bool ReadRaw(unsigned int uVersionIntroduced, unsigned int uNumBytes, void *pDest)
    {
        if (VersionHelper::IsVersionGuaranteed(uVersionIntroduced) || m_uMaskedVersion >= uVersionIntroduced) {

            m_xStream.Read(uNumBytes, pDest);
            return true;
        }
        return false;
    }

    // match: 0x00C18BA0
    template<typename T>
    bool ReadOld(unsigned int uVersionIntroduced, unsigned int uVersionRemoved, T &xValue)
    {
        const bool bInRange = (uVersionIntroduced <= m_uMaskedVersion && m_uMaskedVersion < uVersionRemoved);
        if (!VersionHelper::IsVersionGuaranteed(uVersionRemoved) && bInRange) {
            m_xStream >> xValue;
            return true;
        }
        return false;
    }
    // match: 0x00C670A0
    template<typename T>
    bool ReadOldArray(unsigned int uVersionIntroduced, unsigned int uVersionRemoved, unsigned int uValueCount, T *pxValues)
    {
        const bool bInRange = (uVersionIntroduced <= m_uMaskedVersion && m_uMaskedVersion < uVersionRemoved);
        if (VersionHelper::IsVersionGuaranteed(uVersionIntroduced) || bInRange) {
            Asura_ReadFromStream_Array_Wrapper<T> xArrayWrapper(uValueCount, pxValues);
            m_xStream >> xArrayWrapper;
            return true;
        }
        return false;
    }




    // match: 0x00C24820
    bool SkipOld(unsigned int uVersionIntroduced, unsigned int uVersionRemoved, unsigned int uBytesToSkip)
    {
        const bool bInRange = (uVersionIntroduced <= m_uMaskedVersion && m_uMaskedVersion < uVersionRemoved);
        if (!VersionHelper::IsVersionGuaranteed(uVersionRemoved) && bInRange) {
            m_xStream.Skip(uBytesToSkip);
            return true;
        }
        return false;
    }

protected:
    // match: 0x00BE2060
    bool CheckVersion(unsigned int uMaxVersion) const
    {
        if (!VersionHelper::IsVersionSupported(m_uReadVersion)) {

            ASURA_ASSERTF(0, "This chunk version (%d) is no longer supported outside tools", m_uReadVersion);
            return false;
        }
        const bool bKnownVersion = m_uReadVersion <= uMaxVersion;
        ASURA_ASSERTF(bKnownVersion, "Unknown chunk version (%d), max version recognised is %d", m_uReadVersion, uMaxVersion);
        return bKnownVersion;
    }
    Asura_Chunk_Stream &m_xStream;
    unsigned int m_uReadVersion;
    unsigned int m_uMaskedVersion;
};
template<typename T>
class Asura_ReadFromStream_Enum_Wrapper {
    friend class Asura_Chunk_Stream;
public:
    // match: 0x00F777E0
    Asura_ReadFromStream_Enum_Wrapper(T &xValue) : m_xValue(xValue) {}
private:
    Asura_ReadFromStream_Enum_Wrapper &operator=(const Asura_ReadFromStream_Enum_Wrapper &);
    T &m_xValue;
};
template<typename T>
class Asura_WriteToStream_Enum_Wrapper {
    friend class Asura_Chunk_Stream;
public:
    // match: 0x01218BA0
    Asura_WriteToStream_Enum_Wrapper(const T &xValue) : m_xValue(xValue) {}
private:
    Asura_WriteToStream_Enum_Wrapper &operator=(const Asura_WriteToStream_Enum_Wrapper &);
    const T &m_xValue;
};
template<typename T>
class Asura_WriteToStream_Array_Wrapper {
    friend class Asura_Chunk_Stream;
public:
    // match: 0x00C62620
    Asura_WriteToStream_Array_Wrapper(unsigned int uCount, const T *pxArray) : m_uCount(uCount), m_pxArray(pxArray) {}
private:
    unsigned int m_uCount;
    const T *m_pxArray;
};
// match: 0x01218C90
template<typename T>
inline Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_WriteToStream_Enum_Wrapper<T> &xEnum)
{
    int iValue = static_cast<int>(xEnum.m_xValue);
    return (*this) << iValue;
}
// match: 0x00F78DF0
template<typename T>
inline Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_ReadFromStream_Enum_Wrapper<T> &xEnum)
{
    int iValue;
    (*this) >> iValue;
    xEnum.m_xValue = static_cast<T>(iValue);
    return *this;
}
// match: 0x00C626B0
template<typename T>
inline Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_WriteToStream_Array_Wrapper<T> &xArray)
{
    for (unsigned int u = 0; u < xArray.m_uCount; ++u) {
        (*this) << xArray.m_pxArray[u];
    }
    return *this;
}

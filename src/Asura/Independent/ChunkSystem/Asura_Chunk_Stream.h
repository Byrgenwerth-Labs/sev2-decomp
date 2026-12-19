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

    // addr: 0x00C15B80
    Asura_Chunk_Stream();
    // addr: 0x00C15CC0
    virtual ~Asura_Chunk_Stream();

    virtual unsigned int Read(unsigned int, void *) = 0;
    virtual unsigned int Skip(unsigned int) = 0;
    virtual unsigned int Write(unsigned int, const void *) = 0;
    virtual unsigned int Write(unsigned int, const void *, unsigned int) = 0;
    virtual int PeekInt() = 0;
    unsigned int PeekUInt();
    virtual int GetFileHandle() const;

    bool ReadChunk_GetNextID(char *const);
    bool ReadChunk_GetNextHeader(char *const, const int);
    bool ReadChunk_End(bool);
    bool HasReadChunkHeader() const;
    virtual unsigned int GetPosition() const = 0;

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
    void SkipString();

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
};

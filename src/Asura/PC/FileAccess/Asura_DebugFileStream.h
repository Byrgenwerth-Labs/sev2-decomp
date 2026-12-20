#pragma once

#include "Core/Asura_Stream.h"

// vtable: 0x01943F40
class Asura_DebugFileStream : public Asura_Stream {
    Asura_DebugFileStream(const Asura_DebugFileStream &);
public:
    Asura_DebugFileStream();
    virtual ~Asura_DebugFileStream();
    virtual bool Open(const Asura_Stream::OpenType);
    bool Open(const char *, const Asura_Stream::OpenType, const bool);
    bool OpenForReading(const char *, const bool);
    bool OpenForWriting(const char *, const bool);
    virtual unsigned int ReadData(const unsigned int, void *);
    virtual unsigned int SkipData(const unsigned int);
    virtual unsigned int WriteData(const unsigned int, const void *);
    virtual unsigned int GetCurrentPosition() const;
    virtual unsigned int GetFileSize() const;
    virtual bool SetCurrentPosition(unsigned int);
    virtual bool Close();
private:
    Asura_String m_xFilename;
    void *m_xFileHandle;
    Asura_DebugFileStream &operator=(const Asura_DebugFileStream &);
};

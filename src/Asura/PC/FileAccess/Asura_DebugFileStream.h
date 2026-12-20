#pragma once

#include "Core/Asura_Stream.h"

// vtable: 0x01943F40
class Asura_DebugFileStream : public Asura_Stream {
    Asura_DebugFileStream(const Asura_DebugFileStream &);
public:































    // match: 0x00D682A0
    Asura_DebugFileStream() : m_xFileHandle(INVALID_HANDLE_VALUE) {}
    // match: 0x00D68560
    virtual ~Asura_DebugFileStream() { if (m_bIsOpen) Close(); }
    virtual bool Open(const Asura_Stream::OpenType);
    bool Open(const char *, const Asura_Stream::OpenType, const bool);
    // match: 0x00D69190
    bool OpenForReading(const char *szFilename, const bool bBinary) { return Open(szFilename, READ_DATA, bBinary); }
    // match: 0x00D685E0
    bool OpenForWriting(const char *szFilename, const bool bBinary) { return Open(szFilename, WRITE_DATA, bBinary); }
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

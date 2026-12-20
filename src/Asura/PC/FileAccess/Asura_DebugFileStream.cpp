#include "FileAccess/Asura_DebugFileStream.h"



























































// match: 0x013F18C0
// stop: MATCH? repeated ucIgnore statics (tool gap)
bool Asura_DebugFileStream::Open(Asura_Stream::OpenType eOpenType)
{
    const char *szFilename = m_xFilename.GetString();




    if (m_bIsOpen) {



        ASURA_ASSERTF(!m_bIsOpen, "\"%s\" has already been opened.", szFilename);
        return false;


    } else {



        switch (eOpenType) {
        case READ_DATA: {








            m_xFileHandle = CreateFileA(szFilename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
            break;
        }
        case WRITE_DATA: {








            m_xFileHandle = CreateFileA(szFilename, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
            break;
        }
        default: {


            ASURA_ASSERTF(false, "Unexpected \"Asura_DebugFileStream\" open type specified for \"%s\".", szFilename);
        }
        }





        m_eOpenType = eOpenType;
        m_bIsOpen = m_xFileHandle != INVALID_HANDLE_VALUE;




        return m_bIsOpen;
    }
}


















// match: 0x013F1AF0
bool Asura_DebugFileStream::Open(const char *szFilename, Asura_Stream::OpenType eOpenType, const bool bUseFullPath)
{


    if (m_bIsOpen) {



        ASURA_ASSERTF(!m_bIsOpen, "Cannot open \"%s\" - \"%s\" is already open.", szFilename, m_xFilename.GetString());
        return false;


    } else {



        if (bUseFullPath) {



            m_xFilename = szFilename;



        } else {



            m_xFilename = szFilename;
        }




        return Open(eOpenType);
    }
}



















// match: 0x013F1C30
unsigned int Asura_DebugFileStream::ReadData(const unsigned int uNumberOfBytes, void *pData)
{


    if (IsReading()) {

        DWORD dwNumBytesRead;




        ReadFile(m_xFileHandle, pData, uNumberOfBytes, &dwNumBytesRead, NULL);




        return dwNumBytesRead;


    } else {



        return 0;
    }
}


















// match: 0x013F1D80
unsigned int Asura_DebugFileStream::SkipData(const unsigned int uNumberOfBytes)
{


    if (IsOpen()) {

        DWORD dwResult = SetFilePointer(m_xFileHandle, uNumberOfBytes, NULL, FILE_CURRENT);



        if (dwResult == INVALID_SET_FILE_POINTER) {

            return 0;

        } else {

            return uNumberOfBytes;
        }


    } else {



        return 0;
    }
}



















// match: 0x013F1E60
unsigned int Asura_DebugFileStream::WriteData(const unsigned int uNumberOfBytes, const void *pData)
{


    if (IsWriting()) {

        DWORD dwNumBytesWritten;




        WriteFile(m_xFileHandle, pData, uNumberOfBytes, &dwNumBytesWritten, NULL);




        return dwNumBytesWritten;


    } else {



        return 0;
    }
}













// match: 0x013F1FB0
unsigned int Asura_DebugFileStream::GetCurrentPosition() const
{


    if (m_bIsOpen) {

        DWORD dwCurrentPosition = SetFilePointer(m_xFileHandle, 0, NULL, FILE_CURRENT);




        return dwCurrentPosition;


    } else {



        ASURA_ASSERT(m_bIsOpen, "Cannot get the current position of a file which is not open.");
        return 0;
    }
}













// match: 0x013F20A0
unsigned int Asura_DebugFileStream::GetFileSize() const
{


    if (m_bIsOpen) {

        DWORD dwCurrentPosition = SetFilePointer(m_xFileHandle, 0, NULL, FILE_CURRENT);




        DWORD dwSize = SetFilePointer(m_xFileHandle, 0, NULL, FILE_END);

        SetFilePointer(m_xFileHandle, dwCurrentPosition, NULL, FILE_BEGIN);




        return dwSize;


    } else {



        ASURA_ASSERT(m_bIsOpen, "Cannot get the size of a file which is not open.");
        return 0;
    }
}















// match: 0x013F21E0
bool Asura_DebugFileStream::SetCurrentPosition(unsigned int uNumberOfBytes)
{


    if (IsOpen()) {

        DWORD dwResult = SetFilePointer(m_xFileHandle, uNumberOfBytes, NULL, FILE_BEGIN);
        if (dwResult != INVALID_SET_FILE_POINTER) {



            return true;


        } else {



            return false;
        }


    } else {



        return false;
    }
}













// match: 0x013F2280
bool Asura_DebugFileStream::Close()
{


    if (m_bIsOpen) {



        CloseHandle(m_xFileHandle);




        m_xFileHandle = INVALID_HANDLE_VALUE;
        m_bIsOpen = false;




        return true;


    } else {



        return false;
    }
}

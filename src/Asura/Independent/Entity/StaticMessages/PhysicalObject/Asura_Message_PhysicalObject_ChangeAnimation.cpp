#include "Entity/StaticMessages/PhysicalObject/Asura_Message_PhysicalObject_ChangeAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"










































// match: 0x00F552E0
// Asura_Message_PhysicalObject_ChangeAnimation::Initialise
void Asura_Message_PhysicalObject_ChangeAnimation::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uAnimID = 0u;
    m_uAnimFileID = 0u;
    m_iFlags = 9;
    m_fTweenDuration = 0.2f;
    m_uUseStartTime = 0u;
    m_fStartTime = 0.0f;
    m_uUseEndTime = 0u;
    m_fEndTime = 1.0f;
}







// match: 0x00F55390
// Asura_Message_PhysicalObject_ChangeAnimation::ConvertOldAnimFlags
int Asura_Message_PhysicalObject_ChangeAnimation::ConvertOldAnimFlags(int iOldFlags)
{
    int iFlagsToReturn = 9;

    if (iOldFlags & 0x1) iFlagsToReturn |= 0x10000;
    if (iOldFlags & 0x4) iFlagsToReturn |= 0x20000;
    if (iOldFlags & 0x400) iFlagsToReturn |= 0x40000;

    return iFlagsToReturn;
}
// match: 0x00F55420
// Asura_Message_PhysicalObject_ChangeAnimation::ReadFromChunkStream
void Asura_Message_PhysicalObject_ChangeAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 0)
    {
        xStream >> m_uAnimID;
        xStream >> m_uAnimFileID;
        int iOldAnimFlags;
        xStream >> iOldAnimFlags;
        if (iOldAnimFlags & 0x40000000) m_uUseStartTime = 1;
        if (iOldAnimFlags & 0x80000000) m_uUseEndTime = 1;
        m_iFlags = ConvertOldAnimFlags(iOldAnimFlags);
        xStream >> m_fTweenDuration;
        xStream >> m_fStartTime;
        xStream >> m_fEndTime;
    }
    else if (uVersion <= CURRENT_VERSION)
    {
        xStream >> m_uAnimID;
        xStream >> m_uAnimFileID;
        xStream >> m_iFlags;
        xStream >> m_fTweenDuration;
        xStream >> m_uUseStartTime;
        xStream >> m_fStartTime;
        xStream >> m_uUseEndTime;
        xStream >> m_fEndTime;
    }
    m_uUseStartTime &= 1;
    m_uUseEndTime &= 1;
}

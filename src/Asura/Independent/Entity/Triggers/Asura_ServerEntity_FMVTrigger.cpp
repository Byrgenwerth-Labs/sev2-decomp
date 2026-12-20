#include "Entity/Triggers/Asura_ServerEntity_FMVTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FMV/Asura_FMV.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Entity/Asura_Entity_Classification.h"




















// match: 0x00E804C0
Asura_ServerEntity_FMVTrigger::Asura_ServerEntity_FMVTrigger(unsigned short usClassification)
    : Asura_ServerEntity_Trigger(usClassification, true), m_iRenderStyle(1), m_ucSecondsBeforeSkipAllowed(2), m_bPlayAtStart(false), m_bHasBeenTriggered(false), m_bLoop(false)
{
    SetNeverUpdates(true);
}





// match: 0x00E80650
Asura_ServerEntity_FMVTrigger::Asura_ServerEntity_FMVTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid), m_iRenderStyle(1), m_ucSecondsBeforeSkipAllowed(2), m_bPlayAtStart(false), m_bHasBeenTriggered(false), m_bLoop(false)
{
    SetNeverUpdates(true);
}
// match: 0x00E80710
Asura_Entity *Asura_ServerEntity_FMVTrigger::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_FMVTrigger(28, uGuid);
}
// match: 0x00E807C0
void Asura_ServerEntity_FMVTrigger::OnTrigger()
{
    if (!m_xFMVName.IsBlank())
    {
        Asura_Message *pxMsg = Asura_Network::CreateMessage(212, sizeof(Asura_Message_Play_Fullscreen_FMV), 0, NULL);

        if (pxMsg != NULL)
        {
            Asura_Message_Play_Fullscreen_FMV *pxData = static_cast<Asura_Message_Play_Fullscreen_FMV *>(pxMsg->GetData());



            ASURA_ASSERT(static_cast< u_int >( m_xFMVName.GetLength() ) < ( Asura_Message_Play_Fullscreen_FMV::uMAX_FMV_FILENAME - 1 ), "FMV filename is too long for FMV trigger entity, shorten the name or increase Asura_Message_Play_Fullscreen_FMV::uMAX_FMV_FILENAME");

            Asura_StringUtil::Copy(pxData->m_szFMVName, m_xFMVName.GetString(), Asura_Message_Play_Fullscreen_FMV::uMAX_FMV_FILENAME);
            pxData->m_ucRenderStyle = static_cast<unsigned char>(m_iRenderStyle);
            pxData->m_ucSecondsBeforeSkipAllowed = m_ucSecondsBeforeSkipAllowed;
            pxData->m_bLoop = m_bLoop;

            pxMsg->To = 8u;
            pxMsg->From = GetGuid();

            Asura_Network::Send(pxMsg, true, true);
        }
    }

    Asura_ServerEntity_Trigger::OnTrigger();
}
// match: 0x00E80950
void Asura_ServerEntity_FMVTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Trigger::WriteToChunkStream(xStream);
    int iVersion = iCHUNK_VERSION;
    xStream << iVersion;

    xStream << m_xFMVName;
    xStream << m_iRenderStyle;
    xStream << m_ucSecondsBeforeSkipAllowed;
    xStream << m_bPlayAtStart;
    xStream << m_bHasBeenTriggered;
    xStream << m_bLoop;
}


// match: 0x00E80A40
// stop: 1-byte DIFF in RTC descriptor anonymous union name ($S1 vs $S4; TU-wide VC9 $S counter from header set; all code and relocations identical)
void Asura_ServerEntity_FMVTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Trigger::ReadFromChunkStream(xStream);

    int iVersion = 0;
    xStream >> iVersion;


    ASURA_ASSERT(iVersion <= iCHUNK_VERSION, "Unknown chunk version (need new code?)");
    if (iVersion == 0) {
        union {
            unsigned int uOldFlags;
            struct {
                unsigned int bPC : 1;
                unsigned int bPS2 : 1;
                unsigned int bXBox : 1;
                unsigned int bGC : 1;
                unsigned int bPSP : 1;
                unsigned int bPS3 : 1;
                unsigned int bXBox360 : 1;
                unsigned int bWii : 1;
                unsigned int bPlayAtStart : 1;
                unsigned int bHasBeenTriggered : 1;
            } xFlags;
        };

        xStream >> uOldFlags;
        xStream >> m_xFMVName;

        m_bPlayAtStart = static_cast<bool>(xFlags.bPlayAtStart);
    } else if (iVersion == 1) {
        xStream >> m_xFMVName;
        xStream >> m_iRenderStyle;
        xStream >> m_ucSecondsBeforeSkipAllowed;
        xStream >> m_bPlayAtStart;
        xStream >> m_bLoop;
    } else if (iVersion == 2) {
        xStream >> m_xFMVName;
        xStream >> m_iRenderStyle;
        xStream >> m_ucSecondsBeforeSkipAllowed;
        xStream >> m_bPlayAtStart;
        xStream >> m_bHasBeenTriggered;
        xStream >> m_bLoop;
    }
    if (m_bPlayAtStart) {
        SetNeverUpdates(false);
    }
}









// match: 0x00E80CA0
void Asura_ServerEntity_FMVTrigger::Update()
{
    if (IsDestroyed()) {
        return;
    }
    if (IsActive() && m_bPlayAtStart && !m_bHasBeenTriggered) {
        OnTrigger();
        m_bHasBeenTriggered = true;

        SetNeverUpdates(true);
    }

    Asura_ServerEntity_Trigger::Update();
}






// match: 0x00E80D70
bool Asura_ServerEntity_FMVTrigger::ShouldTrigger()
{
    return false;
}
// match: 0x00E80DB0
bool Asura_ServerEntity_FMVTrigger::IsTriggered() const
{
    return m_bHasBeenTriggered != 0;
}

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A2E6B0
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertElementBaseStyleFlags[4] = {
    { Asura_GUIMenu_Element_Base::ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_WIDTH_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_WIDTH },
    { Asura_GUIMenu_Element_Base::ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_HEIGHT_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_FLAG_HEIGHT },
    { Asura_GUIMenu_Element_Base::ASURA_GUIMENU_ELEMENT_BASE_LOCAL_FLAG_CLIP_TO_PARENT_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_ELEMENT_BASE_STYLE_FLAG_CLIP_TO_PARENT },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};







































// match: 0x00F81670
Asura_GUIMenu_Element_Base::Asura_GUIMenu_Element_Base()
    : m_uStateOverride(0)
    , m_bClipToParent(false)
{
    m_uFlags = 1087;
}

// match: 0x00F81770
Asura_GUIMenu_Element_Base::~Asura_GUIMenu_Element_Base()
{
}

// match: 0x00F817D0
void Asura_GUIMenu_Element_Base::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Root::Copy(pxSource);
    const Asura_GUIMenu_Element_Base *pxSourceBase = static_cast<const Asura_GUIMenu_Element_Base *>(pxSource);

    m_bClipToParent = pxSourceBase->m_bClipToParent;
}

// match: 0x00F81850
void Asura_GUIMenu_Element_Base::Initialise()
{
    Asura_GUIMenu_Root::Initialise();
    m_uStateOverride = 0;
    m_bClipToParent = false;
}

// match: 0x00F81920
void Asura_GUIMenu_Element_Base::Update(float fElapsedTime)
{
    Asura_GUIMenu_Root::Update(fElapsedTime);
}

// match: 0x00F81980
void Asura_GUIMenu_Element_Base::Render(unsigned int uState)
{
    if (IsRenderingDisabled()) {

        return;
    }

    Render(uState | m_uStateOverride, GetScaledWorldBounds());
}

// match: 0x00F81A30
bool Asura_GUIMenu_Element_Base::Whisper(const Asura_Message_GUIMenu_Notify *pxNotify)
{
    bool bProcessed = false;

    HandleMessage(pxNotify);

    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; ++u) {

        bProcessed = m_ppxContainerParts[u]->Whisper(pxNotify);
        if (bProcessed == true) {

            break;
        }
    }

    return bProcessed;
}

// match: 0x00F81B20
bool Asura_GUIMenu_Element_Base::HandleMessage(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    bool bRet = false;
    unsigned int uMessageType = pxMessage->uActionType & 0xFFFF;

    switch (uMessageType) {

    case 7:
        bRet = OnInit(pxMessage);
        break;

    case 8:
        bRet = OnDeInit(pxMessage);
        break;
    }

    return bRet;
}






























// match: 0x00F81C00
void Asura_GUIMenu_Element_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Root::ReadFromChunkStream(xStream, pxParentObject, static_cast<unsigned int>(-1));

    unsigned int uLocalChunkVersion = ReadVersionNumber(xStream);
    if (CheckVersionNumber(uLocalChunkVersion, ASURA_GUIMENU_CHUNK_TYPE_ELEMENT_BASE, xStream.GetFileHandle()) == true) {

        if (uLocalChunkVersion < 4) {

            Asura_Vector_2 xDims;
            xStream >> xDims.x;
            xStream >> xDims.y;

            m_xUnscaledLocalBounds.MaxX = xDims.x + m_xUnscaledLocalBounds.MinX;
            m_xUnscaledLocalBounds.MaxY = xDims.y + m_xUnscaledLocalBounds.MinY;
        }

        if (uLocalChunkVersion >= 1) {

            if (uLocalChunkVersion < 3) {

                unsigned char ucScalingFlags = 0;
                xStream >> ucScalingFlags;

                if (uLocalChunkVersion < 2) {

                    if (ucScalingFlags & 1) {

                        ucScalingFlags = 9;
                    }
                }

                SetScalingFlags(ucScalingFlags);

                if (ucScalingFlags && pxParentObject->GetType() != 1) {

                    pxParentObject->SetScalingFlags(9);
                }

                float fRedundentValue = 0.0f;
                xStream >> fRedundentValue;
                xStream >> fRedundentValue;
            }
        }

        if (uLocalChunkVersion >= 5) {

            xStream >> m_bClipToParent;
        }
    }
}

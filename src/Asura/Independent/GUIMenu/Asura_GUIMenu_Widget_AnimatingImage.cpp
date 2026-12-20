#include "Asura_GUIMenu_Widget_AnimatingImage.h"
#include "Asura_GUIMenu_Element_Image.h"
#include "Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TextureManagement.h"
#include "Rendering/Asura_Overlay_Quad.h"




























// data: 0x01A2EA4C
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertAnimImageStyleFlags[4] = {
    { ASURA_GUIMENU_WIDGET_ANIMIMAGE_LOCAL_FLAG_FPS_SCALE_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_ANIMIMAGE_STYLE_FLAG_FPS_SCALE },
    { ASURA_GUIMENU_WIDGET_ANIMIMAGE_LOCAL_FLAG_FRAME_DATA_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_ANIMIMAGE_STYLE_FLAG_FRAME_DATA },
    { ASURA_GUIMENU_WIDGET_ANIMIMAGE_LOCAL_FLAG_SEQUENCE_DATA_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_ANIMIMAGE_STYLE_FLAG_SEQUENCE_DATA },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};

















// match: 0x00FC01A0
Asura_GUIMenu_Widget_AnimatingImage::Asura_GUIMenu_Widget_AnimatingImage()
    : m_fFPSScale(1.0f),
      m_fTimeLapse(0.0f),
      m_uFrameCount(0),
      m_uCurrentFrame(0),
      m_uAnimMode(ASURA_GUIMENU_ANIMMODE_NONE),
      m_iPingPongDir(0),
      m_uStoredRepeatCount(0),
      m_uCurrentRepeatCount(0),
      m_iAnimDirection(1),
      m_iCurrentAnimSequence(-1)
{
    unsigned int u;

    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE;

    for (u = 0; u < ASURA_GUIMENU_MAX_ANIMIMAGE_FRAMES; ++u) {

        m_axFrameInfo[u].uTexureID = 0xffffffffu;

        m_axFrameInfo[u].axUV[0].u = m_axFrameInfo[u].axUV[0].v = 0.0f;
        m_axFrameInfo[u].axUV[1].u = m_axFrameInfo[u].axUV[1].v = 1.0f;

        m_axFrameInfo[u].uHashTextureName = 0;



    }

    for (u = 0; u < 4; ++u) {

        m_axAnimSequence[u].fFPS = 0.0f;
        m_axAnimSequence[u].puSequenceFrameId = NULL;
        m_axAnimSequence[u].uMaxNumberFrames = 0;
        m_axAnimSequence[u].uCurrentNumFrames = 0;
    }


}



// match: 0x00FC0520
Asura_GUIMenu_Widget_AnimatingImage::~Asura_GUIMenu_Widget_AnimatingImage()
{
    unsigned int i;

    for (i = 0; i < 4; ++i) {

        DestroySequence(i);
    }


}





// match: 0x00FC0630
void Asura_GUIMenu_Widget_AnimatingImage::Render(unsigned int uState)
{





    Asura_Overlay_Quad xQuad;

    if (IsValidAnimSequence(m_iCurrentAnimSequence) == true) {

        const ANIMIMAGE_FRAME *pxFrame = GetFrame(m_uCurrentFrame);

        Asura_Vector_2 xPos = GetScaledWorldPos();
        Asura_RGBA col = GetColour();
        xQuad.Colour = col.ToUIntARGB(false);

        xQuad.m_bNonRotated = true;
        xQuad.m_bGouraudShaded = false;
        xQuad.TextureIndex = pxFrame->uTexureID;
        xQuad.TranslucencyMode = GetTranslucencyMode();

        xQuad.SetRectXY(xPos.x + pxFrame->xRect.MinX - 0.5f,
                        xPos.y + pxFrame->xRect.MinY - 0.5f,
                        pxFrame->xRect.MaxX,
                        pxFrame->xRect.MaxY);


        xQuad.U[0] = pxFrame->axUV[0].u;
        xQuad.V[0] = pxFrame->axUV[0].v;


        xQuad.U[1] = pxFrame->axUV[1].u;
        xQuad.V[1] = pxFrame->axUV[0].v;


        xQuad.U[2] = pxFrame->axUV[1].u;
        xQuad.V[2] = pxFrame->axUV[1].v;


        xQuad.U[3] = pxFrame->axUV[0].u;
        xQuad.V[3] = pxFrame->axUV[1].v;

        xQuad.Render(true);
    }

}


// match: 0x00FC0920
void Asura_GUIMenu_Widget_AnimatingImage::Update(float fElapsedTime)
{



    bool bLooped = false;
    ANIMIMAGE_SEQUENCE *pxSeq = NULL;
    float fFPSScale = GetFPSScale();

    PARENT::Update(fElapsedTime);

    if (fFPSScale > 0.0f && IsValidAnimSequence(m_iCurrentAnimSequence) == true) {

        pxSeq = &m_axAnimSequence[m_iCurrentAnimSequence];

        float fTimeSwap = 1.0f / (pxSeq->fFPS * fFPSScale);

        m_fTimeLapse += fElapsedTime;

        while (m_fTimeLapse > fTimeSwap) {

            m_fTimeLapse -= fTimeSwap;

            switch (m_uAnimMode) {
            case ASURA_GUIMENU_ANIMMODE_ONESHOT:

                m_uCurrentFrame += m_iAnimDirection;

                if (m_iAnimDirection > 0) {

                    if (m_uCurrentFrame >= pxSeq->uCurrentNumFrames) {

                        m_uCurrentFrame = pxSeq->uCurrentNumFrames - 1;
                        m_uAnimMode = ASURA_GUIMENU_ANIMMODE_NONE;
                    }

                } else {

                    if (m_uCurrentFrame == 0) {

                        m_uCurrentFrame = 0;
                        m_uAnimMode = ASURA_GUIMENU_ANIMMODE_NONE;
                    }
                }
                break;

            case ASURA_GUIMENU_ANIMMODE_LOOP:
                if (m_uCurrentRepeatCount) {

                    m_uCurrentFrame += m_iAnimDirection;

                    if (m_uCurrentFrame >= pxSeq->uCurrentNumFrames) {

                        bLooped = true;
                    }

                    if (m_uCurrentRepeatCount != 0xffff && bLooped == true) {

                        --m_uCurrentRepeatCount;
                        if (!m_uCurrentRepeatCount) {

                            m_uAnimMode = ASURA_GUIMENU_ANIMMODE_NONE;

                            if (m_iAnimDirection > 0) {

                                m_uCurrentFrame = pxSeq->uCurrentNumFrames - 1;

                            } else {

                                m_uCurrentFrame = 0;
                            }

                            break;
                        }
                    }
                    m_uCurrentFrame %= pxSeq->uCurrentNumFrames;
                }
                break;

            case ASURA_GUIMENU_ANIMMODE_PINGPONG:
                if (m_uCurrentRepeatCount) {

                    m_uCurrentFrame += m_iPingPongDir * m_iAnimDirection;


                    if (m_uCurrentFrame == pxSeq->uCurrentNumFrames - 1u) {

                        m_iPingPongDir *= -1;

                        if (m_iAnimDirection == -1) {

                            bLooped = true;
                        }
                    }

                    if (m_uCurrentFrame == 0) {

                        m_iPingPongDir *= -1;

                        if (m_iAnimDirection == 1) {

                            bLooped = true;
                        }
                    }

                    if (m_uCurrentRepeatCount != 0xffff && bLooped == true) {

                        --m_uCurrentRepeatCount;
                        if (!m_uCurrentRepeatCount) {

                            m_uAnimMode = ASURA_GUIMENU_ANIMMODE_NONE;
                        }
                    }
                }
                break;
            }





        }
    }

}


// match: 0x00FC0DD0
void Asura_GUIMenu_Widget_AnimatingImage::Copy(const Asura_GUIMenu_Root *pxSource)
{
    PARENT::Copy(pxSource);



    ASURA_ASSERT(false, "Copying of animated image elements not implemented yet!");
}



// match: 0x00FC0E90
bool Asura_GUIMenu_Widget_AnimatingImage::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    PARENT::OnInit(pxMessage);

    return true;
}


// match: 0x00FC0EF0
bool Asura_GUIMenu_Widget_AnimatingImage::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC0F30
bool Asura_GUIMenu_Widget_AnimatingImage::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    unsigned short uSequence;
    unsigned short uType;
    unsigned short uRepeat;

    if (pxMessage->uFromID != GetID()) {


        if (pxMessage->WidgetType == ASURA_GUIMENU_TYPEID_WIDGET_ANIMATINGIMAGE) {

            uSequence = pxMessage->uData & 0xff;
            uType = (pxMessage->uData >> 8) & 0xff;
            uRepeat = (pxMessage->uData >> 16) & 0xffff;

            switch ((pxMessage->uActionType >> 16) & 0xffff) {
            case ASURA_GUIMENU_ANIMIMAGE_PLAY:

                StartAnim(uSequence, uType, uRepeat);
                break;

            case ASURA_GUIMENU_ANIMIMAGE_PLAY_BACKWARDS:
                StartAnimReversed(uSequence, uType, uRepeat);
                break;

            case ASURA_GUIMENU_ANIMIMAGE_STOP:
                StopAnim();
                break;
            }
        }
    }




    return true;
}


// match: 0x00FC1070
bool Asura_GUIMenu_Widget_AnimatingImage::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC10B0
bool Asura_GUIMenu_Widget_AnimatingImage::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC10F0
bool Asura_GUIMenu_Widget_AnimatingImage::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC1130
bool Asura_GUIMenu_Widget_AnimatingImage::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    return true;
}


// match: 0x00FC1170
bool Asura_GUIMenu_Widget_AnimatingImage::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{

    return true;
}


// match: 0x00FC11B0
unsigned int Asura_GUIMenu_Widget_AnimatingImage::AddFrame(unsigned int uTexID, float u0, float v0, float u1, float v1, Asura_Bounding_Rectangle xRect)
{
    bool bTextureContained = false;
    Asura_GUIMenu_Element_Base *pxObj;
    unsigned int uRetSlot = 0xffff;
    Asura_GUIMenu_Element_Image *pxImageUsed = NULL;

    ASURA_ASSERT(m_uFrameCount < ASURA_GUIMENU_MAX_ANIMIMAGE_FRAMES, "Asura_GUIMenu_Widget_AnimatingImage::AddFrame - There are no more frame slots available");

    if (m_uFrameCount < ASURA_GUIMENU_MAX_ANIMIMAGE_FRAMES) {

        const unsigned int uContainerCount = GetContainerCount();
        for (unsigned int i = 0; i < uContainerCount; ++i) {

            pxObj = static_cast<Asura_GUIMenu_Element_Base *>(m_ppxContainerParts[i]);
            if (pxObj->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {

                Asura_GUIMenu_Element_Image *pxImage = static_cast<Asura_GUIMenu_Element_Image *>(pxObj);
                if (static_cast<unsigned int>(pxImage->GetTexture()) == uTexID) {

                    bTextureContained = true;
                    pxImageUsed = pxImage;
                    break;
                }
            }

        }

        ASURA_ASSERT(bTextureContained == true, "Asura_GUIMenu_Widget_AnimatingImage::AddFrame - uTexID not found");

        if (bTextureContained == true) {

            m_axFrameInfo[m_uFrameCount].uTexureID = uTexID;

            m_axFrameInfo[m_uFrameCount].uHashTextureName = pxImageUsed->GetTextureNameHash();

            m_axFrameInfo[m_uFrameCount].xTextureName = pxImageUsed->GetTextureName();


            m_axFrameInfo[m_uFrameCount].axUV[0].u = u0;
            m_axFrameInfo[m_uFrameCount].axUV[0].v = v0;

            m_axFrameInfo[m_uFrameCount].axUV[1].u = u1;
            m_axFrameInfo[m_uFrameCount].axUV[1].v = v1;

            m_axFrameInfo[m_uFrameCount].xRect = xRect;

            uRetSlot = m_uFrameCount;

            ++m_uFrameCount;
        }
    }

    return uRetSlot;
}


// match: 0x00FC1530
unsigned int Asura_GUIMenu_Widget_AnimatingImage::CreateSequence(unsigned short uMaxNumFrames, float fFPS)
{
    unsigned int uRetSeq = 0xffffffffu;
    unsigned int i, j;

    for (j = 0; j < 4; ++j) {

        if (!m_axAnimSequence[j].puSequenceFrameId) {

            m_axAnimSequence[j].fFPS = fFPS;

            m_axAnimSequence[j].puSequenceFrameId = new unsigned int[uMaxNumFrames];

            m_axAnimSequence[j].uMaxNumberFrames = uMaxNumFrames;

            for (i = 0; i < uMaxNumFrames; ++i)
                m_axAnimSequence[j].puSequenceFrameId[i] = 0xffffffffu;

            m_axAnimSequence[j].uCurrentNumFrames = 0;

            uRetSeq = j;
            break;
        }
    }

    return uRetSeq;
}


// match: 0x00FC16D0
bool Asura_GUIMenu_Widget_AnimatingImage::DestroySequence(unsigned int uSequenceIndex)
{
    bool bRet = false;

    if (uSequenceIndex < 4) {

        if (m_axAnimSequence[uSequenceIndex].puSequenceFrameId) {

            delete[] m_axAnimSequence[uSequenceIndex].puSequenceFrameId;
            m_axAnimSequence[uSequenceIndex].puSequenceFrameId = NULL;

            m_axAnimSequence[uSequenceIndex].fFPS = 0.0f;
            m_axAnimSequence[uSequenceIndex].uCurrentNumFrames = 0;
            m_axAnimSequence[uSequenceIndex].uMaxNumberFrames = 0;
            bRet = true;
        }
    }
    return bRet;
}


// match: 0x00FC17E0
bool Asura_GUIMenu_Widget_AnimatingImage::AddFrameToSequence(unsigned int uSequence, unsigned int uFrameIndex)
{
    bool bRet = false;

    if (uSequence < 4 && m_axAnimSequence[uSequence].uCurrentNumFrames < m_axAnimSequence[uSequence].uMaxNumberFrames) {

        m_axAnimSequence[uSequence].puSequenceFrameId[m_axAnimSequence[uSequence].uCurrentNumFrames++] = uFrameIndex;
        bRet = true;
    }

    return bRet;
}


// match: 0x00FC18C0
bool Asura_GUIMenu_Widget_AnimatingImage::IsValidAnimSequence(short iSequence) const
{
    bool bRet = false;



    if (iSequence != -1 && iSequence >= 0 && iSequence < 4) {


        if (m_axAnimSequence[iSequence].puSequenceFrameId) {

            bRet = true;
        }
    }

    return bRet;
}


// match: 0x00FC1940
void Asura_GUIMenu_Widget_AnimatingImage::SetFPSScale(float fFPSScale)
{
    ASURA_ASSERT(fFPSScale >= 0.0f, "Asura_GUIMenu_Widget_AnimatingImage::SetFPSScale - fFPS is < 0.0");

    if (fFPSScale >= 0.0f) {

        m_fFPSScale = fFPSScale;
    }
}


// match: 0x00FC1A20
void Asura_GUIMenu_Widget_AnimatingImage::StartAnim(unsigned int uSequence, unsigned short uAnimMode, unsigned short uRepeatCount)
{
    if (IsValidAnimSequence(static_cast<short>(uSequence)) == true) {

        m_uAnimMode = uAnimMode;
        m_uStoredRepeatCount = uRepeatCount;

        m_uCurrentRepeatCount = m_uStoredRepeatCount;

        if (m_uAnimMode == ASURA_GUIMENU_ANIMMODE_PINGPONG)
            m_iPingPongDir = 1;

        m_iCurrentAnimSequence = static_cast<short>(uSequence);
    }
}


// match: 0x00FC1B00
void Asura_GUIMenu_Widget_AnimatingImage::StartAnimReversed(unsigned int uSequence, unsigned short uAnimMode, unsigned short uRepeatCount)
{
    if (IsValidAnimSequence(static_cast<short>(uSequence)) == true) {

        m_uAnimMode = uAnimMode;
        m_uStoredRepeatCount = uRepeatCount;

        m_uCurrentRepeatCount = m_uStoredRepeatCount;

        SetReverseDirection(true);

        m_uCurrentFrame = GetFrameCount() - 1;

        if (m_uAnimMode == ASURA_GUIMENU_ANIMMODE_PINGPONG)
            m_iPingPongDir = 1;

        m_iCurrentAnimSequence = static_cast<short>(uSequence);
    }
}


// match: 0x00FC1C00
void Asura_GUIMenu_Widget_AnimatingImage::StopAnim()
{
    m_uAnimMode = ASURA_GUIMENU_ANIMMODE_NONE;
    m_uStoredRepeatCount = 0;
    m_uCurrentRepeatCount = 0;
}


// match: 0x00FC1C70
void Asura_GUIMenu_Widget_AnimatingImage::SetReverseDirection(bool bIsReversed)
{
    if (bIsReversed == true)
        m_iAnimDirection = -1;
    else
        m_iAnimDirection = 1;
}


// match: 0x00FC1CE0
const ANIMIMAGE_FRAME *Asura_GUIMenu_Widget_AnimatingImage::GetFrame(unsigned int uIndex) const
{
    return &m_axFrameInfo[uIndex];
}


// match: 0x00FC1D30
unsigned int Asura_GUIMenu_Widget_AnimatingImage::GetFrameCount() const
{
    return m_uFrameCount;
}


// match: 0x00FC1D70
const ANIMIMAGE_SEQUENCE *Asura_GUIMenu_Widget_AnimatingImage::GetSequence(short iSequence) const
{
    return &m_axAnimSequence[iSequence];
}


// match: 0x00FC1DC0
float Asura_GUIMenu_Widget_AnimatingImage::GetFPSScale()
{
    return m_fFPSScale;
}






























































// match: 0x00FC1E00
void Asura_GUIMenu_Widget_AnimatingImage::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    unsigned int i, j;

    Asura_String xTextureName;
    unsigned int uHashTextureName;
    Asura_Bounding_Rectangle xFrameRect;
    float u0, v0, u1, v1;
    char acName[256];


    PARENT::ReadFromChunkStream(xStream, pxParentObject, 0xffffffffu);


    ReadAllChildObjects(xStream, this);




    unsigned int uFrameCount, uSeqCount;

    xStream >> uFrameCount;

    for (i = 0; i < uFrameCount; ++i) {

        xStream >> uHashTextureName;
        xStream.ReadString(acName, sizeof(acName));
        xTextureName = acName;

        xStream >> xFrameRect.MinX;
        xStream >> xFrameRect.MinY;
        xStream >> xFrameRect.MaxX;
        xStream >> xFrameRect.MaxY;

        xStream >> u0;
        xStream >> v0;
        xStream >> u1;
        xStream >> v1;


        int iTexIndex = Asura_Texture_Management::GetIndexFromHashID(uHashTextureName);



        AddFrame(iTexIndex, u0, v0, u1, v1, xFrameRect);
    }



    unsigned short uMaxFrames, uNumFrames;
    unsigned int uSeqFrame, uSeqIndex;
    float fFPS;

    xStream >> uSeqCount;

    for (i = 0; i < uSeqCount; ++i) {

        xStream >> fFPS;
        xStream >> uMaxFrames;
        xStream >> uNumFrames;

        uSeqIndex = CreateSequence(uMaxFrames, fFPS);

        for (j = 0; j < uNumFrames; ++j) {

            xStream >> uSeqFrame;
            AddFrameToSequence(uSeqIndex, uSeqFrame);
        }
    }
}
























































































































































































// match: 0x00FC22A0
void Asura_GUIMenu_Widget_AnimatingImage::SetupDefaultElements()
{

}


// match: 0x00FC22E0
bool Asura_GUIMenu_Widget_AnimatingImage::AddToThisContainer(Asura_GUIMenu_Root *pxObject)
{
    bool bRet = false;

    if (pxObject->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {

        PARENT::AddToThisContainer(pxObject);
        bRet = true;

    } else {

        ASURA_ASSERT(0, "Animating image widgets will only accept image elements at the moment.");
    }
    return bRet;
}

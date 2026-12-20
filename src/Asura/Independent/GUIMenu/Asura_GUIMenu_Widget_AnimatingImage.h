#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Root;
struct Asura_Message_GUIMenu_Notify;

enum Asura_GUIMenu_AnimImage_Mode {
    ASURA_GUIMENU_ANIMMODE_NONE = 0,
    ASURA_GUIMENU_ANIMMODE_ONESHOT = 1,
    ASURA_GUIMENU_ANIMMODE_LOOP = 2,
    ASURA_GUIMENU_ANIMMODE_PINGPONG = 3,
    ASURA_GUIMENU_ANIMMODE_EOL = 4,
};

enum Asura_GUIMenu_AnimatingImage_Message {
    ASURA_GUIMENU_ANIMIMAGE_NONE = 0,
    ASURA_GUIMENU_ANIMIMAGE_PLAY = 1,
    ASURA_GUIMENU_ANIMIMAGE_PLAY_BACKWARDS = 2,
    ASURA_GUIMENU_ANIMIMAGE_STOP = 3,
    ASURA_GUIMENU_ANIMIMAGE_END_OF_MESSAGES = 4,
};

enum Asura_GUIMenu_Inherit_Flag_Widget_AnimImage_Type_Deprecated {
    ASURA_GUIMENU_WIDGET_ANIMIMAGE_LOCAL_FLAG_FPS_SCALE_DEP = 65536,
    ASURA_GUIMENU_WIDGET_ANIMIMAGE_LOCAL_FLAG_FRAME_DATA_DEP = 65536,
    ASURA_GUIMENU_WIDGET_ANIMIMAGE_LOCAL_FLAG_SEQUENCE_DATA_DEP = 65536,
};

#define ASURA_GUIMENU_MAX_ANIMIMAGE_FRAMES 8

// guess: ANIMIMAGE_FRAME: read by 4 modules; narrowest common header (4 readers)
// pdbx: 0x1DC9C, 52 bytes
struct ANIMIMAGE_FRAME {
    /* 0x0000 */ unsigned int uHashTextureName;
    /* 0x0004 */ Asura_String xTextureName;
    /* 0x0010 */ unsigned int uTexureID;
    /* 0x0014 */ Asura_Bounding_Rectangle xRect;
    /* 0x0024 */ Asura_GUIMenu_UV axUV[2];
};

// guess: ANIMIMAGE_SEQUENCE: read by 4 modules; narrowest common header (4 readers)
// pdbx: 0x1DC9E, 12 bytes
struct ANIMIMAGE_SEQUENCE {
    /* 0x0000 */ unsigned short uMaxNumberFrames;
    /* 0x0002 */ unsigned short uCurrentNumFrames;
    /* 0x0004 */ unsigned int *puSequenceFrameId;
    /* 0x0008 */ float fFPS;
};

// guess: Asura_GUIMenu_Widget_AnimatingImage: out-of-line functions in Asura_GUIMenu_Widget_AnimatingImage.cpp (30)
// pdbx: 0x24E49, 744 bytes, vtable 0x0196F4F0
// vtable: 0x0196F4F0
class Asura_GUIMenu_Widget_AnimatingImage : public Asura_GUIMenu_Widget_Base {
public:
    Asura_GUIMenu_Widget_AnimatingImage();
    virtual ~Asura_GUIMenu_Widget_AnimatingImage();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
    unsigned int AddFrame(unsigned int uTexID, float u0, float v0, float u1, float v1, Asura_Bounding_Rectangle xRect);
    unsigned int GetFrameCount() const;
    const ANIMIMAGE_FRAME *GetFrame(unsigned int uIndex) const;
    virtual bool AddToThisContainer(Asura_GUIMenu_Root *pxObject);
    float GetFPSScale();
    void SetFPSScale(float fFPSScale);
    void StartAnim(unsigned int uSequence, unsigned short uAnimMode, unsigned short uRepeatCount);
    void StartAnimReversed(unsigned int uSequence, unsigned short uAnimMode, unsigned short uRepeatCount);
    void StopAnim();
    void SetReverseDirection(bool bIsReversed);
    short GetAnimDirection();
    unsigned int CreateSequence(unsigned short uMaxNumFrames, float fFPS);
    bool DestroySequence(unsigned int uSequenceIndex);
    bool AddFrameToSequence(unsigned int uSequence, unsigned int uFrameIndex);
    bool IsValidAnimSequence(short iSequence) const;
    const ANIMIMAGE_SEQUENCE *GetSequence(short iSequence) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
protected:
    virtual void SetupDefaultElements();
    /* 0x00FC */ float m_fFPSScale;
    /* 0x0100 */ float m_fTimeLapse;
    /* 0x0104 */ ANIMIMAGE_FRAME m_axFrameInfo[ASURA_GUIMENU_MAX_ANIMIMAGE_FRAMES];
    /* 0x02A4 */ unsigned int m_uFrameCount;
    /* 0x02A8 */ ANIMIMAGE_SEQUENCE m_axAnimSequence[4];
    /* 0x02D8 */ unsigned int m_uCurrentFrame;
    /* 0x02DC */ unsigned short m_uAnimMode;
    /* 0x02DE */ short m_iPingPongDir;
    /* 0x02E0 */ unsigned short m_uStoredRepeatCount;
    /* 0x02E2 */ unsigned short m_uCurrentRepeatCount;
    /* 0x02E4 */ short m_iAnimDirection;
    /* 0x02E6 */ short m_iCurrentAnimSequence;
public:
    typedef Asura_GUIMenu_Widget_Base PARENT;
};

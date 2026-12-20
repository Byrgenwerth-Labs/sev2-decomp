#pragma once

#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

#define ASURA_GUIMENU_MAX_PROGRESSBAR_IMAGE_OVERLAYS 4

class Asura_GUIMenu_Element_Image;

enum Asura_GUIMenu_ProgressBar_Axis_Movement {
    ASURA_GUIMENU_PROGRESSBAR_AXIS_NONE = 0,
    ASURA_GUIMENU_PROGRESSBAR_AXIS_NORTH = 1,
    ASURA_GUIMENU_PROGRESSBAR_AXIS_EAST = 2,
    ASURA_GUIMENU_PROGRESSBAR_AXIS_SOUTH = 3,
    ASURA_GUIMENU_PROGRESSBAR_AXIS_WEST = 4,
};

class Asura_GUIMenu_ProgressBar_Overlay_Info {
public:
    void Reset();
    void CopyFromElementImage(const Asura_GUIMenu_Element_Image *const pxElementImage);
    /* 0x0000 */ unsigned int m_uHashImageID;
    /* 0x0004 */ Asura_GUIMenu_ProgressBar_Axis_Movement m_eAxisMovement;
    /* 0x0008 */ Asura_Bounding_Rectangle m_xCurrentRect;
    /* 0x0018 */ Asura_GUIMenu_UV_Set m_xOrgUV;
    /* 0x0028 */ Asura_GUIMenu_UV_Set m_xCurrentUV;
    /* 0x0038 */ unsigned int m_uOverlayFlags;
};

// vtable: 0x01971AF0
class Asura_GUIMenu_Widget_ProgressBar : public Asura_GUIMenu_Widget_Base {
public:
    enum Asura_GUIMenu_Inherit_Flag_Widget_ProgressBar_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_MINIMUM_DEP = 65536,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_MAXIMUM_DEP = 131072,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_STEP_DEP = 262144,
        ASURA_GUIMENU_WIDGET_PROGRESSBAR_LOCAL_FLAG_OVERLAYS_DEP = 524288,
    };
    Asura_GUIMenu_Widget_ProgressBar();
    virtual ~Asura_GUIMenu_Widget_ProgressBar();
    virtual void Update(float fElapsedTime);
    virtual void Render(unsigned int uState);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    void CopyOverlayInfo(const Asura_GUIMenu_Widget_ProgressBar *pxSource);
    virtual void Resize(const Asura_Bounding_Rectangle &xNewBounds);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
    void SetActiveOverlayImageData(const unsigned int uIndex, const unsigned int uHashID, const Asura_GUIMenu_ProgressBar_Axis_Movement eAxis, const unsigned int uOverlayFlags);
    void UpdateActiveOverlayImageData();
    Asura_GUIMenu_ProgressBar_Overlay_Info GetActiveOverlayImageData(unsigned int uIndex) const;
    Asura_GUIMenu_ProgressBar_Overlay_Info *GetActiveOverlayImageDataPtr(unsigned int uIndex);
    void SetMaximumValue(float fMax);
    void SetMinimumValue(float fMin);
    void SetMinAndMaxValue(float fMin, float fMax);
    void SetStepValue(float fStep);
    float GetMaximumValue() const;
    float GetMinimumValue() const;
    float GetStepValue() const;
    void AddStep();
    void SubstractStep();
    // match: 0x00FE5320
    const Asura_GUIMenu_ConsoleVar &GetConsoleVar() const { return m_xConsoleVar; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual void ApplyScalingFlagsToChildren();
    virtual void ApplyAnchoringFlagsToChildren();
protected:
    // match: 0x00FE4A20
    virtual void SetupDefaultElements() { }
    float GetBarPos() const;
    void UpdateBarPos(float fNewPos);
    float ConvertToRange(float fNormalisedPos);
    float ConvertFromRange(float fActualPos);
    Asura_GUIMenu_Root *SearchForOverlayContainerItem(unsigned int uHashID) const;
private:
    void UpdateProgressBarElementInfo(Asura_GUIMenu_ProgressBar_Overlay_Info *pxOverlayInfo, const Asura_GUIMenu_Element_Image *pxElementImage);
    void UpdatePositionFromConsoleVar();
    void RenderImageOverlay(unsigned int uState, unsigned int uOverlayIndex, unsigned int uChildIndex);
    int IsImageOverlay(unsigned int uHashID);
    /* 0x00FC */ float m_fElapsedTime;
    /* 0x0100 */ float m_fPosition;
    /* 0x0104 */ float m_fOldPosition;
    /* 0x0108 */ float m_fMinValue;
    /* 0x010C */ float m_fMaxValue;
    /* 0x0110 */ float m_fStepValue;
    /* 0x0114 */ Asura_GUIMenu_ProgressBar_Overlay_Info m_axImageOverlayToChange[4];
    /* 0x0204 */ Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    /* 0x0224 */ bool m_bUpdatePositionFromConsoleVar;
    typedef Asura_GUIMenu_Widget_Base PARENT;
};

#pragma once

#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"

class Asura_Chunk_Stream;
class Asura_GUIMenu_Element_Path;
class Asura_GUIMenu_Input;
class Asura_GUIMenu_Root;
struct Asura_Message_GUIMenu_Notify;

// vtable: 0x01971FF8
class Asura_GUIMenu_Widget_Slider : public Asura_GUIMenu_Widget_Base {
    enum Asura_GUIMenu_Inherit_Flag_Widget_Slider_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_SLIDER_NUM_STEPS_DEP = 65536,
        ASURA_GUIMENU_WIDGET_SLIDER_FLAGS_DEP = 131072
    };

public:
    Asura_GUIMenu_Widget_Slider();
    virtual ~Asura_GUIMenu_Widget_Slider();
    virtual void Update(float fElapsedTime);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &xInput);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage);
    void SetActivePathFromHash(unsigned int uHashID);
    unsigned int GetActivePathHash() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    // match: 0x00FE7AF0
    void SetEditingAudioHash(unsigned int uEditingAudioHash) { m_uEditingAudioHash = uEditingAudioHash; }
    // match: 0x00FE7B40
    unsigned int GetEditingAudioHash() const { return m_uEditingAudioHash; }
    float GetStepValue() const;
    void SetStepValue(float fStep);
    // match: 0x00FE7B80
    unsigned int GetNumSteps() const { return m_uNumSteps; }
    // match: 0x00FE7BC0
    void SetNumSteps(unsigned int uNumSteps) { m_uNumSteps = uNumSteps; }
    // match: 0x00FE7C10
    unsigned int GetSliderFlags() const { return m_uSliderFlags; }
    unsigned int *GetSliderFlagsPtr();
    // match: 0x00FE7C50
    void SetSliderFlags(unsigned int uSliderFlags) { m_uSliderFlags = uSliderFlags; }
    bool IsSliderFlagSet(unsigned int uSliderFlag) const;
    void SetSliderFlag(unsigned int uSliderFlag, bool bTrueOrFalse);
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject);
    void InitFromConsoleVar();

protected:
    virtual void SetupDefaultElements();

private:
    void PlayEditingAudio();
    void StopEditingAudio();
    void SetConsoleVar() const;
    void SetSliderFromCursorPos(const Asura_Vector_2 &xCursorPos);
    bool HandleInputAutoRepeat(bool bHeldValue);

    Asura_GUIMenu_Element_Path *m_pxPath;
    float m_fPosition;
    float m_fOldPosition;
    float m_fTimeElapsed;
    unsigned int m_uNumSteps;
    unsigned int m_uEditingAudioHash;
    unsigned int m_uSliderFlags;
    int m_hAudio;
    float m_fConsoleVarLowerLimit;
    float m_fConsoleVarUpperLimit;
    Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    bool m_bCursorDrag;
    unsigned int m_uButtonRepeatPhase;
    float m_fCurrentRepeatDelay;
    float m_fInitialRepeatDelay;
    float m_fSecondaryRepeatDelay;

    typedef Asura_GUIMenu_Widget_Base PARENT;
};

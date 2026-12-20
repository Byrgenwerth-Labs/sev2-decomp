#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Base.h"
#include "Rendering/Asura_Colour.h"

#define ASURA_GUIMENU_WIDGET_NUMERIC_PRECISION_MAX 6u

// vtable: 0x01971318
class Asura_GUIMenu_Widget_Numeric : public Asura_GUIMenu_Widget_Base {
    enum Asura_GUIMenu_Inherit_Flag_Widget_Numeric_Type_Deprecated {
        ASURA_GUIMENU_WIDGET_NUMERIC_LOCAL_FLAG_MINIMUM_DEP = 65536,
        ASURA_GUIMENU_WIDGET_NUMERIC_LOCAL_FLAG_MAXIMUM_DEP = 131072,
        ASURA_GUIMENU_WIDGET_NUMERIC_LOCAL_FLAG_STEP_DEP = 262144,
        ASURA_GUIMENU_WIDGET_NUMERIC_LOCAL_FLAG_FEEDBACK_DETAILS_DEP = 524288,
        ASURA_GUIMENU_WIDGET_NUMERIC_LOCAL_FLAG_FLASH_DETAILS_DEP = 1048576,
        ASURA_GUIMENU_WIDGET_NUMERIC_LOCAL_FLAG_CONTROL_REPEAT_DEP = 2097152,
    };
public:
    Asura_GUIMenu_Widget_Numeric();
    virtual ~Asura_GUIMenu_Widget_Numeric();
    virtual void Update(float);
    virtual void Render(unsigned int);
    virtual void Copy(const Asura_GUIMenu_Root *);
    virtual unsigned int ProcessInputActivity(const Asura_GUIMenu_Input &);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnDataChange(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnDataRequest(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnClicked(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnRollIn(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnRollOut(const Asura_Message_GUIMenu_Notify *);
    virtual bool OnEnable(const Asura_Message_GUIMenu_Notify *);
    void SetMaximumValue(float);
    void SetMinimumValue(float);
    void SetMinAndMaxValue(float, float);
    void SetValue(const float);
    void SetStepValue(float);
    // match: 0x00FE1BB0
    // Asura_GUIMenu_Widget_Numeric::GetMaximumValue
    float GetMaximumValue() const { return m_fMaxValue; }
    // match: 0x00FE1BF0
    // Asura_GUIMenu_Widget_Numeric::GetMinimumValue
    float GetMinimumValue() const { return m_fMinValue; }
    float GetValue() const;
    float GetStepValue() const;
    void AddStep();
    void SubstractStep();
    void SetDecrementImage(Asura_GUIMenu_Element_Image *);
    void SetIncrementImage(Asura_GUIMenu_Element_Image *);
    void SetFeedbackTextElement(Asura_GUIMenu_Element_Text *);
    void StartDecrementFlash();
    void StartIncrementFlash();
    void SetFeedbackTextAsInteger();
    void SetFeedbackTextAsFloatingPoint();
    bool IsFeedbackTextInteger() const;
    bool IsFeedbackTextFloatingPoint() const;
    void SetFeedbackTextFloatingPointPrecision(unsigned int);
    unsigned int GetFeedbackTextFloatingPointPrecision() const;
    void SetFlashColour(float, float, float, float);
    void SetFlashColour(unsigned int);
    const Asura_RGBA GetFlashColour() const;
    void SetFlashTime(float);
    float GetFlashTime() const;
    // match: 0x00FE1190
    // Asura_GUIMenu_Widget_Numeric::GetFeedbackTextElement
    Asura_GUIMenu_Root *GetFeedbackTextElement() const { return m_pxFeedbackText; }
    // match: 0x00FE11D0
    // Asura_GUIMenu_Widget_Numeric::GetIncrementImageElement
    Asura_GUIMenu_Root *GetIncrementImageElement() const { return m_pxIncImage; }
    // match: 0x00FE1210
    // Asura_GUIMenu_Widget_Numeric::GetDecrementImageElement
    Asura_GUIMenu_Root *GetDecrementImageElement() const { return m_pxDecImage; }
    void SetConsoleVarName(char *);
    float GetInitialControlRepeatDelay();
    void SetInitialControlRepeatDelay(float);
    float GetSecondaryControlRepeatDelay();
    void SetSecondaryControlRepeatDelay(float);
    bool IsNumericFlagSet(unsigned int) const;
    void SetNumericFlag(unsigned int, bool);
    unsigned int GetNumericFlags() const;
    void SetNumericFlags(unsigned int);
    unsigned int *GetNumericFlagsAsPtr();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &, Asura_GUIMenu_Root *, unsigned int);
    virtual bool RemoveFromThisContainer(Asura_GUIMenu_Root *);
protected:
    void UpdateFlashingElements();
    void UpdateFeedbackText();
    virtual void SetupDefaultElements();
private:
    void InitFromConsoleVar();
    void SetConsoleVar(Asura_CommandConsole_VarRepository::Var *) const;
    void UpdateRangeFromConsoleVar(Asura_CommandConsole_VarRepository::Var *);
    bool HandleInputAutoRepeat(bool);

    float m_fElapsedTime;
    unsigned int m_uButtonRepeatPhase;
    float m_fCurrentRepeatDelay;
    float m_fInitialRepeatDelay;
    float m_fSecondaryRepeatDelay;
    float m_fCurrentValue;
    float m_fMinValue;
    float m_fMaxValue;
    float m_fStepValue;
    Asura_RGBA m_xFlashColour;
    float m_fDecFlashTimerCountdown;
    float m_fIncFlashTimerCountdown;
    float m_fFlashTimerStartVal;
    Asura_GUIMenu_Element_Image *m_pxDecImage;
    Asura_GUIMenu_Element_Image *m_pxIncImage;
    Asura_GUIMenu_Element_Text *m_pxFeedbackText;
    bool m_bDisplayAsInteger;
    unsigned int m_uFloatingPointPrecision;
    unsigned int m_uNumericFlags;
    Asura_GUIMenu_ConsoleVar m_xConsoleVar;
    union {
        unsigned int m_uClickState;
        struct {
            unsigned int m_bClickOnInc : 1;
            unsigned int m_bClickOnDec : 1;
        };
    };
    bool m_bDragging;
    typedef Asura_GUIMenu_Widget_Base PARENT;
};

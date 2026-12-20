#pragma once

class Asura_Chunk_Stream;

// pdbx: 0x9BC8, 16 bytes
class Sniper2_ControlsSettings {
    friend class Sniper2_FrontEnd_Options_Controls;
public:
    enum CONTROL_LAYOUT {
        CONTROL_LAYOUT_A = 0,
        CONTROL_LAYOUT_B = 1,
        CONTROL_LAYOUT_C = 2,
        CONTROL_LAYOUT_MAX = 3,
    };
    enum {
        INVALID_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 3,
    };
    Sniper2_ControlsSettings();
    // match: 0x01508E30
    bool operator!=(const Sniper2_ControlsSettings &xOther) const { return Asura_Mem::Compare(this, &xOther, sizeof(Sniper2_ControlsSettings)) != 0; }
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void AddConsoleCommands();
    void SetLocalToDefaults();
    // match: 0x0170FD40
    // Sniper2_ControlsSettings::IsLookInverted
    bool IsLookInverted() const { return m_bInvertYAxis; }
    // match: 0x015070D0
    void ToggleLookInverted() { m_bInvertYAxis = !m_bInvertYAxis; }
    // match: 0x0166DB80
    void SetControlLayout(Sniper2_ControlsSettings::CONTROL_LAYOUT eLayout) { m_eControlLayout = eLayout; }
    // match: 0x0166DBD0
    Sniper2_ControlsSettings::CONTROL_LAYOUT GetControllerLayout() const { return m_eControlLayout; }
    void ResetSensitivity();
    void SetSensitivityX(float);
    void SetSensitivityY(float);
    // match: 0x0170FD80
    // Sniper2_ControlsSettings::GetSensitivityX
    float GetSensitivityX() const { return m_fXAxisSensitivity; }
    // match: 0x0170FDC0
    // Sniper2_ControlsSettings::GetSensitivityY
    float GetSensitivityY() const { return m_fYAxisSensitivity; }
    float GetMaxXSensitivity() const { return Platform_GetMaxXSensitivity(); }
    float GetMaxYSensitivity() const { return Platform_GetMaxYSensitivity(); }
    float GetMinXSensitivity() const { return Platform_GetMinXSensitivity(); }
    float GetMinYSensitivity() const { return Platform_GetMinYSensitivity(); }
    float GetDefaultXSensitivity() const { return Platform_GetDefaultXSensitivity(); }
    float GetDefaultYSensitivity() const { return Platform_GetDefaultYSensitivity(); }
    void ApplySettings();
    float Platform_GetMaxXSensitivity() const;
    float Platform_GetMaxYSensitivity() const;
    float Platform_GetMinXSensitivity() const;
    float Platform_GetMinYSensitivity() const;
    float Platform_GetDefaultXSensitivity() const;
    float Platform_GetDefaultYSensitivity() const;
    void Platform_SetLocalToDefaults();
private:
    /* 0x0000 */ Sniper2_ControlsSettings::CONTROL_LAYOUT m_eControlLayout;
    /* 0x0004 */ bool m_bInvertYAxis;
    /* 0x0008 */ float m_fXAxisSensitivity;
    /* 0x000C */ float m_fYAxisSensitivity;
};

#pragma once

class Asura_Chunk_Stream;
// vtable: 0x019DA6F8
class Sniper2_DisplaySettings {
public:
    Sniper2_DisplaySettings();
    // match: 0x01508810
    virtual ~Sniper2_DisplaySettings() {}
    // match: 0x01508B80
    bool operator!=(const Sniper2_DisplaySettings &xOther) const { return Asura_Mem::Compare(this, &xOther, sizeof(Sniper2_DisplaySettings)) != 0; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void AddConsoleCommands();
    virtual void SetLocalToDefaults();
    virtual void ApplySettings();

    enum {
        INVALID_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 3,
    };

    enum {
        CONFIRMATION_TIME_LENGTH = 15,
    };

protected:
    friend class Sniper2_FrontEnd_Options_Display;
    float m_fBrightness;
    static bool s_bBrightnessChanged;
};

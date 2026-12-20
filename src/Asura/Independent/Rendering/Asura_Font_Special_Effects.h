#pragma once

class Asura_Chunk_Stream;

































// vtable: 0x01996784
class Asura_Font_Special_Effects {
public:
    enum TeletypeDir {
        ASURA_GUIMENU_TELETYPE_TOP_LEFT = 0,
        ASURA_GUIMENU_TELETYPE_TOP_RIGHT = 1,
        ASURA_GUIMENU_TELETYPE_BOTTOM_LEFT = 2,
        ASURA_GUIMENU_TELETYPE_BOTTOM_RIGHT = 3,
        ASURA_GUIMENU_TELETYPE_SWEEP_LEFT = 4,
        ASURA_GUIMENU_TELETYPE_SWEEP_RIGHT = 5,
        ASURA_GUIMENU_TELETYPE_DIR_MAX = 6
    };


    Asura_Font_Special_Effects();
    // match: 0x011521C0
    virtual ~Asura_Font_Special_Effects() {}

    void Copy(const Asura_Font_Special_Effects *pxSource);

    void Start();
    void Stop();
    unsigned int Update();
    bool IsRunning() const;






    // match: 0x00F8F3D0
    unsigned int GetLastFrameNum() const { return m_uLastFrame; }

    void SetDelayTime(float);
    // match: 0x01158CC0
    float GetDelayTime() const { return m_fDelayTime; }
    // match: 0x01157630
    float GetTime() const { return m_fTime; }
    // match: 0x01158D00
    unsigned int GetNumChars() const { return m_uNumChars; }





    float CalcCharacterAge(unsigned int uCharPos, unsigned int uStringLength,
                           unsigned int uLineStartPos, unsigned int uLineEndPos) const;
    float GetAlpha(float fCharAge) const;








    void SetTeletype(bool);
    // match: 0x01157670
    bool GetTeletype() const { return m_bTeletypeEnabled; }


    // match: 0x01152980
    void SetCharsPerSecond(unsigned int uCharsPerSecond)
    {
        m_uCharsPerSecond = uCharsPerSecond;
        m_fTimePerChar = 1.0f / static_cast<float>(uCharsPerSecond);
    }
    unsigned int GetCharsPerSecond() const;

    void SetTeletypeDir(TeletypeDir);
    TeletypeDir GetTeletypeDir() const;

    void SetDecrypt(bool);
    // match: 0x011576B0
    bool GetDecrypt() const { return m_bDecryptEnabled; }
    void SetDecryptTime(float);
    // match: 0x011576F0
    float GetDecryptTime() const { return m_fDecryptTime; }
    void SetDecryptChangeCharTime(float);
    // match: 0x01157730
    float GetDecryptChangeCharTime() const { return m_fDecryptChangeCharTime; }

    void SetAlphaFadeTime(float);
    float GetAlphaFadeTime() const;

    void SetCursor(bool);
    // match: 0x01157770
    bool GetCursor() const { return m_bCursor; }
    void SetCursorFlashTime(float);
    // match: 0x011577B0
    float GetCursorFlashTime() const { return m_fCursorFlashTime; }
    void SetCursorStopTime(float);
    // match: 0x011577F0
    float GetCursorStopTime() const { return m_fCursorStopTime; }

    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);

private:
    float m_fTime;
    unsigned int m_uLastFrame;
    bool m_bRunning;
    float m_fDelayTime;

    bool m_bTeletypeEnabled;
    float m_fTimePerChar;
    unsigned int m_uCharsPerSecond;
    float m_fAlphaFadeTime;
    TeletypeDir m_eTeletypeDir;
    unsigned int m_uNumChars;

    bool m_bDecryptEnabled;
    float m_fDecryptChangeCharTime;
    float m_fDecryptTime;

    bool m_bCursor;
    float m_fCursorFlashTime;
    float m_fCursorStopTime;
};

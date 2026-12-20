#pragma once

class Asura_AABB_Tree;
class Asura_Active_SB_Sound;
class Asura_Message;
class Asura_Vector_2;
class Asura_Vector_3;
class Asura_VolumeGroup;

// pdbx: 0x1C5CF, 16 bytes, vtable 0x0192E654
class Asura_Default_SB_Sound {
public:
    // match: 0x00C63540
    Asura_Default_SB_Sound() {}
    // match: 0x00C63640
    virtual ~Asura_Default_SB_Sound() {} // vtable +0x00
    void Clear();
    bool IsValid() const;
    // match: 0x00C63590
    virtual unsigned int GetID() const { return 0xFFFF; } // vtable +0x04
    /* 0x0004 */ unsigned int m_uStream;
    /* 0x0008 */ float m_fVolume;
    /* 0x000C */ unsigned int m_uMixerChannel;
};

// pdbx: 0x1C5EC, 132 bytes, vtable 0x0192E644
class Asura_Positional_SB_Sound : public Asura_Default_SB_Sound {
public:
    // match: 0x00C634C0
    Asura_Positional_SB_Sound() {}
    // match: 0x00C637A0
    virtual ~Asura_Positional_SB_Sound() {}
    void Shutdown();
    bool IsActive() const;
    bool IsSphere() const;
    bool IsCylinder() const;
    bool Contains(const Asura_Vector_3 &xPos) const;
    float GetVolumeWeighting(const Asura_Vector_3 &xPosition) const;
    virtual unsigned int GetID() const;
    virtual void Clear(); // vtable +0x08
    /* 0x0010 */ int m_iType;
    /* 0x0014 */ Asura_Bounding_Box m_xInnerBox;
    /* 0x002C */ Asura_Bounding_Box m_xOuterBox;
    /* 0x0044 */ Asura_Quat m_xOrient;
    /* 0x0054 */ float m_fInnerRadius;
    /* 0x0058 */ float m_fOuterRadius;
    /* 0x005C */ Asura_Vector_3 m_xPosition;
    /* 0x0068 */ float m_fInnerHeight;
    /* 0x006C */ float m_fOuterHeight;
    /* 0x0070 */ unsigned int m_uFlags;
    /* 0x0074 */ int m_iPriority;
    /* 0x0078 */ Asura_VolumeGroup *m_pxClipVolume;
    /* 0x007C */ unsigned int m_uID;
    /* 0x0080 */ unsigned int m_uGuid;
};

// pdbx: 0x1C5F1, 20 bytes
class Asura_Desired_SB_Sound {
public:
    bool IsValid();
    bool IsDefaultSound();
    void Clear();
    /* 0x0000 */ int m_iIndex;
    /* 0x0004 */ int m_iPriority;
    /* 0x0008 */ float m_fWeight;
    /* 0x000C */ unsigned int m_uStream;
    /* 0x0010 */ unsigned int m_uID;
};

// pdbx: 0x1C605, 1 bytes
class Asura_StreamingBackgroundSound_System {
    friend class Asura_Chunk_StreamingBackgroundSound;
    friend class Asura_Chunk_StreamingBackgroundSound_InGame;
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void StopAll();
    static void Update();
    static int GetNumberOfSounds();
    static Asura_Positional_SB_Sound *GetSound(int iIndex);
    static Asura_Positional_SB_Sound *GetSoundByID(unsigned int uID);
    static int GetSoundIndexFromID(unsigned int uID);
    static Asura_Default_SB_Sound *GetDefaultSound();
    static void SetDefaultPerLightSet(bool bDefaultPerLightSet);
    static bool GetDefaultPerLightSet();
    static void SetStopDuringMusic(bool bStopDuringMusic);
    static bool GetStopDuringMusic();
    // match: 0x00C63680
    static int GenerateID() { return s_uNextID++; }
    static void HandleMessage(const Asura_Message *pxMessage);
    static float GetMixerVolume(int);
    static void Debug_GetBgdSoundInfo(const unsigned int uIndex, char *const szName, float &fVolume);
    static void Debug_RenderInfo(Asura_Vector_2 xTopLeft, Asura_Vector_2 xBottomRight);
private:
    static void TestVolumeTree();
    static bool VolumeTreeCallback(unsigned short usIndex);
    static int ComparePriorityAndWeight(int iPriority1, float fWeight1, int iPriority2, float fWeight2);
    static bool IsMusicPlaying();
    static void ClearDesiredSounds();
    static unsigned int s_uFlags;
    static int s_iNumberOfSounds;
    static unsigned int s_uNextID;
    static Asura_Positional_SB_Sound *s_pxSounds;
    static Asura_Default_SB_Sound s_xDefaultSound;
    static Asura_Desired_SB_Sound s_axDesiredSounds[2];
    static Asura_AABB_Tree *s_pxVolumeTree;
    static Asura_Vector_3 s_xVolumeTreeTestPos;
    static Asura_Active_SB_Sound *s_apxActiveSounds[2];
};

// guess: Asura_Active_SB_Sound: out-of-line functions in Asura_StreamingBackgroundSound_System.cpp (18)
// pdbx: 0x1C642, 152 bytes, vtable 0x019A0764
class Asura_Active_SB_Sound : public Asura_Positional_SB_Sound {
public:
    enum AASBS_STATE {
        AASBS_STATE_PREPARING = 0,
        AASBS_STATE_PLAYING = 1,
        AASBS_STATE_KEYOFF = 2,
        AASBS_STATE_FINISHED = 3,
    };
    Asura_Active_SB_Sound(const Asura_Positional_SB_Sound *pxBase);
    Asura_Active_SB_Sound(const Asura_Default_SB_Sound *pxBase);
private:
    Asura_Active_SB_Sound();
public:
    virtual ~Asura_Active_SB_Sound();
    void Update();
    void KeyOff();
    bool IsKeyedOff();
    bool CanDelete();
    void SetVolumeScale(float fScale);
    bool IsAntiSound();
    bool HasPosition();
    float GetFinalVolume();
    int GetState();
private:
    static const float fAASBS_MAX_VOLUME_DELTA;
public:
private:
    virtual void Clear();
    void CreateAudioVoice();
    void UpdateVolume();
    float GetMixerChannelVolume();
    float GetMixerChannelMixerWetDry();
    float GetMixerChannelReverbSendLevel();
    /* 0x0084 */ bool m_bHasPosition;
    /* 0x0088 */ int m_iSoundHandle;
    /* 0x008C */ Asura_Active_SB_Sound::AASBS_STATE m_eState;
    /* 0x0090 */ float m_fCurrentVolume;
    /* 0x0094 */ float m_fVolumeScale;
};

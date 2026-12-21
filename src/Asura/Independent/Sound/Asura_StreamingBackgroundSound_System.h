#pragma once

class Asura_AABB_Tree;
class Asura_Active_SB_Sound;
class Asura_Message;
class Asura_Vector_2;
class Asura_Vector_3;
class Asura_VolumeGroup;





















































// vtable: 0x0192E654
// 0x1C5CF: 16 bytes, unique name VAsura_Default_SB_Sound@@, property 0x0226
class Asura_Default_SB_Sound {
    /* 0x0000 */ // vfptr (<vtshape 2> *)
public:

    // match: 0x00C63540
    Asura_Default_SB_Sound() {}
    virtual ~Asura_Default_SB_Sound() {} // vtable +0x00
    // match: 0x011CC680
    void Clear()
    {
        m_uStream = 0;
        m_fVolume = 1.0f;
        m_uMixerChannel = 0;
    }
    // match: 0x011CDFB0
    bool IsValid() const
    {
        return m_uStream != 0;
    }
    // match: 0x00C63590
    virtual unsigned int GetID() const
    {
        return 0xFFFF;
    }
    /* 0x0004 */ unsigned int m_uStream;
    /* 0x0008 */ float m_fVolume;
    /* 0x000C */ unsigned int m_uMixerChannel;
};


// vtable: 0x0192E644
// 0x1C5EC: 132 bytes, unique name VAsura_Positional_SB_Sound@@, property 0x0226
class Asura_Positional_SB_Sound : public Asura_Default_SB_Sound {
    // base Asura_Default_SB_Sound at 0
public:





    // match: 0x00C634C0
    Asura_Positional_SB_Sound() {}
    virtual ~Asura_Positional_SB_Sound() {}
    void Shutdown();
    bool IsActive() const;
    bool IsSphere() const;
    bool IsCylinder() const;
    bool Contains(const Asura_Vector_3 &) const;
    float GetVolumeWeighting(const Asura_Vector_3 &) const;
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




































// 0x1C5F1: 20 bytes, unique name VAsura_Desired_SB_Sound@@, property 0x0200
class Asura_Desired_SB_Sound {
public:

    // match: 0x011CD010
    bool IsValid()
    {
        if (IsDefaultSound()) {

            return m_uStream != 0;
        }
        return m_uID != 0;
    }
    // match: 0x011CD090
    bool IsDefaultSound()
    {
        return m_uID == 0xFFFFu;
    }
    // match: 0x011CC6F0
    void Clear()
    {
        m_iIndex = -1;
        m_iPriority = -2;
        m_fWeight = 0.0f;
        m_uStream = 0u;
        m_uID = 0u;
    }
    /* 0x0000 */ int m_iIndex;
    /* 0x0004 */ int m_iPriority;
    /* 0x0008 */ float m_fWeight;
    /* 0x000C */ unsigned int m_uStream;
    /* 0x0010 */ unsigned int m_uID;
};


























// 0x1C605: 1 bytes, unique name VAsura_StreamingBackgroundSound_System@@, property 0x0200
class Asura_StreamingBackgroundSound_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void StopAll();
    static void Update();
    static int GetNumberOfSounds();
    static Asura_Positional_SB_Sound *GetSound(int);
    static Asura_Positional_SB_Sound *GetSoundByID(unsigned int);
    static int GetSoundIndexFromID(unsigned int);

    // match: 0x011CD0E0
    static Asura_Default_SB_Sound *GetDefaultSound() { return &Asura_StreamingBackgroundSound_System::s_xDefaultSound; }
    static void SetDefaultPerLightSet(bool);
    static bool GetDefaultPerLightSet();
    static void SetStopDuringMusic(bool);
    static bool GetStopDuringMusic();
    friend class Asura_Chunk_StreamingBackgroundSound;
    friend class Asura_Chunk_StreamingBackgroundSound_InGame;

    // match: 0x00C63680
    static int GenerateID() { return s_uNextID++; }
    static void HandleMessage(const Asura_Message *);
    static float GetMixerVolume(int);
    static void Debug_GetBgdSoundInfo(const unsigned int, char *const, float &);
    static void Debug_RenderInfo(const Asura_Vector_2, const Asura_Vector_2);
private:
    static void TestVolumeTree();
    static bool VolumeTreeCallback(unsigned short);
    static int ComparePriorityAndWeight(int, float, int, float);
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

// guess: Asura_Active_SB_Sound: its out-of-line functions are in asura_streamingbackgroundsound_system.cpp (18)
// vtable: 0x019A0764
// 0x1C642: 152 bytes, unique name VAsura_Active_SB_Sound@@, property 0x0236
class Asura_Active_SB_Sound : public Asura_Positional_SB_Sound {
    // base Asura_Positional_SB_Sound at 0
public:
    Asura_Active_SB_Sound(const Asura_Positional_SB_Sound *);
    Asura_Active_SB_Sound(const Asura_Default_SB_Sound *);
private:
    Asura_Active_SB_Sound();
public:
    virtual ~Asura_Active_SB_Sound();
    void Update();
    void KeyOff();
    bool IsKeyedOff();
    bool CanDelete();
    void SetVolumeScale(float);
    bool IsAntiSound();
    bool HasPosition();
    float GetFinalVolume();
    int GetState();
private:
    static const float fAASBS_MAX_VOLUME_DELTA;
    // 0x1C5D8: 4 bytes, unique name W4AASBS_STATE@Asura_Active_SB_Sound@@, property 0x0208
    enum AASBS_STATE /* : int */ {
        AASBS_STATE_PREPARING = 0,
        AASBS_STATE_PLAYING = 1,
        AASBS_STATE_KEYOFF = 2,
        AASBS_STATE_FINISHED = 3,
    };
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

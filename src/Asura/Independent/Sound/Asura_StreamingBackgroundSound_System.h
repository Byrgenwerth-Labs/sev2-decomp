#pragma once

class Asura_AABB_Tree;
class Asura_Active_SB_Sound;
class Asura_Message;
class Asura_VolumeGroup;

// vtable: 0x0192E654
class Asura_Default_SB_Sound {
public:
    Asura_Default_SB_Sound() {}
    virtual ~Asura_Default_SB_Sound() {}
    void Clear()
    {
        m_uStream = 0;
        m_fVolume = 0.0f;
        m_uMixerChannel = 0;
    }
    bool IsValid() const
    {
        return m_uStream != 0;
    }
    virtual unsigned int GetID() const
    {
        return 0;
    }

    unsigned int m_uStream;
    float m_fVolume;
    unsigned int m_uMixerChannel;
};

// vtable: 0x0192E644
class Asura_Positional_SB_Sound : public Asura_Default_SB_Sound {
public:
    Asura_Positional_SB_Sound() {}
    virtual ~Asura_Positional_SB_Sound() {}
    void Shutdown();
    bool IsActive() const;
    bool IsSphere() const;
    bool IsCylinder() const;
    bool Contains(const Asura_Vector_3 &vPos) const;
    float GetVolumeWeighting(const Asura_Vector_3 &vPos) const;
    virtual unsigned int GetID() const;
    virtual void Clear();

    int m_iType;
    Asura_Bounding_Box m_xInnerBox;
    Asura_Bounding_Box m_xOuterBox;
    Asura_Quat m_xOrient;
    float m_fInnerRadius;
    float m_fOuterRadius;
    Asura_Vector_3 m_xPosition;
    float m_fInnerHeight;
    float m_fOuterHeight;
    unsigned int m_uFlags;
    int m_iPriority;
    Asura_VolumeGroup *m_pxClipVolume;
    unsigned int m_uID;
    unsigned int m_uGuid;
};

class Asura_Desired_SB_Sound {
public:
    bool IsValid()
    {
        return m_uStream != 0;
    }
    bool IsDefaultSound()
    {
        return m_iIndex == -1;
    }
    void Clear()
    {
        m_iIndex = -1;
        m_iPriority = 0;
        m_fWeight = 0.0f;
        m_uStream = 0;
        m_uID = 0;
    }

    int m_iIndex;
    int m_iPriority;
    float m_fWeight;
    unsigned int m_uStream;
    unsigned int m_uID;
};

class Asura_StreamingBackgroundSound_System {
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
    static Asura_Default_SB_Sound *GetDefaultSound() { return &s_xDefaultSound; }
    static void SetDefaultPerLightSet(bool bPerLightSet);
    static bool GetDefaultPerLightSet();
    static void SetStopDuringMusic(bool bStop);
    static bool GetStopDuringMusic();
    static int GenerateID() { return static_cast<int>(++s_uNextID); }
    static void HandleMessage(const Asura_Message *pxMsg);
    static float GetMixerVolume(int iMixer);
    static void Debug_GetBgdSoundInfo(const unsigned int uIndex, char *const szBuf, float &fVol);
    static void Debug_RenderInfo(const Asura_Vector_2 xTopLeft, const Asura_Vector_2 xBottomRight);

private:
    static void TestVolumeTree();
    static bool VolumeTreeCallback(unsigned short uIndex);
    static int ComparePriorityAndWeight(int iPrioA, float fWeightA, int iPrioB, float fWeightB);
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

// vtable: 0x019A0764
class Asura_Active_SB_Sound : public Asura_Positional_SB_Sound {
public:
    Asura_Active_SB_Sound(const Asura_Positional_SB_Sound *pxSound);
    Asura_Active_SB_Sound(const Asura_Default_SB_Sound *pxSound);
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
    enum AASBS_STATE {
        AASBS_STATE_PREPARING = 0,
        AASBS_STATE_PLAYING = 1,
        AASBS_STATE_KEYOFF = 2,
        AASBS_STATE_FINISHED = 3
    };
    virtual void Clear();
};

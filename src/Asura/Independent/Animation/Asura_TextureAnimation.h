#pragma once

#include "Rendering/Asura_Colour.h"
#include "Core/Resources/Asura_ResourceSet.h"
class Asura_Message;
template <typename T1, typename T2, int N1> class Asura_ResourceSet;
class Asura_TextureAnimation;
class Asura_TextureAnimationController;
class Asura_TextureAnimationController_SelfIllumination;
struct Asura_TextureAnimationFrame;
struct Asura_TextureAnimationOutput;
struct Asura_TextureAnimationOutputComplete;
class Asura_TextureAnimationSequence;
class Asura_TextureAnimation_Handler;

// pdbx: 0x6CF8, 1 bytes
class Asura_TextureAnimation_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    static bool NewAnimation(const char *pszName, Asura_TextureAnimation *&pxOutputAnim);
    static Asura_TextureAnimation *GetAnimationByHash(unsigned int);
    static int GetNumberOfAnimations();
    static bool GetAnimationState(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutput *pxOutput);
    static unsigned int GetMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int uInitialFlags);
    static bool GetChangedMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int *puOutputAddedFlags, unsigned int *puOutputRemovedFlags);
    static void ResetAnimationControllers();
    static void HandleMessage(const Asura_Message *pxMessage);
    static Asura_TextureAnimation_Handler &GetCurrentHandler();
private:
    static Asura_TextureAnimation_Handler s_xHandler;
};

// pdbx: 0x6224, 20 bytes
class Asura_TextureAnimationController {
    friend class Asura_TextureAnimation;
public:
    Asura_TextureAnimationController();
    ~Asura_TextureAnimationController();
    void SetSequence(unsigned int uSequence);
    // match: 0x00BCA320
    unsigned int GetSequence() const { return m_uSequence; }
    // match: 0x00BC9550
    void SetSpeed(float fSpeed) { m_fSpeed = fSpeed; }
    float GetSpeed() const;
    // match: 0x00B74740
    void UpdateTimer(const float fFrameTime) { m_fTimer += m_fSpeed * fFrameTime; }
    void Reset();
    void SetSelfIllumination(float fContribution, float fColourise, const Asura_RGBA &xColour);
    void SetSelfIlluminationEnable(bool bEnable);
    // match: 0x00CB9260
    const Asura_TextureAnimationController_SelfIllumination *GetSelfIllumination() const { return m_pxSelfIllumination; }
private:
    void DeleteSelfIllumination();
    /* 0x0000 */ mutable float m_fTimer;
    /* 0x0004 */ unsigned int m_uFrameStamp;
    /* 0x0008 */ unsigned int m_uSequence;
    /* 0x000C */ float m_fSpeed;
    /* 0x0010 */ Asura_TextureAnimationController_SelfIllumination *m_pxSelfIllumination;
};
// pdbx: 0x6D28, 40 bytes
class Asura_TextureAnimation {
public:
    Asura_TextureAnimation();
    ~Asura_TextureAnimation();
    void Initialise(const char *pszName);
    bool GetAnimationState(const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutputComplete *pxOutput) const;
    const char *GetName() const;
    unsigned int GetHashID() const;
    // match: 0x00BC97C0
    void ResetAnimationController() { m_xAnimController.Reset(); }
    // match: 0x00BC9490
    void SetSequence(unsigned int uSequence) { m_xAnimController.SetSequence(uSequence); }
    // match: 0x00BC94F0
    void SetSpeed(float fSpeed) { m_xAnimController.SetSpeed(fSpeed); }
    void UpdateGlobalControllerTimer();
private:
    friend class Asura_Chunk_TextureAnimation;
    /* 0x0000 */ Asura_String m_xName;
    /* 0x000C */ unsigned int m_uNumberOfSequences;
    /* 0x0010 */ Asura_TextureAnimationSequence *m_pxSequences;
    /* 0x0014 */ Asura_TextureAnimationController m_xAnimController;
};

// pdbx: 0x6D70, 16 bytes
class Asura_TextureAnimationSequence {
    friend class Asura_TextureAnimation;
public:
    Asura_TextureAnimationSequence();
    ~Asura_TextureAnimationSequence();
    // match: 0x00BCA360
    float GetDuration() const { return m_fDuration; }
    Asura_TextureAnimationSequence &operator=(const Asura_TextureAnimationSequence &xSeq);
private:
    friend class Asura_Chunk_TextureAnimation;
    /* 0x0000 */ unsigned int m_uNumberOfFrames;
    /* 0x0004 */ Asura_TextureAnimationFrame *m_pxFrames;
    /* 0x0008 */ float m_fDuration;
    union {
        /* 0x000C */ unsigned int m_uFlags;
        struct {
            /* 0x000C:0 */ unsigned int m_bLoop : 1;
            /* 0x000C:1 */ unsigned int m_bInterpolate : 1;
            /* 0x000C:2 */ unsigned int m_bRandom : 1;
            /* 0x000C:3 */ unsigned int m_bLoopBackAndForth : 1;
        };
    };
};

// pdbx: 0x6D61, 28 bytes
class Asura_TextureAnimationController_SelfIllumination {
public:
    Asura_TextureAnimationController_SelfIllumination();
    // match: 0x00BCACA0
    void SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }
    // match: 0x00BCABA0
    void Set(float fContribution, float fColourise, const Asura_RGBA &xColour)
    {
        m_fContribution = fContribution;
        m_fColourise = fColourise;
        m_xColour = xColour;
        m_bEnabled = true;
    }
    // match: 0x00CB92A0
    float GetContribution() const { return m_fContribution; }
    // match: 0x00CB92E0
    float GetColourise() const { return m_fColourise; }
    // match: 0x00CB9320
    const Asura_RGBA &GetColour() const { return m_xColour; }
    // match: 0x00CB9360
    bool IsEnabled() const { return m_bEnabled; }
private:
    /* 0x0000 */ float m_fContribution;
    /* 0x0004 */ float m_fColourise;
    /* 0x0008 */ Asura_RGBA m_xColour;
    /* 0x0018 */ bool m_bEnabled;
};

// guess: Asura_Message_EnvironmentTextureAnimation: read by 2 modules; narrowest common header (370 readers)
// pdbx: 0x6D0F, 8 bytes
struct Asura_Message_EnvironmentTextureAnimation {
    /* 0x0000 */ unsigned int m_uAnimHash;
    /* 0x0004 */ short m_sSpeed;
    /* 0x0006 */ unsigned char m_ucSequence;
};

// guess: Asura_TextureAnimationFrame: read by 2 modules; narrowest common header (370 readers)
// pdbx: 0x6D72, 20 bytes
struct Asura_TextureAnimationFrame {
    /* 0x0000 */ float m_fU;
    /* 0x0004 */ float m_fV;
    /* 0x0008 */ float m_fTime;
    /* 0x000C */ unsigned int m_uAddedMaterialFlags;
    /* 0x0010 */ unsigned int m_uRemovedMaterialFlags;
};

// pdbx: 0x6D2C, 8 bytes
struct Asura_TextureAnimationOutput {
    Asura_TextureAnimationOutput();
    /* 0x0000 */ float m_fUOffset;
    /* 0x0004 */ float m_fVOffset;
};

// pdbx: 0x22ABA, 16 bytes
struct Asura_TextureAnimationOutputComplete {
    /* 0x0000 */ float m_fUOffset;
    /* 0x0004 */ float m_fVOffset;
    /* 0x0008 */ unsigned int m_uAddedMaterialFlags;
    /* 0x000C */ unsigned int m_uRemovedMaterialFlags;
};

// guess: Asura_TextureAnimation_Handler: out-of-line functions in Asura_TextureAnimation.cpp (12)
// pdbx: 0x6D0D, 1 bytes
class Asura_TextureAnimation_Handler {
public:
    void Update();
    void Update(const Asura_Message_EnvironmentTextureAnimation *pxData);
    bool NewAnimation(const char *pszName, Asura_TextureAnimation *&pxOutputAnim);
    Asura_TextureAnimation *GetAnimationByHash(unsigned int uHash);
    int GetNumberOfAnimations();
    bool GetAnimationState(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutput *pxOutput);
    unsigned int GetMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int uInitialFlags);
    bool GetChangedMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int *puOutputAddedFlags, unsigned int *puOutputRemovedFlags);
    void ResetAnimationControllers();
private:
    bool UpdateCachedAnimationState(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController);
    static void ResetAnimationControllersCallback(unsigned int uHash, Asura_TextureAnimation *pxAnim);
    static void UpdateAnimationControllersCallback(unsigned int uHash, Asura_TextureAnimation *pxAnim);
    static Asura_ResourceSet<Asura_TextureAnimation,unsigned int,10> s_xAnimSet;
};

// match: 0x00C653E0
inline bool Asura_TextureAnimation_System::NewAnimation(const char *pszName, Asura_TextureAnimation *&pxOutputAnim)
{
    return GetCurrentHandler().NewAnimation(pszName, pxOutputAnim);
}

// match: 0x00C65440
inline Asura_TextureAnimation_Handler &Asura_TextureAnimation_System::GetCurrentHandler()
{
    return s_xHandler;
}

// match: 0x00C65480
inline const char *Asura_TextureAnimation::GetName() const
{
    return m_xName.GetString();
}

// match: 0x00CB67C0
inline bool Asura_TextureAnimation_System::GetAnimationState(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, Asura_TextureAnimationOutput *pxOutput)
{
    return GetCurrentHandler().GetAnimationState(uAnimHash, pxController, pxOutput);
}

// match: 0x00CB6880
inline unsigned int Asura_TextureAnimation_System::GetMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int uInitialFlags)
{
    return GetCurrentHandler().GetMaterialFlags(uAnimHash, pxController, uInitialFlags);
}

// match: 0x00CB91F0
inline bool Asura_TextureAnimation_System::GetChangedMaterialFlags(unsigned int uAnimHash, const Asura_TextureAnimationController *pxController, unsigned int *puOutputAddedFlags, unsigned int *puOutputRemovedFlags)
{
    return GetCurrentHandler().GetChangedMaterialFlags(uAnimHash, pxController, puOutputAddedFlags, puOutputRemovedFlags);
}

// match: 0x011E6A20
inline void Asura_TextureAnimation_System::Update()
{
    GetCurrentHandler().Update();
}

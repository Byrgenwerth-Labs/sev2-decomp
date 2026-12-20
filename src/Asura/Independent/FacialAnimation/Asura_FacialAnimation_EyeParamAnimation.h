#pragma once

enum {
    ASURA_FACIALANIMATION_EYE_LEFTRIGHT,
    ASURA_FACIALANIMATION_EYE_UPDOWN,
    ASURA_FACIALANIMATION_EYE_FOCUS,
    ASURA_FACIALANIMATION_EYE_CLOSE,
    ASURA_FACIALANIMATION_EYE_SQUINT,
    ASURA_FACIALANIMATION_EYE_BALANCE,
    ASURA_FACIALANIMATION_EYE_TARGETMIX,
    ASURA_FACIALANIMATION_EYE_NUMPARAM
};

class Asura_Chunk_Stream;

class Asura_FacialAnimation_EyeParamAnimation_KeyFrame {
public:
    // match: 0x013DB790
    Asura_FacialAnimation_EyeParamAnimation_KeyFrame() {}
    Asura_FacialAnimation_EyeParamAnimation_KeyFrame(const float, const float);
    Asura_FacialAnimation_EyeParamAnimation_KeyFrame(const Asura_FacialAnimation_EyeParamAnimation_KeyFrame &);
    Asura_FacialAnimation_EyeParamAnimation_KeyFrame &operator=(const Asura_FacialAnimation_EyeParamAnimation_KeyFrame &);
    // match: 0x013DB480
    float GetTime() const { return m_fTime; }
    // match: 0x013DB4C0
    float GetValue() const { return m_fValue; }
    // match: 0x013DB7D0
    void Set(const float fTime, const float fValue) { m_fTime = fTime; m_fValue = fValue; }

private:
    float m_fTime;
    float m_fValue;
};

class Asura_FacialAnimation_EyeParamAnimation {
public:
    Asura_FacialAnimation_EyeParamAnimation();

private:
    Asura_FacialAnimation_EyeParamAnimation(const Asura_FacialAnimation_EyeParamAnimation &);

public:
    ~Asura_FacialAnimation_EyeParamAnimation();
    bool CalculateValue(const float, float &) const;
    unsigned int GetNumKeyFrames() const;
    const Asura_FacialAnimation_EyeParamAnimation_KeyFrame &GetKeyFrame(unsigned int) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;

private:
    unsigned int m_uNumKeyFrames;
    Asura_FacialAnimation_EyeParamAnimation_KeyFrame *m_pxKeyFrames;
    static const unsigned int s_uChunkVersion;
    Asura_FacialAnimation_EyeParamAnimation &operator=(const Asura_FacialAnimation_EyeParamAnimation &);
};

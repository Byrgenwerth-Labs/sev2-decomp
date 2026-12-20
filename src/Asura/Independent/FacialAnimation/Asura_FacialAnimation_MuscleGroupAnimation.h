#pragma once

class Asura_Chunk_Stream;

class Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame {
public:
    // match: 0x013DEC40
    Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame() {}
    Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame(const float, const float, const float);
    Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame(const Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame &);
    Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame &operator=(const Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame &);
    // match: 0x013DE8C0
    float GetTime() const { return m_fTime; }
    // match: 0x013DE900
    float GetWeight() const { return m_fWeight; }
    // match: 0x013DE940
    float GetBalance() const { return m_fBalance; }
    // match: 0x013DEC80
    void Set(const float fTime, const float fWeight, const float fBalance) { m_fTime = fTime; m_fWeight = fWeight; m_fBalance = fBalance; }

private:
    float m_fTime;
    float m_fWeight;
    float m_fBalance;
};

class Asura_FacialAnimation_MuscleGroupAnimation {
public:
    Asura_FacialAnimation_MuscleGroupAnimation();
    Asura_FacialAnimation_MuscleGroupAnimation(const unsigned int, Asura_Chunk_Stream &);

private:
    Asura_FacialAnimation_MuscleGroupAnimation(const Asura_FacialAnimation_MuscleGroupAnimation &);

public:
    ~Asura_FacialAnimation_MuscleGroupAnimation();
    bool CalculateWeightAndBalance(const float, float &, float &) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;

private:
    unsigned int m_uNumKeyFrames;
    Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame *m_pxKeyFrames;
    static const unsigned int s_uChunkVersion;
    Asura_FacialAnimation_MuscleGroupAnimation &operator=(const Asura_FacialAnimation_MuscleGroupAnimation &);
};

#pragma once












class Asura_Animation_SoundInstance {
public:
    // match: 0x00B8B440
    // Asura_Animation_SoundInstance::Initialise
    void Initialise()
    {
        m_iHandle = -1;
        m_iAnimSoundID = -1;
        m_uEventHash = 0;
        m_uAnimHash = 0;
        m_uMarkerPosHash = 0;
        m_bUpdatedThisFrame = 0;
        m_bDialogue = 0;
        m_bLoopedSound = 0;
        m_bFollowSkin = 0;
        m_bStopIfAnimStops = 0;
        m_pxNext = NULL;
    }

    void StopSound();

    int m_iHandle;
    int m_iAnimSoundID;
    unsigned int m_uEventHash;
    unsigned int m_uAnimHash;
    unsigned int m_uMarkerPosHash;
    unsigned int m_bUpdatedThisFrame : 1;
    unsigned int m_bDialogue : 1;
    unsigned int m_bLoopedSound : 1;
    unsigned int m_bFollowSkin : 1;
    unsigned int m_bStopIfAnimStops : 1;
    Asura_Animation_SoundInstance *m_pxNext;
};

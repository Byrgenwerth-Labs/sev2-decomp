#pragma once

#include "FMV/Asura_VideoToTexture.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"

class Asura_Bounding_Rectangle;
class Asura_Chunk_Stream;
class Asura_GUIMenu_Root;
template <typename T> class Asura_LinkList;
struct Asura_Message_GUIMenu_Notify;
class Asura_String;

// guess: Asura_GUIMenu_Element_FMV: out-of-line functions in Asura_GUIMenu_Element_FMV.cpp (13)
// pdbx: 0x24E4B, 268 bytes, vtable 0x01969F48
class Asura_GUIMenu_Element_FMV : public Asura_GUIMenu_Element_Image {
public:
    typedef Asura_GUIMenu_Element_Image PARENT;
    Asura_GUIMenu_Element_FMV();
    virtual ~Asura_GUIMenu_Element_FMV();
    virtual void Render(unsigned int uState);
    virtual void Render(unsigned int uState, const Asura_Bounding_Rectangle &xBounds);
    virtual void Copy(const Asura_GUIMenu_Root *pxSource);
    virtual void Update(float fElapsedTime);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion);
    virtual bool OnInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    virtual bool OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage);
    void SetFMVFilename(Asura_String xFilename);
    Asura_String GetFMVFilename();
    void Play();
    void Stop();
    void RegisterFMV();
    void SetLoop(bool);
    bool GetLoop();
    void SetPlaySound(bool);
    bool GetPlaySound();
    void SetAlphaFlag(bool);
    bool GetAlphaFlag() const;
    void SetSoundTrackIndex(unsigned int);
    unsigned int GetSoundTrackIndex();
private:
    /* 0x00F0 */ Asura_String m_xFMVName;
    /* 0x00FC */ unsigned int m_uSoundTrackIndex;
    /* 0x0100 */ bool m_bPlaySound;
    /* 0x0101 */ bool m_bLoop;
    /* 0x0102 */ bool m_bAlpha;
    /* 0x0104 */ int m_iHandle;
    /* 0x0108 */ bool m_bPlaying;
    /* 0x0109 */ bool m_bFMVAllowAutoplayInUpdate;
};

// guess: Asura_GUIMenu_FMV_System: out-of-line functions in Asura_GUIMenu_Element_FMV.cpp (16)
// pdbx: 0x1DD26, 1 bytes
class Asura_GUIMenu_FMV_System {
public:
    enum GUIMENU_FMV_HANDLE {
        GUIMENU_FMV_HANDLE_NONE = -1,
    };
    class Asura_GUIMenu_FMV {
    public:
        /* 0x0000 */ Asura_VideoToTexture *m_pxVideoToTexture;
        /* 0x0004 */ Asura_VideoToTexture::ASURA_FMV_FLAGS m_eFlags;
        /* 0x0008 */ int m_iTextureRTIndex;
        /* 0x000C */ unsigned int m_uFilenameHash;
        /* 0x0010 */ Asura_String m_xFilename;
        /* 0x001C */ unsigned int m_uSoundTrackIndex;
        /* 0x0020 */ int m_iHandle;
        /* 0x0024 */ int m_iRegisterCount;
        /* 0x0028 */ int m_iPlayCount;
        /* 0x002C */ unsigned int m_uHeartBeatFrameNum;
        /* 0x0030 */ unsigned int m_uFrameNumStarted;
        /* 0x0034 */ bool m_bInvalid;
    };
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static int RegisterFMV(Asura_String xFilename, int iTextureRTIndex, unsigned int uSoundTrackIndex, bool bPlaySound, bool bLoop, bool bAlpha);
    static void DeregisterFMV(int &iHandle);
    static bool IsPlaying(int iHandle);
    static bool Play(int iHandle);
    static void Stop(int iHandle);
    static bool ValidateHandle(int &iHandle);
    static void HeartBeat(int iHandle);
    static Asura_VideoToTexture *GetVideoToTexture(int iHandle);
    static void StopAllForced();
    static unsigned int DebugOutput(unsigned int uCol, unsigned int uRow);
private:
    static Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *FindFMV(int iHandle);
    static void DeleteFMV(int iHandle);
    static Asura_LinkList<Asura_GUIMenu_FMV_System::Asura_GUIMenu_FMV *> s_xRegisteredFMV;
    static int s_iNextHandle;
    static unsigned int s_uNumMoviesPlaying;
};

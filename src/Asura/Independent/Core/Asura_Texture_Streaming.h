#pragma once

#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_TextureManagement.h"

class Asura_Animation;
class Asura_Entity_Renderable;
class Asura_Semaphore;
class Asura_String;

// pdbx: 0x18607, 40 bytes
class Asura_Streaming_Texture {
public:
    enum AST_STATUS {
        AST_NOTLOADED = 0,
        AST_LOADING = 1,
        AST_LOADED = 2,
        AST_FREENEXTFRAME = 3,
        AST_FREEIN2FRAMES = 4,
        AST_FREEIN3FRAMES = 5,
        AST_ERROR = 6,
    };
    void Initialise(unsigned int, int);
    // match: 0x00C64B00
    // Asura_Streaming_Texture::Initialise
    void Initialise(unsigned int uHashID, unsigned int uPositionInFile, unsigned int uFileSize, unsigned int uChunkFlags)
    {
        m_uHashID = uHashID;
        m_uPositionInFile = uPositionInFile;
        m_uFileSize = uFileSize;
        m_iTextureIndex = Asura_Texture_Management::GetIndexFromHashID(uHashID);
        m_uPriority = 0;
        m_uChunkFlags = uChunkFlags;
        m_uLastUsedFrameStamp = 0;
        m_eStatus = AST_NOTLOADED;
        m_bForceUnload = false;
        m_iTextureUsage = -1;
    }
    void AddTextureUsage(int);
    int GetTextureIndex() const;
    unsigned int GetPriority() const;
    unsigned int GetLastUsedFrameStamp() const;
    Asura_Streaming_Texture::AST_STATUS GetStatus() const;
    bool GetForceUnload();
    bool IsLoaded() const;
    const Asura_String *GetFilename() const;
    unsigned int GetHashID() const;
    unsigned int GetPositionInFile() const;
    unsigned int GetFileSize() const;
    unsigned int GetChunkFlags() const;
    int GetTextureUsage() const;
    void SetPriority(unsigned int uPriority);
    void SetStatus(Asura_Streaming_Texture::AST_STATUS eStatus);
    void SetForceUnload(bool bForceUnload);
    void SetPositionInFile(unsigned int);
    void SetFileSize(unsigned int);
    void SetChunkFlags(unsigned int);
    static void UpdateCurrentFrameStamp();
private:
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ unsigned int m_uPositionInFile;
    /* 0x0008 */ unsigned int m_uFileSize;
    /* 0x000C */ unsigned int m_uChunkFlags;
    /* 0x0010 */ int m_iTextureIndex;
    /* 0x0014 */ unsigned int m_uPriority;
    /* 0x0018 */ unsigned int m_uLastUsedFrameStamp;
    /* 0x001C */ Asura_Streaming_Texture::AST_STATUS m_eStatus;
    /* 0x0020 */ int m_iTextureUsage;
    /* 0x0024 */ bool m_bForceUnload;
    static unsigned int s_uCurrentFrameStamp;
};

// pdbx: 0x24DE8, 1 bytes
class Asura_Texture_Streaming_System {
    friend class Asura_Chunk_Texture_Streaming;
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void EarlyShutdown();
    static void Update();
    static bool IsTextureLoaded(int iTextureIndex);
    static bool IsTextureStreamed(int iTextureIndex);
    static bool IsTextureInError(int iTextureIndex);
    static bool ForceTextureLoad(int iTextureIndex, bool bReload);
    static unsigned int LoadHighestPriorityTexture();
    static void SetTexturePriorities();
    static void SetTexturePriority(int iTextureIndex, unsigned int uPriority);
    static void SetTexturePriority(Asura_Animation *pxAnimation, float fRelativePriority);
    static void SetMaterialTexturePriority(unsigned int uMaterialID, unsigned int uBasePriority, bool bRespectMaterialOverride);
    static unsigned int GetNumberOfStreamingTextures();
    static unsigned int GetHighestUnloadedPriority();
    static Asura_Streaming_Texture *GetStreamingTexture(unsigned int u);
    static const char *GetTextureStreamingFilename();
    static void SetLoadingDistance(const float fDistance);
    static float GetLoadingDistance();
    static void Test_SetLoadingDelay(float fDelay);
    static void Test_UnloadAll();
    static void SetMaxNumberOfLoadedTextures(unsigned int);
private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static bool ConsoleCommand_UnloadAll(bool bHelp);
    static void TextureStreamingThread(const void *pParam);
    static bool ShouldUpdatePriorities();
    static bool Platform_StartStreaming();
    static void Platform_EndStreaming();
    static void Platform_StreamTexture(Asura_Streaming_Texture &xTexture);
    static void Platform_UnloadTexture(unsigned int uTextureID);
    static void SetTexturePrioritiesForObjects();
    static void Platform_SetTexturePriority(Asura_Animation *pxAnimation, unsigned int uBasePriority);
    static int Platform_GetLargestFreeBlock();
    static unsigned int s_uNumberOfStreamingTextures;
    static Asura_Streaming_Texture s_axStreamingTextures[2048];
    static short s_asTextureIndexToStreamingConversion[2048];
    static Asura_Semaphore *s_pxLoadingThreadTerminated;
    static Asura_Semaphore *s_pxTextureLoadRequired;
    static Asura_Semaphore *s_pxLoadingThreadReady;
    static Asura_StringBuffer<128> s_xTextureStreamingFilename;
    static unsigned int s_uMaxNumberOfLoadedTextures;
    static unsigned int s_uNumberOfLoadedTextures;
    static unsigned int s_uTextureMemoryUsedInBytes;
    static float s_fMemoryUsedRatio;
    static bool s_bHasStartedStreaming;
    static float s_fObjectIncludeCameraRadius;
    static float s_fLoadingDistance;
};

// guess: Asura_Texture_Streaming_System_ObjectTexturePrioritiesFunctor: out-of-line functions in Asura_Texture_Streaming.cpp (2)
// pdbx: 0x2110C, 1 bytes
class Asura_Texture_Streaming_System_ObjectTexturePrioritiesFunctor {
public:
    void operator()(Asura_Entity_Renderable &xEntity);
    bool ShouldStop() const;
};

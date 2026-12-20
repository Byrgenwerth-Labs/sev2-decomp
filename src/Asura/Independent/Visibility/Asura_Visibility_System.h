#pragma once

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_OcclusionMap;
class Asura_OcclusionMesh;
class Asura_Vector_3;

// pdbx: 0x21AA, 4 bytes
class Asura_Visibility_Query {
public:
    Asura_Visibility_Query();
    bool IsPositionVisibleFromCurrentCamera(const Asura_Vector_3 &xPosition) const;
    bool IsSphereVisibleFromCurrentCamera(const Asura_Vector_3 &xPosition, const float fRadius) const;
    bool IsAABBVisibleFromCurrentCamera(const Asura_Bounding_Box &xAABB) const;
    bool IsAABBVisibleFromCameraIndex(const Asura_Bounding_Box &xAABB, unsigned int uCameraIndex) const;
private:
    void UpdateStamp(unsigned int uCurrentFrameStamp) const;
    /* 0x0000 */ unsigned int m_uLastVisibleFrameStamp;
};

// pdbx: 0x21BB, 1 bytes
class Asura_Visibility_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void FinishUpdate();
    static bool IsAABBVisible(const Asura_Bounding_Box &xAABB, bool bDoFrustumCheck, bool bDoAccurateCheck);
    static bool IsModuleLinkedInFromCurrentCamera(unsigned int uModuleIndex);
    static bool IsSkyboxVisibleFromCurrentCamera();
    static bool ShouldRenderEverything();
    static void ToggleRenderEverything();
    static void SetRenderEverything(bool);
    // match: 0x01150910
    static bool ShouldRenderInXRayMode() { return s_bXRayMode; }
    static void DebugRender();
    static bool LoadOcclusionMesh(Asura_Chunk_Stream &xStream, int iVersion);
    static void SetOcclusionMapSize(int iWidth, int iHeight);
    static bool ShouldUsePlatformVersion();
private:
    static void ThreadedUpdate();
    static void AddConsoleCommands();
    static bool s_bRenderEverything;
    static bool s_bFreezeCameraNode;
    static bool s_bXRayMode;
    static Asura_OcclusionMesh *s_pxOcclusionMesh;
    static Asura_OcclusionMap *s_pxOcclusionMap;
    static int s_iOcclusionMapW;
    static int s_iOcclusionMapH;
};

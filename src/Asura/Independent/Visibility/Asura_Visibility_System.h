#pragma once
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_OcclusionMap;
class Asura_OcclusionMesh;
class Asura_Vector_3;
// pdbx: 0x21AA, 4 bytes
class Asura_Visibility_Query {
public:
    // match: 0x00E5ED10
    Asura_Visibility_Query() : m_uLastVisibleFrameStamp(0) {}
    bool IsPositionVisibleFromCurrentCamera(const Asura_Vector_3 &xPosition) const;
    bool IsSphereVisibleFromCurrentCamera(const Asura_Vector_3 &xPosition, const float fRadius) const;
    bool IsAABBVisibleFromCurrentCamera(const Asura_Bounding_Box &xAABB) const;
    bool IsAABBVisibleFromCameraIndex(const Asura_Bounding_Box &xAABB, unsigned int uCameraIndex) const;
private:
    // match: 0x00E60290
    void UpdateStamp(unsigned int uCurrentFrameStamp) const
    {
        m_uLastVisibleFrameStamp = uCurrentFrameStamp + Asura_Random::GetIntU(10, 20);
    }
    /* 0x0000 */ mutable unsigned int m_uLastVisibleFrameStamp; // guess: mutable, UpdateStamp is const and writes it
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






































































// match: 0x011F0AC0
inline bool Asura_Visibility_Query::IsAABBVisibleFromCameraIndex(const Asura_Bounding_Box &xAABB, unsigned int uCameraIndex) const
{

    return IsAABBVisibleFromCurrentCamera(xAABB);
}
// match: 0x00E702E0
inline bool Asura_Visibility_Query::IsPositionVisibleFromCurrentCamera(const Asura_Vector_3 &xPosition) const
{
    return IsSphereVisibleFromCurrentCamera(xPosition, 0.0f);
}
// match: 0x00E70340
inline bool Asura_Visibility_Query::IsSphereVisibleFromCurrentCamera(const Asura_Vector_3 &xPosition, const float fRadius) const
{
    if (Asura_Camera::IsSphereInFrustum(xPosition, fRadius)) {

        const unsigned int uCurrentFrameStamp = Asura_Timers::GetFrameNumber();

        Asura_Bounding_Box xAABB;
        if (m_uLastVisibleFrameStamp >= uCurrentFrameStamp) return true;


        xAABB.SetToPoint(xPosition);
        xAABB.Grow(fRadius);

        if (Asura_Visibility_System::IsAABBVisible(xAABB, false, false)) {


            UpdateStamp(uCurrentFrameStamp);
            return true;
        }
    }

    return false;
}
// match: 0x00E601E0
inline bool Asura_Visibility_Query::IsAABBVisibleFromCurrentCamera(const Asura_Bounding_Box &xAABB) const
{
    if (Asura_Camera::IsAABBInFrustum(xAABB)) {
        const unsigned int uCurrentFrameStamp = Asura_Timers::GetFrameNumber();


        if (m_uLastVisibleFrameStamp >= uCurrentFrameStamp) {
            return true;
        }
        if (Asura_Visibility_System::IsAABBVisible(xAABB, false, false)) {

            UpdateStamp(uCurrentFrameStamp);
            return true;
        }
    }

    return false;

}

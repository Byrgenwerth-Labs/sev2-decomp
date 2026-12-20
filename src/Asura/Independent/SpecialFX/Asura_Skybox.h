#pragma once

class Asura_ClientEntity_PhysicalObject;
template <typename T> class Asura_Hashed_List;
class Asura_Skin_Instance;
class Asura_String;

// pdbx: 0x18684, 1 bytes
class Asura_Skybox {
public:
    enum ASURA_SKYBOX_TEXTURES {
        ASURA_SKYBOX_DN = 0,
        ASURA_SKYBOX_FR = 1,
        ASURA_SKYBOX_BK = 2,
        ASURA_SKYBOX_LF = 3,
        ASURA_SKYBOX_RT = 4,
        ASURA_SKYBOX_UP = 5,
        ASURA_SKYBOX_FRACTALSKY = 6,
        ASURA_SKYBOX_FRACTALSKY_2 = 7,
        ASURA_SKYBOX_NUM_TEXTURES = 8,
    };
    struct SkyboxObject {
        SkyboxObject();
        ~SkyboxObject();
        /* 0x0000 */ Asura_Vector_3 m_xPosition;
        /* 0x000C */ Asura_Matrix_3x3 m_xOrientation;
        /* 0x0030 */ int m_iAnimFlags;
        /* 0x0034 */ unsigned int m_uShapeOrSkinID;
        /* 0x0038 */ unsigned int m_uAnimID;
        /* 0x003C */ unsigned int m_uLightSets;
        /* 0x0040 */ Asura_Skin_Instance *m_pxShapeInst;
        union {
            /* 0x0044 */ unsigned int m_uFlags;
            /* 0x0044:0 */ unsigned int m_bFullBright : 1;
        };
    };
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Render();
    static void SetTexture(const char *szName, int iFace);
    static void SetOrientationAroundYAxis(float fAngle);
    static void SetColours(float fRed, float fGreen, float fBlue);
    static void SetObjectColours(float fRed, float fGreen, float fBlue);
    static void SetBackTextureIsFrontUpsideDown(bool bBackIsFront);
    static void SetRightTextureIsLeftUpsideDown(bool bRightIsLeft);
    static void SetMirrorBelowHorizon(bool bMirror);
    // match: 0x00C56D40
    static void SetDrawClouds(bool bDrawClouds) { s_bDrawClouds = bDrawClouds; }
    static void SetUseSecondCloudTexture(bool);
    static const Asura_String &GetTexture(int);
    static void GetOrientationAroundYAxis(float &);
    static void GetColours(float &fRed, float &fGreen, float &fBlue);
    static void GetObjectColours(float &fRed, float &fGreen, float &fBlue);
    // match: 0x00C56D80
    static bool GetDrawClouds() { return s_bDrawClouds; }
    static float GetR();
    static float GetG();
    static float GetB();
    static bool GetIsUsingSecondClouds();
    static bool GetBackTextureIsFrontUpsideDown();
    static bool GetRightTextureIsLeftUpsideDown();
    static bool GetMirrorBelowHorizon();
    static unsigned int GetNumSkyboxTextures();
    static void AddSkyboxObject(Asura_ClientEntity_PhysicalObject *pxEntity);
    static void RemoveSkyboxObject(Asura_ClientEntity_PhysicalObject *pxEntity);
    static void SetSkyboxVisible(bool);
    static bool IsSkyboxVisible();
    static void RequestRenderSetup();
    // match: 0x00C57750
    static void SetSkyboxColour(float *pfColour)
    {
        for (int i = 0; i < 3; i++) {
            s_afSkyboxColour[i] = pfColour[i];
        }
    }
    static void GetSkyboxColour(float *);
    // match: 0x00C577C0
    static void SetHaze(float *pfColour1, float *pfColour2, bool bDisableHaze, bool bDisable2Haze, bool b1MirrorBelowHorizon, bool b2MirrorBelowHorizon)
    {
        for (int i = 0; i < 3; i++) {
            s_afHazeColour1[i] = pfColour1[i];
            s_afHazeColour2[i] = pfColour2[i];
        }
        s_bDisableHaze = bDisableHaze;
        s_bDisable2Haze = bDisable2Haze;
        s_b1MirrorBelowHorizon = b1MirrorBelowHorizon;
        s_b2MirrorBelowHorizon = b2MirrorBelowHorizon;
    }
    static void GetHaze(float *, float *, bool &, bool &, bool &, bool &);
    // match: 0x00C57870
    static void SetSun(float *pfColour1, float *pfColour2, bool bDisableSun, bool bDisable2Sun)
    {
        for (int i = 0; i < 3; i++) {
            s_afSunColour1[i] = pfColour1[i];
            s_afSunColour2[i] = pfColour2[i];
        }
        s_bDisableSun = bDisableSun;
        s_bDisable2Sun = bDisable2Sun;
    }
    static void GetSun(float *, float *, bool &, bool &);
    // match: 0x00C57910
    static void SetHazeStrength(float fStrength1, float fStrength2)
    {
        s_fHazeStrength1 = fStrength1;
        s_fHazeStrength2 = fStrength2;
    }
    static void GetHazeStrength(float *, float *);
    // match: 0x00C57960
    static void SetSunSize(float fSize1, float fSize2)
    {
        s_fSunStrength1 = fSize1;
        s_fSunStrength2 = fSize2;
    }
    static void GetSunSize(float *, float *);
    // match: 0x00C579B0
    static void SetSunDir(float *pfDirection1, float *pfDirection2)
    {
        for (int i = 0; i < 3; i++) {
            s_afSunDir1[i] = pfDirection1[i];
            s_afSunDir2[i] = pfDirection2[i];
        }
    }
    static void GetSunDir(float *, float *);
    static bool GetUseNewSkyboxShader();
    // match: 0x00C57A30
    static void SetUseNewSkyboxShader(bool bUseNewSkyboxShader)
    {
        s_bUseNewSkyboxShader = bUseNewSkyboxShader;
    }
private:
    static float s_afSkyboxColour[3];
    static float s_afHazeColour1[3];
    static float s_fHazeStrength1;
    static float s_afHazeColour2[3];
    static float s_fHazeStrength2;
    static float s_afSunColour1[3];
    static float s_fSunStrength1;
    static float s_afSunColour2[3];
    static float s_fSunStrength2;
    static float s_afSunDir1[3];
    static float s_afSunDir2[3];
    static Asura_String s_axTextureName[8];
    static float s_fOrientationAroundYAxis;
    static float s_fRed;
    static float s_fGreen;
    static float s_fBlue;
    static float s_fObjectRed;
    static float s_fObjectGreen;
    static float s_fObjectBlue;
    static bool s_bDrawClouds;
    static bool s_bUseSecondClouds;
    static bool s_bBackTextureIsFrontUpsideDown;
    static bool s_bRightTextureIsLeftUpsideDown;
    static bool s_bMirrorBelowHorizon;
    static bool s_bSkyboxVisible;
    static bool s_bUseNewSkyboxShader;
    static bool s_bDisableHaze;
    static bool s_bDisable2Haze;
    static bool s_bDisableSun;
    static bool s_bDisable2Sun;
    static bool s_b1MirrorBelowHorizon;
    static bool s_b2MirrorBelowHorizon;
    static void ResetInternal(bool bCallPlatformReset);
    static void Platform_Initialise();
    static void Platform_Render();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_DoRenderSetup();
    static bool Platform_ShouldModifyFogForSkyboxObjects();
    static Asura_Hashed_List<Asura_ClientEntity_PhysicalObject> s_xSkyboxObjects;
};























// match: 0x011E6C40
inline bool Asura_Skybox::IsSkyboxVisible()
{
    return s_bSkyboxVisible;
}

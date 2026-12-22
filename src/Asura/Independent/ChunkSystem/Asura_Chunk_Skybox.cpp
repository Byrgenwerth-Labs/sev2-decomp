#include "ChunkSystem\Asura_Chunk_Skybox.h"
#include "Animation\Asura_Hierarchy.h"
#include "FileAccess\Asura_FileAccess.h"
#include "SpecialFX\Asura_Skybox.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"













// match: 0x00C56610
bool Asura_Chunk_SkyBox::Process(int iFileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_SKYBOX_VERSION, "Unrecognised pxChunk version");

    Asura_Skybox::SetColours(m_fRed, m_fGreen, m_fBlue);




    if (Version == 1) {
        Asura_Skybox::SetOrientationAroundYAxis(0.0f);
        for (int i = 0; i < Asura_Skybox::ASURA_SKYBOX_NUM_TEXTURES; i++) {

            Asura_Skybox::SetTexture("", i);
        }
        return true;
    }



    float fAngle;
    Asura_FileAccess::ReadData(iFileHandle, &fAngle, sizeof(float), false);

    Asura_Skybox::SetOrientationAroundYAxis(fAngle);


    int iValidValues;
    switch (Version) {
    case 2:
        iValidValues = 6;
        break;
    case 3:
    case 4:
        iValidValues = 7;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        iValidValues = 8;
        break;
    default:
        ASURA_ASSERT(false, "Unexpected skybox version");
        iValidValues = 0;
        break;
    }

    for (int i = 0; i < iValidValues; i++) {
        if (Version < 6 && i == 2) {
            Asura_Skybox::SetTexture(Asura_FileAccess::ReadString(iFileHandle, NULL, NULL), 3);
        } else if (Version < 6 && i == 3) {
            Asura_Skybox::SetTexture(Asura_FileAccess::ReadString(iFileHandle, NULL, NULL), 2);
        } else {
            Asura_Skybox::SetTexture(Asura_FileAccess::ReadString(iFileHandle, NULL, NULL), i);
        }
    }

    for (int i = iValidValues; i < Asura_Skybox::ASURA_SKYBOX_NUM_TEXTURES; i++) {
        Asura_Skybox::SetTexture("", i);
    }

    if (Version >= 6) {
        unsigned int uFlags;
        Asura_FileAccess::ReadData(iFileHandle, &uFlags, sizeof(unsigned int), false);
        Asura_Skybox::SetDrawClouds((uFlags & 1) != 0);
        Asura_Skybox::SetBackTextureIsFrontUpsideDown((uFlags & 2) != 0);
        Asura_Skybox::SetRightTextureIsLeftUpsideDown((uFlags & 4) != 0);
        Asura_Skybox::SetMirrorBelowHorizon((uFlags & 8) != 0);
    } else if (Version >= 4) {
        int iTemp;
        Asura_FileAccess::ReadData(iFileHandle, &iTemp, sizeof(int), false);
        Asura_Skybox::SetDrawClouds(iTemp != 0);
    }

    if (!Asura_Skybox::GetDrawClouds()) {
        Asura_Skybox::SetTexture("", Asura_Skybox::ASURA_SKYBOX_FRACTALSKY);
        Asura_Skybox::SetTexture("", Asura_Skybox::ASURA_SKYBOX_FRACTALSKY_2);
    }

    if (Version >= 7 && Version < 12) {
        unsigned int uNumObjects = 0;
        Asura_FileAccess::ReadData(iFileHandle, &uNumObjects, sizeof(unsigned int), false);
        while (uNumObjects--) {
            Asura_FileAccess::SkipData(iFileHandle, sizeof(Asura_Vector_3), false);
            Asura_FileAccess::SkipData(iFileHandle, sizeof(Asura_Matrix_3x3), false);
            Asura_FileAccess::SkipData(iFileHandle, sizeof(unsigned int), false);
            unsigned int uAnimID;
            Asura_FileAccess::ReadData(iFileHandle, &uAnimID, sizeof(unsigned int), false);
            if (uAnimID != 0) {
                Asura_FileAccess::SkipData(iFileHandle, sizeof(int), false);
            }
            if (Version >= 9) {
                Asura_FileAccess::SkipData(iFileHandle, sizeof(unsigned int), false);
            }
            if (Version >= 11) {
                Asura_FileAccess::SkipData(iFileHandle, sizeof(unsigned int), false);
            }
        }
    }

    if (Version >= 8) {
        float fObjectR;
        float fObjectG;
        float fObjectB;
        Asura_FileAccess::ReadData(iFileHandle, &fObjectR, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &fObjectG, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &fObjectB, sizeof(float), false);
        Asura_Skybox::SetObjectColours(fObjectR, fObjectG, fObjectB);
    } else {
        Asura_Skybox::SetObjectColours(255.0f, 255.0f, 255.0f);
    }

    if (Version >= 10) {
        Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);
    }

    return true;
}








































// match: 0x00C56DC0
bool Asura_Chunk_SkyBox_Shader::Process(int iFileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_SKYBOX_VERSION, "Unrecognised pxChunk version");

    Asura_Skybox::SetColours(m_fRed, m_fGreen, m_fBlue);




    if (Version == 1) {
        Asura_Skybox::SetOrientationAroundYAxis(0.0f);
        for (int i = 0; i < Asura_Skybox::ASURA_SKYBOX_NUM_TEXTURES; i++) {

            Asura_Skybox::SetTexture("", i);
        }
        return true;
    }



    float fAngle;
    Asura_FileAccess::ReadData(iFileHandle, &fAngle, sizeof(float), false);

    Asura_Skybox::SetOrientationAroundYAxis(fAngle);


    int iValidValues;
    switch (Version) {
    case 2:
        iValidValues = 6;
        break;
    case 3:
    case 4:
        iValidValues = 7;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        iValidValues = 8;
        break;
    default:
        ASURA_ASSERT(false, "Unexpected skybox version");
        iValidValues = 0;
        break;
    }

    bool bUseNewShader = true;
    for (int i = 0; i < iValidValues; i++) {
        const char *szTextureName = Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);
        if (szTextureName[0] != '\0') {
            bUseNewShader = false;
        }
        if (Version < 6 && i == 2) {
            Asura_Skybox::SetTexture(szTextureName, 3);
        } else if (Version < 6 && i == 3) {
            Asura_Skybox::SetTexture(szTextureName, 2);
        } else {
            Asura_Skybox::SetTexture(szTextureName, i);
        }
    }

    for (int i = iValidValues; i < Asura_Skybox::ASURA_SKYBOX_NUM_TEXTURES; i++) {
        Asura_Skybox::SetTexture("", i);
    }

    if (Version >= 6) {
        unsigned int uFlags;
        Asura_FileAccess::ReadData(iFileHandle, &uFlags, sizeof(unsigned int), false);
        Asura_Skybox::SetDrawClouds((uFlags & 1) != 0);
        Asura_Skybox::SetBackTextureIsFrontUpsideDown((uFlags & 2) != 0);
        Asura_Skybox::SetRightTextureIsLeftUpsideDown((uFlags & 4) != 0);
        Asura_Skybox::SetMirrorBelowHorizon((uFlags & 8) != 0);
    } else if (Version >= 4) {
        int iTemp;
        Asura_FileAccess::ReadData(iFileHandle, &iTemp, sizeof(int), false);
        Asura_Skybox::SetDrawClouds(iTemp != 0);
    }

    if (!Asura_Skybox::GetDrawClouds()) {
        Asura_Skybox::SetTexture("", Asura_Skybox::ASURA_SKYBOX_FRACTALSKY);
        Asura_Skybox::SetTexture("", Asura_Skybox::ASURA_SKYBOX_FRACTALSKY_2);
    }

    if (Version >= 7 && Version < 12) {
        unsigned int uNumObjects = 0;
        Asura_FileAccess::ReadData(iFileHandle, &uNumObjects, sizeof(unsigned int), false);
        while (uNumObjects--) {
            Asura_FileAccess::SkipData(iFileHandle, sizeof(Asura_Vector_3), false);
            Asura_FileAccess::SkipData(iFileHandle, sizeof(Asura_Matrix_3x3), false);
            Asura_FileAccess::SkipData(iFileHandle, sizeof(unsigned int), false);
            unsigned int uAnimID;
            Asura_FileAccess::ReadData(iFileHandle, &uAnimID, sizeof(unsigned int), false);
            if (uAnimID != 0) {
                Asura_FileAccess::SkipData(iFileHandle, sizeof(int), false);
            }
            if (Version >= 9) {
                Asura_FileAccess::SkipData(iFileHandle, sizeof(unsigned int), false);
            }
            if (Version >= 11) {
                Asura_FileAccess::SkipData(iFileHandle, sizeof(unsigned int), false);
            }
        }
    }

    if (Version >= 8) {
        float fObjectR;
        float fObjectG;
        float fObjectB;
        Asura_FileAccess::ReadData(iFileHandle, &fObjectR, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &fObjectG, sizeof(float), false);
        Asura_FileAccess::ReadData(iFileHandle, &fObjectB, sizeof(float), false);
        Asura_Skybox::SetObjectColours(fObjectR, fObjectG, fObjectB);
    } else {
        Asura_Skybox::SetObjectColours(255.0f, 255.0f, 255.0f);
    }

    if (Version >= 10) {
        Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);
    }

    if (Version >= 13) {
        float af[6];
        bool ab[4];
        Asura_FileAccess::ReadData(iFileHandle, af, sizeof(float) * 3, false);
        Asura_Skybox::SetSkyboxColour(af);
        Asura_FileAccess::ReadData(iFileHandle, af, sizeof(float) * 6, false);
        Asura_FileAccess::ReadData(iFileHandle, ab, sizeof(bool) * 4, false);
        Asura_Skybox::SetHaze(&af[0], &af[3], ab[0], ab[1], ab[2], ab[3]);
        Asura_FileAccess::ReadData(iFileHandle, af, sizeof(float) * 6, false);
        Asura_FileAccess::ReadData(iFileHandle, ab, sizeof(bool) * 2, false);
        Asura_Skybox::SetSun(&af[0], &af[3], ab[0], ab[1]);
        Asura_FileAccess::ReadData(iFileHandle, af, sizeof(float) * 2, false);
        Asura_Skybox::SetHazeStrength(af[0], af[1]);
        Asura_FileAccess::ReadData(iFileHandle, af, sizeof(float) * 2, false);
        Asura_Skybox::SetSunSize(af[0], af[1]);
        Asura_FileAccess::ReadData(iFileHandle, af, sizeof(float) * 6, false);
        Asura_Skybox::SetSunDir(&af[0], &af[3]);
        Asura_FileAccess::ReadData(iFileHandle, &bUseNewShader, sizeof(bool), false);
    } else {
        bUseNewShader = false;
    }
    Asura_Skybox::SetUseNewSkyboxShader(bUseNewShader);

    return true;
}

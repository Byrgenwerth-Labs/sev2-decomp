#include "ChunkSystem/Asura_Chunk_WeatherSystem.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "SpecialFX/Asura_Weather_System.h"
#include "Core/Asura_TextureManagement.h"

struct OldVersionExtraHeaderData {
    unsigned int uNumShelters;
    unsigned int auPad[5];
};


























// match: 0x00C65FB0
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, OldVersionExtraHeaderData &xHdr)
{
    xStream >> xHdr.uNumShelters;
    xStream >> xHdr.auPad[0];
    xStream >> xHdr.auPad[1];
    xStream >> xHdr.auPad[2];
    xStream >> xHdr.auPad[3];
    xStream >> xHdr.auPad[4];

    return xStream;
}





















































// match: 0x00C66060
bool Asura_Chunk_WeatherSystem::Process(int iFileHandle) const {

    Asura_Weather_System::Reset();

    ASURA_ASSERT((Version>0), "Unsupported Chunk version!");

    Asura_Chunk_File_Stream xFileStream(iFileHandle);

    Asura_Chunk_Stream_ReadHelper<9> xReadHelper(xFileStream);

    xReadHelper.SetAndCheckVersion(Version, 17);




    OldVersionExtraHeaderData xExtraHdrData;
    if (xReadHelper.ReadOld(0, 10, xExtraHdrData) && xExtraHdrData.uNumShelters != 0) {





        xReadHelper.SkipOld(0, 2, xExtraHdrData.uNumShelters * 28);
        xReadHelper.SkipOld(2, 4, xExtraHdrData.uNumShelters * 32);
        xReadHelper.SkipOld(4, 10, xExtraHdrData.uNumShelters * 36);
    }


    xReadHelper.Read<unsigned int>(3, Asura_Weather_System::s_uSunFlags, 0);
    xReadHelper.Read<Asura_Vector_3>(3, Asura_Weather_System::s_xSunPos, Asura_Maths::ZeroVector3);
    xReadHelper.Read<float>(3, Asura_Weather_System::s_fSunColourR, 0.25f);
    xReadHelper.Read<float>(3, Asura_Weather_System::s_fSunColourG, 0.1875f);
    xReadHelper.Read<float>(3, Asura_Weather_System::s_fSunColourB, 0.15625f);

    xReadHelper.SkipOld(5, 7, 48);


    xReadHelper.SkipOld(8, 17, 8);


    xReadHelper.Read<float>(9, Asura_Weather_System::s_fHorizonGlareSizeDown, 0.0f);
    xReadHelper.Read<float>(9, Asura_Weather_System::s_fHorizonGlareSizeUp, 0.25f);



    xReadHelper.SkipOld(11, 14, 12);

    if (Version < 17) {
        unsigned int uNumStrengths;
        if (!xReadHelper.ReadOld(13, 17, uNumStrengths)) {

            uNumStrengths = 1;
        }
        float *const pfStrengths = new float[uNumStrengths];
        xReadHelper.ReadOldArray(13, 17, uNumStrengths, pfStrengths);







        delete[] pfStrengths;

        xReadHelper.SkipOld(11, 14, 1);
    }



    {
        unsigned int uNumEntries;
        if (xReadHelper.ReadOld(12, 17, uNumEntries)) {
            float *const pfSplits = new float[uNumEntries];
            xReadHelper.ReadArray(12, uNumEntries, pfSplits);










            delete[] pfSplits;
        }
    }


    {
        unsigned int uNumber;
        if (xReadHelper.Read(16, uNumber)) {



            Asura_Weather_System::DestroyCylinderResources();



            if (uNumber == 0) {

                Asura_Weather_System::InitialiseCylinderResources();

            } else {


                Asura_Weather_System::s_uNumWeatherCylinders = uNumber;

                Asura_Weather_System::s_pxWeatherCylinderProperties = new Asura_Weather_CylinderProperties[Asura_Weather_System::s_uNumWeatherCylinders];






                for (unsigned int u = 0; u < uNumber; ++u) {



                    Asura_Weather_CylinderProperties &xProperties = Asura_Weather_System::s_pxWeatherCylinderProperties[u];




                    xFileStream >> xProperties.m_xCylinderName;
                    xFileStream >> xProperties.m_uCylinderHash;
                    xFileStream >> xProperties.m_fRadius;
                    xFileStream >> xProperties.m_fBaseFadeOutDistance;
                    xFileStream >> xProperties.m_fTopFadeOutDistance;
                    xFileStream >> xProperties.m_fHeight;
                    xFileStream >> xProperties.m_uUScale;
                    xFileStream >> xProperties.m_fVScale;
                    xFileStream >> xProperties.m_fScrollSpeed;
                    xFileStream >> xProperties.m_uSegments;
                    xFileStream >> xProperties.m_fMaxAlpha;
                    xFileStream >> xProperties.m_fStrength;
                    xFileStream >> xProperties.m_fCameraOffset;
                    xFileStream >> xProperties.m_uWeatherPFXTemplate;
                    xFileStream >> xProperties.m_fWeatherPFXHeight;
                    xFileStream >> xProperties.m_xTextureName;

                    const Asura_String &xTextureName = xProperties.m_xTextureName;
                    if (!xTextureName.IsBlank()) {

                        xProperties.m_iTextureID = Asura_Texture_Management::GetTextureIndex(xTextureName.GetString());
                    }
                    if (xProperties.m_iTextureID == ASURA_TEXTURE_NONE) {
                        if (!xProperties.m_xTextureName.IsBlank()) {




                            ASURA_ASSERTF(xProperties.m_iTextureID != ASURA_TEXTURE_NONE, "Could not find weather cylinder texture: %s", xTextureName.GetString());
                        }
                    }
                }
            }
        }
    }

    return true;
}

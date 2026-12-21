#include "Sound/Asura_StreamingBackgroundSound_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_AABB_Tree.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_String.h"
#include "Debugging/Asura_Assert.h"
#include "Network/Asura_Message.h"
#include "Entity/Sound/Asura_ServerEntity_StreamingBackgroundSoundController.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Audio_Voice.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Volume/Asura_VolumeGroup.h"

// data: 0x019A0518
const float Asura_Active_SB_Sound::fAASBS_MAX_VOLUME_DELTA = 0.33f;

// data: 0x01A30474
unsigned int Asura_StreamingBackgroundSound_System::s_uNextID = 1u;

// data: 0x01BEC158
Asura_Active_SB_Sound *Asura_StreamingBackgroundSound_System::s_apxActiveSounds[2];

// data: 0x01BEC160
unsigned int Asura_StreamingBackgroundSound_System::s_uFlags;

// data: 0x01BEC164
Asura_Desired_SB_Sound Asura_StreamingBackgroundSound_System::s_axDesiredSounds[2];

// data: 0x01BEC18C
int Asura_StreamingBackgroundSound_System::s_iNumberOfSounds;

// data: 0x01BEC190
Asura_Positional_SB_Sound *Asura_StreamingBackgroundSound_System::s_pxSounds;

// data: 0x01BEC194
Asura_AABB_Tree *Asura_StreamingBackgroundSound_System::s_pxVolumeTree;





































































// data: 0x01BEC1A0
Asura_Vector_3 Asura_StreamingBackgroundSound_System::s_xVolumeTreeTestPos;






// data: 0x01BEC1AC
Asura_Default_SB_Sound Asura_StreamingBackgroundSound_System::s_xDefaultSound;









// match: 0x011CC5E0
void Asura_StreamingBackgroundSound_System::Initialise()
{



    s_xDefaultSound.Clear();


    s_axDesiredSounds[0].Clear();
    s_axDesiredSounds[1].Clear();

    s_apxActiveSounds[0] = NULL;
    s_apxActiveSounds[1] = NULL;

    s_xVolumeTreeTestPos.Zero();

    s_uFlags = 0u;
}
// match: 0x011CC770
void Asura_StreamingBackgroundSound_System::Shutdown()
{
    delete s_apxActiveSounds[0]; s_apxActiveSounds[0] = NULL;
    delete s_apxActiveSounds[1]; s_apxActiveSounds[1] = NULL;

    for (int i = 0; i < s_iNumberOfSounds; i++)
    {
        s_pxSounds[i].Shutdown();
    }

    delete [] s_pxSounds;
    s_pxSounds = NULL;
    s_iNumberOfSounds = 0;

    delete s_pxVolumeTree;
    s_pxVolumeTree = NULL;
}
// match: 0x011CCA00
void Asura_StreamingBackgroundSound_System::Reset()
{
    Shutdown();
    Initialise();
}

// match: 0x011CCA50
void Asura_StreamingBackgroundSound_System::Update()
{









    if (GetStopDuringMusic() && IsMusicPlaying())
    {


        ClearDesiredSounds();
    }
    else
    {


        TestVolumeTree();
    }

    Asura_Vector_3 xListenerPos;
    Asura_Audio_System::GetListenerPosition(&xListenerPos, NULL, 0u);

    bool bDesiredIsActive[2];
    bDesiredIsActive[0] = false;
    bDesiredIsActive[1] = false;



    for (int iActiveSound = 0; iActiveSound < 2; iActiveSound++)
    {
        if (s_apxActiveSounds[iActiveSound] != NULL)
        {
            if (!s_apxActiveSounds[iActiveSound]->IsKeyedOff())
            {


                bool bActiveSoundIsDesired = false;

                for (int iDesired = 0; iDesired < 2; iDesired++)
                {
                    const unsigned int uID = s_apxActiveSounds[iActiveSound]->GetID();

                    if (s_axDesiredSounds[iDesired].IsValid() && s_axDesiredSounds[iDesired].m_uID == uID)
                    {
                        bActiveSoundIsDesired = true;
                        bDesiredIsActive[iDesired] = true;
                        break;
                    }
                }

                if (!bActiveSoundIsDesired)
                {


                    s_apxActiveSounds[iActiveSound]->KeyOff();
                }
                else
                {




                    if (!s_apxActiveSounds[iActiveSound]->HasPosition() || (s_apxActiveSounds[iActiveSound == 0] != NULL && s_apxActiveSounds[iActiveSound == 0]->m_iPriority > s_apxActiveSounds[iActiveSound]->m_iPriority))
                    {



                        if (s_apxActiveSounds[iActiveSound == 0] != NULL && !s_apxActiveSounds[iActiveSound == 0]->IsKeyedOff())
                        {
                            s_apxActiveSounds[iActiveSound]->SetVolumeScale(1.0f - s_apxActiveSounds[iActiveSound == 0]->GetVolumeWeighting(xListenerPos));
                        }
                        else
                        {

                            s_apxActiveSounds[iActiveSound]->SetVolumeScale(1.0f);
                        }
                    }
                    else
                    {

                        s_apxActiveSounds[iActiveSound]->SetVolumeScale(s_apxActiveSounds[iActiveSound]->GetVolumeWeighting(xListenerPos));
                    }
                }
            }



            s_apxActiveSounds[iActiveSound]->Update();



            if (s_apxActiveSounds[iActiveSound]->CanDelete())
            {
                delete s_apxActiveSounds[iActiveSound];
                s_apxActiveSounds[iActiveSound] = NULL;
            }
        }
    }


    for (int iDesired = 0; iDesired < 2; iDesired++)
    {
        if (s_axDesiredSounds[iDesired].IsValid() && !bDesiredIsActive[iDesired])
        {

            for (int iActive = 0; iActive < 2; iActive++)
            {
                if (s_apxActiveSounds[iActive] == NULL)
                {


                    if (s_axDesiredSounds[iDesired].IsDefaultSound())
                    {
                        s_apxActiveSounds[iActive] = new Asura_Active_SB_Sound(GetDefaultSound());
                    }
                    else
                    {
                        s_apxActiveSounds[iActive] = new Asura_Active_SB_Sound(&s_pxSounds[s_axDesiredSounds[iDesired].m_iIndex]);
                    }
                    break;
                }
            }
        }
    }
}

// match: 0x011CD120
void Asura_StreamingBackgroundSound_System::ClearDesiredSounds()
{
    for (int iSound = 0; iSound < 2; iSound++)
    {
        s_axDesiredSounds[iSound].m_iIndex = -1;
        s_axDesiredSounds[iSound].m_iPriority = -1;
        s_axDesiredSounds[iSound].m_fWeight = 0.0f;
        s_axDesiredSounds[iSound].m_uStream = 0u;
        s_axDesiredSounds[iSound].m_uID = 0u;
    }
}



// match: 0x011CD1E0
void Asura_StreamingBackgroundSound_System::Debug_GetBgdSoundInfo(const unsigned int uIndex, char *const szName, float &fVolume)
{
    if (uIndex >= 2u)
    {
        return;
    }

    if (s_apxActiveSounds[uIndex] != NULL)
    {
        if (s_apxActiveSounds[uIndex]->IsAntiSound())
        {
            Asura_StringUtil::Copy(szName, "[Anti Sound]", 16u);
            fVolume = 1.0f;
        }
        else
        {

            Asura_Audio_StreamInfo *pxInfo = Asura_Audio_System::GetStreamInfo(s_apxActiveSounds[uIndex]->m_uStream);
            if (pxInfo != NULL)
            {
                Asura_PrintfToBfr(szName, "%s", 128u, true, pxInfo->m_szFilename);
                Asura_StringUtil::StripExtension(szName);
                Asura_StringUtil::StripPath(szName);
            }




            fVolume = s_apxActiveSounds[uIndex]->GetFinalVolume();
        }
    }
    else
    {
        Asura_StringUtil::Copy(szName, "None", 16u);
        fVolume = 0.0f;
    }
}

// match: 0x011CD340
void Asura_StreamingBackgroundSound_System::Debug_RenderInfo(const Asura_Vector_2 xTopLeft, const Asura_Vector_2 xBottomRight)
{
    Asura_Vector_2 xPos(xTopLeft);

    const unsigned int uMinorCol = Asura_Audio_Debug::GetColour2(1.0f);
    const unsigned int uMajorCol = Asura_Audio_Debug::GetColour1(1.0f);

    const unsigned int uVolChars = 8u;

    const float fDivStartX = xTopLeft.x;
    const float fDivEndX = xBottomRight.x - Asura_Primitive_Render::GetDebugFontWidth() * 2.0f;
    float fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.2f + xPos.y;



    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Desired Streams");
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);

    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;

    for (int iDesired = 0; iDesired < 2; iDesired++)
    {
        if (s_axDesiredSounds[iDesired].IsValid())
        {
            if (s_axDesiredSounds[iDesired].m_uStream != 0u)
            {

                Asura_Audio_StreamInfo *pxInfo = Asura_Audio_System::GetStreamInfo(s_axDesiredSounds[iDesired].m_uStream);
                if (pxInfo != NULL)
                {
                    char szBuffer[128];
                    Asura_PrintfToBfr(szBuffer, "%s", 64u, true, pxInfo->m_szFilename);
                    Asura_StringUtil::StripExtension(szBuffer);
                    Asura_StringUtil::StripPath(szBuffer);
                    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%d) %s", iDesired, szBuffer);
                }
            }



            else
            {
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%d) [Anti Sound]", iDesired);
            }


            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            if (s_axDesiredSounds[iDesired].IsDefaultSound())
            {
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "   Priority: N/A (default sound)");
            }
            else
            {
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "   Priority: %d", s_axDesiredSounds[iDesired].m_iPriority);
            }
        }
        else
        {
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%d) [None]", iDesired);
            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        }
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;


    fDivY = Asura_Primitive_Render::GetDebugFontHeight() * 1.2f + xPos.y;
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Active Streams");
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uMinorCol);

    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;

    for (int iActive = 0; iActive < 2; iActive++)
    {
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMinorCol, "Stream %d", iActive);

        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;

        if (s_apxActiveSounds[iActive] != NULL)
        {
            if (!s_apxActiveSounds[iActive]->IsAntiSound())
            {

                Asura_Audio_StreamInfo *pxInfo = Asura_Audio_System::GetStreamInfo(s_apxActiveSounds[iActive]->m_uStream);
                if (pxInfo != NULL)
                {
                    char szBuffer[128];
                    Asura_PrintfToBfr(szBuffer, "%s", 64u, true, pxInfo->m_szFilename);
                    Asura_StringUtil::StripExtension(szBuffer);
                    Asura_StringUtil::StripPath(szBuffer);
                    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "%s", szBuffer);
                }
            }



            else
            {
                Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "[Anti Sound]");
            }

            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;

            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "Volume  : %.2f", s_apxActiveSounds[iActive]->GetFinalVolume());

            xPos.x = xBottomRight.x - Asura_Primitive_Render::GetDebugFontWidth() * 10.0f;

            const float fVolMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * uVolChars;
            const float fVolWidth = s_apxActiveSounds[iActive]->GetFinalVolume() * fVolMaxWidth;

            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolMaxWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMinorCol);
            Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolWidth, Asura_Primitive_Render::GetDebugFontHeight() - 2.0f + xPos.y), uMajorCol);

            xPos.x = xTopLeft.x;

            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;

            switch (s_apxActiveSounds[iActive]->GetState())
            {

            case 0: Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "State   : Preparing"); break;
            case 1: Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "State   : Playing  "); break;
            case 2: Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "State   : Key off  "); break;
            case 3: Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "State   : Finished "); break;
            }
        }
        else
        {
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, uMajorCol, "[None]");
            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
            xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        }
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
        xPos.y = Asura_Primitive_Render::GetDebugFontHeight() + xPos.y;
    }
}



// match: 0x011CDBB0
void Asura_StreamingBackgroundSound_System::TestVolumeTree()
{

    ClearDesiredSounds();










    Asura_Vector_3 xListenerPos;
    Asura_Audio_System::GetListenerPosition(&xListenerPos, NULL, 0u);

    if (s_pxVolumeTree != NULL)
    {
        s_xVolumeTreeTestPos = xListenerPos;

        Asura_Bounding_Box xTestBox;
        xTestBox.MaxX = s_xVolumeTreeTestPos.x; xTestBox.MinX = xTestBox.MaxX;
        xTestBox.MaxY = s_xVolumeTreeTestPos.y; xTestBox.MinY = xTestBox.MaxY;
        xTestBox.MaxZ = s_xVolumeTreeTestPos.z; xTestBox.MinZ = xTestBox.MaxZ;

        s_pxVolumeTree->TestTree(xTestBox, VolumeTreeCallback);
    }



    if (GetDefaultSound()->IsValid())
    {
        int iDefaultIndex = -1;

        if (!(s_axDesiredSounds[0].IsValid() && s_axDesiredSounds[1].IsValid()))
        {
            if (!(s_axDesiredSounds[0].IsValid() || s_axDesiredSounds[1].IsValid()))
            {

                iDefaultIndex = 0;
            }
            else if (s_axDesiredSounds[0].IsValid())
            {

                if (s_axDesiredSounds[0].m_fWeight < 1.0f)
                {
                    iDefaultIndex = 1;
                }
            }
            else if (s_axDesiredSounds[1].IsValid())
            {

                if (s_axDesiredSounds[1].m_fWeight < 1.0f)
                {
                    iDefaultIndex = 0;
                }
            }
        }

        if (iDefaultIndex != -1)
        {

            s_axDesiredSounds[iDefaultIndex].m_iIndex = -2;
            s_axDesiredSounds[iDefaultIndex].m_fWeight = 0.0f;
            s_axDesiredSounds[iDefaultIndex].m_iPriority = -2;
            s_axDesiredSounds[iDefaultIndex].m_uStream = GetDefaultSound()->m_uStream;
            s_axDesiredSounds[iDefaultIndex].m_uID = GetDefaultSound()->GetID();
        }
    }



    if (s_axDesiredSounds[0].IsValid() && s_axDesiredSounds[0].m_fWeight == 1.0f && s_axDesiredSounds[1].IsValid() && s_axDesiredSounds[1].m_fWeight == 1.0f)
    {
        int iDesiredToRemove = -1;

        if (s_axDesiredSounds[1].m_iPriority > s_axDesiredSounds[0].m_iPriority)
        {
            iDesiredToRemove = 0;
        }
        else if (s_axDesiredSounds[0].m_iPriority > s_axDesiredSounds[1].m_iPriority)
        {
            iDesiredToRemove = 1;
        }

        if (iDesiredToRemove != -1)
        {
            s_axDesiredSounds[iDesiredToRemove].m_iIndex = -1;
            s_axDesiredSounds[iDesiredToRemove].m_iPriority = -1;
            s_axDesiredSounds[iDesiredToRemove].m_fWeight = 0.0f;
            s_axDesiredSounds[iDesiredToRemove].m_uStream = 0u;
            s_axDesiredSounds[iDesiredToRemove].m_uID = 0u;
        }
    }
}
// match: 0x011CE000
bool Asura_StreamingBackgroundSound_System::VolumeTreeCallback(unsigned short usIndex)
{
    ASURA_ASSERT(static_cast<int>( usIndex ) < s_iNumberOfSounds, "Invalid sound index");
    if (usIndex >= s_iNumberOfSounds)
    {
        return true;
    }

    const Asura_Positional_SB_Sound *pxSound = &s_pxSounds[usIndex];

    if (!pxSound->Contains(s_xVolumeTreeTestPos))
    {
        return true;
    }









    if (!pxSound->IsActive())
    {
        return true;
    }


    const float fWeight = pxSound->GetVolumeWeighting(s_xVolumeTreeTestPos);
    if (fWeight <= 0.0f)
    {
        return true;
    }

    int iPriority = pxSound->m_iPriority;
    int iSlot = 0;


    for (iSlot = 0; iSlot < 2; iSlot++)
    {

        if (s_axDesiredSounds[iSlot].m_iIndex != -1 && s_axDesiredSounds[iSlot].m_uStream == pxSound->m_uStream)
        {

            if (ComparePriorityAndWeight(iPriority, fWeight, s_axDesiredSounds[iSlot].m_iPriority, s_axDesiredSounds[iSlot].m_fWeight) > 0)
            {
                s_axDesiredSounds[iSlot].m_iIndex = usIndex;
                s_axDesiredSounds[iSlot].m_fWeight = fWeight;
                s_axDesiredSounds[iSlot].m_iPriority = iPriority;
                s_axDesiredSounds[iSlot].m_uID = pxSound->GetID();
            }
            return true;
        }
    }

    for (iSlot = 0; iSlot < 2; iSlot++)
    {
        if (ComparePriorityAndWeight(iPriority, fWeight, s_axDesiredSounds[iSlot].m_iPriority, s_axDesiredSounds[iSlot].m_fWeight) > 0)
        {
            if (iSlot == 0)
            {
                s_axDesiredSounds[1] = s_axDesiredSounds[0];
            }

            s_axDesiredSounds[iSlot].m_iIndex = usIndex;
            s_axDesiredSounds[iSlot].m_uStream = pxSound->m_uStream;
            s_axDesiredSounds[iSlot].m_fWeight = fWeight;
            s_axDesiredSounds[iSlot].m_iPriority = iPriority;
            s_axDesiredSounds[iSlot].m_uID = pxSound->GetID();
            return true;
        }
    }

    return true;
}
// match: 0x011CE3B0
Asura_Positional_SB_Sound *Asura_StreamingBackgroundSound_System::GetSoundByID(unsigned int uID)
{
    const int iIndex = GetSoundIndexFromID(uID);
    return GetSound(iIndex);
}
// match: 0x011CE410
Asura_Positional_SB_Sound *Asura_StreamingBackgroundSound_System::GetSound(int iIndex)
{
    if (iIndex >= 0 && iIndex < s_iNumberOfSounds)
    {
        return &s_pxSounds[iIndex];
    }
    return NULL;
}
// match: 0x011CE470
int Asura_StreamingBackgroundSound_System::GetSoundIndexFromID(unsigned int uID)
{
    for (int i = 0; i < s_iNumberOfSounds; i++)
    {
        if (s_pxSounds[i].m_uID == uID)
        {
            return i;
        }
    }
    return -1;
}




















































































































































































// match: 0x011CE4F0
void Asura_StreamingBackgroundSound_System::StopAll()
{
    delete s_apxActiveSounds[0]; s_apxActiveSounds[0] = NULL;
    delete s_apxActiveSounds[1]; s_apxActiveSounds[1] = NULL;
}















































// match: 0x011CE610
void Asura_StreamingBackgroundSound_System::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_STREAMINGBACKGROUNDSOUND_FLAGS:
        {
            const Asura_Message_StreamingBackgroundSoundFlags *pxData = static_cast<const Asura_Message_StreamingBackgroundSoundFlags *>(pxMessage->GetData());

            Asura_Positional_SB_Sound *pxSound = GetSoundByID(pxData->m_uSoundID);

            if (pxSound != NULL)
            {
                pxSound->m_uFlags = ~pxData->m_uFlagsToSet & pxSound->m_uFlags;
                pxSound->m_uFlags = pxData->m_uFlags & pxData->m_uFlagsToSet | pxSound->m_uFlags;
            }
        } break;

    default:

        ASURA_ASSERT(0, "Unexpected message.");
        break;
    }
}
// match: 0x011CE740
int Asura_StreamingBackgroundSound_System::ComparePriorityAndWeight(int iPriority1, float fWeight1, int iPriority2, float fWeight2)
{
    if (iPriority1 > iPriority2) return 1;
    if (iPriority1 < iPriority2) return -1;
    if (fWeight1 > fWeight2) return 1;
    if (fWeight2 > fWeight1) return -1;
    return 0;
}
// match: 0x011CE7C0
bool Asura_StreamingBackgroundSound_System::IsMusicPlaying()
{

    return Asura_Dynamic_Music_System::IsPlaying();
}




// match: 0x011CE810
void Asura_Positional_SB_Sound::Shutdown()
{
    delete m_pxClipVolume;
    m_pxClipVolume = NULL;
}
// match: 0x011CE8D0
float Asura_Positional_SB_Sound::GetVolumeWeighting(const Asura_Vector_3 &xPosition) const
{
    if (IsSphere())
    {
        float fDist = (xPosition - m_xPosition).Magnitude();
        if (m_fInnerRadius >= fDist) return 1.0f;
        if (fDist > m_fOuterRadius) return 0.0f;

        float fVolume = (m_fOuterRadius - fDist) / (m_fOuterRadius - m_fInnerRadius);
        fVolume = Asura_Maths::ClampToRange<float>(fVolume, 0.0f, 1.0f);

        return fVolume;
    }
    else if (IsCylinder())
    {

        Asura_Vector_3 xRelativePos = xPosition - m_xPosition;

        if (m_xOrient.w != 1.0f)
        {

            Asura_Quat xOrientInverse = m_xOrient;
            xOrientInverse.Invert();
            xRelativePos = xOrientInverse.RotateVector(xRelativePos);
        }

        float fLengthWeight;

        const float fTwiceDistAlongAxis = Asura_Maths::Abs(xRelativePos.y) * 2.0f;
        if (m_fInnerHeight >= fTwiceDistAlongAxis)
        {
            fLengthWeight = 1.0f;
        }
        else if (fTwiceDistAlongAxis > m_fOuterHeight)
        {
            return 0.0f;
        }
        else
        {
            fLengthWeight = (m_fOuterHeight - fTwiceDistAlongAxis) / (m_fOuterHeight - m_fInnerHeight);
        }

        xRelativePos.y = 0.0f;
        float fRadiusWeight;
        const float fDistFromAxis = xRelativePos.Magnitude();

        if (m_fInnerRadius >= fDistFromAxis)
        {
            fRadiusWeight = 1.0f;
        }
        else if (fDistFromAxis > m_fOuterRadius)
        {
            return 0.0f;
        }
        else
        {
            fRadiusWeight = (m_fOuterRadius - fDistFromAxis) / (m_fOuterRadius - m_fInnerRadius);
        }

        return fLengthWeight * fRadiusWeight;
    }

    else
    {
        Asura_Vector_3 xRotatedPosition(xPosition);

        if (m_xOrient.w != 1.0f)
        {

            Asura_Vector_3 xCentre = m_xOuterBox.CalculateCentre();
            Asura_Vector_3 xRelative = xPosition - xCentre;


            Asura_Quat xOrientInverse = m_xOrient;
            xOrientInverse.Invert();
            xRelative = xOrientInverse.RotateVector(xRelative);

            xRotatedPosition = xRelative + xCentre;
        }

        if (m_xInnerBox.Contains(xRotatedPosition))
        {

            return 1.0f;
        }
        if (!m_xOuterBox.Contains(xRotatedPosition))
        {

            return 0.0f;
        }

        float fVolume = 1.0f;


        if (xRotatedPosition.x > m_xInnerBox.MaxX)
        {
            fVolume = (m_xOuterBox.MaxX - xRotatedPosition.x) / (m_xOuterBox.MaxX - m_xInnerBox.MaxX) * fVolume;
        }
        else if (m_xInnerBox.MinX > xRotatedPosition.x)
        {
            fVolume = (m_xOuterBox.MinX - xRotatedPosition.x) / (m_xOuterBox.MinX - m_xInnerBox.MinX) * fVolume;
        }

        if (xRotatedPosition.y > m_xInnerBox.MaxY)
        {
            fVolume = (m_xOuterBox.MaxY - xRotatedPosition.y) / (m_xOuterBox.MaxY - m_xInnerBox.MaxY) * fVolume;
        }
        else if (m_xInnerBox.MinY > xRotatedPosition.y)
        {
            fVolume = (m_xOuterBox.MinY - xRotatedPosition.y) / (m_xOuterBox.MinY - m_xInnerBox.MinY) * fVolume;
        }

        if (xRotatedPosition.z > m_xInnerBox.MaxZ)
        {
            fVolume = (m_xOuterBox.MaxZ - xRotatedPosition.z) / (m_xOuterBox.MaxZ - m_xInnerBox.MaxZ) * fVolume;
        }
        else if (m_xInnerBox.MinZ > xRotatedPosition.z)
        {
            fVolume = (m_xOuterBox.MinZ - xRotatedPosition.z) / (m_xOuterBox.MinZ - m_xInnerBox.MinZ) * fVolume;
        }

        return fVolume;
    }

}

// match: 0x011CF150
bool Asura_Positional_SB_Sound::Contains(const Asura_Vector_3 &xPos) const
{

    bool bInMainVolume;
    if (IsSphere())
    {
        float fDistSquared = (xPos - m_xPosition).MagnitudeSquared();
        bInMainVolume = m_fOuterRadius * m_fOuterRadius >= fDistSquared;
    }
    else if (IsCylinder())
    {

        Asura_Vector_3 xRelativePos = xPos - m_xPosition;

        if (m_xOrient.w != 1.0f)
        {

            Asura_Quat xOrientInverse = m_xOrient;
            xOrientInverse.Invert();
            xRelativePos = xOrientInverse.RotateVector(xRelativePos);
        }


        const float fTwiceDistAlongAxis = Asura_Maths::Abs(xRelativePos.y) * 2.0f;
        bInMainVolume = m_fOuterHeight >= fTwiceDistAlongAxis;

        if (bInMainVolume)
        {

            xRelativePos.y = 0.0f;
            const float fDistFromAxisSquared = xRelativePos.MagnitudeSquared();

            bInMainVolume = m_fOuterRadius * m_fOuterRadius >= fDistFromAxisSquared;
        }
    }

    else
    {
        if (m_xOrient.w != 1.0f)
        {

            Asura_Vector_3 xCentre = m_xOuterBox.CalculateCentre();
            Asura_Vector_3 xRelative = xPos - xCentre;


            Asura_Quat xOrientInverse = m_xOrient;
            xOrientInverse.Invert();
            xRelative = xOrientInverse.RotateVector(xRelative);

            Asura_Vector_3 xRotatedPosition = xRelative + xCentre;

            bInMainVolume = m_xOuterBox.Contains(xRotatedPosition);
        }
        else
        {
            bInMainVolume = m_xOuterBox.Contains(xPos);
        }
    }

    if (!bInMainVolume) return false;

    if (m_pxClipVolume != NULL && (m_uFlags & 4))
    {
        bool bInClipVolume = m_pxClipVolume->Contains(xPos);
        if (m_uFlags & 8)
        {
            return !bInClipVolume;
        }
        else
        {
            return bInClipVolume;
        }
    }
    return true;
}











































// match: 0x011CF5D0
bool Asura_StreamingBackgroundSound_System::GetDefaultPerLightSet()
{
    return (s_uFlags & 2) != 0;
}
// match: 0x011CF610
void Asura_StreamingBackgroundSound_System::SetDefaultPerLightSet(bool bDefaultPerLightSet)
{
    if (bDefaultPerLightSet)
    {
        s_uFlags = s_uFlags | 2;

        return;
    }
    s_uFlags = s_uFlags & ~2u;

}
// match: 0x011CF670
bool Asura_StreamingBackgroundSound_System::GetStopDuringMusic()
{
    return (s_uFlags & 1) != 0;
}
// match: 0x011CF6B0
void Asura_StreamingBackgroundSound_System::SetStopDuringMusic(bool bStopDuringMusic)
{
    if (bStopDuringMusic)
    {
        s_uFlags = s_uFlags | 1;

        return;
    }
    s_uFlags = s_uFlags & ~1u;

}




// match: 0x011CF710
bool Asura_Positional_SB_Sound::IsActive() const
{
    return (m_uFlags & 1) ? true : false;
}

// match: 0x011CF760
bool Asura_Positional_SB_Sound::IsSphere() const
{
    return m_iType == 1;
}

// match: 0x011CF7B0
bool Asura_Positional_SB_Sound::IsCylinder() const
{
    return m_iType == 2;
}

// match: 0x011CF800
unsigned int Asura_Positional_SB_Sound::GetID() const
{
    return m_uID;
}

// match: 0x011CF840
void Asura_Positional_SB_Sound::Clear()
{
    Asura_Default_SB_Sound::Clear();

    m_iType = 0;
    m_xInnerBox.Zero();
    m_xOuterBox.Zero();
    m_fInnerRadius = 0.0f;
    m_fOuterRadius = 0.0f;
    m_xPosition.Zero();
    m_fInnerHeight = 0.0f;
    m_fOuterHeight = 0.0f;
    m_uFlags = 0u;
    m_iPriority = 0;
    m_pxClipVolume = NULL;
    m_uID = 0u;
    m_uGuid = 999u;






}










// match: 0x011CF960
Asura_Active_SB_Sound::Asura_Active_SB_Sound(const Asura_Positional_SB_Sound *pxBase)
    : Asura_Positional_SB_Sound()
{


    Clear();

    m_uID = pxBase->GetID();

    ASURA_ASSERT(pxBase, "Must pass a valid background streaming sound");

    m_uStream = pxBase->m_uStream;
    m_fVolume = pxBase->m_fVolume;
    m_iType = pxBase->m_iType;
    m_xInnerBox = pxBase->m_xInnerBox;
    m_xOuterBox = pxBase->m_xOuterBox;
    m_xOrient = pxBase->m_xOrient;
    m_fInnerRadius = pxBase->m_fInnerRadius;
    m_fOuterRadius = pxBase->m_fOuterRadius;
    m_xPosition = pxBase->m_xPosition;
    m_fInnerHeight = pxBase->m_fInnerHeight;
    m_fOuterHeight = pxBase->m_fOuterHeight;
    m_uMixerChannel = pxBase->m_uMixerChannel;
    m_uFlags = pxBase->m_uFlags;
    m_iPriority = pxBase->m_iPriority;
    m_pxClipVolume = pxBase->m_pxClipVolume;
    m_uGuid = pxBase->m_uGuid;


    m_bHasPosition = true;

    CreateAudioVoice();
}

// match: 0x011CFCB0
Asura_Active_SB_Sound::Asura_Active_SB_Sound(const Asura_Default_SB_Sound *pxBase)
{


    Clear();

    m_uID = pxBase->GetID();

    m_uStream = pxBase->m_uStream;
    m_fVolume = pxBase->m_fVolume;
    m_uMixerChannel = pxBase->m_uMixerChannel;


    m_bHasPosition = false;

    CreateAudioVoice();
}

// match: 0x011CFD80
void Asura_Active_SB_Sound::Clear()
{
    Asura_Positional_SB_Sound::Clear();




    m_iSoundHandle = -1;
    m_eState = AASBS_STATE_FINISHED;
    m_bHasPosition = false;
    m_fCurrentVolume = 0.0f;
    m_fVolumeScale = 0.0f;
}

// match: 0x011CFE30
void Asura_Active_SB_Sound::CreateAudioVoice()
{


    if (IsAntiSound())
    {
        m_eState = AASBS_STATE_PLAYING;
        return;
    }

    m_iSoundHandle = Asura_Audio_System::CreateStreamingVoice(m_uStream, false, false, 0.0f, 0u);
    Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iSoundHandle);
    if (pxVoice != NULL)
    {


        pxVoice->SetVolume(0.0f);
        pxVoice->SetHasPosition(false);
        pxVoice->SetSpeakerMappingType(ASURA_ASM_DIRECT);
        pxVoice->SetRearFill(true);
        {



            unsigned int uMixer = m_uMixerChannel;
            if (m_uMixerChannel == 0u)
            {
                uMixer = Asura_Sound_Mixer_System::GetStreamingSoundChannel();
            }
            const Asura_Sound_Mixer_Channel *pxChannel = Asura_Sound_Mixer_System::FindChannel(uMixer);
            if (pxChannel != NULL)
            {

                pxVoice->SetPitchUsesTimescale(!pxChannel->IsIgnoreGameSpeedPitch());
                pxVoice->SetMasterDSPWetDry(pxChannel->GetMasterDSPWetDryMix());
                pxVoice->SetReverbSendLevel(pxChannel->GetReverbSendLevel());
            }
        }























        m_eState = AASBS_STATE_PREPARING;
    }
}

// match: 0x011CFFD0
Asura_Active_SB_Sound::~Asura_Active_SB_Sound()
{

    Asura_Audio_System::DestroyVoice(m_iSoundHandle);







}

// match: 0x011D0040
void Asura_Active_SB_Sound::Update()
{
    if (IsAntiSound())
    {

        return;
    }

    Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iSoundHandle);
    if (pxVoice == NULL)
    {
        return;
    }

    switch (m_eState)
    {
    case AASBS_STATE_PREPARING:

        if (!pxVoice->IsPreparing())
        {

            UpdateVolume();
            pxVoice->Start();

            m_eState = AASBS_STATE_PLAYING;
        }

        break;
    case AASBS_STATE_PLAYING:


        UpdateVolume();

        if (m_fCurrentVolume == 0.0f || !pxVoice->IsPlaying())
        {

            pxVoice->SetVolume(0.0f);
            m_eState = AASBS_STATE_FINISHED;
        }

        break;
    case AASBS_STATE_KEYOFF:


        if (pxVoice->IsPreparing())
        {

            break;
        }

        if (!pxVoice->IsPlaying())
        {
            m_eState = AASBS_STATE_FINISHED;
        }
        {

            const float fMaxDelta = Asura_Timers::GetFrameTime() * fAASBS_MAX_VOLUME_DELTA;
            if (fMaxDelta >= m_fCurrentVolume)
            {
                m_fCurrentVolume = 0.0f;
            }
            else
            {
                m_fCurrentVolume = m_fCurrentVolume - fMaxDelta;
            }

            pxVoice->SetVolume(GetMixerChannelVolume() * m_fCurrentVolume);


            if (m_fCurrentVolume == 0.0f)
            {

                m_eState = AASBS_STATE_FINISHED;
            }
        }
        break;
    default:
        break;
    }




}

// match: 0x011D02F0
void Asura_Active_SB_Sound::KeyOff()
{
    ASURA_ASSERT(( m_eState != AASBS_STATE_KEYOFF ) && ( m_eState != AASBS_STATE_FINISHED ), "This stream has already been keyed off");

    if (IsAntiSound())
    {
        m_eState = AASBS_STATE_FINISHED;
        return;
    }

    if (m_eState != AASBS_STATE_PREPARING)
    {
        if (m_fCurrentVolume == 0.0f)
        {

            Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iSoundHandle);
            if (pxVoice != NULL)
            {
                pxVoice->SetVolume(0.0f);
            }
            m_eState = AASBS_STATE_FINISHED;
            return;
        }
    }
    m_eState = AASBS_STATE_KEYOFF;
}

// match: 0x011D0450
void Asura_Active_SB_Sound::UpdateVolume()
{


    ASURA_ASSERT(!IsAntiSound(), "Do not update the volume of an anti sound stream");

    Asura_Audio_Voice *pxVoice = Asura_Audio_System::GetVoice(m_iSoundHandle);
    if (pxVoice != NULL)
    {


        float fVolume = m_fVolume * m_fVolumeScale;



        const float fMaxDelta = Asura_Timers::GetFrameTime() * fAASBS_MAX_VOLUME_DELTA;
        if (Asura_Maths::Abs(m_fCurrentVolume - fVolume) > fMaxDelta)
        {
            if (fVolume > m_fCurrentVolume)
            {
                fVolume = Asura_Maths::Min<float>(1.0f, m_fCurrentVolume + fMaxDelta);
            }
            else
            {
                fVolume = Asura_Maths::Max<float>(0.0f, m_fCurrentVolume - fMaxDelta);
            }
        }



        m_fCurrentVolume = fVolume;



        if (fVolume > 0.0f)
        {
            fVolume = GetMixerChannelVolume() * fVolume;
        }



        pxVoice->SetVolume(fVolume);
        pxVoice->SetMasterDSPWetDry(GetMixerChannelMixerWetDry());
        pxVoice->SetReverbSendLevel(GetMixerChannelReverbSendLevel());
    }
}

// match: 0x011D06D0
bool Asura_Active_SB_Sound::IsKeyedOff()
{
    return m_eState == AASBS_STATE_KEYOFF || m_eState == AASBS_STATE_FINISHED;
}

// match: 0x011D0750
bool Asura_Active_SB_Sound::CanDelete()
{

    return m_eState == AASBS_STATE_FINISHED;
}
// match: 0x011D07A0
bool Asura_Active_SB_Sound::HasPosition()
{
    return m_bHasPosition;
}
// match: 0x011D07E0
float Asura_Active_SB_Sound::GetMixerChannelVolume()
{
    unsigned int uMixer = m_uMixerChannel;
    if (m_uMixerChannel == 0u)
    {
        uMixer = Asura_Sound_Mixer_System::GetStreamingSoundChannel();
    }

    const Asura_Sound_Mixer_Channel *pxChannel = Asura_Sound_Mixer_System::FindChannel(uMixer);
    return Asura_Sound_Mixer_System::GetMixerVolume(pxChannel);
}
// match: 0x011D0870
float Asura_Active_SB_Sound::GetMixerChannelMixerWetDry()
{
    unsigned int uMixer = m_uMixerChannel;
    if (m_uMixerChannel == 0u)
    {
        uMixer = Asura_Sound_Mixer_System::GetStreamingSoundChannel();
    }

    const Asura_Sound_Mixer_Channel *pxChannel = Asura_Sound_Mixer_System::FindChannel(uMixer);
    return Asura_Sound_Mixer_System::GetMixerMasterDSPWetDryMix(pxChannel);
}
// match: 0x011D0900
float Asura_Active_SB_Sound::GetMixerChannelReverbSendLevel()
{
    unsigned int uMixer = m_uMixerChannel;
    if (m_uMixerChannel == 0u)
    {
        uMixer = Asura_Sound_Mixer_System::GetStreamingSoundChannel();
    }

    const Asura_Sound_Mixer_Channel *pxChannel = Asura_Sound_Mixer_System::FindChannel(uMixer);
    return Asura_Sound_Mixer_System::GetMixerReverbSendLevel(pxChannel);
}
// match: 0x011D0990
void Asura_Active_SB_Sound::SetVolumeScale(float fScale)
{
    m_fVolumeScale = Asura_Maths::ClampToRange<float>(fScale, 0.0f, 1.0f);
}

// match: 0x011D0A30
float Asura_Active_SB_Sound::GetFinalVolume()
{
    if (IsAntiSound())
    {
        return m_fVolumeScale;
    }


    return m_fCurrentVolume;
}
// match: 0x011D0AA0
int Asura_Active_SB_Sound::GetState()
{
    return m_eState;
}

// match: 0x011D0AE0
bool Asura_Active_SB_Sound::IsAntiSound()
{
    return m_uStream == 0u;
}

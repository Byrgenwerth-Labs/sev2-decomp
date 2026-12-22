#include "ChunkSystem/Asura_Chunk_Cutscene.h"
#include "ChunkSystem/Asura_Chunk_FSFX.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Cutscene/Asura_Cutscene.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene_Attachment.h"
#include "Cutscene/Asura_Cutscene_Event.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Cutscene/Asura_Cutscene_Track.h"
#include "Core/Asura_TextureManagement.h"
#include "FileAccess/Asura_FileAccess.h"
#include "FSFX/Asura_FSFX_Template.h"

// data: 0x01A44C4C
Asura_Cutscene *Asura_Chunk_Cutscene::CurrentCutscene = NULL;
// data: 0x01A44C50
int Asura_Chunk_Cutscene::NextActorIndex = 0;
// data: 0x01A44C54
int Asura_Chunk_Cutscene::NextEventIndex = 0;
// data: 0x01A44C64
Asura_Cutscene_Actor *Asura_Chunk_Actor::CurrentActor = NULL;
// data: 0x01A44C48
int Asura_Chunk_Actor::NextTrackIndex = 0;
// data: 0x01A44C58
static bool dbg_bForceServerCutscenes = false;


// match: 0x00C1B530
static void ConvertOldCutsceneMessageBlock(unsigned short usBlockID, Asura_StaticMessageBlock &xBlock)
{



}
































// match: 0x00C1A560
bool Asura_Chunk_Cutscene::Process(int fileHandle)
{

    ASURA_ASSERT(Version<=ASURA_CHUNK_CUTSCENE_VERSION, "Unknown chunk version");
    ASURA_ASSERT(Version!=7, "This cutscene version no longer supported. (unless really , really , really needed).");

    const char *name = Asura_FileAccess::ReadString(fileHandle, NULL, NULL);
    if (Asura_Cutscene_System::GetCutscene(name))
    {
        ASURA_ASSERT(0, "This cutscene already exists");
        CurrentCutscene = NULL;

        return false;
    }


    int cutsceneType = 0;
    if (Version > 4)
    {
        Asura_FileAccess::ReadData(fileHandle, &cutsceneType, 4, false);
    }


    int playsOnServer = 0;
    if (Version > 5)
    {
        Asura_FileAccess::ReadData(fileHandle, &playsOnServer, 4, false);
    }


    Asura_String xName(name);
    Asura_Cutscene *cutscene = Asura_Cutscene::AllocateCutscene(cutsceneType, xName);
    ASURA_ASSERT(cutscene, "");


    if (cutscene != NULL)
    {





        Asura_Cutscene_System::AddCutscene(cutscene);

        Asura_Chunk_File_Stream xStream(fileHandle);
        cutscene->ReadFromChunkStream(xStream, this);














        CurrentCutscene = cutscene;
        NextActorIndex = 0;
        NextEventIndex = 0;
    }
    else {


        CurrentCutscene = NULL;

        return false;
    }

    return true;
}

// match: 0x00C1AAC0
void Asura_Cutscene::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Cutscene *pxChunk)
{



    ASURA_ASSERT(pxChunk->Version >= 14, "");






    xStream >> CutsceneDirectory;












    xStream >> SoundTrackName;
    UseSoundTrack = !SoundTrackName.IsBlank();







    xStream >> CutsceneEndTime;







    SkinNames.ReadFromChunkStream(xStream);
    SkinFileNames.ReadFromChunkStream(xStream);
    SkinFileNames.TidyFilenames();
    AnimationNames.ReadFromChunkStream(xStream);
    AnimationFileNames.ReadFromChunkStream(xStream);
    AnimationFileNames.TidyFilenames();






    xStream >> m_iCutsceneFlags;
    if (pxChunk->Version < 23)
    {
        unsigned int uTemp;
        xStream >> uTemp;
        ConvertOldCutsceneMessageBlock(static_cast<unsigned short>(uTemp), m_xEndCutsceneMessageBlock);

    } else {

        m_xEndCutsceneMessageBlock.ReadFromChunkStream(xStream);
    }











    if (pxChunk->Version > 9 && pxChunk->Version < 16)
    {




        xStream.Skip(4);
    }







    {
        int iNumberOfSubtitles; xStream >> iNumberOfSubtitles;
        if (iNumberOfSubtitles != 0)
        {
            xStream.Skip(iNumberOfSubtitles << 2);
        }
    }





    xStream >> m_fSoundTrackVolume;


    if (pxChunk->Version > 14)
    {
        xStream >> m_fCutsceneStartTime;
    }

    if (pxChunk->Version > 18)
    {
        xStream >> m_uLightSets;
    }

    if (pxChunk->Version > 19)
    {
        xStream >> m_uMixerPreset;
    }

    m_bSoundTrackContainsMusic = false;
    if (pxChunk->Version > 20)
    {
        int iSoundTrackContainsMusic = 0;
        xStream >> iSoundTrackContainsMusic;
        m_bSoundTrackContainsMusic = iSoundTrackContainsMusic ? true : false;
    }

    if (pxChunk->Version > 23)
    {
        xStream >> m_uGuid;




        xStream.Skip(8);
    }



    NumberOfActors = pxChunk->NumberOfActors;
    if (NumberOfActors)
    {
        Actors = new Asura_Cutscene_Actor *[NumberOfActors];
        int i;
        for (i = 0; i < NumberOfActors; i++)
        {
            Actors[i] = NULL;
        }
    }


    NumberOfEvents = pxChunk->NumberOfEvents;
    if (NumberOfEvents)
    {
        Events = new Asura_Cutscene_Event *[NumberOfEvents];
        int i;
        for (i = 0; i < NumberOfEvents; i++)
        {
            Events[i] = NULL;
        }
    }
    Position = pxChunk->Position;
}










































































































// match: 0x00C1B560
Asura_Cutscene_Actor *&Asura_Chunk_Cutscene::GetNextActor()
{
    ASURA_ASSERT(CurrentCutscene, "");
    ASURA_ASSERT(NextActorIndex<CurrentCutscene->NumberOfActors, "");
    return CurrentCutscene->Actors[NextActorIndex++];
}
// match: 0x00C1B6A0
Asura_Cutscene_Actor *Asura_Chunk_Cutscene::GetActor(const Asura_String &name)
{
    ASURA_ASSERT(CurrentCutscene, "");
    for (int i = 0; i < CurrentCutscene->NumberOfActors; i++)
    {
        if (name == CurrentCutscene->Actors[i]->ActorName) {

            return CurrentCutscene->Actors[i];
        }
    }
    return NULL;
}
// match: 0x00C1B820
Asura_Cutscene_Event *&Asura_Chunk_Cutscene::GetNextEvent()
{
    ASURA_ASSERT(CurrentCutscene, "");
    ASURA_ASSERT(NextEventIndex<CurrentCutscene->NumberOfEvents, "");
    return CurrentCutscene->Events[NextEventIndex++];
}































// match: 0x00C1B960
bool Asura_Chunk_Actor::Process(int fileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_ACTOR_VERSION, "Unknown chunk version");

    if (!Asura_Chunk_Cutscene::CurrentCutscene)
    {
        return false;
    }


    Asura_Cutscene_Actor *&actor = Asura_Chunk_Cutscene::GetNextActor();

    bool bServer = dbg_bForceServerCutscenes || Asura_Chunk_Cutscene::CurrentCutscene->PlaysOnServer;
    actor = Asura_Cutscene_Actor::AllocateActor(Type, bServer, Asura_Chunk_Cutscene::CurrentCutscene);

    ASURA_ASSERT(actor, "");

    Asura_Chunk_File_Stream xStream(fileHandle);
    actor->ReadFromChunkStream(xStream, this);



    actor->NumberOfTracks = NumberOfTracks;
    if (NumberOfTracks != 0)
    {
        actor->Tracks = new Asura_Cutscene_Track *[NumberOfTracks];
        int i;
        for (i = 0; i < NumberOfTracks; i++)
        {
            actor->Tracks[i] = NULL;
        }
    }

    CurrentActor = actor;
    NextTrackIndex = 0;

    return true;
}







































// match: 0x00C1BC70
Asura_Cutscene_Track *&Asura_Chunk_Actor::GetNextTrack()
{
    ASURA_ASSERT(CurrentActor, "");
    ASURA_ASSERT(NextTrackIndex<CurrentActor->NumberOfTracks, "");
    return CurrentActor->Tracks[NextTrackIndex++];
}
// match: 0x00C1BDB0
Asura_Cutscene_Attachment *&Asura_Chunk_Actor::GetNextAttachment()
{
    ASURA_ASSERT(CurrentActor, "");
    ASURA_ASSERT(CurrentActor->IsHierarchyActor(), "");
    Asura_Cutscene_Actor_Hierarchy *pxHierarchyActor = static_cast<Asura_Cutscene_Actor_Hierarchy *>(CurrentActor);


    for (int i = 0; i < pxHierarchyActor->m_iNumberOfAttachments; i++)
    {
        if (pxHierarchyActor->m_ppxAttachments[i] == NULL) return pxHierarchyActor->m_ppxAttachments[i];
    }

    ASURA_ASSERT(0, "Error finding next attachment");
    return pxHierarchyActor->m_ppxAttachments[0];
}






















// match: 0x00C1BFA0
void Asura_Cutscene_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Actor *pxChunk)
{
    xStream >> ActorName;
    if (pxChunk->Version >= 5)
    {
        xStream >> m_uGuid;
    }

    ASURA_ASSERT(Cutscene, "");






    if (pxChunk->Version >= 14)
    {
        xStream >> m_uGuidToReplace;
    }

    if (pxChunk->Version >= 12)
    {
        xStream >> m_uActorFlags;
    }
    if (pxChunk->Version >= 20)
    {



        xStream.Skip(4);
    }

}










































// match: 0x00C1C0E0
void Asura_Cutscene_Actor_Hierarchy::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Actor *pxChunk)
{




    ASURA_ASSERT(pxChunk->Version >= 9, "Attempting to load an ancient cutscene actor chunk , which is no longer supported");


    Asura_Cutscene_Actor::ReadFromChunkStream(xStream, pxChunk);


    int iNumSavedSkins;
    if (pxChunk->Version < 19)
    {
        iNumSavedSkins = 1;
    }
    else {

        xStream >> iNumSavedSkins;
    }
    int iNumSkinsToLoad = Asura_Maths::Min(iNumSavedSkins, 3);

    for (int i = 0; i < iNumSkinsToLoad; i++)
    {
        xStream >> m_aiSkinID[i];
    }


    for (int i = iNumSkinsToLoad; i < iNumSavedSkins; i++)
    {

        int iTempSkinID; xStream >> iTempSkinID;
        ASURA_ASSERT(iTempSkinID == -1, "Cutscene actor was saved out using more skins than is currently allowed , and one of the excess skins was being used.");
    }

    xStream >> AnimID;


    xStream >> m_iAnimationFlags;
    xStream >> m_fAnimationDelay;

    xStream >> m_iNumberOfAttachments;
    if (m_iNumberOfAttachments != 0)
    {
        m_ppxAttachments = new Asura_Cutscene_Attachment *[m_iNumberOfAttachments];
        for (int i = 0; i < m_iNumberOfAttachments; i++)
        {
            m_ppxAttachments[i] = NULL;
        }
    }

    xStream >> m_uHierarchyFlags;

    if (pxChunk->Version >= 11 && pxChunk->Version < 25)
    {

        unsigned int uDummyTextureHash; xStream >> uDummyTextureHash;
    }

    if (pxChunk->Version >= 18)
    {
        xStream >> m_uIKTemplateID;
    }
    if (pxChunk->Version >= 21)
    {

        xStream >> m_uFaceID;
    }




    if (pxChunk->Version < 26)
    {

        if (m_uHierarchyFlags & 1)
        {
            m_uHierarchyFlags |= 0x20;
        }
    }
}

























// match: 0x00C1C4F0
void Asura_Cutscene_Actor_Camera::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_Actor *pxChunk)
{
    Asura_Cutscene_Actor::ReadFromChunkStream(xStream, pxChunk);

    if (pxChunk->Version >= 12)
    {
        xStream >> m_xTargetName;

    } else {




        int i;





        const Asura_Cutscene *pxParentCutscene = Cutscene;
        const int iNumActors = pxParentCutscene->NumberOfActors;
        for (i = 0; i < iNumActors; i++)
        {
            const Asura_Cutscene_Actor *pxNextActor = pxParentCutscene->Actors[i];
            if (pxNextActor && pxNextActor != this && pxNextActor->Type == ACAT_CameraTarget)
            {
                m_xTargetName = pxNextActor->ActorName;
                break;
            }
        }


        if (i == iNumActors)
        {
            m_xTargetName = "Camera Target";
        }
    }

    if (pxChunk->Version >= 13)
    {
        xStream >> m_fInitialFOV;
    }







    if (pxChunk->Version < 23)
    {

        m_fInitialFOV = Asura_Cutscene::ConvertHorizontalToVerticalFOV(m_fInitialFOV, 16.0f / 9.0f);
    }

    if (pxChunk->Version >= 15)
    {
        m_xInitialShake.ReadFromChunkStream(xStream);
    }

    if (pxChunk->Version >= 17)
    {
        xStream >> m_uCameraFlags;
        xStream >> m_fInitialPlayerControlYawLimit;
        xStream >> m_fInitialPlayerControlPitchLimit;
    }

    if (pxChunk->Version >= 22)
    {
        xStream >> m_fNearClip;
        xStream >> m_fFarClip;
    }

    if (pxChunk->Version >= 27)
    {
        xStream >> m_fCameraInterpolationTime;
    }
}















































































// match: 0x00C1C730
void Asura_Cutscene_Track::InitialiseFromChunkBuffer(const char *&pcChunkBuffer)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);

    int iVersion = 0;
    xStream >> iVersion;

    if (iVersion >= ASURA_CHUNK_CUTSCENETRACK_VERSION)
    {
        int iNumberOfPoints = 0;
        xStream >> iNumberOfPoints;


        xStream >> TrackName;



        Asura_Vector_3 *pxPoints = iNumberOfPoints > 0 ? new Asura_Vector_3[iNumberOfPoints] : NULL;

        for (int i = 0; i < iNumberOfPoints; i++)
        {
            xStream >> pxPoints[i];
        }

        SetPoints(iNumberOfPoints, pxPoints);
        delete[] pxPoints;
        pxPoints = NULL;


        for (int i = 0; i < iNumberOfPoints; i++)
        {

            xStream >> PointArrivalTimes[i];
        }

        for (int i = 0; i < iNumberOfPoints; i++)
        {

            xStream >> PointFlags[i];
        }


        int iNumberOfPointDurations = 0;
        xStream >> iNumberOfPointDurations;
        if (iNumberOfPointDurations != 0)
        {
            ASURA_ASSERT(iNumberOfPointDurations == iNumberOfPoints, "Number of durations should match number of points!");

            PointDurations = new float[iNumberOfPointDurations];
            for (int i = 0; i < iNumberOfPointDurations; i++)
            {
                xStream >> PointDurations[i];
            }
        }


        xStream >> m_uTrackFlags;


        for (int i = 0; i < iNumberOfPoints; i++)
        {
            xStream >> m_pxPointOrientations[i];
        }
    }
    else
    {
        ASURA_ASSERT(iVersion <= ASURA_CHUNK_CUTSCENETRACK_VERSION, "incompatible cutscene track chunk version");
    }


    CalculateLengths();
}
// match: 0x00C1CC80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Cutscene_Track::LoadFromChunkBuffer(int iFileHandle, int iNumberOfPoints, int iVersion, int iChunkFlags) {
    ASURA_ASSERT(iVersion <= ASURA_CHUNK_CUTSCENETRACK_VERSION, "incompatible cutscene track chunk version");




    ASURA_ASSERT(iVersion >= 6, "");


    if (iVersion >= ASURA_CHUNK_CUTSCENETRACK_VERSION)
    {




        Asura_FileAccess::ReadData(iFileHandle, &iVersion, 4, false);
        Asura_FileAccess::ReadData(iFileHandle, &iNumberOfPoints, 4, false);
    }


    TrackName = Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);



    Asura_Vector_3 *points = iNumberOfPoints > 0 ? new Asura_Vector_3[iNumberOfPoints] : NULL;
    Asura_FileAccess::ReadData(iFileHandle, points, iNumberOfPoints * sizeof(Asura_Vector_3), false);

    SetPoints(iNumberOfPoints, points);
    delete[] points;
    points = NULL;






    Asura_FileAccess::ReadData(iFileHandle, PointArrivalTimes, iNumberOfPoints * sizeof(float), false);






















    Asura_FileAccess::ReadData(iFileHandle, PointFlags, iNumberOfPoints * sizeof(int), false);


    if (iVersion >= ASURA_CHUNK_CUTSCENETRACK_VERSION)
    {
        int iNumberOfPointDurations = 0;
        Asura_FileAccess::ReadData(iFileHandle, &iNumberOfPointDurations, 4, false);

        if (iNumberOfPointDurations > 0)
        {
            ASURA_ASSERT(iNumberOfPointDurations == iNumberOfPoints, "Number of point durations should match number of points!");
            PointDurations = new float[iNumberOfPointDurations];
            Asura_FileAccess::ReadData(iFileHandle, PointDurations, iNumberOfPointDurations * sizeof(float), false);
        }

    } else {


        if (iChunkFlags & Asura_Chunk_CutsceneTrack::ChunkFlag_HasDurationArray)
        {
            PointDurations = iNumberOfPoints > 0 ? new float[iNumberOfPoints] : NULL;
            Asura_FileAccess::ReadData(iFileHandle, PointDurations, iNumberOfPoints * sizeof(float), false);
        }

    }





    Asura_FileAccess::ReadData(iFileHandle, &m_uTrackFlags, 4, false);






    Asura_FileAccess::ReadData(iFileHandle, m_pxPointOrientations, iNumberOfPoints * sizeof(Asura_Quat), false);






    CalculateLengths();
}





// match: 0x00C1D1B0
bool Asura_Chunk_CutsceneTrack::Process(int iFileHandle)
{
    if (!Asura_Chunk_Cutscene::CurrentCutscene)
    {
        return false;
    }


    Asura_Cutscene_Track *&track = Asura_Chunk_Actor::GetNextTrack();


    track = new Asura_Cutscene_Track;

    track->LoadFromChunkBuffer(iFileHandle, NumberOfPoints, Version, Flags);

    if (Version < 6 && Asura_Chunk_Actor::CurrentActor)
    {

        track->m_uTrackFlags |= Asura_Chunk_Actor::CurrentActor->GetDefaultTrackFlags();
    }

    return true;
}




















// match: 0x00C1D300
bool Asura_Chunk_CutsceneAttachment::Process(int iFileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_CUTSCENEATTACHMENT_VERSION, "Unknown chunk version");
    if (!Asura_Chunk_Cutscene::CurrentCutscene)
    {
        return false;
    }


    Asura_Cutscene_Attachment *&pxAttachment = Asura_Chunk_Actor::GetNextAttachment();


    pxAttachment = Asura_Cutscene_Attachment::AllocateAttachment(static_cast<Asura_Cutscene_Actor_Hierarchy *>(Asura_Chunk_Actor::CurrentActor), m_iType);
    ASURA_ASSERT(pxAttachment, "");

    Asura_Chunk_File_Stream xStream(iFileHandle);
    pxAttachment->ReadFromChunkStream(xStream, this);

    return true;
}

































// match: 0x00C1D4F0
void Asura_Cutscene_Attachment::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    xStream >> m_xMarkerName;
    if (pxChunk->Version < 1) { return; }

    xStream >> m_xName;
    xStream >> m_uID;
    xStream >> m_uFlags;

    if (pxChunk->Version < 3) { return; }
    xStream >> m_xOffsetOrient;
    xStream >> m_xOffsetPos;



}



















// match: 0x00C1D5D0
void Asura_Cutscene_Attachment_Hierarchy::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);


    int iNumSavedSkins = 1;
    if (pxChunk->Version >= 2)
    {
        xStream >> iNumSavedSkins;
    }
    int iNumSkinsToLoad = Asura_Maths::Min(iNumSavedSkins, 3);

    for (int i = 0; i < iNumSkinsToLoad; i++)
    {
        xStream >> m_aiSkinID[i];
    }


    for (int i = iNumSkinsToLoad; i < iNumSavedSkins; i++)
    {

        int iTempSkinID; xStream >> iTempSkinID;
        ASURA_ASSERT(iTempSkinID == -1, "Cutscene attachment was saved out using more skins than is currently allowed , and one of the excess skins was being used.");
    }

    xStream >> m_iAnimID;
}















// match: 0x00C1D7C0
void Asura_Cutscene_Attachment_Actor::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_xAttachedActorName;
}














// match: 0x00C1D830
void Asura_Cutscene_Attachment_Entity::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_uEntityGUID;
}



















// match: 0x00C1D8A0
void Asura_Cutscene_Attachment_Corona::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_fRed;
    xStream >> m_fGreen;
    xStream >> m_fBlue;
    xStream >> m_fSize;
    xStream >> m_uCoronaFlags;
    xStream >> m_iTextureID;


    if (m_iTextureID != -1)
    {
        m_iTextureID = Asura_Texture_Management::ConvertIndex(m_iTextureID);
    }

}















// match: 0x00C1D9A0
void Asura_Cutscene_Attachment_PFX::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_uEffectTemplateHash;
}
















// match: 0x00C1DA10
void Asura_Cutscene_Attachment_SoundEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_uSoundEvent;
    if (pxChunk->Version >= 4)
    {
        xStream >> m_fTriggerRadius;
        xStream >> m_uSoundFlags;
    }
}























// match: 0x00C1DAB0
void Asura_Cutscene_Attachment_Container::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneAttachment *pxChunk)
{
    Asura_Cutscene_Attachment::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_uContainer;


    unsigned int uNumInputs; xStream >> uNumInputs;
    m_xInputState.SetNumInputs(uNumInputs);

    for (unsigned int i = 0; i < uNumInputs; i++)
    {

        unsigned int uState; xStream >> uState;

        m_xInputState.SetStateHash(i, uState);
    }
}















// match: 0x00C1DCC0
bool Asura_Chunk_CutsceneEvent::Process(int fileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_CUTSCENEEVENT_VERSION, "Unknown chunk version");

    if (!Asura_Chunk_Cutscene::CurrentCutscene)
    {
        return false;
    }

    if (Type == ACET_Obsolete_NextScriptLine || Type == ACET_Obsolete_DepthOfField)
    {







        ASURA_ASSERT(0, "Obsolete cutscene event being removed. This could possibly mess up LoopBack events in the same cutscene");
        Asura_Chunk_Cutscene::CurrentCutscene->NumberOfEvents--;
        return false;
    }


    Asura_Cutscene_Event *&event = Asura_Chunk_Cutscene::GetNextEvent();

    event = Asura_Cutscene_Event::AllocateEvent(Type, Asura_Chunk_Cutscene::CurrentCutscene);
    ASURA_ASSERT(event, "");

    event->m_fTriggerTime = TriggerTime;

    Asura_Chunk_File_Stream xStream(fileHandle);
    event->ReadFromChunkStream(xStream, this);

    return true;
}














































































// match: 0x00C1DF60
void Asura_Cutscene_Event::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    xStream >> m_xTargetActorName;
    if (pxChunk->Version >= 4)
    {
        xStream >> m_iParentEventIndex;
    }
    if (pxChunk->Version >= 8)
    {
        xStream >> m_xAnimationFlagActorName;
        xStream >> m_iAnimationFlag;
    }
    if (pxChunk->Version >= 10)
    {
        xStream >> m_uEventFlags;
    }
    if (pxChunk->Version >= 11)
    {
        xStream >> m_iEnableID;
    }

    if (m_xTargetActorName.GetLength())
    {
        m_pxTargetActor = Asura_Chunk_Cutscene::GetActor(m_xTargetActorName);
    }
    if (m_xAnimationFlagActorName.GetLength())
    {
        m_pxAnimationFlagActor = Asura_Chunk_Cutscene::GetActor(m_xAnimationFlagActorName);
    }
    if (pxChunk->Version >= 9)
    {

        int iToolsDataSize; xStream >> iToolsDataSize;
        if (iToolsDataSize != 0)
        {











            xStream.Skip(iToolsDataSize);
        }
    }


}



















// match: 0x00C1E170
void Asura_Cutscene_Event_AnimationChange::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    if (pxChunk->Version < 5)
    {
        Asura_String AnimationName;
        Asura_String AnimationFileName("");

        xStream >> m_iAnimationFlags;
        xStream >> AnimationName;

        if (pxChunk->Version >= 2)
        {
            xStream >> m_fTweenDuration;
        }
        if (pxChunk->Version >= 3)
        {
            xStream >> AnimationFileName;
        }


        if (!AnimationName.IsBlank())
        {
            m_iAnimationIndex = Asura_Chunk_Cutscene::CurrentCutscene->AnimationNames.AddName(AnimationName);



            int filenameindex = Asura_Chunk_Cutscene::CurrentCutscene->AnimationFileNames.AddName(AnimationFileName);
            ASURA_ASSERT(filenameindex == m_iAnimationIndex, "");
        }


    }
    else {

        xStream >> m_iAnimationFlags;
        xStream >> m_fTweenDuration;
        xStream >> m_iAnimationIndex;
    }

    if (pxChunk->Version >= 7)
    {
        xStream >> m_fStartTimer;
        xStream >> m_fEndTimer;
    }
    if (pxChunk->Version >= 13)
    {
        xStream >> m_fAnimDelay;
    }

}
















// match: 0x00C1E730
void Asura_Cutscene_Event_SecondaryAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event_AnimationChange::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_fWeight;
    xStream >> m_fDuration;

}
















// match: 0x00C1E7B0
void Asura_Cutscene_Event_TextureAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_iSequence;
    xStream >> m_fSpeed;
    xStream >> m_uTextureAnimFlags;

}















// match: 0x00C1E850
void Asura_Cutscene_Event_TimeScale::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_fTimeScale;
}

















// match: 0x00C1E8C0
void Asura_Cutscene_Event_FieldOfView::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_fDuration;
    xStream >> m_fFinalFOV;

    if (pxChunk->Version < 15)
    {

        m_fFinalFOV = Asura_Cutscene::ConvertHorizontalToVerticalFOV(Asura_Maths::DegToRad(m_fFinalFOV), 16.0f / 9.0f);
    }
}














// match: 0x00C1E9C0
void Asura_Cutscene_Event_Trigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    if (pxChunk->Version < 16)
    {

        unsigned short usBlockID; xStream >> usBlockID;
        xStream.Skip(2);

        ConvertOldCutsceneMessageBlock(usBlockID, m_xMessageBlock);

    } else {

        m_xMessageBlock.ReadFromChunkStream(xStream);
    }

}















// match: 0x00C1EAC0
void Asura_Cutscene_Event_LoopBack::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
    xStream >> m_fNumSecondsToLoopBack;
    if (pxChunk->Version >= 6)
    {
        xStream >> m_iEventToLoopBackTo;
    }
}













// match: 0x00C1EB50
void Asura_Cutscene_Event_Attachment::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
    xStream >> m_uAttachmentID;
}


































// match: 0x00C1EBC0
void Asura_Cutscene_Event_AttachmentControl::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);
    xStream >> m_uNumAttachments;

    m_pxAttachments = m_uNumAttachments ? new Asura_Cutscene_Event_AttachmentControl_Attachment[m_uNumAttachments] : NULL;
    for (unsigned int i = 0; i < m_uNumAttachments; i++)
    {
        xStream >> m_pxAttachments[i].m_uID;
        xStream >> m_pxAttachments[i].m_uType;
    }
}


















// match: 0x00C1ED10
void Asura_Cutscene_Event_Fade::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);


    xStream >> m_fRed;
    xStream >> m_fGreen;
    xStream >> m_fBlue;
    xStream >> m_fDuration;

    xStream >> m_uFlags;

}















// match: 0x00C1EDD0
void Asura_Cutscene_Event_Subtitle::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);


    xStream >> m_uTextHash;
    xStream >> m_fDuration;

}













// match: 0x00C1EE50
void Asura_Cutscene_Event_Sound::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_xSoundName;

}















// match: 0x00C1EEC0
void Asura_Cutscene_Event_ChangeCameraTarget::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_xCameraTargetName;

}

















// match: 0x00C1EF30
void Asura_Cutscene_Event_ChangeCameraShake::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{

    unsigned int uVersion; xStream >> uVersion;
    ASURA_ASSERT(uVersion <= CHUNK_VERSION, "Asura_Cutscene_Event_ChangeCameraShake::ReadFromChunkStream - Unrecognised chunk version");

    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    m_xShake.ReadFromChunkStream(xStream);
    xStream >> m_fDuration;
}
























// match: 0x00C1F060
void Asura_Cutscene_Event_SetAlpha::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{

    unsigned int uVersion; xStream >> uVersion;
    ASURA_ASSERT(uVersion <= CHUNK_VERSION, "Asura_Cutscene_Event_SetAlpha::ReadFromChunkStream - Unrecognised chunk version");

    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_fDuration;
    m_xAlpha.ReadFromChunkStream(xStream);
}



















// match: 0x00C1F190
void Asura_Cutscene_Event_ChangePlayerCameraControl::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{

    unsigned int uVersion; xStream >> uVersion;
    ASURA_ASSERT(uVersion <= CHUNK_VERSION, "Asura_Cutscene_Event_ChangePlayerCameraControl::ReadFromChunkStream - Unrecognised chunk version");

    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_fPitchLimit;
    xStream >> m_fYawLimit;
    xStream >> m_fDuration;
}


















// match: 0x00C1F2D0
void Asura_Cutscene_Event_FacialAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);


    xStream >> m_uAnimID;
    if (pxChunk->Version >= 14)
    {
        xStream >> m_uAnimationFlags;
    }
}















// match: 0x00C1F360
void Asura_Cutscene_Event_MixerPreset::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_uMixerPreset;
}





// match: 0x00C1F3D0
void Asura_Cutscene_Event_DialogueEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);


    unsigned int uVersion; xStream >> uVersion;
    if (uVersion > CURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERT(false, "Wrong version in dialogue cutscene event chunk");
        return;
    }

    xStream >> m_uDialogueEvent;
    xStream >> m_uSpeaker;
    if (uVersion == 1)
    {

        bool bJunk; xStream >> bJunk;
    }
}






























// match: 0x00C1F540
void Asura_Cutscene_Event_MaterialResponseOverride::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{

    unsigned int uVersion; xStream >> uVersion;

    ASURA_ASSERT(uVersion <= uASURA_CUTSCENE_EVENT_MATERIALRESPONSEOVERRIDE_VERSION, "Unexpected version number for material response override event chunk.");

    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);

    xStream >> m_uOverrideHash;
}































// match: 0x00C1F660
void Asura_Cutscene_Event_SkinElementVisibility::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{

    unsigned int uVersion; xStream >> uVersion;

    ASURA_ASSERT(uVersion <= uASURA_CUTSCENE_EVENT_SKINELEMENTVISIBILITY_VERSION, "Unexpected version number for skin element visibility event chunk.");

    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);



    unsigned int uSize; xStream >> uSize;
    m_xElementsToShow.Reserve(uSize);
    unsigned int uElement; for (unsigned int i = 0; i < uSize; i++)
    {
        xStream >> uElement;
        m_xElementsToShow.Insert(uElement);
    }

    xStream >> uSize;
    m_xElementsToHide.Reserve(uSize);
    for (unsigned int i = 0; i < uSize; i++)
    {
        xStream >> uElement;
        m_xElementsToHide.Insert(uElement);
    }
}


























// match: 0x00C1F860
void Asura_Cutscene_Event_FSFX::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const Asura_Chunk_CutsceneEvent *pxChunk)
{
    Asura_Cutscene_Event::ReadFromChunkStream(xStream, pxChunk);


    unsigned int uVersion; xStream >> uVersion;

    ASURA_ASSERT(uVersion <= uASURA_CUTSCENE_EVENT_FSFX_VERSION, "Unexpected version number for FSFX event chunk.");

    xStream >> m_fDuration;
    xStream >> m_fIntensity;


    int iFSFXVersion; xStream >> iFSFXVersion;

    ASURA_ASSERT(iFSFXVersion <= Asura_Chunk_FSFX::CHUNK_VERSION, "Invalid FSFX chunk version in Asura_Cutscene_Event_FSFX");
    m_pxTemplate->ReadFromChunkStream(xStream, iFSFXVersion);
}

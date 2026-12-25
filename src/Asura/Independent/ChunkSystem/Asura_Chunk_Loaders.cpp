#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Debugging/Asura_Logfile.h"
#include "ChunkSystem/Asura_Chunk_AnimationTable.h"
#include "ChunkSystem/Asura_Chunk_Attractors.h"
#include "ChunkSystem/Asura_Chunk_Blueprints.h"
#include "ChunkSystem/Asura_Chunk_CompoundAnimation.h"
#include "ChunkSystem/Asura_Chunk_Container.h"
#include "ChunkSystem/Asura_Chunk_Corona.h"
#include "ChunkSystem/Asura_Chunk_Cutscene.h"
#include "ChunkSystem/Asura_Chunk_DLC_RetailUnit.h"
#include "ChunkSystem/Asura_Chunk_DSP.h"
#include "ChunkSystem/Asura_Chunk_Decals.h"
#include "ChunkSystem/Asura_Chunk_Dialogue.h"
#include "ChunkSystem/Asura_Chunk_DynamicMusic.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Env.h"
#include "ChunkSystem/Asura_Chunk_FMVSubtitles.h"
#include "ChunkSystem/Asura_Chunk_FSFX.h"
#include "ChunkSystem/Asura_Chunk_FSFXOverrides.h"
#include "ChunkSystem/Asura_Chunk_FacialAnimation.h"
#include "ChunkSystem/Asura_Chunk_FileInfo.h"
#include "ChunkSystem/Asura_Chunk_Fog.h"
#include "ChunkSystem/Asura_Chunk_Font.h"
#include "ChunkSystem/Asura_Chunk_GI_Solution.h"
#include "ChunkSystem/Asura_Chunk_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_HashedLocalisedText.h"
#include "ChunkSystem/Asura_Chunk_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_IK_Template.h"
#include "ChunkSystem/Asura_Chunk_LocalText.h"
#include "ChunkSystem/Asura_Chunk_Material.h"
#include "ChunkSystem/Asura_Chunk_MaterialResponse.h"
#include "ChunkSystem/Asura_Chunk_MaterialResponseOverrides.h"
#include "ChunkSystem/Asura_Chunk_MetaTag_Library.h"
#include "ChunkSystem/Asura_Chunk_ModuleReverb.h"
#include "ChunkSystem/Asura_Chunk_Navigation.h"
#include "ChunkSystem/Asura_Chunk_PFX.h"
#include "ChunkSystem/Asura_Chunk_PFXOverrides.h"
#include "ChunkSystem/Asura_Chunk_PhysicsEnvironment.h"
#include "ChunkSystem/Asura_Chunk_RagdollDescription.h"
#include "ChunkSystem/Asura_Chunk_RenderSettings.h"
#include "ChunkSystem/Asura_Chunk_ResourceFile.h"
#include "ChunkSystem/Asura_Chunk_ResourceFileList.h"
#include "ChunkSystem/Asura_Chunk_ReverbPresets.h"
#include "ChunkSystem/Asura_Chunk_ReverbVolumes.h"
#include "ChunkSystem/Asura_Chunk_Skybox.h"
#include "ChunkSystem/Asura_Chunk_SoundEvent.h"
#include "ChunkSystem/Asura_Chunk_StartPosition.h"
#include "ChunkSystem/Asura_Chunk_StreamingBackgroundSound.h"
#include "ChunkSystem/Asura_Chunk_StreamingSounds.h"
#include "ChunkSystem/Asura_Chunk_Texture.h"
#include "ChunkSystem/Asura_Chunk_TextureAnimation.h"
#include "ChunkSystem/Asura_Chunk_Texture_Streaming.h"
#include "ChunkSystem/Asura_Chunk_TiledTexture.h"
#include "ChunkSystem/Asura_Chunk_Visibility.h"
#include "ChunkSystem/Asura_Chunk_VolumeTextureData.h"
#include "ChunkSystem/Asura_Chunk_WaypointingSettings.h"
#include "ChunkSystem/Asura_Chunk_WeatherSystem.h"
#include "ChunkSystem/Axon_Chunk_AnimTemplates.h"
#include "ChunkSystem/Axon_Chunk_BehaviourTrees.h"
#include <ctype.h>

// data: 0x01A2C77C
static bool dbg_bLogFailedAsuraFileLoads = true;
// data: 0x01A2C77D
static bool dbg_bPrintFailedAsuraFileLoads = true;
// data: 0x01A2C780
static const char *FILELOADING_LOGFILE = "logfiles\\loads.txt";
// data: 0x01A44D7C
static bool dbg_bLogSucessfulAsuraFileLoads = false;
// data: 0x01A44D7D
static bool dbg_bPrintSuccessfulAsuraFileLoads = false;
// data: 0x01A44D7E
static bool dbg_bCheckGuardBytesForEveryChunk = false;
// data: 0x01A44D80
static bool (__cdecl *ProjectSpecificChunkParser)(Asura_Chunk_Header *, Asura_Chunk_File_Stream &) = NULL;
// data: 0x01A2C784
int Asura_ChunkLoading_System::s_iRecursionLevel = -1;
// data: 0x01A2C788
int Asura_ChunkLoading_System::s_xLastFileHandle = -1;
// data: 0x01A44D6C
float Asura_ChunkLoading_System::s_fUncompressedFileSize = 0.0f;
// data: 0x01A44D70
void (__cdecl *Asura_ChunkLoading_System::s_pfnEndLoadCallback)(bool) = NULL;
// data: 0x01A44D74
void (__cdecl *Asura_ChunkLoading_System::s_pfnBeginLoadCallback)(const char *) = NULL;
// data: 0x01A44D78
ASURA_CHUNKID Asura_ChunkLoading_System::s_eCurrentChunkID = ASURA_CHUNK_VOID;
// data: 0x01A44D7F
bool Asura_ChunkLoading_System::s_bDisplayDebugInfo = false;
// data: 0x01A44D84
bool Asura_ChunkLoading_System::s_bShouldTerminate = false;
// data: 0x01A44D88
int Asura_ChunkLoading_System::s_iAllowTerminationCounter = 0;

#define PROCESS_CHUNK(CHUNK_TYPE, SOURCE) \
    { \
        ASURA_ASSERT(sizeof(CHUNK_TYPE) <= uASURA_MAX_CHUNKHEADER_SIZE, "chunk header too big"); \
        xStream.ReadChunk_GetNextHeader(pcChunkBuffer, sizeof(CHUNK_TYPE)); \
        CHUNK_TYPE *chunk2 = static_cast<CHUNK_TYPE *>(pxChunkHeader); \
        bChunkReadCompletely = chunk2->Process(SOURCE); \
    }












// match: 0x00C37770
void SetProjectSpecificChunkParser(bool (__cdecl *function)(Asura_Chunk_Header *, Asura_Chunk_File_Stream &))
{
    ProjectSpecificChunkParser = function;
}
// match: 0x00C377B0
bool LoadAsuraFile(const char *szName)
{
    return Asura_ChunkLoading_System::LoadAsuraFile(szName, NULL);
}






































// match: 0x00C37800
bool Asura_ChunkLoading_System::LoadAsuraFile(const char *szName, unsigned char *pucChecksumOutput)
{
    if (szName == NULL) return false;














    ++s_iRecursionLevel;

    bool bComputeChecksum = pucChecksumOutput != NULL;
    int iHandle = Asura_FileAccess::Open(szName, bComputeChecksum, false);






    s_xLastFileHandle = iHandle;

    if (iHandle == ASURA_INVALID_HANDLE)
    {

        if (dbg_bLogFailedAsuraFileLoads)
        {
            ASURA_LOGFILE_OUTPUT(FILELOADING_LOGFILE, "failed to load %s\n", szName);
        }
        if (dbg_bPrintFailedAsuraFileLoads)
        {
            ASURA_OUTPUT_TO_DEBUGGER("failed to load %s\n", szName);
        }

        --s_iRecursionLevel;
        return false;
    }
    else
    {

        if (dbg_bLogSucessfulAsuraFileLoads)
        {
            ASURA_LOGFILE_OUTPUT(FILELOADING_LOGFILE, "loaded %s\n", szName);
        }
        if (dbg_bPrintSuccessfulAsuraFileLoads)
        {
            ASURA_OUTPUT_TO_DEBUGGER("loaded %s\n", szName);
        }
    }











    if (s_bDisplayDebugInfo)
    {
        ASURA_OUTPUT_TO_DEBUGGER("\nLoading Asura file \"%s\"...\n", szName);
    }


    bool bOkay = LoadAsuraFileMain(iHandle);


    if (s_bDisplayDebugInfo)
    {
        if (bOkay)
        {
            ASURA_OUTPUT_TO_DEBUGGER("...succeeded.\n\n");
        }
        else
        {
            ASURA_OUTPUT_TO_DEBUGGER("...failed.\n\n");
        }
    }













    Asura_FileAccess::Close(iHandle, pucChecksumOutput, false);
    --s_iRecursionLevel;
    return bOkay;
}
// match: 0x00C379F0
bool Asura_ChunkLoading_System::LoadAsuraFile(int iFileHandle)
{
    ++s_iRecursionLevel;
    bool bOkay = LoadAsuraFileMain(iFileHandle);
    --s_iRecursionLevel;
    return bOkay;
}


// match: 0x00C37A70
void Asura_ChunkLoading_System::SetFileLoadCallbacks(void (__cdecl *pfnBeginLoad)(const char *), void (__cdecl *pfnEndLoad)(bool))
{
    s_pfnBeginLoadCallback = pfnBeginLoad;
    s_pfnEndLoadCallback = pfnEndLoad;
}
// match: 0x00C37AC0
bool Asura_ChunkLoading_System::ProcessAsuraFileHeader(Asura_Chunk_File_Stream &xStream)
{
    const int iHandle = xStream.GetFileHandle();
    if (Asura_FileAccess::ProcessAsuraFileHeader(iHandle, false)) {
        return true;
    }
    return false;
}












// match: 0x00C37B40
// stop: relocation CRC: L347 ASURA_OUTPUT_TO_DEBUGGER leaves +1 before L390 (competing plain cases VISIBILITY L360 / ENTITY_NEXTGUID L386 and pre-switch gaps L310..316, L335..344) and +1 at ASURA_CHUNK_VOID L694
bool Asura_ChunkLoading_System::ProcessChunk(Asura_Chunk_File_Stream &xStream)
{







    Asura_ChunkBuffer xChunkBuffer;
    char *pcChunkBuffer = reinterpret_cast<char *>(&xChunkBuffer); // RULE-EXCEPTION: R4, Asura_ChunkBuffer is a raw byte buffer for ReadChunk_GetNextID(char*)
    int iHandle = xStream.GetFileHandle();


    if (xStream.ReadChunk_GetNextID(pcChunkBuffer))
    {

        Asura_Chunk_Header *pxChunkHeader = reinterpret_cast<Asura_Chunk_Header *>(pcChunkBuffer); // RULE-EXCEPTION: R4, chunk header overlay on pcChunkBuffer


        s_eCurrentChunkID = pxChunkHeader->ID;




        bool bChunkReadCompletely = false;
        bool bReadInChunkHeader = true;










        if (s_bDisplayDebugInfo)
        {
            ASURA_OUTPUT_TO_DEBUGGER("- Chunk \"%c%c%c%c\", size = %d bytes\n", pxChunkHeader->TextID[0], pxChunkHeader->TextID[1], pxChunkHeader->TextID[2], pxChunkHeader->TextID[3], pxChunkHeader->Size);
        }


        switch (s_eCurrentChunkID)
        {

        case ASURA_CHUNK_LIGHTS: bReadInChunkHeader = false; break;
        case ASURA_CHUNK_MESH_COLOURS: bReadInChunkHeader = false; break;
        case ASURA_CHUNK_LIGHTSCALE: bReadInChunkHeader = false; break;
        case ASURA_CHUNK_LIGHTVISIBILITIES: bReadInChunkHeader = false; break;
        case ASURA_CHUNK_MODULELINKING: bReadInChunkHeader = false; break;
        case ASURA_CHUNK_ENVIRONMENT_LBAABBTREES: bReadInChunkHeader = false; break;
        case ASURA_CHUNK_VISIBILITY: bReadInChunkHeader = false; break;

























        case ASURA_CHUNK_ENTITY_NEXTGUID: bReadInChunkHeader = false; break;



        case ASURA_CHUNK_ENVIRONMENT_MODULELIST: PROCESS_CHUNK(Asura_Chunk_Environment_ModuleList, iHandle); break;
        case ASURA_CHUNK_TEXTURENAMES: PROCESS_CHUNK(Asura_Chunk_TextureNames, xStream); break;
        case ASURA_CHUNK_TEXTUREFLAGS: PROCESS_CHUNK(Asura_Chunk_TextureFlags, xStream); break;
        case ASURA_CHUNK_MATERIAL: PROCESS_CHUNK(Asura_Chunk_Material, iHandle); break;
        case ASURA_CHUNK_MATERIALNAMES: PROCESS_CHUNK(Asura_Chunk_MaterialNames, iHandle); break;










        case ASURA_CHUNK_MATERIAL_RESPONSE: PROCESS_CHUNK(Asura_Chunk_MaterialResponse, iHandle); break;
        case ASURA_CHUNK_MATERIAL_RESPONSE_OVERRIDES: PROCESS_CHUNK(Asura_Chunk_MaterialResponseOverrides, iHandle); break;



        case ASURA_CHUNK_STARTPOSITION: PROCESS_CHUNK(Asura_Chunk_StartPosition, iHandle); break;

        case ASURA_CHUNK_HIERARCHY_SKIN: PROCESS_CHUNK(Asura_Chunk_Hierarchy_Skin, iHandle); break;
        case ASURA_CHUNK_HIERARCHY_SKINLOD: PROCESS_CHUNK(Asura_Chunk_Hierarchy_SkinLOD, xStream); break;
        case ASURA_CHUNK_HIERARCHY_MARKERPOINTS: PROCESS_CHUNK(Asura_Chunk_Hierarchy_MarkerPoints, iHandle); break;
        case ASURA_CHUNK_HIERARCHY_ANIM: PROCESS_CHUNK(Asura_Chunk_Hierarchy_Anim, iHandle); break;
        case ASURA_CHUNK_COMPOUNDANIMATION: PROCESS_CHUNK(Asura_Chunk_CompoundAnimation, xStream); break;
        case ASURA_CHUNK_METATAG_LIBRARY_ANIMATION: PROCESS_CHUNK(Asura_Chunk_MetaTag_Library_Animation, xStream); break;

        case ASURA_CHUNK_METATAGGEDRESOURCE_QUERYCACHE_HIERARCHY_ANIM: PROCESS_CHUNK(Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim, xStream); break;
        case ASURA_CHUNK_METATAGGEDRESOURCE_QUERYCACHE_COMPOUNDANIMATION: PROCESS_CHUNK(Asura_Chunk_MetaTaggedResource_QueryCache_CompoundAnimation, xStream); break;









        case ASURA_CHUNK_FACIALANIMATION_FACE: PROCESS_CHUNK(Asura_Chunk_FacialAnimation_Face, iHandle); break;
        case ASURA_CHUNK_FACIALANIMATION_FACEANIMATION: PROCESS_CHUNK(Asura_Chunk_FacialAnimation_FaceAnimation, iHandle); break;










        case ASURA_CHUNK_TEXTUREANIMATION: PROCESS_CHUNK(Asura_Chunk_TextureAnimation, xStream); break;

        case ASURA_CHUNK_PHYSICSENVIRONMENT: PROCESS_CHUNK(Asura_Chunk_PhysicsEnvironment, iHandle); break;

        case ASURA_CHUNK_TILEDTEXTURE: PROCESS_CHUNK(Asura_Chunk_TiledTexture, xStream); break;

        case ASURA_CHUNK_HIERARCHY_COMPRESSEDANIM: PROCESS_CHUNK(Asura_Chunk_Hierarchy_CompressedAnim, iHandle); break;
        case ASURA_CHUNK_GI_SOLUTION: PROCESS_CHUNK(Asura_Chunk_GI_Solution, iHandle); break;

        case ASURA_CHUNK_CORONA: PROCESS_CHUNK(Asura_Chunk_Corona, iHandle); break;



        case ASURA_CHUNK_HIERARCHY_SECTIONBBS: PROCESS_CHUNK(Asura_Chunk_Hierarchy_SectionBBs, iHandle); break;

        case ASURA_CHUNK_REVERBVOLUMES: PROCESS_CHUNK(Asura_Chunk_ReverbVolumes, xStream); break;


        case ASURA_CHUNK_SOUNDEVENT_SAMPLE: PROCESS_CHUNK(Asura_Chunk_SoundEvent_Sample, xStream); break;
        case ASURA_CHUNK_SOUNDEVENT_EVENT: PROCESS_CHUNK(Asura_Chunk_SoundEvent_Event, xStream); break;
        case ASURA_CHUNK_SOUNDEVENT_MAPPING: PROCESS_CHUNK(Asura_Chunk_SoundEvent_Mapping, xStream); break;
        case ASURA_CHUNK_SOUNDEVENT_PHONON: PROCESS_CHUNK(Asura_Chunk_SoundEvent_Phonon, xStream); break;
        case ASURA_CHUNK_SOUNDEVENT_MIXER: PROCESS_CHUNK(Asura_Chunk_SoundEvent_Mixer, xStream); break;
        case ASURA_CHUNK_SOUNDEVENT_GLOBALSETTINGS: PROCESS_CHUNK(Asura_Chunk_SoundEvent_GlobalSettings, xStream); break;





        case ASURA_CHUNK_DIALOGUE_EVENT: PROCESS_CHUNK(Asura_Chunk_Dialogue_Event, xStream); break;
        case ASURA_CHUNK_DIALOGUE_LINE: PROCESS_CHUNK(Asura_Chunk_Dialogue_Line, xStream); break;
        case ASURA_CHUNK_DIALOGUE_LINE_TEMPLATE: PROCESS_CHUNK(Asura_Chunk_Dialogue_Line_Template, xStream); break;
        case ASURA_CHUNK_DIALOGUE_EVENT_TEMPLATE: PROCESS_CHUNK(Asura_Chunk_Dialogue_Event_Template, xStream); break;










        case ASURA_CHUNK_STREAMINGBACKGROUNDSOUND: PROCESS_CHUNK(Asura_Chunk_StreamingBackgroundSound, xStream); break;
        case ASURA_CHUNK_MODULEREVERB: PROCESS_CHUNK(Asura_Chunk_ModuleReverb, iHandle); break;

        case ASURA_CHUNK_HIERARCHY_SOUNDS: PROCESS_CHUNK(Asura_Chunk_Hierarchy_Sounds, iHandle); break;






        case ASURA_CHUNK_SKYBOX: PROCESS_CHUNK(Asura_Chunk_SkyBox, iHandle); break;



        case ASURA_CHUNK_SKYBOX_SHADER: PROCESS_CHUNK(Asura_Chunk_SkyBox_Shader, iHandle); break;

        case ASURA_CHUNK_NAVIGATION: PROCESS_CHUNK(Asura_Chunk_Navigation, xStream); break;

        case ASURA_CHUNK_WAYPOINTINGSETTINGS: PROCESS_CHUNK(Asura_Chunk_WaypointingSettings, xStream); break;


        case ASURA_CHUNK_RESOURCEFILE: PROCESS_CHUNK(Asura_Chunk_ResourceFile, iHandle); break;
        case ASURA_CHUNK_RESOURCEFILELIST: PROCESS_CHUNK(Asura_Chunk_ResourceFileList, iHandle); break;

        case ASURA_CHUNK_CUTSCENE: PROCESS_CHUNK(Asura_Chunk_Cutscene, iHandle); break;
        case ASURA_CHUNK_CUTSCENEACTOR: PROCESS_CHUNK(Asura_Chunk_Actor, iHandle); break;
        case ASURA_CHUNK_CUTSCENETRACK: PROCESS_CHUNK(Asura_Chunk_CutsceneTrack, iHandle); break;
        case ASURA_CHUNK_CUTSCENEEVENT: PROCESS_CHUNK(Asura_Chunk_CutsceneEvent, iHandle); break;
        case ASURA_CHUNK_CUTSCENEATTACHMENT: PROCESS_CHUNK(Asura_Chunk_CutsceneAttachment, iHandle); break;





        case ASURA_CHUNK_ENTITY: PROCESS_CHUNK(Asura_Chunk_Entity, xStream); break;
        case ASURA_CHUNK_ENTITY_TOOLSDATA: PROCESS_CHUNK(Asura_Chunk_Entity_ToolsData, xStream); break;



        case ASURA_CHUNK_STATICMESSAGES: PROCESS_CHUNK(Asura_Chunk_StaticMessages, xStream); break;
        case ASURA_CHUNK_ANIMATIONTABLE: PROCESS_CHUNK(Asura_Chunk_AnimationTable, iHandle); break;



        case ASURA_CHUNK_FONT: PROCESS_CHUNK(Asura_Chunk_Font, iHandle); break;
        case ASURA_CHUNK_FONT_KERNING: PROCESS_CHUNK(Asura_Chunk_Font_Kerning, iHandle); break;
        case ASURA_CHUNK_LOCALTEXT: PROCESS_CHUNK(Asura_Chunk_LocalText, iHandle); break;
        case ASURA_CHUNK_HASHEDLOCALISEDTEXT: PROCESS_CHUNK(Asura_Chunk_HashedLocalisedText, iHandle); break;
        case ASURA_CHUNK_LOCALTEXT_PAGE: PROCESS_CHUNK(Asura_Chunk_LocalText_Page, iHandle); break;















        case ASURA_CHUNK_FSFX: PROCESS_CHUNK(Asura_Chunk_FSFX, iHandle); break;





        case ASURA_CHUNK_FSFX_OVERRIDES: PROCESS_CHUNK(Asura_Chunk_FSFXOverrides, iHandle); break;






        case ASURA_CHUNK_ATTRACTORS: PROCESS_CHUNK(Asura_Chunk_Attractors, iHandle); break;


        case ASURA_CHUNK_WEATHERSYSTEM: PROCESS_CHUNK(Asura_Chunk_WeatherSystem, iHandle); break;
        case ASURA_CHUNK_FOG: PROCESS_CHUNK(Asura_Chunk_Fog, iHandle); break;

        case ASURA_CHUNK_FILEINFO: PROCESS_CHUNK(Asura_Chunk_FileInfo, iHandle); break;
        case ASURA_CHUNK_RENDERSETTINGS: PROCESS_CHUNK(Asura_Chunk_RenderSettings, xStream); break;

        case ASURA_CHUNK_PFX_PCLE_TEMP: PROCESS_CHUNK(Asura_Chunk_PFX_ParticleTemp, xStream); break;
        case ASURA_CHUNK_PFX_SOURCE_TEMP: PROCESS_CHUNK(Asura_Chunk_PFX_SourceTemp, xStream); break;
        case ASURA_CHUNK_PFX_EFFECT_TEMP: PROCESS_CHUNK(Asura_Chunk_PFX_EffectTemp, xStream); break;
        case ASURA_CHUNK_PFX_TRAIL_TEMP: PROCESS_CHUNK(Asura_Chunk_PFX_TrailTemp, xStream); break;
        case ASURA_CHUNK_PFX_OVERRIDES: PROCESS_CHUNK(Asura_Chunk_PFXOverrides, iHandle); break;

        case ASURA_CHUNK_FMVSUBTITLES: PROCESS_CHUNK(Asura_Chunk_FMVSubtitles, iHandle); break;




        case ASURA_CHUNK_OCCLUSIONMESH: PROCESS_CHUNK(Asura_Chunk_OcclusionMesh, iHandle); break;


        case ASURA_CHUNK_TEXTURE_STREAMING: PROCESS_CHUNK(Asura_Chunk_Texture_Streaming, iHandle); break;



        case ASURA_CHUNK_BLUEPRINTS: PROCESS_CHUNK(Asura_Chunk_Blueprints, xStream); break;


        case ASURA_CHUNK_DECALS: PROCESS_CHUNK(Asura_Chunk_Decals, iHandle); break;


        case AXON_CHUNK_ANIMTEMPLATES: PROCESS_CHUNK(Axon_Chunk_AnimTemplates, iHandle); break;
        case AXON_CHUNK_BEHAVIOURTREES: PROCESS_CHUNK(Axon_Chunk_BehaviourTrees, iHandle); break;




        case AXON_CHUNK_BLACKBOARDS: PROCESS_CHUNK(Axon_Chunk_Blackboards, iHandle); break;

        case ASURA_CHUNK_GUIMENU_ANIMSEQUENCE: PROCESS_CHUNK(Asura_Chunk_GUIMenu_AnimatorSequences, xStream); break;
        case ASURA_CHUNK_GUIMENU_MENUPAGE: PROCESS_CHUNK(Asura_Chunk_GUIMenu, xStream); break;
        case ASURA_CHUNK_GUIMENU_AUDIO: PROCESS_CHUNK(Asura_Chunk_GUIMenu_Audio, xStream); break;
        case ASURA_CHUNK_GUIMENU_TEXTPAGE: PROCESS_CHUNK(Asura_Chunk_GUIMenu_TextPage, xStream); break;













        case ASURA_CHUNK_RAGDOLLDESCRIPTION: PROCESS_CHUNK(Asura_Chunk_RagdollDescription, xStream); break;









        case ASURA_CHUNK_CONTAINER: PROCESS_CHUNK(Asura_Chunk_Container, xStream); break;



        case ASURA_CHUNK_IK_TEMPLATE: PROCESS_CHUNK(Asura_Chunk_IK_Template, xStream); break;


        case ASURA_CHUNK_DSP: PROCESS_CHUNK(Asura_Chunk_DSP, iHandle); break;
        case ASURA_CHUNK_REVERB_PRESETS: PROCESS_CHUNK(Asura_Chunk_ReverbPresets, xStream); break;
        case ASURA_CHUNK_STREAMING_SOUNDS: PROCESS_CHUNK(Asura_Chunk_StreamingSounds, xStream); break;




        case ASURA_CHUNK_DYNAMICMUSIC: PROCESS_CHUNK(Asura_Chunk_DynamicMusic, xStream); break;
        case ASURA_CHUNK_DYNAMICMUSIC_COMMON: PROCESS_CHUNK(Asura_Chunk_DynamicMusic_Common, xStream); break;





















        case ASURA_CHUNK_DLC_RETAIL_UNIT: PROCESS_CHUNK(Asura_Chunk_DLC_RetailUnit, xStream); break;















        case ASURA_CHUNK_VOLUME_TEXTURE_DATA: PROCESS_CHUNK(Asura_Chunk_VolumeTextureData, xStream); break;










        case ASURA_CHUNK_VOID: ASURA_ASSERT(false, "");



        default:
        {
            if (ProjectSpecificChunkParser != NULL)
            {
                bChunkReadCompletely = ProjectSpecificChunkParser(pxChunkHeader, xStream);
                if (xStream.HasReadChunkHeader())
                {


                    break;
                }
            }





            char szID[5];
            Asura_PrintfToBfr(szID, "%c%c%c%c", 5, true, pxChunkHeader->TextID[0], pxChunkHeader->TextID[1], pxChunkHeader->TextID[2], pxChunkHeader->TextID[3]);





            ASURA_ASSERTF(false, "ERROR: Unknown chunk type '%s'.", szID);



            bReadInChunkHeader = false;
        }
        }



        if (dbg_bCheckGuardBytesForEveryChunk)
        {
            Asura_MemoryManagement_System::CheckMallocGuardBytes();
        }




        if (!bReadInChunkHeader)
        {

            xStream.ReadChunk_GetNextHeader(pcChunkBuffer, sizeof(Asura_Chunk_Header));
        }

        xStream.ReadChunk_End(bChunkReadCompletely);
        return true;
    }
    else
    {
        return false;
    }
}
// match: 0x00C3C600
void Asura_ChunkLoading_System::EndProcessAsuraFile(Asura_Chunk_File_Stream &xStream)
{
}















// match: 0x00C3C630
bool Asura_ChunkLoading_System::LoadAsuraFileMain(int iHandle)
{
    ASURA_ASSERT(iHandle != ASURA_INVALID_HANDLE, "");

    const char *szName = Asura_FileAccess::GetFilename(iHandle);
    if (s_iRecursionLevel == 0 && s_pfnBeginLoadCallback != NULL) {
        s_pfnBeginLoadCallback(szName);
    }

    Asura_Chunk_File_Stream xStream(iHandle);
    bool bLoadedOK = false;

    if (ProcessAsuraFileHeader(xStream)) {
        int iNumChunks = 0;
        if (s_iAllowTerminationCounter == 0) {
            s_bShouldTerminate = false;
        }
        ++s_iAllowTerminationCounter;

        bool bMoreToProcess;
        do {
            bMoreToProcess = ProcessChunk(xStream);
            ++iNumChunks;
        } while (bMoreToProcess && !s_bShouldTerminate);

        --s_iAllowTerminationCounter;
        if (s_iAllowTerminationCounter == 0) {
            s_bShouldTerminate = false;
        }

        EndProcessAsuraFile(xStream);
        bLoadedOK = true;
    }

    if (s_iRecursionLevel == 0 && s_pfnEndLoadCallback != NULL) {
        s_pfnEndLoadCallback(bLoadedOK);
    }

    return bLoadedOK;
}






































































// match: 0x00C3C870
void Asura_ChunkLoading_System::SetFileSize(unsigned int uFileSize)
{
    s_fUncompressedFileSize = static_cast<float>(uFileSize);
}
// match: 0x00C3C8D0
void Asura_ChunkLoading_System::YieldBackgroundProcessing()
{
}

// match: 0x00C3C900
void Asura_ChunkLoading_System::FixUpDirectoryPathInReferencedFile(int iCurFileHandle, char *szReferencedFile)
{








    const char *szCurFilePath = Asura_FileAccess::GetFilename(iCurFileHandle);

    const char *szLastSlash = NULL;
    for (const char *szIt = szCurFilePath; *szIt; ++szIt)
    {
        if (*szIt == '/' || *szIt == '\\') szLastSlash = szIt;
    }

    if (szLastSlash != NULL)
    {
        const char *szIt1, *szIt2;

        for (szIt1 = szReferencedFile, szIt2 = szCurFilePath; szIt2 < szLastSlash + 1; ++szIt1, ++szIt2)
        {
            const char c1 = (*szIt1 == '/') ? '\\' : static_cast<char>(tolower(*szIt1));
            const char c2 = (*szIt2 == '/') ? '\\' : static_cast<char>(tolower(*szIt2));

            if (c1 != c2) break;
        }

        if (szIt2 == szLastSlash + 1)
        {
            Asura_Mem::Copy(szReferencedFile, szCurFilePath, static_cast<unsigned int>(szLastSlash + 1 - szCurFilePath));
        }
    }
}

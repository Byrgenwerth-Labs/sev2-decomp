#include "ChunkSystem/Asura_Chunk_Hierarchy.h"
#include "Animation/Asura_Animation_BoundsData.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_Library.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_QueryCache.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Physics/Asura_Physics.h"

#define ASURA_CHUNK_HIERARCHY_SKIN_VERSION 14
#define ASURA_CHUNK_HIERARCHY_SECTIONBBS_VERSION 1
#define ASURA_CHUNK_HIERARCHY_SOUNDS_VERSION 6
#define ASURA_MAX_NO_OF_BONES_PER_MODEL 128

// match: 0x00C2EB10
bool Asura_Chunk_Hierarchy_Anim::Process(int fileHandle) const



































































































































































































































































































































































































































































































































































































































































































































































{
    ASURA_ASSERT(false, "loading uncompressed anim - no longer supported.\n");
    return false;
}
// match: 0x00C2EBC0
bool Asura_Chunk_Hierarchy_Anim::Process(Asura_Chunk_Stream &xStream, const char *szFilename, Asura_Hierarchy_Anim *pxPreAllocatedAnim) const
{
    ASURA_ASSERT(false, "loading uncompressed anim - no longer supported.\n");
    return false;
}

























































































































































































































































































// match: 0x00C2EC70
bool Asura_Chunk_Hierarchy_Skin::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);
    Asura_Hierarchy_Skin *pxSkin = Process(xStream, NULL, true);
    return pxSkin != NULL;
}


































// match: 0x00C2ED60
// stop: VC9 -ZI temp layout ($T id mod 1024) cyclic shift on 6 new/delete temps (-0x380..-0x344)
Asura_Hierarchy_Skin *Asura_Chunk_Hierarchy_Skin::Process(Asura_Chunk_Stream &xStream, Asura_Hierarchy_Skin *pxPreAllocatedSkin, bool bConvertMaterialIDs) const
{


    ASURA_ASSERT(Version<=ASURA_CHUNK_HIERARCHY_SKIN_VERSION, "Unknown chunk version");




    ASURA_ASSERT(Version >= 4, "");
    Asura_Hierarchy_Skin *pxSkin;
    char szSkinName[100];

    xStream.ReadString(szSkinName, 100u);









    if (pxPreAllocatedSkin != NULL)
    {

        pxSkin = pxPreAllocatedSkin;
        pxSkin->Name = szSkinName;
        pxSkin->m_uNameHashID = Asura_GetHashID(pxSkin->Name.GetString());
    }

    else
    {

        bool bSuccess = Asura_Animation_System::NewSkin(szSkinName, pxSkin);

        if (!bSuccess)
        {
            return NULL;
        }
    }



    ASURA_ASSERTF(NumberOfBones <= ASURA_MAX_NO_OF_BONES_PER_MODEL, "Skin %s has %d bones. Fix this model or increase ASURA_MAX_NO_OF_BONES_PER_MODEL for your project. MEMORY WILL NOW BE GETTING TRASHED.", szSkinName, NumberOfBones);

    pxSkin->Initialise(NumberOfVertices, NumberOfBones);


    if (NumberOfVertices != 0)
    {









        if (Flags & ChunkFlag_NoIndependentSkinData)
        {




            ASURA_ASSERTF(!Asura_PlatformHierarchy_NeedIndependentSkinData() || pxPreAllocatedSkin, "Skin '%s' doesn't contain the tools vertex data", szSkinName);
        }
        else
        {
            if (Asura_PlatformHierarchy_NeedIndependentSkinData())
            {

























                xStream.Read(NumberOfVertices * sizeof(Asura_Hierarchy_Skin_Vertex), pxSkin->VertexData);


                Asura_Hierarchy_Skin_Vertex *destPtr = pxSkin->VertexData;
                for (int i = 0; i < NumberOfVertices; ++i)
                {

                    int mostImportant = 0;
                    for (int b = 1; b < 4; ++b)
                    {
                        if (destPtr->Weight[b] == -1.0f) break;
                        if (destPtr->Weight[b] > destPtr->Weight[mostImportant])
                        {
                            mostImportant = b;
                        }
                    }
                    if (mostImportant != 0)
                    {
                        int tempBoneID = destPtr->BoneID[0];
                        float tempWeight = destPtr->Weight[0];
                        Asura_Vector_3 tempOffset(destPtr->Offset[0]);

                        destPtr->BoneID[0] = destPtr->BoneID[mostImportant];
                        destPtr->Weight[0] = destPtr->Weight[mostImportant];
                        destPtr->Offset[0] = destPtr->Offset[mostImportant];

                        destPtr->BoneID[mostImportant] = static_cast<short>(tempBoneID);
                        destPtr->Weight[mostImportant] = tempWeight;
                        destPtr->Offset[mostImportant] = tempOffset;
                    }

                    ++destPtr;
                }
            }
            else
            {










                xStream.Skip(NumberOfVertices * sizeof(Asura_Hierarchy_Skin_Vertex));
            }
        }
    }




    xStream.Read(NumberOfBones * sizeof(int), pxSkin->ParentBone);


    xStream.Read(NumberOfBones * 28, pxSkin->BoneRestPose);

    if (Version >= 10)
    {
        bool bAutoGenerateLOSCollisionMesh;
        xStream >> bAutoGenerateLOSCollisionMesh;
    }





    if (Flags & ChunkFlag_HasSectionArray)
    {

        pxSkin->SectionData = (pxSkin->NumberOfBones > 0) ? new Asura_Hierarchy_Section[pxSkin->NumberOfBones] : NULL;

        for (int i = 0; i < pxSkin->NumberOfBones; ++i)
        {
            char szSectionName[200];
            xStream.ReadString(szSectionName, 200u);







            if (Version >= 10)
            {
                bool bManualCollisionMesh;
                xStream >> bManualCollisionMesh;
            }
            int iSize;













            xStream >> iSize;

            if (iSize != 0)
            {
                int iCollisionMeshVersion;
                pxSkin->SectionData[i].m_pxLOSMesh = new Asura_CollisionMesh;
                pxSkin->SectionData[i].m_pxLOSMesh->ReadFromChunkStream(xStream, bConvertMaterialIDs, &iCollisionMeshVersion);
            }


















































        }
    }

    pxSkin->CalculateRestPose();

    if (Version >= 5)
    {
        if (Flags & ChunkFlag_HasCollisionBB)
        {
            Asura_Bounding_Box xBB;
            xStream >> xBB;
            pxSkin->SetCollisionBB(xBB);
        }
    }

    if (Version >= 6)
    {
        if (Flags & ChunkFlag_HasCollisionMesh)
        {

            int iCollisionChunkSize = 0;
            xStream >> iCollisionChunkSize;


            Asura_CollisionMesh *pxCollMesh = new Asura_CollisionMesh;
            pxCollMesh->ReadFromChunkStream(xStream, bConvertMaterialIDs, NULL);

            pxSkin->SetCollisionMesh(pxCollMesh);
        }
    }

    if (Version >= 7)
    {
        pxSkin->m_piMirroredBone = (pxSkin->NumberOfBones > 0) ? new int[pxSkin->NumberOfBones] : NULL;
        xStream.Read(NumberOfBones * sizeof(int), pxSkin->m_piMirroredBone);
    }







    if ((Flags & ChunkFlag_HasInitialRestPose) && Version >= 8)
    {




        xStream.Skip(NumberOfBones * 28);
    }


    if ((Flags & ChunkFlag_HasBoneSortKey) && Version >= 9)
    {




        xStream.Skip(NumberOfBones * sizeof(int));
    }


    if (Version >= 11)
    {
        xStream >> pxSkin->m_uFlags;
    }

    if ((Flags & ChunkFlag_HasBoneHashIDs) && Version >= 12)
    {
        xStream >> pxSkin->m_uBoneHierarchyHash;
        pxSkin->m_puBoneIDs = (pxSkin->NumberOfBones > 0) ? new unsigned int[pxSkin->NumberOfBones] : NULL;
        xStream.Read(pxSkin->NumberOfBones * sizeof(unsigned int), pxSkin->m_puBoneIDs);
    }
















    if (Version >= 13)
    {
        xStream >> pxSkin->m_fMaxDistanceForSkin;
    }

    if (Version >= 14)
    {
        unsigned int uNumLODLevels;
        xStream >> uNumLODLevels;
        for (unsigned int uItr = 0u; uItr < uNumLODLevels; ++uItr)
        {
            float fRange;
            xStream >> fRange;
            int iBone;
            xStream >> iBone;
            if (uItr < 3u)
            {
                pxSkin->m_axBoneLODLevels[uItr].m_fFOVScaledDistance = fRange;
                pxSkin->m_axBoneLODLevels[uItr].m_iMaxBone = iBone;
            }
        }
    }

    return pxSkin;
}
















































// match: 0x00C30190
bool Asura_Chunk_Hierarchy_SkinLOD::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);
    return Process(xStream, NULL, NULL);
}

// match: 0x00C30270
bool Asura_Chunk_Hierarchy_SkinLOD::Process(Asura_Chunk_Stream &xStream, Asura_Hierarchy_Skin *pxPreAllocatedSkin, Asura_String *pxOutputRootSkinName) const
{
    ASURA_ASSERT(Version<=0, "Unknown chunk version");
    Asura_Hierarchy_Skin *pxSkin = NULL;
    Asura_Hierarchy_Skin *pxRootSkin = NULL;

    char szRootSkinName[100];
    char szLODSkinName[100];
    xStream.ReadString(szRootSkinName, 100u);
    xStream.ReadString(szLODSkinName, 100u);

    if (pxOutputRootSkinName != NULL)
        *pxOutputRootSkinName = szRootSkinName;


    if (pxPreAllocatedSkin != NULL)
    {
        pxSkin = pxPreAllocatedSkin;
    }
    else
    {
        pxRootSkin = Asura_Animation_System::GetSkin(szRootSkinName);


        ASURA_ASSERT(pxRootSkin, "");
        pxSkin = Asura_Hierarchy_System::Project_AllocateSkin();
        pxSkin->CopyFromRootSkin(pxRootSkin);
    }

    pxSkin->Name = szLODSkinName;
    pxSkin->m_uNameHashID = Asura_GetHashID(pxSkin->Name.GetString());
    xStream >> pxSkin->NumberOfVertices;

    if (pxSkin->NumberOfVertices != 0 && !(Flags & ChunkFlag_NoIndependentSkinData))
    {
        if (Asura_PlatformHierarchy_NeedIndependentSkinData())
        {
















            pxSkin->VertexData = (pxSkin->NumberOfVertices > 0) ? new Asura_Hierarchy_Skin_Vertex[pxSkin->NumberOfVertices] : NULL;
            xStream.Read(pxSkin->NumberOfVertices * sizeof(Asura_Hierarchy_Skin_Vertex), pxSkin->VertexData);
        }
        else
        {
            xStream.Skip(pxSkin->NumberOfVertices * sizeof(Asura_Hierarchy_Skin_Vertex));
        }
    }

    xStream >> pxSkin->m_fMinDistanceForLOD;

    if (pxPreAllocatedSkin == NULL)
    {
        Asura_Hierarchy_Skin *pxParentSkin = pxRootSkin;
        if (pxParentSkin != NULL)
        {
            while (pxParentSkin->m_pxNextLowerSkin != NULL)
            {
                pxParentSkin = pxParentSkin->m_pxNextLowerSkin;
            }
            pxParentSkin->m_pxNextLowerSkin = pxSkin;
        }
        pxSkin->m_pxNextHigherSkin = pxParentSkin;
    }

    return true;
}

// match: 0x00C30720
bool Asura_Chunk_Hierarchy_MarkerPoints::Process(int fileHandle) const























































































{
    const char *skinName = Asura_FileAccess::ReadString(fileHandle, NULL, NULL);
    Asura_Hierarchy_Skin *skin = Asura_Animation_System::GetSkin(skinName);
    if (skin == NULL)
    {



        ASURA_ASSERT(skin, "Failed to find skin for marker points.");
        return false;
    }
    if (skin->NumberOfMarkerPoints != 0)
    {
        return false;
    }

    skin->NumberOfMarkerPoints = NumberOfMarkerPoints;





    skin->MarkerPoint = (NumberOfMarkerPoints > 0) ? new Asura_Hierarchy_Marker_Point[NumberOfMarkerPoints] : NULL;

    Asura_Hierarchy_Marker_Point *marker = skin->MarkerPoint;
    for (int i = 0; i < skin->NumberOfMarkerPoints; ++i, ++marker)
    {
        Asura_FileAccess::ReadData(fileHandle, &marker->Position, 12, false);
        Asura_FileAccess::ReadData(fileHandle, &marker->Matrix, 36, false);
        Asura_FileAccess::ReadData(fileHandle, &marker->BoneIndex, 4, false);
        marker->SetName(Asura_FileAccess::ReadString(fileHandle, NULL, NULL));
    }

    return true;
}

// match: 0x00C30AC0
bool Asura_Chunk_Hierarchy_SectionBBs::Process(int iFileHandle) const
















































{
    ASURA_ASSERT(Version <= ASURA_CHUNK_HIERARCHY_SECTIONBBS_VERSION, "Chunk version is too new. You need new code.");
    const char *szSkinName = Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);
    Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkin(szSkinName);
    if (pxSkin == NULL)
    {


        ASURA_ASSERTF(false, "Couldn't find skin \"%s\" in order to process section BB chunk.", szSkinName);
        return false;
    }
    else if (pxSkin->m_pxSectionBoundingBoxData != NULL)
    {
        return false;
    }

    int iBoneCount;
    Asura_FileAccess::ReadData(iFileHandle, &iBoneCount, 4, false);
    if (iBoneCount != pxSkin->NumberOfBones)
    {





        ASURA_ASSERTF(false, "Bone count in section BB chunk doesn't match bone count in skin \"%s\".", szSkinName);
        return false;
    }

    pxSkin->m_pxSectionBoundingBoxData = (iBoneCount > 0) ? new Asura_Hierarchy_SectionBoundingBox[iBoneCount] : NULL;
    Asura_FileAccess::ReadData(iFileHandle, pxSkin->m_pxSectionBoundingBoxData, iBoneCount * sizeof(Asura_Hierarchy_SectionBoundingBox), false);

    for (int i = 0; i < iBoneCount; ++i)
    {
        if (pxSkin->m_pxSectionBoundingBoxData[i].m_uValid)
        {

            ASURA_ASSERT(pxSkin->m_pxSectionBoundingBoxData[i].m_xBB.MinX < Asura_Maths::LargeFloat, "Section BB data is invalid.");
        }
    }

    pxSkin->SetupBB();
    return true;
}

















































































































































































































































































































// match: 0x00C30F40
bool Asura_Chunk_Hierarchy_Sounds::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);
    return Process(xStream, true, NULL, NULL, NULL);
}

// match: 0x00C31020
bool Asura_Chunk_Hierarchy_Sounds::Process(Asura_Chunk_Stream &xStream, bool bApplyToSkinOrAnim, int *piNumberOfSoundDefns, Asura_Hierarchy_Sound **ppxSoundDefns, Asura_String *pxName) const










{
    ASURA_ASSERT(Version <= ASURA_CHUNK_HIERARCHY_SOUNDS_VERSION, "Unknown chunk version for hierarchy sounds");
    if (Version > ASURA_CHUNK_HIERARCHY_SOUNDS_VERSION)
    {
        return false;
    }

    char acName[256];
    xStream.ReadString(acName, 256u);
    if (pxName != NULL)
        *pxName = acName;



    Asura_Hierarchy_Anim *pxAnim = NULL;
    Asura_Hierarchy_Skin *pxSkin = NULL;
    if (bApplyToSkinOrAnim)
    {
        if (Flags & ChunkFlag_AnimSounds)
        {
            pxAnim = Asura_Animation_System::GetAnim(acName);
            if (pxAnim == NULL)
            {
                ASURA_ASSERT(pxAnim, "Failed to find anim for sounds.");
                return false;
            }
            if (pxAnim->m_iNumberOfSoundDefns != 0)
            {
                return false;
            }
            piNumberOfSoundDefns = &pxAnim->m_iNumberOfSoundDefns;
            ppxSoundDefns = &pxAnim->m_pxSoundDefns;
        }
        else
        {
            pxSkin = Asura_Animation_System::GetSkin(acName);
            if (pxSkin == NULL)
            {





                ASURA_ASSERT(pxSkin, "Failed to find skin for sounds.");
                return false;
            }
            if (pxSkin->m_iNumberOfSoundDefns != 0)
            {
                return false;
            }
            piNumberOfSoundDefns = &pxSkin->m_iNumberOfSoundDefns;
            ppxSoundDefns = &pxSkin->m_pxSoundDefns;
        }
    }
    else
    {




        ASURA_ASSERT(piNumberOfSoundDefns && ppxSoundDefns, "");
    }

    *piNumberOfSoundDefns = m_iNumberOfSoundDefns;

    *ppxSoundDefns = (m_iNumberOfSoundDefns > 0) ? new Asura_Hierarchy_Sound[m_iNumberOfSoundDefns] : NULL;

    Asura_Hierarchy_Sound *pxSound = *ppxSoundDefns;
    for (int i = 0; i < m_iNumberOfSoundDefns; ++i, ++pxSound)
    {
        xStream >> pxSound->m_iAnimSoundID;
        if (Version < 1)
        {
            pxSound->m_fVolume = 1.0f;
        }
        else
        {
            xStream >> pxSound->m_fVolume;
        }
        if (Version < 2)
        {
            pxSound->m_fInnerRadius = 1.0f;
            pxSound->m_fOuterRadius = 10.0f;
        }
        else
        {
            xStream >> pxSound->m_fInnerRadius;
            xStream >> pxSound->m_fOuterRadius;
        }
        if (Version < 3)
        {
            pxSound->m_fPitch = 1.0f;
        }
        else
        {
            xStream >> pxSound->m_fPitch;
        }
        if (Version < 4)
        {
            pxSound->m_uSoundEvent = 0u;
        }
        else
        {
            xStream >> pxSound->m_uSoundEvent;
        }
        if (Version < 6)
        {
            pxSound->m_uAltSoundEvent = 0u;
        }
        else
        {
            xStream >> pxSound->m_uAltSoundEvent;
        }
        if (Version < 5)
        {
            pxSound->m_uDialogueEvent = 0u;
        }
        else
        {
            xStream >> pxSound->m_uDialogueEvent;
        }

        char acSoundName[256];
        xStream.ReadString(acSoundName, 256u);
        pxSound->m_uSoundHash = Asura_GetHashID(acSoundName);

        if ((pxAnim != NULL || pxSkin != NULL) && pxSound->m_uSoundHash != 0u)
        {
            ASURA_ASSERTF(pxSound->m_uSoundHash==0, "%s '%s' is still using individual wavs for sounds instead of sound events",
                pxAnim != NULL ? "Anim" : "Skin",





















                pxAnim != NULL ? pxAnim->Name.GetString() : pxSkin->Name.GetString());
        }
    }

    return true;
}





































































































































// match: 0x00C31800
bool Asura_Chunk_Hierarchy_CompressedAnim::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);
    unsigned int uChunkStartPos = xStream.GetPosition() - sizeof(Asura_Chunk_Header);
    if (!Process(xStream))
    {
        const int iNumBytesReadAlready = xStream.GetPosition() - uChunkStartPos;
        Asura_FileAccess::SkipData(iFileHandle, Size - iNumBytesReadAlready, false);
    }
    return true;
}

// match: 0x00C31920
bool Asura_Chunk_Hierarchy_CompressedAnim::Process(Asura_Chunk_Stream &xStream) const
{
    Asura_Chunk_Stream_ReadHelper<0> xReader(xStream);
    if (!xReader.SetAndCheckVersion(Version, 11u, 0xFFFFFFFFu))
    {
        return false;
    }

    int iNumberOfBones;
    float fDuration;
    float fSpeed;
    float fDirection;
    unsigned int uTotalNumberOfKeyFrames;
    unsigned int uTotalNumberOfBoneOffsets;
    int iNumberOfAnimationFlags;
    xReader.Read(0u, iNumberOfBones);
    xReader.Read(0u, fDuration);
    xReader.Read(0u, fSpeed);
    xReader.Read(0u, fDirection);
    xReader.Read(0u, uTotalNumberOfKeyFrames);
    xReader.Read(0u, uTotalNumberOfBoneOffsets);
    xReader.Read(0u, iNumberOfAnimationFlags);

    Asura_String xAnimName;
    xReader.Read(0u, xAnimName);
    const char *szAnimName = xAnimName.GetString();

    Asura_Hierarchy_Anim *pxAnim;
    if (!Asura_Animation_System::NewAnimation(szAnimName, pxAnim))
    {
        return false;
    }

    pxAnim->Name = szAnimName;
    pxAnim->m_uHashID = Asura_GetHashID(szAnimName);
    pxAnim->Duration = fDuration;
    pxAnim->Direction = fDirection;
    pxAnim->Speed = fSpeed;
    pxAnim->NumberOfBones = iNumberOfBones;
    pxAnim->m_uTotalNumberOfCompressedKeyFrames = uTotalNumberOfKeyFrames;
    pxAnim->m_uTotalNumberOfCompressedBoneOffsets = uTotalNumberOfBoneOffsets;
    pxAnim->NumberOfAnimationFlags = iNumberOfAnimationFlags;
    pxAnim->m_bHasMovementData = (Flags & ChunkFlag_HasMovementData) ? true : false;
    pxAnim->m_bSharedAnimDeltaPos = (Flags & ChunkFlag_SharedAnimDeltaPos) ? true : false;
    pxAnim->m_bSharedAnimDeltaOrient = (Flags & ChunkFlag_SharedAnimDeltaOrient) ? true : false;
    pxAnim->m_bHasFacialAnimation = (Flags & ChunkFlag_HasFacialAnimation) ? true : false;
    pxAnim->BoneAnims = NULL;
    if (Flags & ChunkFlag_DeltaAnimation)
        pxAnim->IsDeltaAnimation = 1;



    int iBoneArraySize = pxAnim->GetBoneArraySize();









    pxAnim->m_pxCompressedBoneData = (iBoneArraySize > 0) ? new Asura_Hierarchy_Bone[iBoneArraySize] : NULL;

    if (Flags & ChunkFlag_CompressedBoneDataStructure)
    {
        for (int i = 0; i < iBoneArraySize; ++i)
        {
            xReader.Read(0u, pxAnim->m_pxCompressedBoneData[i].m_usNumberOfKeyFrames);
            xReader.Read(0u, pxAnim->m_pxCompressedBoneData[i].m_usFirstKeyFrameIndex);
            xReader.Read(0u, pxAnim->m_pxCompressedBoneData[i].m_usNumberOfBoneOffsets);
            xReader.Read(0u, pxAnim->m_pxCompressedBoneData[i].m_usFirstBoneOffsetIndex);
        }
    }
    else
    {


        Asura_Hierarchy_Bone_OldVersion *pxTempBuffer = (iBoneArraySize > 0) ? new Asura_Hierarchy_Bone_OldVersion[iBoneArraySize] : NULL;
        xReader.ReadRaw(0u, iBoneArraySize * sizeof(Asura_Hierarchy_Bone_OldVersion), pxTempBuffer);
        for (int i = 0; i < iBoneArraySize; ++i)
        {
            const Asura_Hierarchy_Bone_OldVersion *pxOldBone = &pxTempBuffer[i];
            Asura_Hierarchy_Bone *pxBone = &pxAnim->m_pxCompressedBoneData[i];
            if (pxOldBone->m_uNumberOfKeyFrames != 0u)
            {

                ASURA_ASSERT(pxOldBone->m_uNumberOfKeyFrames < 65536, "too many keyframes");
                ASURA_ASSERT(pxOldBone->m_uFirstKeyFrameIndex < 65536, "animation value out of range");
                ASURA_ASSERT(pxOldBone->m_uNumberOfBoneOffsets < 65536, "animation value out of range");
                ASURA_ASSERT(pxOldBone->m_uFirstBoneOffsetIndex < 65536, "animation value out of range");
                pxBone->m_usNumberOfKeyFrames = static_cast<unsigned short>(pxOldBone->m_uNumberOfKeyFrames);
                pxBone->m_usFirstKeyFrameIndex = static_cast<unsigned short>(pxOldBone->m_uFirstKeyFrameIndex);
                pxBone->m_usNumberOfBoneOffsets = static_cast<unsigned short>(pxOldBone->m_uNumberOfBoneOffsets);
                pxBone->m_usFirstBoneOffsetIndex = static_cast<unsigned short>(pxOldBone->m_uFirstBoneOffsetIndex);
            }
            else
            {
                pxBone->m_usNumberOfKeyFrames = 0;
                pxBone->m_usFirstKeyFrameIndex = 0;
                pxBone->m_usNumberOfBoneOffsets = 0;
                pxBone->m_usFirstBoneOffsetIndex = 0;
            }
        }
        delete[] pxTempBuffer;
    }



    pxAnim->m_pxCompressedQuatKeyFrames = (uTotalNumberOfKeyFrames > 0u) ? new Asura_Comp_Quat_Fast[uTotalNumberOfKeyFrames] : NULL;
    xReader.ReadArray(0u, uTotalNumberOfKeyFrames, pxAnim->m_pxCompressedQuatKeyFrames);

    if (xReader.GetVersion() < 5u)
    {
        Asura_Quat xTempQuat;
        Asura_Comp_Quat_Fast *pxCompQuat = pxAnim->m_pxCompressedQuatKeyFrames;
        for (unsigned int i = 0u; i < uTotalNumberOfKeyFrames; ++i, ++pxCompQuat)
        {
            reinterpret_cast<Asura_Comp_Quat *>(pxCompQuat)->ToQuat(xTempQuat); // RULE-EXCEPTION: R4, version < 5 stores Asura_Comp_Quat in the Asura_Comp_Quat_Fast buffer
            pxCompQuat->FromQuat(xTempQuat);
        }
    }



    pxAnim->m_pxCompressedTimeKeyFrames = (uTotalNumberOfKeyFrames > 0u) ? new unsigned short[uTotalNumberOfKeyFrames] : NULL;
    xReader.ReadArray(0u, uTotalNumberOfKeyFrames, pxAnim->m_pxCompressedTimeKeyFrames);

    pxAnim->m_pxCompressedBoneOffsets = (uTotalNumberOfBoneOffsets > 0u) ? new Asura_Vector_3[uTotalNumberOfBoneOffsets] : NULL;
    xReader.ReadArray(0u, uTotalNumberOfBoneOffsets, pxAnim->m_pxCompressedBoneOffsets);

    if (Flags & ChunkFlag_HasBoneLengths)
    {
        pxAnim->BoneLengths = (pxAnim->NumberOfBones > 0) ? new float[pxAnim->NumberOfBones] : NULL;
        xReader.ReadArray(0u, pxAnim->NumberOfBones, pxAnim->BoneLengths);
        pxAnim->DetermineMovementScaleBone();
    }

    if (pxAnim->NumberOfAnimationFlags != 0)
    {
        pxAnim->AnimationFlags = new Asura_Animation_Flag_Interval[pxAnim->NumberOfAnimationFlags];
        for (int i = 0; i < pxAnim->NumberOfAnimationFlags; ++i)
        {
            xReader.Read(0u, pxAnim->AnimationFlags[i].Flag);
            xReader.Read(0u, pxAnim->AnimationFlags[i].StartTime);
            xReader.Read(0u, pxAnim->AnimationFlags[i].EndTime);
            xReader.Read(8u, pxAnim->AnimationFlags[i].m_uFlags, 6u);
        }
    }


    if (Flags & ChunkFlag_HasBoundingBox)
    {
        Asura_Bounding_Box xBB;
        if (!xReader.Read(1u, xBB))
        {
            xBB.Reset();
        }
        pxAnim->SetBB(&xBB);
    }

    float fLoop;
    xReader.Read(2u, fLoop, 0.0f);
    pxAnim->SetLoopPoint(fLoop);

    xReader.Read(3u, pxAnim->m_iNumberOfAnimationSounds, 0);


    pxAnim->m_pxAnimationSounds = (pxAnim->m_iNumberOfAnimationSounds > 0) ? new Asura_Animation_Sound[pxAnim->m_iNumberOfAnimationSounds] : NULL;
    for (int i = 0; i < pxAnim->m_iNumberOfAnimationSounds; ++i)
    {
        xReader.Read(3u, pxAnim->m_pxAnimationSounds[i].m_fStartTime);
        xReader.Read(3u, pxAnim->m_pxAnimationSounds[i].m_iAnimSoundID);
        xReader.Read(6u, pxAnim->m_pxAnimationSounds[i].m_fEndTime, pxAnim->m_pxAnimationSounds[i].m_fStartTime);
        xReader.Read(7u, pxAnim->m_pxAnimationSounds[i].m_uFlags, 0u);
        if (xReader.GetVersion() == 7u)
        {
            pxAnim->m_pxAnimationSounds[i].m_uFlags |= 6u;
        }
        xReader.Read(11u, pxAnim->m_pxAnimationSounds[i].m_uMarkerPoint, 0u);
    }

    if (Flags & ChunkFlag_HasBoneHashIDs)
    {
        xReader.Read(9u, pxAnim->m_uBoneHierarchyHash, 0u);
        pxAnim->m_puBoneIDs = (pxAnim->NumberOfBones > 0) ? new unsigned int[pxAnim->NumberOfBones] : NULL;
        xReader.ReadArray(9u, pxAnim->NumberOfBones, pxAnim->m_puBoneIDs);
    }

    xReader.Read(10u, pxAnim->GetMetaTagReferenceList());
    Asura_MetaTaggedResource_Library<Asura_Hierarchy_Anim> &xMetaTaggedResourceLibrary = Asura_Animation_System::GetMetaTaggedResourceLibrary();
    xMetaTaggedResourceLibrary.Register(pxAnim->m_uHashID, *pxAnim);
    return true;
}

// data: 0x0192957C
const int Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim::s_iChunkVersion = 1;





























// match: 0x00C33270
const Asura_Hierarchy_Anim *Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim::ResourceFindFunctor::FindResourceA(const unsigned int uResourceHash) const
{
    return Asura_Animation_System::GetAnimByHash(uResourceHash);
}
// match: 0x00C332D0
bool Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 0 && Version <= s_iChunkVersion)
    {
        Asura_MetaTaggedResource_QueryCache<Asura_Hierarchy_Anim> &xCache = Asura_Animation_System::GetMetaTagQueryCache();
        ResourceFindFunctor xFunctor;
        return xCache.ReadFromChunkStream(xStream, xFunctor);
    }
    else
    {

        ASURA_ASSERTF(false, "Unexpected chunk-version %d when reading \"Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim\"", Version);
        return false;
    }
}

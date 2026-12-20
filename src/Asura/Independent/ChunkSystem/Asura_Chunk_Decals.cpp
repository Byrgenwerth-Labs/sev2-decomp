#include "ChunkSystem/Asura_Chunk_Decals.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Decals/Asura_Decal_Manager.h"













































































































// match: 0x00C20160
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Chunk_Decals::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);




    if (Asura_Decal_Manager::s_pxMaterials) {

        delete[] Asura_Decal_Manager::s_pxMaterials;
        Asura_Decal_Manager::s_pxMaterials = NULL;
        Asura_Decal_Manager::s_iNumMaterials = 0;
    }

    int iNumMaterials = 0;
    xStream >> iNumMaterials;

    Asura_Decal_Manager::s_pxMaterials = new Asura_DecalManager_Material[iNumMaterials];
    Asura_Decal_Manager::s_iNumMaterials = iNumMaterials;

    for (int i = 0; i < iNumMaterials; ++i) {

        Asura_DecalManager_Material *pxMtl = Asura_Decal_Manager::GetDecalMaterialByIndex(i);
        xStream >> pxMtl->m_xMtlName;
        Asura_String xDummy;
        xStream >> xDummy;

        Asura_String xTempString;

        if (Version < 4) {


            xStream >> xTempString;
            xStream >> xTempString;
        }

        if (Version > 1 && Version < 4) {

            xStream >> xTempString;
        }

        xStream >> pxMtl->m_uMtlNameHash;
        if (Version > 3) {

            xStream >> pxMtl->m_uMaterialResponseHash;
        }

        xStream >> pxMtl->m_iMaxDecals;
        int idummy;
        xStream >> idummy;
        if (Version > 4) {

            xStream >> pxMtl->m_bApplyToSingleMaterial;

        } else {

            pxMtl->m_bApplyToSingleMaterial = false;
        }
        xStream >> pxMtl->m_bEnableFades;
        xStream >> pxMtl->m_fFadeInLength;
        xStream >> pxMtl->m_fFadeOutLength;
        xStream >> pxMtl->m_fLifeTime;

        if (Version > 0) {

            xStream >> pxMtl->m_bStaticDecalBackFaceCull;
            xStream >> pxMtl->m_bStaticDecalBackFaceProject;
            xStream >> pxMtl->m_bExportAsStaticDecal;
        }

        if (Version > 2) {

            xStream >> pxMtl->m_fUScrollSpeed;
            xStream >> pxMtl->m_fVScrollSpeed;
            xStream >> pxMtl->m_fUScrollRange;
            xStream >> pxMtl->m_fVScrollRange;
        }
    }





    if (Asura_Decal_Manager::s_pxSets) {

        delete[] Asura_Decal_Manager::s_pxSets;
        Asura_Decal_Manager::s_pxSets = NULL;
        Asura_Decal_Manager::s_iNumSets = 0;
    }

    int iNumSets;
    xStream >> iNumSets;

    Asura_Decal_Manager::s_pxSets = new Asura_DecalManager_DecalSet[iNumSets];
    Asura_Decal_Manager::s_iNumSets = iNumSets;

    for (int i = 0; i < iNumSets; ++i) {

        Asura_DecalManager_DecalSet *pxSet = Asura_Decal_Manager::GetDecalSetByIndex(i);

        xStream >> pxSet->m_xSetName;
        xStream >> pxSet->m_uMtlNameHash;
        xStream >> pxSet->m_uSetNameHash;
        xStream >> pxSet->m_bRandomOrientation;
        xStream >> pxSet->m_iNumDecals;

        if (pxSet->m_iNumDecals == 0) {

            pxSet->m_pxDecals = NULL;

        } else {

            pxSet->m_pxDecals = new Asura_DecalManager_Decal[pxSet->m_iNumDecals];

            for (int j = 0; j < pxSet->m_iNumDecals; ++j) {

                xStream >> pxSet->m_pxDecals[j].m_fU;
                xStream >> pxSet->m_pxDecals[j].m_fV;
                xStream >> pxSet->m_pxDecals[j].m_fDeltaU;
                xStream >> pxSet->m_pxDecals[j].m_fDeltaV;
                xStream >> pxSet->m_pxDecals[j].m_iFlags;
                xStream >> pxSet->m_pxDecals[j].m_fWidth;
                xStream >> pxSet->m_pxDecals[j].m_fHeight;
            }
        }
    }

    Asura_Decal_Manager::RebuildTemplates(true);

    return true;
}

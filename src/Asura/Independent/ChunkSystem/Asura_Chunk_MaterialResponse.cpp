#include "ChunkSystem/Asura_Chunk_MaterialResponse.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_MaterialResponse_System.h"

// data: 0x0192C144
const int Asura_Chunk_MaterialResponse::iCURRENT_VERSION = 29;















































// match: 0x00C3D250
// stop: relocation CRC only (4322/4322 bytes and all referents identical; scope/label numbering)
bool Asura_Chunk_MaterialResponse::Process(const int iFileHandle)
{
    if (Version > iCURRENT_VERSION || Version < 8) {
        const char *const szAssertText = (Version < iCURRENT_VERSION)
            ? "Material response chunk is too old (version %d, should be %d.) Re-export the level."
            : "Material response chunk is too new (version %d, should be %d.) You need a new build.";




        ASURA_ASSERTF(false, szAssertText, Version, iCURRENT_VERSION);
        return false;
    }

    Asura_Chunk_File_Stream xStream(iFileHandle);

    int iNumMaterials;
    xStream >> iNumMaterials;

    typedef Asura_Collection_Vector<Asura_Pair<Asura_ReferenceWrapper<Asura_MaterialResponse>, unsigned int> > MaterialsToPatch;
    MaterialsToPatch xMaterialsToPatch(iNumMaterials);

    const int iMaterialOffset = Asura_MaterialResponse_System::GetNumMaterialsTextureLines();
    int iMaterialIndex = iMaterialOffset;

    for (int i = 0; i < iNumMaterials; ++i) {
        unsigned int uHashID;
        xStream >> uHashID;

        Asura_MaterialResponse *pxExistingMaterial;
        Asura_MaterialResponse *const pxNewMaterial = Asura_MaterialResponse_System::CreateNewMaterial(uHashID, &pxExistingMaterial);
        if (pxNewMaterial == NULL) {
            if (pxExistingMaterial != NULL) {
                pxExistingMaterial->ValidateTextureIDs();
            } else {
                if (uHashID != 0x5C13D641) {














                    ASURA_ASSERT(false, "Code Bug: Allocation of new material unsuccessful!");
                }
            }

            unsigned int uSkipBytes = (Version < 29) ? sizeof(int) : sizeof(unsigned int);
            uSkipBytes += 5 * sizeof(unsigned int);
            if (Version < 24) {
                uSkipBytes += 6 * sizeof(float);
            }
            uSkipBytes += sizeof(unsigned int);
            uSkipBytes += sizeof(unsigned int);
            uSkipBytes += sizeof(unsigned int);
            uSkipBytes += sizeof(float) + sizeof(Asura_RGBA) + sizeof(float);
            uSkipBytes += sizeof(unsigned int) + 3 * sizeof(Asura_RGBA) + sizeof(float) + 6 * sizeof(float) + sizeof(float) + sizeof(float) + 6 * sizeof(float);
            if (Version >= 13) {
                uSkipBytes += sizeof(float);
            }
            uSkipBytes += sizeof(unsigned int);
            uSkipBytes += sizeof(unsigned int) + sizeof(float);
            if (Version >= 9) {
                uSkipBytes += sizeof(unsigned int);
                uSkipBytes += sizeof(float);
            }
            if (Version >= 16) {
                uSkipBytes += 2 * sizeof(unsigned int);
                uSkipBytes += 4 * sizeof(float);
            }
            if (Version >= 18) {
                uSkipBytes += sizeof(unsigned int);
            }
            if (Version < 10) {
                uSkipBytes += 9 * sizeof(unsigned int);
            }
            if (Version >= 17) {
                uSkipBytes += 2 * sizeof(unsigned int);
            } else if (Version >= 14) {
                uSkipBytes += sizeof(unsigned int);
            } else {
                if (Version >= 11) {
                    uSkipBytes += sizeof(unsigned char);
                }
                if (Version >= 12) {
                    uSkipBytes += 2 * sizeof(unsigned char);
                }
            }
            if (Version >= 15) {
                uSkipBytes += sizeof(float);
                if (Version < 27) {
                    uSkipBytes += sizeof(float);
                }
            }
            if (Version >= 19) {
                if (Version >= 22) {
                    uSkipBytes += sizeof(Asura_Hash64_ID);
                } else {
                    uSkipBytes += sizeof(unsigned int);
                }
            }
            if (Version >= 20) {
                uSkipBytes += sizeof(float);
            }
            if (Version >= 21) {
                uSkipBytes += sizeof(Asura_RGBA);
                uSkipBytes += sizeof(Asura_RGBA);
                if (Version < 25) {
                    uSkipBytes += sizeof(float);
                }
            }
            if (Version >= 28) {
                uSkipBytes += 2 * sizeof(float);
            }
            if (Version >= 26) {
                uSkipBytes += sizeof(float);
            }

            xStream.Skip(uSkipBytes);

            if (Version >= 29) {
                ++iMaterialIndex;
            }
            continue;
        }

        bool bParented = false;
        if (Version < 29) {
            xStream >> pxNewMaterial->m_iMaterialIndex;
            pxNewMaterial->m_iMaterialIndex += iMaterialOffset;
        } else {
            unsigned int uParentHash;
            xStream >> uParentHash;

            if (uParentHash == 0) {
                pxNewMaterial->m_iMaterialIndex = iMaterialIndex++;
            } else {
                Asura_Pair<Asura_ReferenceWrapper<Asura_MaterialResponse>, unsigned int> xDataToPatch(*pxNewMaterial, uParentHash);
                xMaterialsToPatch.Insert(xDataToPatch);
                bParented = true;
            }
        }

        if (Version >= 10) {
            xStream >> pxNewMaterial->m_auTextureHashes[0];
            xStream >> pxNewMaterial->m_auTextureHashes[1];
            xStream >> pxNewMaterial->m_auTextureHashes[2];
            xStream >> pxNewMaterial->m_auTextureHashes[3];
            xStream >> pxNewMaterial->m_auTextureHashes[4];
        } else {
            xStream >> pxNewMaterial->m_auTextureHashes[0];
            xStream.Skip(4);
            xStream >> pxNewMaterial->m_auTextureHashes[1];
            xStream.Skip(4);
            xStream >> pxNewMaterial->m_auTextureHashes[2];
            xStream.Skip(4);
            xStream >> pxNewMaterial->m_auTextureHashes[3];
            xStream.Skip(4);
            xStream >> pxNewMaterial->m_auTextureHashes[4];
            xStream.Skip(4);
        }

        if (Version < 24) {
            xStream.Skip(24);
        }

        xStream >> pxNewMaterial->m_uTextureAnimHashID;
        if (Version < 10) {
            xStream.Skip(4);
        }

        {
            unsigned int uTemp;
            xStream >> uTemp;
            pxNewMaterial->m_eBlendMode = static_cast<Asura_MaterialResponse::BLEND_MODE>(uTemp);
        }

        xStream >> pxNewMaterial->m_auTextureHashes[5];
        if (Version < 10) {
            xStream.Skip(4);
        }

        xStream >> pxNewMaterial->m_fSelfIlluminationContribution;
        xStream >> pxNewMaterial->m_xSelfIlluminationColour;
        xStream >> pxNewMaterial->m_fSelfIlluminationColourise;

        {
            unsigned int uTemp;
            xStream >> uTemp;
            pxNewMaterial->m_eSpecialFXMode = static_cast<Asura_MaterialResponse::SPECIALFX_MODE>(uTemp);
        }

        xStream >> pxNewMaterial->m_xWaterReflectionColour;
        xStream >> pxNewMaterial->m_xWaterRefractionColour;
        xStream >> pxNewMaterial->m_xWaterFogColour;
        xStream >> pxNewMaterial->m_fWaterFogStrength;

        for (int j = 0; j < 6; ++j) {
            xStream >> pxNewMaterial->m_afWaterUVControl[j];
        }

        xStream >> pxNewMaterial->m_fWaterRippleScale;
        if (Version >= 13) {
            xStream >> pxNewMaterial->m_fWaterDistortionScale;
        }
        xStream >> pxNewMaterial->m_fWaterEdgeSoftness;

        for (int j = 0; j < 6; ++j) {
            xStream >> pxNewMaterial->m_afWaterWaveControl[j];
        }

        xStream >> pxNewMaterial->m_uSurfaceTypeHash;
        xStream >> pxNewMaterial->m_auTextureHashes[6];
        if (Version < 10) {
            xStream.Skip(4);
        }
        xStream >> pxNewMaterial->m_fReflectivity;

        if (Version >= 9) {
            xStream >> pxNewMaterial->m_auTextureHashes[7];
            if (Version < 10) {
                xStream.Skip(4);
            }
            xStream >> pxNewMaterial->m_fParallaxScale;
        }

        if (Version >= 16) {
            xStream >> pxNewMaterial->m_auTextureHashes[8];
            xStream >> pxNewMaterial->m_auTextureHashes[9];

            xStream >> pxNewMaterial->m_fAlbedoDetailMapUVScale;
            xStream >> pxNewMaterial->m_fAlbedoDetailMapValueScale;
            xStream >> pxNewMaterial->m_fNormalDetailMapUVScale;
            xStream >> pxNewMaterial->m_fNormalDetailMapValueScale;
        }

        if (Version >= 18) {
            xStream >> pxNewMaterial->m_uProjectContext;
        } else {
            pxNewMaterial->m_uProjectContext = 0;
        }

        if (Version >= 17) {
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(pxNewMaterial->m_uChunkedFlags);
            xStream >> xBitfield;

            unsigned int uRenderType;
            xStream >> uRenderType;
            pxNewMaterial->m_eRenderType = static_cast<Asura_MaterialResponse::RENDER_TYPE>(uRenderType);
        } else if (Version >= 14) {
            union {
                unsigned int m_uAllFlags;
                struct {
                    unsigned int m_bDontRender : 1;
                    unsigned int m_bAlwaysCastShadows : 1;
                    unsigned int m_bDecal : 1;
                };
            } xOldChunkedFlags;

            Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(xOldChunkedFlags.m_uAllFlags);
            xStream >> xBitfield;

            pxNewMaterial->m_bDecal = xOldChunkedFlags.m_bDecal;
            if (xOldChunkedFlags.m_bDontRender) {
                if (xOldChunkedFlags.m_bAlwaysCastShadows) {
                    pxNewMaterial->m_eRenderType = Asura_MaterialResponse::RENDER_TYPE_DONT_RENDER_BUT_CAST_SHADOW;
                } else {
                    pxNewMaterial->m_eRenderType = Asura_MaterialResponse::RENDER_TYPE_DEFAULT;
                }
            } else {
                pxNewMaterial->m_eRenderType = Asura_MaterialResponse::RENDER_TYPE_DEFAULT;
            }
        } else {
            if (Version >= 11) {
                unsigned char ucTemp;
                xStream >> ucTemp;
                pxNewMaterial->m_bDecal = ucTemp;
            } else {
                pxNewMaterial->m_bDecal = (pxNewMaterial->GetBlendMode() != Asura_MaterialResponse::BLEND_MODE_OPAQUE);
            }

            if (Version >= 12) {
                unsigned char ucDontRender;
                unsigned char ucAlwaysCastShadows;
                xStream >> ucDontRender;
                xStream >> ucAlwaysCastShadows;

                if (ucDontRender) {
                    if (ucAlwaysCastShadows) {
                        pxNewMaterial->m_eRenderType = Asura_MaterialResponse::RENDER_TYPE_DONT_RENDER_BUT_CAST_SHADOW;
                    } else {
                        pxNewMaterial->m_eRenderType = Asura_MaterialResponse::RENDER_TYPE_DEFAULT;
                    }
                } else {
                    pxNewMaterial->m_eRenderType = Asura_MaterialResponse::RENDER_TYPE_DEFAULT;
                }
            }
        }

        if (Version >= 15) {
            xStream >> pxNewMaterial->m_fDiffuseGraphScale;
            if (Version < 27) {
                xStream.Skip(4);
            }
        }

        if (Version >= 19) {
            if (Version >= 22) {
                xStream >> pxNewMaterial->m_uPartialShaderHash;




















































































































                ASURA_ASSERT(sizeof(pxNewMaterial->m_uPartialShaderHash) == sizeof(Asura_Hash64_ID), "Version mismatch");

                ASURA_ASSERT((pxNewMaterial->m_uPartialShaderHash & uASURA_MRPS_HASH_BITMASK_TERMINATOR) != 0, "Invalid 64bit shader HashID");
            } else {
                unsigned int uOldHashID;
                xStream >> uOldHashID;
                pxNewMaterial->m_uPartialShaderHash = static_cast<Asura_Hash64_ID>(uOldHashID) | uASURA_MRPS_HASH_BITMASK_TERMINATOR;
            }
        }

        if (Version >= 20) {
            xStream >> pxNewMaterial->m_fRefractivity;
        }

        if (Version >= 21) {
            if (Version < 23) {
                xStream.Skip(16);
            }
            xStream >> pxNewMaterial->m_xSpecularColourisation;
            if (Version < 25) {
                xStream.Skip(4);
            }
        }

        if (Version >= 28) {
            xStream >> pxNewMaterial->m_fSpecularPower;
            xStream >> pxNewMaterial->m_fRimLightingIntensity;
        }

        if (Version >= 23) {
            xStream >> pxNewMaterial->m_xAlbedoModifierColour;
        }

        if (Version >= 26) {
            xStream >> pxNewMaterial->m_fPrelightDiffuseStrength;
        }

        pxNewMaterial->ValidateTextureIDs();

        if (!bParented) {
            Asura_MaterialResponse_System::InitialiseMaterial(*pxNewMaterial);
        }
    }

    if (!xMaterialsToPatch.IsEmpty()) {
        for (MaterialsToPatch::Iterator xIterator = xMaterialsToPatch.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
            Asura_MaterialResponse &xMaterialToPatch = xIterator.GetData().GetValue1();
            const unsigned int uDestinationMaterialHash = xIterator.GetData().GetValue2();
            const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(uDestinationMaterialHash, true);

            if (pxMaterial == NULL) {


















                ASURA_ASSERTF(false, "Cannot find destination-material %08X to patch", uDestinationMaterialHash);
            } else {
                xMaterialToPatch.m_iMaterialIndex = pxMaterial->m_iMaterialIndex;
                Asura_MaterialResponse_System::InitialiseMaterial(xMaterialToPatch);
            }
        }
    }

    return true;
}

#include "ChunkSystem/Axon_Chunk_AnimTemplates.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"



























// match: 0x018750F0
bool Axon_Chunk_AnimTemplates::Process(int hFile) const
{
    Asura_Chunk_File_Stream xStream(hFile);

    bool bOk = true;
    if (Version == 3) {

        bOk &= ReadTemplatesIn(xStream);

    } else if (Version == 2 || Version == 1) {

        bOk &= ReadTemplatesIn(xStream);
        bOk &= ReadPackagesIn(xStream);

    } else if (Version == 0) {

        bOk &= ReadTemplatesIn(xStream);

    } else {

        ASURA_ASSERTF(false, "Axon_Chunk_AnimTemplates::Process - unhandled chunk version (%d)", Version);
        bOk = false;
    }

    return bOk;
}











































// match: 0x01875300
bool Axon_Chunk_AnimTemplates::ReadTemplatesIn(Asura_Chunk_File_Stream &xStream) const
{
    if (Version == 3 || Version == 2) {


        unsigned int uNumTemplates;
        xStream >> uNumTemplates;
        while (uNumTemplates--) {

            unsigned int uTemplateType;
            xStream >> uTemplateType;

            Axon_Gamescene_AnimTemplate::TemplateType eTemplateType = static_cast<Axon_Gamescene_AnimTemplate::TemplateType>(uTemplateType);

            Axon_Gamescene_AnimTemplate *pxTemplate = NULL;
            if (eTemplateType == Axon_Gamescene_AnimTemplate::TT_STANDARD) {
                pxTemplate = new Axon_Gamescene_AnimTemplate(Axon_Gamescene_AnimTemplate::TT_STANDARD);
            } else {


                pxTemplate = new Axon_Gamescene_FidgetAnimTemplate();
            }

            if (pxTemplate) {

                pxTemplate->ReadFromChunkStream(xStream, static_cast<unsigned int>(-1));

                // RULE-EXCEPTION: R17, empty if-branch matches target's je+2/jmp
                if (Axon_Gamescene_AnimTemplate_System::AddAnimTemplate(pxTemplate)) {









                } else {










                    delete pxTemplate;
                }
            }
        }

    } else if (Version == 1 || Version == 0) {


        int iNumTemplates;
        xStream >> iNumTemplates;
        while (iNumTemplates--) {

            unsigned int uTemplateType;
            xStream >> uTemplateType;

            Axon_Gamescene_AnimTemplate *pxTemplate = NULL;
            if (uTemplateType == 3) {

                pxTemplate = new Axon_Gamescene_FidgetAnimTemplate();
                pxTemplate->ReadFromChunkStream(xStream, static_cast<unsigned int>(-1));

            } else {

                pxTemplate = new Axon_Gamescene_AnimTemplate(Axon_Gamescene_AnimTemplate::TT_STANDARD);
                pxTemplate->ReadFromChunkStream(xStream, uTemplateType);
            }

            // RULE-EXCEPTION: R17, empty if-branch matches target's je+2/jmp
            if (Axon_Gamescene_AnimTemplate_System::AddAnimTemplate(pxTemplate)) {











            } else {










                delete pxTemplate;
            }
        }
    }

    return true;
}

// match: 0x018757F0
bool Axon_Chunk_AnimTemplates::ReadPackagesIn(Asura_Chunk_File_Stream &xStream) const
{

    int iNumPackages;
    xStream >> iNumPackages;




    return true;
}

#include "Entity/Locations/Sniper2_ServerEntity_SoundMasker.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Core/Axon_Sound_Registry.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"
#include "Knowledge/Sniper2_Knowledge.h"










// data: 0x01E65D24
Asura_Hashed_List<Sniper2_ServerEntity_SoundMasker> Sniper2_ServerEntity_SoundMasker::s_xList(3);




// match: 0x01613C10
Sniper2_ServerEntity_SoundMasker::Sniper2_ServerEntity_SoundMasker(unsigned short usClassification, unsigned int uGuid) : Asura_ServerEntity_Node(usClassification, uGuid),

      m_pxVolumeGroup(NULL),
      m_iNumVolumes(0),
      m_bUseAdvancedVolumes(false),
      m_fRadius(1.0f),
      m_uAttachedToGuid(999u), m_iBitFlags(0)
{
    m_pxVolumeGroup = new Asura_VolumeGroup;

    SetNeverUpdateClient();
    SetNeverUpdates(false);

    s_xList.AddToList(this, true);
}



// match: 0x01613E70
Sniper2_ServerEntity_SoundMasker::~Sniper2_ServerEntity_SoundMasker()
{

    delete m_pxVolumeGroup;
    m_pxVolumeGroup = NULL;

    s_xList.RemoveFromList(this);
}



// match: 0x01613F50
void Sniper2_ServerEntity_SoundMasker::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    PARENT::WriteToChunkStream(xStream);

    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);

    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
    xStream << m_iNumVolumes;
    xStream << m_bUseAdvancedVolumes;
    xStream << m_fRadius;
    xStream << m_uAttachedToGuid;
    xStream << m_iBitFlags;

}



// match: 0x01614030
void Sniper2_ServerEntity_SoundMasker::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    PARENT::ReadFromChunkStream(xStream);

    unsigned int uVersion;

    xStream >> uVersion;

    if (uVersion <= CURRENT_CHUNK_VERSION) {

        m_pxVolumeGroup->ReadFromChunkStream(xStream);
        xStream >> m_iNumVolumes;
        xStream >> m_bUseAdvancedVolumes;
        xStream >> m_fRadius;
        xStream >> m_uAttachedToGuid;
        xStream >> m_iBitFlags;
    }
}



// match: 0x01614150
void Sniper2_ServerEntity_SoundMasker::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();

}



// match: 0x016141A0
void Sniper2_ServerEntity_SoundMasker::Update()
{
    PARENT::Update();

    if (IsEntityActive()) {


        if (m_uAttachedToGuid != 999u) {

            unsigned int uFollowGuid = m_uAttachedToGuid;


            Asura_ServerEntity_PhysicalObject *pxFollowObject = Asura_ServerEntity_PhysicalObject::FindEntity(uFollowGuid);

            if (pxFollowObject) {

                SetPosition(pxFollowObject->GetPosition());
            }
        }
    }
}



// match: 0x016142C0
bool Sniper2_ServerEntity_SoundMasker::ShouldMaskSoundType(const Asura_Vector_3 &xPosition, unsigned int uSoundType)
{
    for (Asura_Hashed_List_It<Sniper2_ServerEntity_SoundMasker> it(GetList(), true); !it.Done(); it.Next()) {

        Sniper2_ServerEntity_SoundMasker *pxSoundMaskEntity = it.GetCurrent();

        bool bIsInside = false;

        if (pxSoundMaskEntity && pxSoundMaskEntity->IsEntityActive()) {

            if (pxSoundMaskEntity->GetUsesAdvancedVolumes()) {

                if (pxSoundMaskEntity->Contains(xPosition)) {

                    bIsInside = true;
                }

            } else {

                float fDistSq = (pxSoundMaskEntity->GetPosition() - xPosition).MagnitudeSquared();
                float fRadius = pxSoundMaskEntity->GetRadius() * pxSoundMaskEntity->GetRadius();

                if (fRadius > fDistSq) {

                    bIsInside = true;
                }
            }

            if (bIsInside) {

                return pxSoundMaskEntity->DoesMaskSound(uSoundType);

            } else {

                continue;
            }
        }
    }

    return false;
}



// match: 0x01614560
bool Sniper2_ServerEntity_SoundMasker::DoesMaskSound(unsigned int uSoundType)
{
    if (IncludeAllSoundTypes()) {

        return true;
    }

    switch (uSoundType) {


    case AXON_SOUND_TYPE_FOOTSTEP:
    case SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP:

        if (IncludeFootStepSounds()) {

            return true;
        }

        break;

    case AXON_SOUND_TYPE_GUNFIRE:
        if (IncludeGunfireSounds()) {

            return true;
        }

        break;

    case AXON_SOUND_TYPE_RICOCHET:
        if (IncludeRicochetSounds()) {

            return true;
        }

        break;

    case AXON_SOUND_TYPE_EXPLOSION:
        if (IncludeExplosionSounds()) {

            return true;
        }

        break;

    case SNIPER2_SOUND_TYPE_THROWN_OBJECT:
        if (IncludeThrownObjectSounds()) {

            return true;
        }

        break;

    case SNIPER2_SOUND_TYPE_SNIPER_FIRE:
        if (IncludeSniperFireSounds()) {

            return true;
        }

        break;

    case SNIPER2_SOUND_TYPE_SNIPER_RICOCHET:
        if (IncludeSniperRicochetSounds()) {

            return true;
        }

        break;

    case SNIPER2_SOUND_TYPE_ENVIRONMENTAL:
        if (IncludeEnviromentalSounds()) {

            return true;
        }

        break;


    case SNIPER2_SOUND_TYPE_GRENADE:
        if (IncludeGrenadeSounds()) {

            return true;
        }

        break;
    default:
        break;
    }



    return false;
}



// match: 0x01614AB0
Asura_Entity *Sniper2_ServerEntity_SoundMasker::Create(unsigned int uGuid)
{
    return new Sniper2_ServerEntity_SoundMasker(32788, uGuid);
}

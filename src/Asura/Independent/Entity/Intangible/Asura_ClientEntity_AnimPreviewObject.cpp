#include "Entity/Intangible/Asura_ClientEntity_AnimPreviewObject.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Intangible/Asura_ServerEntity_AnimPreviewObject.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Viewport.h"
#include "Shadows/Asura_Shadow_System.h"















// data: 0x01BA2AE4
Asura_Hashed_List<Asura_ClientEntity_AnimPreviewObject> Asura_ClientEntity_AnimPreviewObject::s_xList(5, false);

// data: 0x01A2D704
static float dbg_fTextLineSpacing = 1.1f;
// data: 0x01A2D708
static float dbg_fTextYOffset = 0.25f;










// match: 0x00DBE440
Asura_ClientEntity_AnimPreviewObject::Asura_ClientEntity_AnimPreviewObject(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Renderable(usClassification), m_xSkinList(), m_xAnimList(), m_pxAnimation(NULL)
    , m_xPosition(Asura_Maths::ZeroVector3), m_xOrientation(Asura_Maths::IdentityMatrix3x3), m_uCurrentAnimIndex(0), m_bPaused(false), m_uAnimControllerID(0)
{

    m_xSkinList.Reserve(3);
    m_xSkinList.Assign(3, 0);

    s_xList.AddToList(this, true);

    Asura_Entity_Client::AddToUpdateableClientList(this);
}


// match: 0x00DBE610
Asura_ClientEntity_AnimPreviewObject::~Asura_ClientEntity_AnimPreviewObject()
{
    delete m_pxAnimation;
    s_xList.RemoveFromList(this);
}


// match: 0x00DBE760
void Asura_ClientEntity_AnimPreviewObject::Update()
{
    Asura_Entity::Update();

    if (IsEntityActive()) {

        if (m_pxAnimation == NULL) {


            m_pxAnimation = new Asura_Animation(GetSkinIDByIndex(0));
            if (m_pxAnimation != NULL) {


                for (unsigned int u = 1; u < m_xSkinList.GetSize(); u++) {

                    m_pxAnimation->SetSkin(GetSkinIDByIndex(u), u);
                }


                Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->CreateControllerAnimation(0x10001, 0, GetAnimIDByIndex(m_uCurrentAnimIndex), NULL, NULL);
                if (pxAnimController != NULL) {

                    m_uAnimControllerID = pxAnimController->GetControllerHash();
                    pxAnimController->Play();
                }
            }
        }


        if (m_pxAnimation != NULL) {

            m_pxAnimation->SetPositionAndOrientation(m_xPosition, m_xOrientation);
            m_pxAnimation->Update(m_bPaused ? 0.0f : -1.0f, true);
        }
    }
}


// match: 0x00DBE9D0
void Asura_ClientEntity_AnimPreviewObject::Render()
{
    if (IsEntityActive()) {

        if (m_pxAnimation != NULL) {

            m_pxAnimation->Render(0, 0xFFFFFFFF);
        }

        if (GetPreviewObjectNearCamera(8.0f) == this) {

            Asura_Vector_3 xTextRenderPos(m_xPosition);

            const Asura_Hierarchy_Skin *pxSkin = m_pxAnimation->GetSkin(0);
            if (pxSkin != NULL) {

                Asura_Vector_3 xOffsetFromBase(0.0f, -pxSkin->GetCollisionBB().CalculateExtents().GetY(), 0.0f);
                xTextRenderPos += xOffsetFromBase * m_xOrientation;
            }

            xTextRenderPos.y -= dbg_fTextYOffset;
            if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xTextRenderPos, false) && xTextRenderPos.z > 0.0f) {

                float fAnimTimer = 0.0f;
                if (m_pxAnimation != NULL) {

                    const Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->GetControllerAnimationFromHash(m_uAnimControllerID);
                    if (pxAnimController != NULL) {

                        fAnimTimer = pxAnimController->GetParametricTimer();
                    }
                }

                const float fFontScale = 1.0f;
                const unsigned int uFormatFlags = ASURA_TEXTFORMAT_CENTREJUSTIFIED | ASURA_TEXTFORMAT_CAMERARELATIVEPOSITION | ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_DROPSHADOWS;
                Asura_Font_System::SetFontToDefault();
                Asura_Font_System::Print(xTextRenderPos.x, xTextRenderPos.y, fFontScale, 0xFFFFFFFFu, uFormatFlags, "Anim: %s", GetAnimNameByIndex(m_uCurrentAnimIndex));
                xTextRenderPos.y += Asura_Font_System::GetFontHeight() / Asura_Viewport::GetHeight() * dbg_fTextLineSpacing * fFontScale;
                Asura_Font_System::Print(xTextRenderPos.x, xTextRenderPos.y, fFontScale, 0xFFFFFFFFu, uFormatFlags, "Timer: %.3f", fAnimTimer);
            }
        }
    }
}


// match: 0x00DBED10
void Asura_ClientEntity_AnimPreviewObject::RenderShadow()
{
    if (!IsInvisible()) {

        if (m_pxAnimation != NULL) {

            Asura_Shadow_System::RegisterShadowCaster(m_pxAnimation, 0);
        }
    }
}

// match: 0x00DBED90
bool Asura_ClientEntity_AnimPreviewObject::HasShadow()
{

    return !IsInvisible();
}



// match: 0x00DBEDF0
void Asura_ClientEntity_AnimPreviewObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(Asura_ServerEntity_AnimPreviewObject::CURRENT_CHUNK_VERSION);


    Asura_Entity_Server::SkippedServerData xSkippedData;
    Asura_Entity_Server::SkipDataInChunkStream(xStream, &xSkippedData);
    SetStatusFromLoad(xSkippedData.m_xStatus);
    SetBlueprintHashID(xSkippedData.m_uBlueprintHashID);
    SetBlueprintTypeHashID(xSkippedData.m_uBlueprintTypeHashID);


    if (xReadHelper.GetVersion() < 3) {

        unsigned int uOldSkinID = 0;
        xReadHelper.ReadOld<unsigned int>(0, 3, uOldSkinID);
        m_xSkinList.Reserve(1);
        m_xSkinList[0] = uOldSkinID;
    }

    xReadHelper.Read<Asura_Vector_3>(0, m_xPosition);
    xReadHelper.Read<Asura_Matrix_3x3>(0, m_xOrientation);


    if (xReadHelper.GetVersion() == 1) {


        Asura_Collection_Vector<unsigned int> xHashIDList;
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xHashIDList, xStream);

        m_xAnimList.Reserve(xHashIDList.GetSize());


        Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xConstIt(xHashIDList.BeginIteration());
        for (; !xConstIt.IsDone(); xConstIt.Next()) {




            const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(xConstIt.GetData());


            if (pxAnim != NULL) {

                m_xAnimList.PushBack(pxAnim->GetName());
            }
        }
    }

    if (xReadHelper.GetVersion() >= 2) {

        m_xAnimList.Clear();
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xAnimList, xStream);
    }

    if (xReadHelper.GetVersion() >= 3) {

        m_xSkinList.Clear();
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xSkinList, xStream);
    }
}


// match: 0x00DBF250
void Asura_ClientEntity_AnimPreviewObject::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_pxAnimation != NULL) {

        m_pxAnimation->GetCoarseBoundingBox(xAABB);
    }
}


// match: 0x00DBF2C0
void Asura_ClientEntity_AnimPreviewObject::NextAnim()
{
    m_uCurrentAnimIndex = (m_uCurrentAnimIndex + 1) % m_xAnimList.GetSize();

    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.1f, false);
    Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->CreateControllerAnimation(0x10001, 0, GetAnimIDByIndex(m_uCurrentAnimIndex), pxBlend, NULL);
    if (pxAnimController != NULL) {

        m_uAnimControllerID = pxAnimController->GetControllerHash();
        pxAnimController->Play();
    }
}


// match: 0x00DBF410
void Asura_ClientEntity_AnimPreviewObject::PrevAnim()
{
    m_uCurrentAnimIndex = (m_uCurrentAnimIndex > 0) ? m_uCurrentAnimIndex - 1 : m_xAnimList.GetSize() - 1;

    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.1f, false);
    Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->CreateControllerAnimation(0x10001, 0, GetAnimIDByIndex(m_uCurrentAnimIndex), pxBlend, NULL);
    if (pxAnimController != NULL) {

        m_uAnimControllerID = pxAnimController->GetControllerHash();
        pxAnimController->Play();
    }
}


// match: 0x00DBF580
void Asura_ClientEntity_AnimPreviewObject::TogglePauseAnim()
{
    m_bPaused = !m_bPaused;
}


// match: 0x00DBF5E0
Asura_Entity *Asura_ClientEntity_AnimPreviewObject::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_AnimPreviewObject *pxEntity = new Asura_ClientEntity_AnimPreviewObject(AsuraEntityClass_AnimPreviewObject, uGuid);
    if (pxEntity != NULL) {

        pxEntity->ReadFromChunkStream(xStream);
    }

    return pxEntity;
}


// match: 0x00DBF710
unsigned int Asura_ClientEntity_AnimPreviewObject::GetSkinIDByIndex(unsigned int uIndex) const
{
    if (uIndex < m_xSkinList.GetSize()) {

        return m_xSkinList[uIndex];

    } else {

        return 0;
    }
}


// match: 0x00DBF790
unsigned int Asura_ClientEntity_AnimPreviewObject::GetAnimIDByIndex(unsigned int uIndex) const
{
    if (uIndex < m_xAnimList.GetSize()) {

        return m_xAnimList[uIndex].GetHash();

    } else {

        return 0;
    }
}

// match: 0x00DBF810
const char *Asura_ClientEntity_AnimPreviewObject::GetAnimNameByIndex(unsigned int uIndex) const
{
    if (uIndex < m_xAnimList.GetSize()) {

        return m_xAnimList[uIndex].GetString();

    } else {

        return "*UNKNOWN*";
    }
}

// match: 0x00DBF8A0
Asura_ClientEntity_AnimPreviewObject *Asura_ClientEntity_AnimPreviewObject::GetPreviewObjectNearCamera(const float fTestDistance)
{
    float fClosestDist = LargeFloat;
    Asura_ClientEntity_AnimPreviewObject *pxClosestObject = NULL;

    Asura_Hashed_List_It<Asura_ClientEntity_AnimPreviewObject> xIt(s_xList, true);
    for (; !xIt.Done(); xIt.Next()) {

        Asura_ClientEntity_AnimPreviewObject *pxObject = xIt.GetCurrent();
        if (pxObject == NULL || !pxObject->IsEntityActive()) continue;

        Asura_Vector_3 xBBCentre(pxObject->m_xPosition);
        if (pxObject->m_pxAnimation != NULL) {

            const Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(pxObject->GetSkinIDByIndex(0));
            if (pxSkin != NULL) {

                xBBCentre += pxSkin->GetCollisionBB().CalculateCentre() * pxObject->m_xOrientation;
            }
        }

        Asura_Vector_3 xToCamera = xBBCentre - *Asura_Camera::GetPosition();
        if (xToCamera.MagnitudeSquared() < fTestDistance * fTestDistance) {

            float fDistance = xToCamera.Magnitude();
            if (fDistance < fClosestDist) {

                fClosestDist = fDistance;
                pxClosestObject = pxObject;
            }
        }
    }

    return pxClosestObject;
}



// match: 0x00DBFB80
void Asura_ClientEntity_AnimPreviewObject::SetTexturePriority()
{

    Asura_Animation *pxAnimation = m_pxAnimation;
    if (pxAnimation != NULL) {

        Asura_Texture_Streaming_System::SetTexturePriority(pxAnimation, 1.0f);


        Asura_AnimationAttachment *pxAttachment = pxAnimation->GetFirstAttachment();
        while (pxAttachment != NULL) {

            Asura_Animation *pxAttachedAnimation = pxAttachment->GetAttachedAnimation();
            if (pxAttachedAnimation != NULL) {

                Asura_Texture_Streaming_System::SetTexturePriority(pxAttachedAnimation, 1.0f);
            }

            pxAttachment = pxAttachment->GetNextAttachment();
        }
    }

}

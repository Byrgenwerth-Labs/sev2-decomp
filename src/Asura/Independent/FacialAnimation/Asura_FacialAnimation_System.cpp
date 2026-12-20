#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "Core/Asura_Timers.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"

































// data: 0x01E5CE58
Asura_ResourceSet<Asura_FacialAnimation_Face, unsigned int, 10> Asura_FacialAnimation_System::s_xFaceResourceSet("FaceSet");
// data: 0x01E5DE70
Asura_ResourceSet<Asura_FacialAnimation_FaceAnimation, unsigned int, 10> Asura_FacialAnimation_System::s_xFaceAnimationResourceSet("FaceAnimSet");
// data: 0x01E5EE84
Asura_TemplateHashTree<Asura_FacialAnimation_AnimationHandler *> Asura_FacialAnimation_System::s_xAnimationHandlerContainer;


















// match: 0x013DEFA0
void Asura_FacialAnimation_System::Initialise()
{
}









// match: 0x013DEFD0
void Asura_FacialAnimation_System::Reset()
{
    s_xAnimationHandlerContainer.Reset();
}









// match: 0x013DF020
void Asura_FacialAnimation_System::Shutdown()
{
    s_xAnimationHandlerContainer.Reset();
}









// match: 0x013DF070
void Asura_FacialAnimation_System::Update()
{
    Asura_CPUProfile_Renderer::SetName(75, "Facial Animation Update");
    Asura_CPUProfile_Renderer::StartProfile(75);
    const float fTimeStep = Asura_Timers::GetGameTimeSlice();
    for (Asura_TemplateHashTree_Iterator<Asura_FacialAnimation_AnimationHandler *> xIterator(s_xAnimationHandlerContainer); !xIterator.Done(); xIterator.Next()) {
        Asura_FacialAnimation_AnimationHandler **ppxAnimationHandler = xIterator.GetCurrent();
        Asura_FacialAnimation_AnimationHandler *pxAnimationHandler = (ppxAnimationHandler == NULL) ? NULL : *ppxAnimationHandler;
        if (pxAnimationHandler != NULL) {
            pxAnimationHandler->Update(fTimeStep);
        }
    }
    Asura_CPUProfile_Renderer::StopProfile(75);
}


















// match: 0x013DF220
bool Asura_FacialAnimation_System::AddAnimationHandler(const unsigned int uGuid, Asura_FacialAnimation_AnimationHandler *pxHandler)
{
    Asura_FacialAnimation_AnimationHandler **ppxHandler = s_xAnimationHandlerContainer.GetDataByHash(uGuid, true);
    if (ppxHandler == NULL) {
        ppxHandler = s_xAnimationHandlerContainer.AddNode(uGuid, pxHandler);
        return ppxHandler != NULL;
    } else {




        ASURA_ASSERTF(false, "Already have a facial-animation animation-handler for GUID %d.", uGuid);
        return false;
    }
}










// match: 0x013DF330
bool Asura_FacialAnimation_System::RemoveAnimationHandler(const unsigned int uGuid)
{
    Asura_FacialAnimation_AnimationHandler **ppxHandler = s_xAnimationHandlerContainer.GetDataByHash(uGuid, true);
    if (ppxHandler == NULL) {


        ASURA_ASSERTF(false, "Cannot find the facial-animation animation-handler for GUID %d.", uGuid);
        return false;
    } else {
        return s_xAnimationHandlerContainer.DeleteNodeByHash(uGuid);
    }
}




// match: 0x013DF430
Asura_FacialAnimation_Face *Asura_FacialAnimation_System::CreateFace(const unsigned int uHash)
{
    Asura_FacialAnimation_Face *pxFace = FindFace(uHash);
    if (pxFace == NULL)
    {
        pxFace = new Asura_FacialAnimation_Face;
        s_xFaceResourceSet.AddResource(uHash, *pxFace, true);
    }
    return pxFace;
}

// match: 0x013DF510
Asura_FacialAnimation_Face *Asura_FacialAnimation_System::CreateFace(const unsigned int uHash, Asura_Chunk_Stream &xStream)
{
    Asura_FacialAnimation_Face *pxFace = CreateFace(uHash);
    if (pxFace != NULL) {
        pxFace->ReadFromChunkStream(xStream);
    }
    return pxFace;
}

// match: 0x013DF580
Asura_FacialAnimation_Face *Asura_FacialAnimation_System::FindFace(const unsigned int uHash)
{
    return s_xFaceResourceSet.GetResource(uHash);
}







// match: 0x013DF5D0
Asura_FacialAnimation_FaceAnimation *Asura_FacialAnimation_System::CreateFaceAnimation(const unsigned int uHash)
{
    Asura_FacialAnimation_FaceAnimation *pxFaceAnim = FindFaceAnimation(uHash);
    if (pxFaceAnim == NULL)
    {
        pxFaceAnim = new Asura_FacialAnimation_FaceAnimation;
        s_xFaceAnimationResourceSet.AddResource(uHash, *pxFaceAnim, true);
    }
    return pxFaceAnim;
}

// match: 0x013DF6B0
Asura_FacialAnimation_FaceAnimation *Asura_FacialAnimation_System::CreateFaceAnimation(const unsigned int uHash, Asura_Chunk_Stream &xStream)
{
    Asura_FacialAnimation_FaceAnimation *pxFaceAnim = CreateFaceAnimation(uHash);
    if (pxFaceAnim != NULL) {
        pxFaceAnim->ReadFromChunkStream(xStream);
    }
    return pxFaceAnim;
}

// match: 0x013DF720
Asura_FacialAnimation_FaceAnimation *Asura_FacialAnimation_System::FindFaceAnimation(const unsigned int uHash)
{
    return s_xFaceAnimationResourceSet.GetResource(uHash);
}

#pragma once
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_AnimationHandler.h"
class Asura_Chunk_Stream;
class Asura_FacialAnimation_AnimationHandler;
class Asura_FacialAnimation_FaceAnimation;
template <typename T1, typename T2, int N1> class Asura_ResourceSet;
template <typename T> class Asura_TemplateHashTree;
template <typename T> class Asura_TemplateHashTree_ConstIterator;
template <typename T> class Asura_TemplateHashTree_Iterator;
// pdbx: 0x11074, 1 bytes
class Asura_FacialAnimation_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static Asura_FacialAnimation_Face *CreateFace(const unsigned int uHash);
    static Asura_FacialAnimation_Face *CreateFace(const unsigned int uHash, Asura_Chunk_Stream &xStream);
    static Asura_FacialAnimation_Face *FindFace(const unsigned int uHash);
    static Asura_FacialAnimation_FaceAnimation *CreateFaceAnimation(const unsigned int uHash);
    static Asura_FacialAnimation_FaceAnimation *CreateFaceAnimation(const unsigned int uHash, Asura_Chunk_Stream &xStream);
    static Asura_FacialAnimation_FaceAnimation *FindFaceAnimation(const unsigned int uHash);
    static bool AddAnimationHandler(const unsigned int uGuid, Asura_FacialAnimation_AnimationHandler *pxHandler);
    static bool RemoveAnimationHandler(const unsigned int uGuid);



















































    // match: 0x00E49740
    static Asura_FacialAnimation_AnimationHandler *FindAnimationHandler(const unsigned int uGuid) { Asura_FacialAnimation_AnimationHandler **ppxAnimationHandler = s_xAnimationHandlerContainer.GetDataByHash(uGuid); return (ppxAnimationHandler == NULL) ? NULL : *ppxAnimationHandler; }
    typedef Asura_TemplateHashTree<Asura_FacialAnimation_AnimationHandler *> AnimationHandlerContainer;
    typedef Asura_TemplateHashTree_Iterator<Asura_FacialAnimation_AnimationHandler *> AnimationHandlerIterator;
    typedef Asura_TemplateHashTree_ConstIterator<Asura_FacialAnimation_AnimationHandler *> AnimationHandlerConstIterator;
private:
    static Asura_ResourceSet<Asura_FacialAnimation_Face,unsigned int,10> s_xFaceResourceSet;
    static Asura_ResourceSet<Asura_FacialAnimation_FaceAnimation,unsigned int,10> s_xFaceAnimationResourceSet;
    static Asura_TemplateHashTree<Asura_FacialAnimation_AnimationHandler *> s_xAnimationHandlerContainer;
    Asura_FacialAnimation_System();
    Asura_FacialAnimation_System(const Asura_FacialAnimation_System &);
    ~Asura_FacialAnimation_System();
    Asura_FacialAnimation_System &operator=(const Asura_FacialAnimation_System &);
};

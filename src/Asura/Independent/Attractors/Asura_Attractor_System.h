#pragma once

#include "Attractors/Asura_Attractor_Compiled.h"
#include "Attractors/Asura_Attractor_EntityRelative.h"
#include "Core/Asura_LBAABB_Tree.h"
#include "Core/Asura_HashedList.h"

class Asura_Message;

class Asura_Attractor_Handler {
    friend class Asura_Chunk_Attractors;
    friend class Asura_Chunk_Attractors_InGame;
public:
    void Reset();
    Asura_Attractor_Handler();
    ~Asura_Attractor_Handler();
    const Asura_Attractor_Compiled *GetAttractor(const int iIndex) const;
    int GetNumAttractors() const;
    Asura_Attractor_Compiled *GetAttractorByID(unsigned int uID);
    const Asura_Attractor_Compiled *GetAttractorByID(unsigned int) const;
    void CollectAttractors(const Asura_Vector_3 &, const Asura_Vector_3 &, const float, const float, void (__cdecl *)(void *, const Asura_Attractor_Compiled *const), void *, bool);
    void CollectAttractors(const Asura_Bounding_Box &, void (__cdecl *)(void *, const Asura_Attractor_Compiled *const), void *);
private:
    void DestroyTree();
    static void CollectAttractorsCallback(const unsigned int);
    static void CollectAllAttractorsCallback(const unsigned int);
    static void CollectAttractorsBBCallback(const unsigned int);
    static Asura_Attractor_Handler *s_pxHandlerForCallback;
    void (__cdecl *m_pfnCallback)(void *, const Asura_Attractor_Compiled *const);
    void *m_pCallbackData;
    int m_iNumCompiledAttractors;
    Asura_Attractor_Compiled *m_pxCompiledAttractors;
    int m_iNumRelativeAttractors;
    Asura_Attractor_EntityRelative *m_pxRelativeAttractors;
    Asura_LBAABB_Tree m_xAttractorTree;
    Asura_Hashed_List<Asura_Attractor_Compiled> m_xAttractorList;
    unsigned int m_uNumLinks;
    unsigned int *m_puLinks;
};



















// match: 0x017B5580
inline const Asura_Attractor_Compiled *Asura_Attractor_Handler::GetAttractor(const int iIndex) const { return &m_pxCompiledAttractors[iIndex]; }
// match: 0x017B5630
inline int Asura_Attractor_Handler::GetNumAttractors() const { return m_iNumCompiledAttractors; }
// match: 0x013B5710
inline Asura_Attractor_Compiled *Asura_Attractor_Handler::GetAttractorByID(unsigned int uID) { return m_xAttractorList.FindObject(uID, true); }
































































class Asura_Attractor_System {
public:
    static Asura_Attractor_System *Initialise();
    static void Shutdown();
    static void Reset();
    // match: 0x00C15A10
    static Asura_Attractor_System *GetInstance() { ASURA_ASSERT(s_pxInstance != NULL, "Asura_Attractor_System not created"); return s_pxInstance; }
    // match: 0x017B5520
    const Asura_Attractor_Compiled *GetAttractor(const int iIndex) { return GetCurrentHandler().GetAttractor(iIndex); }
    // match: 0x017B55D0
    int GetNumAttractors() { return GetCurrentHandler().GetNumAttractors(); }
    const Asura_Attractor_Compiled *GetAttractorByID(unsigned int);
    void CollectAttractors(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const float, const float, void (__cdecl *)(void *, const Asura_Attractor_Compiled *const), void *, bool);
    void CollectAttractors(const Asura_Vector_3 &, const Asura_Vector_3 &, const float, const float, void (__cdecl *)(void *, const Asura_Attractor_Compiled *const), void *, bool);
    void CollectAttractors(const Asura_Bounding_Box &, void (__cdecl *)(void *, const Asura_Attractor_Compiled *const), void *);
    void HandleMessage(const Asura_Message *);
    // match: 0x00C15AB0
    Asura_Attractor_Handler &GetCurrentHandler() { return m_xHandler; }
private:
    static Asura_Attractor_System *s_pxInstance;
    Asura_Attractor_Handler m_xHandler;
};

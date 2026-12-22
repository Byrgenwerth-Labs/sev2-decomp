#pragma once

#include "Core/Asura_Maths.h"

class Asura_Physics_Contact;

// 0x5AE3: 16 bytes, unique name VAsura_Physics_EnvironmentCache_Face@@, property 0x0202
class Asura_Physics_EnvironmentCache_Face {
public:
    static Asura_Physics_EnvironmentCache_Face *Create();
    static void Destroy(Asura_Physics_EnvironmentCache_Face *);
    /* 0x0000 */ unsigned int m_uFaceID;
    /* 0x0004 */ Asura_Physics_Contact *m_pxContact;
    /* 0x0008 */ unsigned int m_uLastSeparationPlane;
    /* 0x000C */ Asura_Physics_EnvironmentCache_Face *m_pxNext;
private:
    Asura_Physics_EnvironmentCache_Face();
    ~Asura_Physics_EnvironmentCache_Face();
};

// 0x5AEC: 16 bytes, unique name VAsura_Physics_EnvironmentCache_Edge@@, property 0x0202
class Asura_Physics_EnvironmentCache_Edge {
public:
    static Asura_Physics_EnvironmentCache_Edge *Create();
    static void Destroy(Asura_Physics_EnvironmentCache_Edge *);
    /* 0x0000 */ unsigned int m_uEdgeVertex0ID;
    /* 0x0004 */ unsigned int m_uEdgeVertex1ID;
    /* 0x0008 */ Asura_Physics_Contact *m_pxContact;
    /* 0x000C */ Asura_Physics_EnvironmentCache_Edge *m_pxNext;
private:
    Asura_Physics_EnvironmentCache_Edge();
    ~Asura_Physics_EnvironmentCache_Edge();
};

// 0x5AF5: 16 bytes, unique name VAsura_Physics_EnvironmentCache_Vertex@@, property 0x0202
class Asura_Physics_EnvironmentCache_Vertex {
public:
    static Asura_Physics_EnvironmentCache_Vertex *Create();
    static void Destroy(Asura_Physics_EnvironmentCache_Vertex *);
    /* 0x0000 */ unsigned int m_uVertexID;
    /* 0x0004 */ unsigned int m_uObjectFaceLastRejectedBy;
    /* 0x0008 */ Asura_Physics_Contact *m_pxContact;
    /* 0x000C */ Asura_Physics_EnvironmentCache_Vertex *m_pxNext;
private:
    Asura_Physics_EnvironmentCache_Vertex();
    ~Asura_Physics_EnvironmentCache_Vertex();
};

class Asura_Physics_EnvironmentCache {
public:
    Asura_Physics_EnvironmentCache();
    ~Asura_Physics_EnvironmentCache();

    void Reset();
    void Flush();
    void Update(const Asura_Bounding_Box &xBox, const float fPadding, const Asura_AVector3 &vVel);
    void Update(const Asura_Bounding_Box &xBox, const float fPadding);
    unsigned short GetFlagsOfPolysToIgnore() const;
    void SetFlagsOfPolysToIgnore(const unsigned short usFlags);
    bool GetFacesOnly() const;
    void SetFacesOnly(const bool bFacesOnly);
    Asura_Physics_EnvironmentCache_Face *GetFaceList() const;
    // match: 0x010D3BD0
    Asura_Physics_EnvironmentCache_Edge *GetEdgeList() const { return m_pxEdgeList; }
    Asura_Physics_EnvironmentCache_Vertex *GetVertexList() const { return m_pxVertexList; } // match: 0x010D5330
    const Asura_Bounding_Box &GetCacheBoundingBox() const;
    void SetMatchingMaterialResponseID(const unsigned int uID);
    unsigned int GetMatchingMaterialResponseID() const;
    bool HasMatchingMaterialResponseID() const;
    void AddFaceToCache(unsigned int uFace);
    void AddEdgeToCache(unsigned int uFace, unsigned int uEdge);
    void AddVertexToCache(unsigned int uVert);

    static unsigned int s_uNumberOfCacheUpdates;

private:
    void PruneCache();

    Asura_Bounding_Box m_xCacheBoundingBox;
    Asura_Physics_EnvironmentCache_Face *m_pxFaceList;
    Asura_Physics_EnvironmentCache_Edge *m_pxEdgeList;
    Asura_Physics_EnvironmentCache_Vertex *m_pxVertexList;
    unsigned int m_uMatchingMaterialResponseID;
    unsigned short m_usFlagsOfPolysToIgnore;
    unsigned short m_bFacesOnly : 1;
};

// match: 0x010EFC70
inline unsigned short Asura_Physics_EnvironmentCache::GetFlagsOfPolysToIgnore() const { return m_usFlagsOfPolysToIgnore; }
// match: 0x010EFCB0
inline bool Asura_Physics_EnvironmentCache::GetFacesOnly() const { return m_bFacesOnly; }
// match: 0x010EF7C0
inline const Asura_Bounding_Box &Asura_Physics_EnvironmentCache::GetCacheBoundingBox() const { return m_xCacheBoundingBox; }
// match: 0x013CBF40
inline void Asura_Physics_EnvironmentCache::SetMatchingMaterialResponseID(const unsigned int uID) { m_uMatchingMaterialResponseID = uID; }
// match: 0x010EFD00
inline unsigned int Asura_Physics_EnvironmentCache::GetMatchingMaterialResponseID() const { return m_uMatchingMaterialResponseID; }
// match: 0x010EFD40
inline bool Asura_Physics_EnvironmentCache::HasMatchingMaterialResponseID() const { return m_uMatchingMaterialResponseID != 0; }

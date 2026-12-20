#pragma once

#include "Core/Asura_Maths.h"

class Asura_Physics_EnvironmentCache_Face;
class Asura_Physics_EnvironmentCache_Edge;
class Asura_Physics_EnvironmentCache_Vertex;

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
    Asura_Physics_EnvironmentCache_Edge *GetEdgeList() const;
    Asura_Physics_EnvironmentCache_Vertex *GetVertexList() const;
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

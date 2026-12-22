#pragma once

class Asura_LOS_OutputData;
class Asura_Vector_3;



















































































// pdbx: 0x218E, 56 bytes
class Asura_LOS_InputData {
public:
    Asura_LOS_InputData(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore) { Initialise(xOrigin, xDirection, uEntityToIgnore); } // match: 0x00CAFFD0
    Asura_LOS_InputData(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange) { Initialise(xOrigin, xDirection, uEntityToIgnore, fMaxRange); } // match: 0x00B7CC20
    Asura_LOS_InputData(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const bool);
    Asura_LOS_InputData(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly) { Initialise(xOrigin, xDirection, uEntityToIgnore, fMaxRange, bBoundingBoxOnly); } // match: 0x00DF8FF0
    Asura_LOS_InputData(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly, const unsigned int uFlagsToIgnore) { Initialise(xOrigin, xDirection, uEntityToIgnore, fMaxRange, bBoundingBoxOnly, uFlagsToIgnore); } // match: 0x00BD4C40
    Asura_LOS_InputData(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly, const unsigned int uFlagsToIgnore, const unsigned int uFlagsToTestFor) { Initialise(xOrigin, xDirection, uEntityToIgnore, fMaxRange, bBoundingBoxOnly, uFlagsToIgnore, uFlagsToTestFor); } // match: 0x0183B3C0
protected:
    Asura_LOS_InputData();
public:
    void Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore);
    void Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange);
    void Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const bool bBoundingBoxOnly);
    void Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly);
    void Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly, const unsigned int uFlagsToIgnore);
    void Initialise(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xDirection, const unsigned int uEntityToIgnore, const float fMaxRange, const bool bBoundingBoxOnly, const unsigned int uFlagsToIgnore, const unsigned int uFlagsToTestFor);
    void ResetBoneScale();
    void SetBoneScale(const Asura_Vector_3 &);
    void SetIncludeBackfacingTris(bool);
    bool GetIncludeBackfacingTris() const { return m_bIncludeBackfacing; } // match: 0x010F20E0
    void SetIgnoreNonStaticContainers(bool);

    bool GetIgnoreNonStaticContainers() const { return m_bIgnoreNonStaticContainers; } // match: 0x00EA4150
    void SetUpdateAnimationBoneData(bool);

    bool GetUpdateAnimationBoneData() const { return m_bUpdateAnimationBoneData; } // match: 0x00B78E50

    Asura_LOS_InputData &operator=(const Asura_LOS_InputData &xRhs) { m_xOrigin = xRhs.m_xOrigin; m_xDirection = xRhs.m_xDirection; m_xBoneScale = xRhs.m_xBoneScale; m_uEntityToIgnore = xRhs.m_uEntityToIgnore; m_fInitialMaximumRange = xRhs.m_fInitialMaximumRange; m_uFlags = xRhs.m_uFlags; m_uPolyFlagsToIgnore = xRhs.m_uPolyFlagsToIgnore; m_uPolyFlagsToTestFor = xRhs.m_uPolyFlagsToTestFor; return *this; } // match: 0x0161E960
    /* 0x0000 */ Asura_Vector_3 m_xOrigin;
    /* 0x000C */ Asura_Vector_3 m_xDirection;
    /* 0x0018 */ Asura_Vector_3 m_xBoneScale;
    /* 0x0024 */ unsigned int m_uEntityToIgnore;
    /* 0x0028 */ float m_fInitialMaximumRange;
    union {
        /* 0x002C */ unsigned int m_uFlags;
        struct {
            /* 0x002C:0 */ unsigned int m_bBoundingBoxOnly : 1;
            /* 0x002C:1 */ unsigned int m_bBoundingSphereOnly : 1;
            /* 0x002C:2 */ unsigned int m_bUseBoneScale : 1;
            /* 0x002C:3 */ unsigned int m_bIncludeBackfacing : 1;
            /* 0x002C:4 */ unsigned int m_bIgnoreNonStaticContainers : 1;
            /* 0x002C:5 */ unsigned int m_bUpdateAnimationBoneData : 1;
        };
    };
    /* 0x0030 */ unsigned int m_uPolyFlagsToIgnore;
    /* 0x0034 */ unsigned int m_uPolyFlagsToTestFor;
};
// guess: Asura_LOS: out-of-line functions in Asura_LOS.cpp (7)
// pdbx: 0x81D9, 1 bytes
class Asura_LOS {
public:
    enum {
        uNO_ENTITY = 0,
    };
    static void Initialise();
    static void Shutdown();
    static void BeginFrame();
    static const Asura_LOS_OutputData *TestAgainstEverything(const Asura_LOS_InputData *pxInputData);
    static const Asura_LOS_OutputData *TestAgainstEnvironment(const Asura_LOS_InputData *pxInputData);
    static const Asura_LOS_OutputData *TestAgainstEntities(const Asura_LOS_InputData *pxInputData);
    static void AddPrimitiveRenderArrow(const Asura_LOS_InputData *pxInputData, const unsigned int uARGB);
protected:
    static Asura_LOS_OutputData s_xData;
};
// guess: Asura_LOS_OutputData: out-of-line functions in Asura_LOS.cpp (1)
// pdbx: 0x23358, 40 bytes
class Asura_LOS_OutputData {
public:
    void Reset(float fInitialMaximumRange);
    /* 0x0000 */ float m_fDistanceToIntersection;
    /* 0x0004 */ unsigned int m_uHitEntity;
    /* 0x0008 */ int m_iHitBoneID;
    /* 0x000C */ int m_iHitAttachmentID;
    /* 0x0010 */ unsigned short m_usPolyFlags;
    /* 0x0014 */ unsigned int m_uMaterialResponseHashID;
    /* 0x0018 */ Asura_Vector_3 m_xNormal;
    /* 0x0024 */ bool m_bHitEnvironment;
    /* 0x0025 */ bool m_bStartedInside;
    bool operator==(const Asura_LOS_OutputData &) const;
};

#define ASURA_LOS_MAX_DISTANCE LargeFloat

namespace Asura_Maths {
// addr: 0x00CA87C0
float RayIntersectsTri(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, bool &);
// addr: 0x00CA8A40
float RayIntersectsTri(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AVector3 &, bool &);
// addr: 0x00CA9520
bool RayIntersectsBoundingBox_AllowInside(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Bounding_Box &, float *, Asura_Vector_3 *, bool *, Asura_Vector_3 *);
// addr: 0x00CA9EE0
float GetMinDistSqdBetweenLineSegmentAndRay(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &);
}

namespace Asura_Maths {
// addr: 0x00CA9FA0
void GetLeastOffsetBetweenLineSegmentAndRay(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, Asura_Vector_3 &, Asura_Vector_3 *, Asura_Vector_3 *);
}

#pragma once

#include "Entity/Locations/Spline/Asura_ServerNode_Spline.h"
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Graph;
template <typename T> class Asura_Hashed_List;
class Asura_Quat;
class Asura_Vector_3;
// vtable: 0x0194E614
// vtable: 0x0194E640
// pdbx: 0x1F777, 184 bytes
class Asura_ServerNode_LiftSpline : public Asura_ServerNode_Spline {
protected:
    float GetProportionFromTime(float fTimeElapsed) const;
    union {
        /* 0x00A8 */ unsigned int m_uLiftSplineFlags;
        struct {
            /* 0x00A8:0 */ unsigned int m_bTakeOrientationFromPoints : 1;
            /* 0x00A8:1 */ unsigned int m_bDeprecated1 : 1;
            /* 0x00A8:2 */ unsigned int m_bOverrideDuration : 1;
            /* 0x00A8:3 */ unsigned int m_bIntegratedGraph : 1;
            /* 0x00A8:4 */ unsigned int m_bDistanceVsTimeGraph : 1;
            /* 0x00A8:5 */ unsigned int SpareBits_LiftSpline : 27;
        };
    };
    /* 0x00AC */ Asura_Graph<float> *m_pxSpeedOverTimeGraph;
    /* 0x00B0 */ float m_fTotalTimeRequired;
    /* 0x00B4 */ float m_fDurationOverride;
private:
    static Asura_Hashed_List<Asura_ServerNode_LiftSpline> s_xLiftSplineList;
public:

    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    typedef Asura_ServerNode_Spline PARENT;
    Asura_ServerNode_LiftSpline(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_LiftSpline();
    float GetAverageLinkSpeed() const;
    float GetPositionFromTime(const float fTimeElapsed, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const;
    float GetSpeedFromTime(const float fTimeElapsed) const;
    const Asura_Quat &GetLinkOrientation(const int iIndex) const;
    bool TakeOrientationFromPoints() const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;

    // match: 0x00DF6E30
    float GetTotalLinkTime() const { return (m_bOverrideDuration || m_bDistanceVsTimeGraph) ? m_fDurationOverride : m_fTotalTimeRequired; }
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static Asura_Hashed_List<Asura_ServerNode_LiftSpline> *GetList();

    static Asura_ServerNode_LiftSpline *FindEntity(const unsigned int uGuid);
};



























// match: 0x00E2E630
inline Asura_Hashed_List<Asura_ServerNode_LiftSpline> *Asura_ServerNode_LiftSpline::GetList() { return &Asura_ServerNode_LiftSpline::s_xLiftSplineList; }
inline Asura_ServerNode_LiftSpline *Asura_ServerNode_LiftSpline::FindEntity(const unsigned int uGuid) { return Asura_ServerNode_LiftSpline::s_xLiftSplineList.FindEntity(uGuid, true); } // match: 0x00E2D780

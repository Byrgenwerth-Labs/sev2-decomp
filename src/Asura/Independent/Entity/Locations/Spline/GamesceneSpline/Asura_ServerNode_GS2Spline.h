#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Entity/Locations/Spline/Asura_ServerNode_Spline.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Graph;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Quat;
class Asura_String;
class Asura_Vector_3;
class Axon_BehaviourParams;
class Axon_BehaviourTree;

// pdbx: 0x7E63, 200 bytes
class Asura_ServerNode_GS2Spline : public Asura_ServerNode_Spline {
public:
    typedef Asura_ServerNode_Spline PARENT;
    Asura_ServerNode_GS2Spline(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_GS2Spline();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    void EnterSpline(const unsigned int uActorGuid);
    void ExitSpline(const unsigned int uActorGuid);
    Axon_BehaviourTree *GetBT() const;
    Axon_BehaviourParams *GetBespokeBTParams() const;
    // match: 0x0180A450
    // Asura_ServerNode_GS2Spline::ShouldUsePointOrientation
    bool ShouldUsePointOrientation() const { return m_bUsePointOrientation != 0; }
    // match: 0x01808550
    // Asura_ServerNode_GS2Spline::ShouldTestForCollisions
    bool ShouldTestForCollisions() const { return m_bTestForCollisions != 0; }
    // match: 0x0180A4A0
    // Asura_ServerNode_GS2Spline::ShouldIgnoreCollisions
    bool ShouldIgnoreCollisions() const { return m_bIgnoreCollisions != 0; }
    // match: 0x0180A4F0
    // Asura_ServerNode_GS2Spline::ShouldFollowSurface
    bool ShouldFollowSurface(bool bIgnoreToolsOptimisation) const
    {
        return (bIgnoreToolsOptimisation && m_bFollowSurfaceTools) || (!bIgnoreToolsOptimisation && m_bFollowSurface);
    }
    float GetAverageLinkSpeed() const;
    float GetPositionFromTime(const float fTimeElapsed, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const;
    float GetTangentFromTime(const float fTimeElapsed, Asura_Vector_3 &xOutput) const;
    float GetSpeedFromTime(const float fTimeElapsed) const;
    float GetFinalSpeed() const;
    // match: 0x00DF4060
    // Asura_ServerNode_GS2Spline::GetTotalLinkTime
    float GetTotalLinkTime() const { return (m_bOverrideDuration || m_bDistanceVsTimeGraph) ? m_fDurationOverride : m_fTotalTimeRequired; }
    float GetProportionFromTime(float fTimeElapsed) const;
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    static Asura_Entity *Create(const unsigned int uGuid);
    // match: 0x00DF4830
    // Asura_ServerNode_GS2Spline::GetList
    static Asura_Hashed_List<Asura_ServerNode_GS2Spline> *GetList() { return &s_xList; }
    // match: 0x01473EE0
    // Asura_ServerNode_GS2Spline::FindEntity
    static Asura_ServerNode_GS2Spline *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
protected:
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
private:
    void GetDefaultBTName(Asura_String &xName) const;
    union {
        /* 0x00A8 */ unsigned int m_uFlags;
        struct {
            /* 0x00A8:0 */ unsigned int m_bUsePointOrientation : 1;
            /* 0x00A8:1 */ unsigned int m_bIgnoreCollisions : 1;
            /* 0x00A8:2 */ unsigned int m_bUNUSED_1 : 1;
            /* 0x00A8:3 */ unsigned int m_bDistanceVsTimeGraph : 1;
            /* 0x00A8:4 */ unsigned int m_bOverrideDuration : 1;
            /* 0x00A8:5 */ unsigned int m_bTestForCollisions : 1;
            /* 0x00A8:6 */ unsigned int m_bFollowSurface : 1;
            /* 0x00A8:7 */ unsigned int m_bFollowSurfaceTools : 1;
            /* 0x00A8:8 */ unsigned int m_bIntegratedGraph : 1;
            /* 0x00A8:9 */ unsigned int m_bUsingBespokeBT : 1;
        };
    };
    /* 0x00AC */ Asura_Graph<float> *m_pxSpeedOverTimeGraph;
    /* 0x00B0 */ float m_fTotalTimeRequired;
    /* 0x00B4 */ float m_fDurationOverride;
    /* 0x00B8 */ unsigned int m_uBTHashID;
    /* 0x00BC */ Asura_LinkList<unsigned int> m_xOccupierGuids;
    static const unsigned int uCURRENT_CHUNK_VERSION = 5;
    static Asura_Hashed_List<Asura_ServerNode_GS2Spline> s_xList;
};

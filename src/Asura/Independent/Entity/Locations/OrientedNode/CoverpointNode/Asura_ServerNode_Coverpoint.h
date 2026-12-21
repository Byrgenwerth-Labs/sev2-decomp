#pragma once

#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "Core/Asura_HashedList.h"
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Euler_3;
template <typename T> class Asura_Hashed_List;
class Asura_Vector_3;

// vtable: 0x0194C9A0
class Asura_ServerNode_Coverpoint : public Asura_ServerNode_OrientedNode {
public:
    enum {
        MAX_NUM_EMERGE_POINTS = 2,
    };
    enum {
        CURRENT_CHUNK_VERSION = 12,
    };
    struct DistanceData;
    struct EmergePoint;
    struct DistanceData {
        /* 0x0000 */ unsigned char ucMax;
        /* 0x0001 */ unsigned char ucMin;
    };
    struct EmergePoint {
        /* 0x0000 */ Asura_Vector_3 m_xPosition;
        /* 0x000C */ Asura_Euler_3 m_xOrientation;
        /* 0x0018 */ float m_fHorizontalAngle;
        /* 0x001C */ float m_fVerticalAngle;
        /* 0x0020 */ unsigned int m_uNumSlices;
        /* 0x0024 */ unsigned int m_uNumSegments;
        /* 0x0028 */ unsigned int m_uPreviousNumSlices;
        /* 0x002C */ unsigned int m_uPreviousNumSegments;
        /* 0x0030 */ float m_fCosHalfHorizontalAngle;
        /* 0x0034 */ float m_fHalfVerticalAngle;
    };
    typedef Asura_ServerNode_OrientedNode PARENT;
    Asura_ServerNode_Coverpoint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_Coverpoint();
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static Asura_Hashed_List<Asura_ServerNode_Coverpoint> *GetList();
    const Asura_Vector_3 &GetEmergePointPosition(unsigned int uEmergepointIndex) const;
    const Asura_Euler_3 &GetEmergePointOrientation(unsigned int uEmergepointIndex) const;

    unsigned short GetNearestWaypoint() const;
    float GetCoverAngle() const;
    virtual bool ProvidesCoverFrom(const Asura_Vector_3 &xPosition) const; // vtable +0x84
    bool ProvidesCoverFrom(int iThreatCount, const Asura_Vector_3 *axThreatPositions) const;
    virtual bool ProvidesCoverFromAndCanSeePosition(const Asura_Vector_3 &xPosition) const; // vtable +0x88
    void SetEmergePointPosition(unsigned int uEmergepointIndex, const Asura_Vector_3 &xPosition);
    void SetIsLowCover(bool);
    void SetNearestWaypoint(unsigned short);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    bool GetFailedValidation() const;
    void SetFailedValidation(bool);
    // match: 0x00DDD390
    unsigned int GetEmergePointCount() const { return m_uEmergepointCount; }


    // match: 0x00DE0BB0
    bool GetIsLowCover() const { return m_bIsLowCover; }





















    // match: 0x01494C90
    static Asura_ServerNode_Coverpoint *FindEntity(unsigned int uGuid) { return s_xValidCoverpointList.FindEntity(uGuid); }
    void SetCoverDataNumSlices(unsigned int);
    void SetCoverDataNumSegments(unsigned int);

    // match: 0x00DDB3C0
    virtual unsigned int GetCoverDataNumSlices() const { return s_uCoverDataNumSlices; } // vtable +0x8C
    // match: 0x00DDB400
    virtual unsigned int GetCoverDataNumSegments() const { return s_uCoverDataNumSegments; } // vtable +0x90
    // match: 0x00DE0C00
    static float GetCharacterHeightForHighCover() { return s_fCharacterHeightForHighCover; }
    // match: 0x00DE0C40
    static float GetCharacterHeightForLowCover() { return s_fCharacterHeightForLowCover; }
    // match: 0x00DE0CF0
    static float GetEmergedCharacterHeightForLowCover() { return s_fCharacterEmergeHeightForLowCover; }
    virtual float GetCharacterHeightForCover() const; // vtable +0x94
    virtual float GetEmergedCharacterHeightForCover() const; // vtable +0x98
    void CleanupCoverData();
    void InitialiseCoverData();
    void ReadCoverDataFromChunkStreamOld(Asura_Chunk_Stream &xStream);
    void ReadCoverDataFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    void WriteCoverDataToChunkStream(Asura_Chunk_Stream &xStream) const;
    void TestFunction(Asura_Vector_3 &xTestDirection, unsigned char &ucMin, unsigned char &ucMax) const;
    void EmergePointTestFunction(unsigned int uEmergepointIndex, Asura_Vector_3 &xTestDirection, unsigned char &ucMin, unsigned char &ucMax) const;
    void GetSliceAndSegmentFromDirection(Asura_Vector_3 &xTestDirection, unsigned int &uSlice, unsigned int &uSegment) const;
    void GetSliceAndSegmentFromDirection_UsingAngle(Asura_Vector_3 &xTestDirection, int &iSlice, int &iSegment) const;
    void EmergePoint_GetSliceAndSegmentFromDirection_UsingAngle(unsigned int uEmergePointIndex, Asura_Vector_3 &xTestDirection, int &iSlice, int &iSegment) const;
    void UpdateAngles();
    void RemoveFromHashedListIfValid();
    Asura_ServerNode_Coverpoint::DistanceData ***GetEmergePointData() const;
    static unsigned char s_ucMaxRange;
protected:
    /* 0x0050 */ float m_fCosHalfHorizontalFOV;
    /* 0x0054 */ float m_fHorizontalCoverAngle;
    /* 0x0058 */ float m_fHalfVerticalFOV;
    /* 0x005C */ float m_fVerticalCoverAngle;
    /* 0x0060 */ float m_fMinCoverRange;
    /* 0x0064 */ float m_fMaxCoverRange;
    /* 0x0068 */ unsigned int m_uDegreesPerSlice;
    /* 0x006C */ unsigned int m_uDegreesPerSegment;
    /* 0x0070 */ unsigned int m_uNumSlices;
    /* 0x0074 */ unsigned int m_uNumSegments;
    /* 0x0078 */ unsigned int m_uPreviousNumSlices;
    /* 0x007C */ unsigned int m_uPreviousNumSegments;
    union {
        /* 0x0080 */ unsigned int m_uCoverpointDataBitfield;
        struct {
            /* 0x0080:0 */ unsigned int m_bIsLowCover : 1;
            /* 0x0080:1 */ unsigned int m_uEmergepointCount : 2;
            /* 0x0080:3 */ unsigned int m_bUsesAutoGeneratedData : 1;
            /* 0x0080:4 */ unsigned int m_bValidationDependsOnWaypoiting : 1;
            /* 0x0080:5 */ unsigned int m_bFailedValidation : 1;
            /* 0x0080:6 */ unsigned int SpareBits_CoverpointNode : 10;
            /* 0x0080:16 */ unsigned int m_usNearestWaypoint : 16;
        };
    };
public:
protected:
    /* 0x0084 */ Asura_ServerNode_Coverpoint::EmergePoint m_axEmergePoint[2];
    /* 0x00F4 */ bool m_abEmergePointValid[2];
public:
protected:
    /* 0x00F8 */ union {
        /* 0x0000 */ unsigned char m_ucEmergePointFlags;
        struct {
            /* 0x0000:0 */ unsigned int m_bExists : 1;
            /* 0x0000:1 */ unsigned int m_bIsValid : 1;
            /* 0x0000:2 */ unsigned int SpareBits_EmergePoint : 6;
        };
    } m_aucEmergePointFlags[2];
    /* 0x0100 */ Asura_ServerNode_Coverpoint::DistanceData **m_pxCoverPointDistanceData;
    /* 0x0104 */ Asura_ServerNode_Coverpoint::DistanceData ***m_pxEmergePointDistanceData;
    static unsigned int s_uNumValidCoverpoints;
    static unsigned int s_uCoverDataNumSlices;
    static unsigned int s_uCoverDataNumSegments;
    static float s_fCharacterHeightForHighCover;
    static float s_fCharacterHeightForLowCover;
    static float s_fCharacterEmergeHeightForLowCover;
private:
    static Asura_Hashed_List<Asura_ServerNode_Coverpoint> s_xValidCoverpointList;
public:
};

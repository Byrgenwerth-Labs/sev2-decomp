#pragma once

class Asura_Chunk_Stream;

class Asura_Affector_Global_Directional {
public:
    ~Asura_Affector_Global_Directional();
    // match: 0x00B380D0
    void Reset()
    {
        m_uFlags = 0;
        m_bActive = 1;
        m_xVelocity = Asura_Maths::ZeroVector3;
        m_xBBConstraints.Reset();
    }
    void SetConstraints(const Asura_Bounding_Box &);
    // match: 0x00B363C0
    const Asura_Bounding_Box &GetAffectorBoundingBox() const { return m_xBBConstraints; }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void SetAsActive(const bool);
    // match: 0x00B37880
    bool IsActive() const { return m_bActive; }
    // match: 0x0162B6F0
    void SetVelocity(const Asura_Vector_3 &xVel) { m_xVelocity = xVel; }
    // match: 0x00B38720
    const Asura_Vector_3 &GetVelocity() { return m_xVelocity; }
    // match: 0x00B36400
    static void SetGlobalDirectionalAffectorBoundingBoxConstraints(const Asura_Bounding_Box &xBB)
    {
        s_xBBGlobalConstraints = xBB;
    }
    // match: 0x011FF390
    static const Asura_Bounding_Box &GetGlobalDirectionalAffectorBoundingBoxConstraints()
    {
        return s_xBBGlobalConstraints;
    }
    static void ResizeGlobalDirectionalAffectorBoundingBoxConstraints();
    // match: 0x00B37210
    static void ResetGlobalDirectionalAffectorBoundingBoxConstraints()
    {
        Asura_Bounding_Box xTempBB;
        xTempBB.MinX = xTempBB.MinY = xTempBB.MinZ = xTempBB.MaxX = xTempBB.MaxY = xTempBB.MaxZ = 0.0f;
        SetGlobalDirectionalAffectorBoundingBoxConstraints(xTempBB);
    }

protected:
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bActive : 1;
        };
    };

private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
    Asura_Vector_3 m_xVelocity;
    Asura_Bounding_Box m_xBBConstraints;
    static Asura_Bounding_Box s_xBBGlobalConstraints;
};

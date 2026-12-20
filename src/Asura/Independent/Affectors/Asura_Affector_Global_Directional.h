#pragma once

class Asura_Chunk_Stream;

class Asura_Affector_Global_Directional {
public:
    ~Asura_Affector_Global_Directional();
    void Reset();
    void SetConstraints(const Asura_Bounding_Box &);
    // match: 0x00B363C0
    const Asura_Bounding_Box &GetAffectorBoundingBox() const { return m_xBBConstraints; }
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void SetAsActive(const bool);
    bool IsActive() const;
    void SetVelocity(const Asura_Vector_3 &xVel);
    const Asura_Vector_3 &GetVelocity();
    // match: 0x00B36400
    static void SetGlobalDirectionalAffectorBoundingBoxConstraints(const Asura_Bounding_Box &xBB)
    {
        s_xBBGlobalConstraints = xBB;
    }
    static const Asura_Bounding_Box &GetGlobalDirectionalAffectorBoundingBoxConstraints();
    static void ResizeGlobalDirectionalAffectorBoundingBoxConstraints();
    static void ResetGlobalDirectionalAffectorBoundingBoxConstraints();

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

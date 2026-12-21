#pragma once

#include "Entity/Locations/Asura_ServerEntity_Node.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_Euler_3;
class Asura_Matrix_3x3;
class Asura_Quat;

// vtable: 0x0194C730
class Asura_ServerNode_OrientedNode : public Asura_ServerEntity_Node {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_ServerEntity_Node PARENT;
    Asura_ServerNode_OrientedNode(unsigned short usClassification, unsigned int uGuid);
    void SetOrientation(const Asura_Euler_3 &);
    void SetOrientation(const Asura_Quat &);
    void SetOrientation(const Asura_Matrix_3x3 &);
    void GetOrientation(Asura_Euler_3 &) const;
    // match: 0x00DDA440
    void GetOrientation(Asura_Quat &xOri) const { m_xOrientCQF.ToQuat(xOri); }
    void GetOrientation(Asura_Matrix_3x3 &xOri) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void RenderDebugInfo();
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
protected:
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
private:
    /* 0x004C */ Asura_Comp_Quat_Fast m_xOrientCQF;
public:
};




// match: 0x00B3FD00
inline void Asura_ServerNode_OrientedNode::GetOrientation(Asura_Matrix_3x3 &xOri) const { Asura_Quat xOriQ; m_xOrientCQF.ToQuat(xOriQ); xOriQ.ToMatrix(xOri); }

#pragma once

class Asura_DebugLineRender_LineSet;
class Asura_Quat;
class Asura_OBB;
class Asura_Frustum;

class Asura_DebugLineRender {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static Asura_DebugLineRender_LineSet *CreateOneShotLineSet(const unsigned int);
    static Asura_DebugLineRender_LineSet *CreateTimedLineSet(const unsigned int, const float, const float);
    static bool DestroyLineSet(Asura_DebugLineRender_LineSet *);
    static void Update();
    static void Render();
    static unsigned int AddLine(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int);
    static unsigned int AddLine(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int);
    static unsigned int AddArrow(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int, const float, const float);
    static unsigned int AddArrow(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const float, const float);
    static unsigned int AddCross(const Asura_Vector_3 &, const unsigned int, const float);
    static unsigned int AddCylinder(const Asura_Vector_3 &, const Asura_Quat &, const float, const float, const unsigned int, const unsigned int);
    static unsigned int AddOBB(const Asura_OBB &, const unsigned int);
    static unsigned int AddSphere(const Asura_Vector_3 &, const float, const unsigned int, const unsigned int, const unsigned int);
    static unsigned int AddAxis(const Asura_Vector_3 &, const Asura_Quat &, const float, const float);
    static unsigned int AddAxis(const Asura_AVector3 &, const Asura_AMatrix3x3 &, const float, const float);
    static unsigned int AddAxis(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const float, const float);
    static unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    static unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    static unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    static unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
private:
    static Asura_DebugLineRender_LineSet *s_pxFirstLineSet;
    static Asura_DebugLineRender_LineSet *s_pxOneShotLineSet;
    Asura_DebugLineRender(const Asura_DebugLineRender &);
    Asura_DebugLineRender();
    ~Asura_DebugLineRender();
    Asura_DebugLineRender &operator=(const Asura_DebugLineRender &);
};

class Asura_DebugLineRender_SingleLine;

class Asura_DebugLineRender_LineSet {
    Asura_DebugLineRender_LineSet(const Asura_DebugLineRender_LineSet &);
    Asura_DebugLineRender_LineSet();
public:
    Asura_DebugLineRender_LineSet(const unsigned int);
    virtual ~Asura_DebugLineRender_LineSet();
    virtual void Reset();
    virtual void Update(const float) = 0;
protected:
    void Render(const float);
public:
    virtual void Render() = 0;
    unsigned int AddLine(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int);
    unsigned int AddLine(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int);
    unsigned int AddArrow(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int, const float, const float);
    unsigned int AddArrow(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const float, const float);
    unsigned int AddCross(const Asura_Vector_3 &, const unsigned int, const float);
    unsigned int AddCylinder(const Asura_Vector_3 &, const Asura_Quat &, const float, const float, const unsigned int, const unsigned int);
    unsigned int AddOBB(const Asura_OBB &, const unsigned int);
    unsigned int AddSphere(const Asura_Vector_3 &, const float, const unsigned int, const unsigned int, const unsigned int);
    unsigned int AddAxis(const Asura_Vector_3 &, const Asura_Quat &, const float, const float);
    unsigned int AddAxis(const Asura_AVector3 &, const Asura_AMatrix3x3 &, const float, const float);
    unsigned int AddAxis(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const float, const float);
    unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    virtual bool IsFinished() const = 0;
    void SetNextLineSet(Asura_DebugLineRender_LineSet *);
    const Asura_DebugLineRender_LineSet *GetNextLineSet() const;
    Asura_DebugLineRender_LineSet *GetNextLineSet();
private:
    unsigned int m_uNumLines;
    unsigned int m_uMaxLines;
    Asura_DebugLineRender_SingleLine *m_pxSingleLines;
    Asura_DebugLineRender_LineSet *m_pxNextLineSet;
    Asura_DebugLineRender_LineSet &operator=(const Asura_DebugLineRender_LineSet &);
};














































































// match: 0x013A9FE0
inline unsigned int Asura_DebugLineRender_LineSet::AddBoundingBox(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB)
{
    Asura_Matrix_3x3 xOrientationMatrix;

    xOrientation.ToMatrix(xOrientationMatrix);
    return AddBoundingBox(xBB, xPosition, xOrientationMatrix, uARGB);
}

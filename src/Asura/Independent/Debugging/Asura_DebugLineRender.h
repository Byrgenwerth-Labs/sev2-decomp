#pragma once

#include "Core/Asura_Maths.h"

class Asura_DebugLineRender_LineSet;
class Asura_Frustum;

class Asura_DebugLineRender_SingleLine {
public:













































    // match: 0x00D538D0
    // Asura_DebugLineRender_SingleLine::Asura_DebugLineRender_SingleLine
    Asura_DebugLineRender_SingleLine() {}

    // match: 0x00D53BD0
    // Asura_DebugLineRender_SingleLine::Asura_DebugLineRender_SingleLine
    Asura_DebugLineRender_SingleLine(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB)
        : m_xStart(xStart), m_xEnd(xEnd), m_uARGB(uARGB)
    {
    }

    // match: 0x00D53E30
    // Asura_DebugLineRender_SingleLine::Asura_DebugLineRender_SingleLine
    Asura_DebugLineRender_SingleLine(const Asura_AVector3 &xStart, const Asura_AVector3 &xEnd, const unsigned int uARGB)
        : m_xStart(xStart), m_xEnd(xEnd), m_uARGB(uARGB)
    {
    }

    Asura_DebugLineRender_SingleLine(const Asura_DebugLineRender_SingleLine &);




    // match: 0x00D53C50
    // Asura_DebugLineRender_SingleLine::operator=
    Asura_DebugLineRender_SingleLine &operator=(const Asura_DebugLineRender_SingleLine &xOther)
    {
        m_xStart = xOther.m_xStart;
        m_xEnd = xOther.m_xEnd;
        m_uARGB = xOther.m_uARGB;
        return *this;
    }

    void Render(const float) const;
    const Asura_Vector_3 &GetStart() const;
    const Asura_Vector_3 &GetEnd() const;
    unsigned int GetARGB() const;

private:
    Asura_Vector_3 m_xStart;
    Asura_Vector_3 m_xEnd;
    unsigned int m_uARGB;
};

// vtable: 0x019403A0
class Asura_DebugLineRender_LineSet {
public:
    Asura_DebugLineRender_LineSet(const unsigned int);
private:
    Asura_DebugLineRender_LineSet();
    Asura_DebugLineRender_LineSet(const Asura_DebugLineRender_LineSet &);
public:
    virtual ~Asura_DebugLineRender_LineSet();









    // match: 0x00D53930
    // Asura_DebugLineRender_LineSet::Reset
    virtual void Reset() { m_uNumLines = 0; }
    virtual void Update(const float) = 0;
    virtual void Render() = 0;
protected:
    void Render(const float);
public:
    unsigned int AddLine(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int);
    unsigned int AddLine(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int);
    unsigned int AddArrow(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const float, const float);
    unsigned int AddArrow(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int, const float, const float);
    unsigned int AddCross(const Asura_Vector_3 &, const unsigned int, const float);
    unsigned int AddCylinder(const Asura_Vector_3 &, const Asura_Quat &, const float, const float, const unsigned int, const unsigned int);
    unsigned int AddOBB(const Asura_OBB &, const unsigned int);
    unsigned int AddSphere(const Asura_Vector_3 &, const float, const unsigned int, const unsigned int, const unsigned int);
    unsigned int AddAxis(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const float, const float);
    unsigned int AddAxis(const Asura_AVector3 &, const Asura_AMatrix3x3 &, const float, const float);
    unsigned int AddAxis(const Asura_Vector_3 &, const Asura_Quat &, const float, const float);
    unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
























    // match: 0x013A9FE0
    unsigned int AddBoundingBox(const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB) {
        Asura_Matrix_3x3 xOrientationMatrix;

        xOrientation.ToMatrix(xOrientationMatrix);
        return AddBoundingBox(xBB, xPosition, xOrientationMatrix, uARGB);
    }
    unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int);
    unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    virtual bool IsFinished() const = 0;
    void SetNextLineSet(Asura_DebugLineRender_LineSet *);
    Asura_DebugLineRender_LineSet *GetNextLineSet();
    const Asura_DebugLineRender_LineSet *GetNextLineSet() const;
private:
    unsigned int m_uNumLines;
    unsigned int m_uMaxLines;
    Asura_DebugLineRender_SingleLine *m_pxSingleLines;
    Asura_DebugLineRender_LineSet *m_pxNextLineSet;
    Asura_DebugLineRender_LineSet &operator=(const Asura_DebugLineRender_LineSet &);
};

// vtable: 0x01A0E2D4
class Asura_DebugLineRender_OneShotLineSet : public Asura_DebugLineRender_LineSet {
public:
    // match: 0x017A3960
    Asura_DebugLineRender_OneShotLineSet(const unsigned int uMaxLines) : Asura_DebugLineRender_LineSet(uMaxLines) {}
private:
    Asura_DebugLineRender_OneShotLineSet();
    Asura_DebugLineRender_OneShotLineSet(const Asura_DebugLineRender_OneShotLineSet &);
public:
    virtual void Update(const float);
    virtual void Render();
    // match: 0x017A39D0
    virtual bool IsFinished() const { return false; }
    typedef Asura_DebugLineRender_LineSet PARENT;
private:
    Asura_DebugLineRender_OneShotLineSet &operator=(const Asura_DebugLineRender_OneShotLineSet &);
};

class Asura_DebugLineRender_TimedLineSet : public Asura_DebugLineRender_LineSet {
public:
    Asura_DebugLineRender_TimedLineSet(const unsigned int, const float, const float);
private:
    Asura_DebugLineRender_TimedLineSet();
    Asura_DebugLineRender_TimedLineSet(const Asura_DebugLineRender_TimedLineSet &);
public:
    virtual void Update(const float);
    virtual void Render();
    virtual void Reset();
    virtual bool IsFinished() const;
    typedef Asura_DebugLineRender_LineSet PARENT;
private:
    float m_fTimeLeft;
    float m_fFadeTimeLeft;
    float m_fFadeDuration;
    Asura_DebugLineRender_TimedLineSet &operator=(const Asura_DebugLineRender_TimedLineSet &);
};
class Asura_DebugLineRender {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    // match: 0x00EB9900
    static Asura_DebugLineRender_LineSet *CreateOneShotLineSet(const unsigned int) { return NULL; }
    // match: 0x0146EE10
    static Asura_DebugLineRender_LineSet *CreateTimedLineSet(const unsigned int uMaxLines, const float fDuration, const float fFadeDuration) { return NULL; }
    static bool DestroyLineSet(Asura_DebugLineRender_LineSet *);
    static void Update();
    static void Render();

    static unsigned int AddArrow(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int, const float, const float);
    static unsigned int AddAxis(const Asura_AVector3 &, const Asura_AMatrix3x3 &, const float, const float);

    static unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);





































































































































































    // match: 0x00B40DB0
    static unsigned int AddLine(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int) {
        return 0;
    }

    // match: 0x00BCF1F0
    static unsigned int AddLine(const Asura_AVector3 &, const Asura_AVector3 &, const unsigned int) {
        return 0;
    }


    // match: 0x00B40DE0
    static unsigned int AddArrow(const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const float, const float) {
        return 0;
    }






    // match: 0x00B67DD0
    static unsigned int AddCross(const Asura_Vector_3 &, const unsigned int, const float) {
        return 0;
    }

    // match: 0x00B68030
    static unsigned int AddCylinder(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fRadius, const float fHeight, const unsigned int uARGB, const unsigned int uNumSegments) {
        return 0;
    }



    // match: 0x01470290
    static unsigned int AddOBB(const Asura_OBB &xOBB, const unsigned int uARGB) { return 0; }






    // match: 0x00B406F0
    static unsigned int AddSphere(const Asura_Vector_3 &, const float, const unsigned int, const unsigned int, const unsigned int) {
        return 0;
    }


    // match: 0x00E19240
    static unsigned int AddAxis(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const float fSize, const float fAlpha) {
        return 0;
    }






    // match: 0x01022A60
    static unsigned int AddBoundingBox(const Asura_Bounding_Box &, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const unsigned int) {
        return 0;
    }
    static unsigned int AddFrustum(const Asura_Frustum &, const Asura_Vector_3 &, const Asura_Quat &, const unsigned int);
    // match: 0x016814E0
    static unsigned int AddFrustum(const Asura_Frustum &xFrustum, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uARGB) {
        return 0;
    }


    // match: 0x00DDA720
    static unsigned int AddAxis(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fSize, const float fAlpha) {
        return 0;
    }
private:
    static Asura_DebugLineRender_LineSet *s_pxFirstLineSet;
    static Asura_DebugLineRender_LineSet *s_pxOneShotLineSet;
    Asura_DebugLineRender(const Asura_DebugLineRender &);
    Asura_DebugLineRender();
    ~Asura_DebugLineRender();
    Asura_DebugLineRender &operator=(const Asura_DebugLineRender &);
};

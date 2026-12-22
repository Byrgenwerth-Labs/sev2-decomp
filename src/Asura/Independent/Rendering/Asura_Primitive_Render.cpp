#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Colour.h"
#include "Rendering/Asura_Frustum.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_StringBuffer.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_DebugOverlay_Alphabet.h"
#include "Debugging/Asura_DebugText.h"
#include "Camera/Asura_Camera.h"

namespace Asura_Primitive_Render_Data {

enum ASURA_DO_COMMAND {
    ASURA_DO_SPHERE,
    ASURA_DO_LINE,
    ASURA_DO_ARROW,
    ASURA_DO_CROSS,
    ASURA_DO_OBB,
    ASURA_DO_AXIS,
    ASURA_DO_BOUNDING_BOX,
    ASURA_DO_ELLIPSOID,
    ASURA_DO_FRUSTUM,
    ASURA_DO_CYLINDER,
    ASURA_DO_CAPSULE,
    ASURA_DO_CONSOLE_STRING,
    ASURA_DO_DEBUG_STRING,
    ASURA_DO_FONT_STRING,
    ASURA_DO_RECTANGLE,
    ASURA_DO_QUAD,
    ASURA_DO_NUM_PRIMS
};

// data: 0x01A2FEF0
static unsigned int s_auPrimMemSize[ASURA_DO_NUM_PRIMS] = {
    40, 40, 48, 32, 56, 48, 68, 64, 60, 56, 56, 16, 28, 40, 40, 64
};

// data: 0x01BD1E7C
static unsigned int s_uDefaultConsoleColour;
// data: 0x01BD1E80
static unsigned char *s_pucStaticListStart;
// data: 0x01BD1E84
static unsigned char *s_pucStaticListEnd;
// data: 0x01BD1E88
static unsigned char *s_pucStaticListNext;
// data: 0x01BD1E8C
static unsigned char *s_pucListStart;
// data: 0x01BD1E90
static unsigned char *s_pucListEnd;
// data: 0x01BD1E94
static unsigned char *s_pucListNext;
// data: 0x01BD1E98
static unsigned int s_uBufferUsedLastFrame;
// data: 0x01BD1E9C
static unsigned int s_uPeakBufferUsed;

























































// data: 0x01BD1F58
static Asura_Vector_2 s_xConsoleStartPos(0.05f, 0.21f);
// data: 0x01BD1F60
static Asura_Vector_2 s_xConsoleLineSize(0.0f, 0.025f);
// data: 0x01BD1F68
static Asura_Vector_2 s_xConsoleCurrentPos(0.0f, 0.0f);


bool Initialise(const int iMemorySize);
bool Shutdown();
void ResetCommandList();
void Reset();
void RenderCommandList(unsigned char *const pucListEnd, const bool bDrawIgnoreZBuffer);
void Update();
void Render();
bool RenderSphere(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderFlatLine(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderArrow(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderCross(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderOBB(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderAxis(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderEllipsoid(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderCylinder(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderCapsule(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderRectangle(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderQuad(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderConsoleString(const unsigned int uNumBytes);
bool RenderDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes);
bool RenderFontString(const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes);
void RenderStringScreenInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_2 &xPos);
void RenderStringWorldInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_3 &xPos);
void RenderStringInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const char *const szString, const unsigned int uARGB);
void RenderLineStripInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const float *const pfCoords, const unsigned int uNumPoints, const unsigned int uARGB);
bool CanAdd(ASURA_DO_COMMAND eCommand, bool bAddToStaticData);
bool CanAdd(unsigned int uNumBytes, bool bAddToStaticData);
bool AddData(const void *const pData, const unsigned int uNumBytes, bool bAddToStaticData);
bool AddFloat(const float fValue, bool bAddToStaticData);
bool AddUint(const unsigned int uValue, bool bAddToStaticData);
bool AddHandle(const int iValue, bool bAddToStaticData);
bool AddBool(const bool bValue, bool bAddToStaticData);
bool AddVector(const Asura_Vector_3 &xVector, bool bAddToStaticData);
bool AddQuat(const Asura_Quat &xQuat, bool bAddToStaticData);
bool AddRGBA(const Asura_RGBA &xColour, bool bAddToStaticData);
bool AddARGB(const unsigned int uARGB, bool bAddToStaticData);
bool AddString(const char *const szString, const unsigned int uNumBytes, bool bAddToStaticData);
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer, float fTime, bool bAddToStaticData);
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes, float fTime, bool bAddToStaticData);
bool ReadData(void *const pData, const unsigned int uNumBytes, bool bReadFromStaticData);
bool ReadFloat(float &fValue, bool bReadFromStaticData);
bool ReadUint(unsigned int &uValue, bool bReadFromStaticData);
bool ReadHandle(int &iValue, bool bReadFromStaticData);
bool ReadBool(bool &bValue, bool bReadFromStaticData);
bool ReadVector(Asura_Vector_3 &xVector, bool bReadFromStaticData);
bool ReadQuat(Asura_Quat &xQuat, bool bReadFromStaticData);
bool ReadRGBA(Asura_RGBA &xColour, bool bReadFromStaticData);
bool ReadARGB(unsigned int &uARGB, bool bReadFromStaticData);
bool ReadString(const char *&szString, const unsigned int uNumBytes, bool bReadFromStaticData);
bool ReadHeader(unsigned int &uNumBytes, ASURA_DO_COMMAND &eCommand, bool &bWorldSpace, bool &bIgnoreZBuffer, float &fEndTime, bool bReadFromStaticData);



















// match: 0x0115CE20
bool Initialise(const int iMemorySize)
{
    s_pucListEnd = NULL;
    s_pucListNext = NULL;
    s_uBufferUsedLastFrame = 0;
    s_uPeakBufferUsed = 0;
    s_pucListStart = new unsigned char[iMemorySize];
    if (!s_pucListStart) {

        return false;
    }
    s_pucStaticListStart = new unsigned char[256 * 1024];
    if (!s_pucStaticListStart) {

        delete[] s_pucListStart;
        s_pucListStart = NULL;
        return false;
    }
    s_pucListEnd = s_pucListStart + iMemorySize;
    s_pucListNext = s_pucListStart;
    s_pucStaticListEnd = s_pucStaticListStart + 256 * 1024;
    s_pucStaticListNext = s_pucStaticListStart;

    Asura_RGBA xDefaultConsoleColour(150.0f / 255.0f, 1.0f, 180.0f / 255.0f, 1.0f);
    s_uDefaultConsoleColour = xDefaultConsoleColour.ToUIntARGB(false);

    return true;
}

// match: 0x0115D0B0
bool Shutdown()
{
    delete[] s_pucListStart;
    delete[] s_pucStaticListStart;
    s_pucListStart = NULL;
    s_pucListEnd = NULL;
    s_pucListNext = NULL;
    s_pucStaticListStart = NULL;
    s_pucStaticListEnd = NULL;
    s_pucStaticListNext = NULL;
    return true;
}
// match: 0x0115D180
void ResetCommandList()
{

    s_uBufferUsedLastFrame = s_pucListNext - s_pucListStart;
    s_uPeakBufferUsed = Asura_Maths::Max(s_uBufferUsedLastFrame, s_uPeakBufferUsed);

    s_pucListNext = s_pucListStart;
    s_xConsoleCurrentPos = s_xConsoleStartPos;
}

// match: 0x0115D220
void Reset()
{
    ResetCommandList();
}
// match: 0x0115D270
void RenderCommandList(unsigned char *const pucListEnd, const bool bDrawIgnoreZBuffer)
{
    while (s_pucListNext < pucListEnd) {
        unsigned int uNumBytes;
        ASURA_DO_COMMAND eCommand;
        bool bWorldSpace;
        bool bIgnoreZBuffer;
        float fEndTime;


        if (!ReadHeader(uNumBytes, eCommand, bWorldSpace, bIgnoreZBuffer, fEndTime, false)) {

            ASURA_ASSERT(false, "RenderCommandList ReadHeader failed");
            return;
        }

        if (bDrawIgnoreZBuffer != bIgnoreZBuffer) {


            s_pucListNext += uNumBytes - 12;
            continue;
        }
        bool bOK = false;

        switch (eCommand) {


        case ASURA_DO_SPHERE: {
            bOK = RenderSphere(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_LINE: {
            bOK = RenderFlatLine(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_ARROW: {
            bOK = RenderArrow(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_CROSS: {
            bOK = RenderCross(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_OBB: {
            bOK = RenderOBB(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_AXIS: {
            bOK = RenderAxis(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_BOUNDING_BOX: {
            bOK = RenderBoundingBox(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_ELLIPSOID: {
            bOK = RenderEllipsoid(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_FRUSTUM: {
            bOK = RenderFrustum(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_CYLINDER: {
            bOK = RenderCylinder(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_CAPSULE: {
            bOK = RenderCapsule(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_CONSOLE_STRING: {
            bOK = RenderConsoleString(uNumBytes);
            break;
        }

        case ASURA_DO_DEBUG_STRING: {
            bOK = RenderDebugString(bWorldSpace, bIgnoreZBuffer, uNumBytes);
            break;
        }

        case ASURA_DO_FONT_STRING: {
            bOK = RenderFontString(bWorldSpace, bIgnoreZBuffer, uNumBytes);
            break;
        }

        case ASURA_DO_RECTANGLE: {
            bOK = RenderRectangle(bWorldSpace, bIgnoreZBuffer);
            break;
        }

        case ASURA_DO_QUAD: {
            bOK = RenderQuad(bWorldSpace, bIgnoreZBuffer);
            break;
        }





















































        default: {
            ASURA_ASSERTF(false, "RenderCommandList unknown eCommand %d\n", eCommand);
            break;
        }
        }
        if (!bOK) {


            s_pucListNext = pucListEnd;
        }
    }
}
// match: 0x0115D760
void Update()
{


    unsigned char *pucEnd = s_pucStaticListNext;

    s_pucStaticListNext = s_pucStaticListStart;

    while (s_pucStaticListNext < pucEnd) {
        unsigned int uNumBytes;
        ASURA_DO_COMMAND eCommand;
        bool bWorkspace;
        bool bIgnoreZBuffer;
        float fEndTime;




        unsigned char *pucPrevPos = s_pucStaticListNext;

        if (!ReadHeader(uNumBytes, eCommand, bWorkspace, bIgnoreZBuffer, fEndTime, true)) {

            ASURA_ASSERT(false, "ReadHeader failed reading command size");
            return;
        }

        s_pucStaticListNext = pucPrevPos;

        if (Asura_Timers::GetLocalScaledTime() > fEndTime) {



            unsigned int uBytesToShift = pucEnd - (s_pucStaticListNext + uNumBytes);

            if (uBytesToShift) {

                Asura_Mem::Move(s_pucStaticListNext, s_pucStaticListNext + uNumBytes, uBytesToShift);
            }

            pucEnd -= uNumBytes;

        } else {



            if (!AddData(s_pucStaticListNext, uNumBytes, false)) {

                ASURA_ASSERT(false, "AddData failed copying data from static command list to main command list");
            }

            s_pucStaticListNext += uNumBytes;
        }
    }
}





// match: 0x0115DA20
void Render()
{
    s_xConsoleCurrentPos = s_xConsoleStartPos;


    const float fFontHeight = Asura_Primitive_Render::GetUseVectorFont() ? Asura_Primitive_Render::GetVectorFontWidth() / Asura_Primitive_Render::GetVectorFontWHRatio() : Asura_Primitive_Render::GetDebugFontHeight();
    s_xConsoleLineSize.y = fFontHeight / static_cast<float>(Asura_Viewport::GetHeight());

    Asura_Vector_2 xConsoleStartPos(s_xConsoleCurrentPos);

    unsigned char *pucListEnd = s_pucListNext;




    s_xConsoleCurrentPos = xConsoleStartPos;
    s_pucListNext = s_pucListStart;

    Asura_Render::CurrentStates.RequestZBufferEnabled(true);
    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(true);
    RenderCommandList(pucListEnd, false);


    s_xConsoleCurrentPos = xConsoleStartPos;
    s_pucListNext = s_pucListStart;

    Asura_Render::CurrentStates.RequestZBufferEnabled(false);
    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(false);
    RenderCommandList(pucListEnd, true);


    Asura_Render::CurrentStates.RequestZBufferEnabled(true);
    Asura_Render::CurrentStates.RequestZBufferWriteEnabled(true);
}



// match: 0x0115DCD0
bool RenderSphere(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xCentre;
    if (!ReadVector(xCentre, false)) {

        ASURA_ASSERT(false, "RenderSphere failed to read centre vector");
        return false;
    }
    float fRadius;
    if (!ReadFloat(fRadius, false)) {

        ASURA_ASSERT(false, "RenderSphere failed to read radius value");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderSphere failed to read ARGB value");
        return false;
    }
    unsigned int uNumSegments;
    if (!ReadUint(uNumSegments, false)) {

        ASURA_ASSERT(false, "RenderSphere failed to read num segments value");
        return false;
    }
    unsigned int uNumSlices;
    if (!ReadUint(uNumSlices, false)) {

        ASURA_ASSERT(false, "RenderSphere failed to read num slices value");
        return false;
    }
    if (!uNumSegments || (!uNumSlices && bWorldSpace)) {

        return true;
    }

    if (!bWorldSpace) {

        Asura_Vector_2 xLastVertex;
        for (unsigned int uSegment = 0; uSegment <= uNumSegments; ++uSegment) {

            const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;

            const float fY = Asura_Maths::Cosine(xAngle) * fRadius + xCentre.y;
            const float fX = Asura_Maths::Sine(xAngle) * fRadius + xCentre.x;

            Asura_Vector_2 xThisVertex(fX, fY);

            if (uSegment > 0) {

                Asura_Render::Render2DLine(xLastVertex, xThisVertex, uARGB);
            }
            xLastVertex = xThisVertex;
        }

    } else {



        for (unsigned int uSlice = 1; uSlice < uNumSlices; ++uSlice) {

            const float xSliceAngle = uSlice * Asura_Maths::Deg180 / uNumSlices;
            const float fSliceRadius = Asura_Maths::Sine(xSliceAngle) * fRadius;
            const float fY = Asura_Maths::Cosine(xSliceAngle) * fRadius + xCentre.y;

            Asura_Vector_3 xLastVertex;
            for (unsigned int uSegment = 0; uSegment <= uNumSegments; ++uSegment) {

                const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;
                const float fX = Asura_Maths::Sine(xAngle) * fSliceRadius + xCentre.x;
                const float fZ = Asura_Maths::Cosine(xAngle) * fSliceRadius + xCentre.z;
                Asura_Vector_3 xThisVertex(fX, fY, fZ);

                if (uSegment > 0) {

                    Asura_Render::RenderLine(xLastVertex, xThisVertex, uARGB);
                }
                xLastVertex = xThisVertex;
            }
        }


        for (unsigned int uSegment = 0; uSegment < uNumSegments; ++uSegment) {

            Asura_Vector_3 xLastVertex;
            for (unsigned int uSlice = 0; uSlice <= uNumSlices; ++uSlice) {

                const float xSliceAngle = uSlice * Asura_Maths::Deg180 / uNumSlices;
                const float fSliceRadius = Asura_Maths::Sine(xSliceAngle) * fRadius;
                const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;

                const float fX = Asura_Maths::Sine(xAngle) * fSliceRadius + xCentre.x;
                const float fY = Asura_Maths::Cosine(xSliceAngle) * fRadius + xCentre.y;
                const float fZ = Asura_Maths::Cosine(xAngle) * fSliceRadius + xCentre.z;
                Asura_Vector_3 xThisVertex(fX, fY, fZ);

                if (uSlice > 0) {

                    Asura_Render::RenderLine(xLastVertex, xThisVertex, uARGB);
                }
                xLastVertex = xThisVertex;
            }
        }
    }

    return true;
}
// match: 0x0115E790
bool RenderFlatLine(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xStart;
    if (!ReadVector(xStart, false)) {

        ASURA_ASSERT(false, "RenderLine failed to read start vector");
        return false;
    }
    Asura_Vector_3 xEnd;
    if (!ReadVector(xEnd, false)) {

        ASURA_ASSERT(false, "RenderLine failed to read end vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderLine failed to read ARGB value");
        return false;
    }
    if (bWorldSpace) {

        Asura_Render::RenderLine(xStart, xEnd, uARGB);

    } else {

        Asura_Render::Render2DLine(Asura_Vector_2(xStart.x, xStart.y), Asura_Vector_2(xEnd.x, xEnd.y), uARGB);
    }

    return true;
}

// match: 0x0115EA50
bool RenderArrow(const bool bWorldSpace, const bool bIgnoreZBuffer) {
    Asura_Vector_3 xStart;
    if (!ReadVector(xStart, false)) {

        ASURA_ASSERT(false, "RenderArrow failed to read start vector");
        return false;
    }
    Asura_Vector_3 xEnd;
    if (!ReadVector(xEnd, false)) {

        ASURA_ASSERT(false, "RenderArrow failed to read end vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderArrow failed to read ARGB value");
        return false;
    }
    float fHeadProportion;
    if (!ReadFloat(fHeadProportion, false)) {

        ASURA_ASSERT(false, "RenderArrow failed to read head proportion value");
        return false;
    }
    float fCrossSize;
    if (!ReadFloat(fCrossSize, false)) {

        ASURA_ASSERT(false, "RenderArrow failed to read cross size value");
        return false;
    }

    Asura_Vector_3 xDirection = xEnd - xStart;
    const float fLength = xDirection.Normalise();

    Asura_Vector_3 xHeadStart;
    Asura_Vector_3 xXAxis;
    Asura_Vector_3 xYAxis;


    xHeadStart.Lerp(xEnd, xStart, fHeadProportion);

    if (Asura_Maths::Abs(xDirection.GetY()) > 0.707f) {

        xXAxis = xDirection ^ Asura_Vector_3(0.0f, 0.0f, 1.0f);
        xYAxis = xXAxis ^ xDirection;

    } else {

        xXAxis = xDirection ^ Asura_Vector_3(0.0f, 1.0f, 0.0f);
        xYAxis = xXAxis ^ xDirection;
    }


    if (fCrossSize > 0.0f) {
        if (bWorldSpace) {
            Asura_Render::RenderLine(xStart - xDirection * fCrossSize, xEnd, uARGB);
            Asura_Vector_3 xXHalfCross = xXAxis * fCrossSize;
            Asura_Render::RenderLine(xStart - xXHalfCross, xStart + xXHalfCross, uARGB);
            Asura_Vector_3 xYHalfCross = xYAxis * fCrossSize;
            Asura_Render::RenderLine(xStart - xYHalfCross, xStart + xYHalfCross, uARGB);
        } else {
            Asura_Vector_2 x2DStart(xStart.x, xStart.y);
            Asura_Vector_2 x2DDir(xDirection.x, xDirection.y);
            Asura_Vector_2 x2DEnd(xEnd.x, xEnd.y);
            Asura_Render::Render2DLine(x2DStart - x2DDir * fCrossSize, x2DEnd, uARGB);
            Asura_Vector_2 xXHalfCross = Asura_Vector_2(xXAxis.x, xXAxis.y) * fCrossSize;
            Asura_Render::Render2DLine(x2DStart - xXHalfCross, x2DStart + xXHalfCross, uARGB);
            // NOTE: the original takes the second component from xXAxis.
            Asura_Vector_2 xYHalfCross = Asura_Vector_2(xYAxis.x, xXAxis.y) * fCrossSize;
            Asura_Render::Render2DLine(x2DStart - xYHalfCross, x2DStart + xYHalfCross, uARGB);
        }
    } else {
        if (bWorldSpace) {
            Asura_Render::RenderLine(xStart, xEnd, uARGB);
        } else {
            Asura_Render::Render2DLine(Asura_Vector_2(xStart.x, xStart.y), Asura_Vector_2(xEnd.x, xEnd.y), uARGB);
        }
    }
    if (bWorldSpace) {
        const float fHeadSize = fLength * fHeadProportion;
        Asura_Vector_3 xXHalfHead = xXAxis * fHeadSize;
        Asura_Vector_3 xYHalfHead = xYAxis * fHeadSize;
        Asura_Render::RenderLine(xHeadStart + xXHalfHead, xEnd, uARGB);
        Asura_Render::RenderLine(xHeadStart - xXHalfHead, xEnd, uARGB);
        Asura_Render::RenderLine(xHeadStart + xYHalfHead, xEnd, uARGB);
        Asura_Render::RenderLine(xHeadStart - xYHalfHead, xEnd, uARGB);
    } else {
        const float fHeadSize = fLength * fHeadProportion;
        Asura_Vector_2 xXHalfHead = Asura_Vector_2(xXAxis.x, xXAxis.y) * fHeadSize;
        Asura_Vector_2 xYHalfHead = Asura_Vector_2(xYAxis.x, xYAxis.y) * fHeadSize;
        Asura_Vector_2 x2DHeadStart(xHeadStart.x, xHeadStart.y);
        Asura_Vector_2 x2DEnd(xEnd.x, xEnd.y);
        Asura_Render::Render2DLine(x2DHeadStart + xXHalfHead, x2DEnd, uARGB);
        Asura_Render::Render2DLine(x2DHeadStart - xXHalfHead, x2DEnd, uARGB);
        Asura_Render::Render2DLine(x2DHeadStart + xYHalfHead, x2DEnd, uARGB);
        Asura_Render::Render2DLine(x2DHeadStart - xYHalfHead, x2DEnd, uARGB);
    }





















    return true;
}

// match: 0x0115F8A0
bool RenderCross(const bool bWorldSpace, const bool bIgnoreZBuffer) {
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition, false)) {

        ASURA_ASSERT(false, "RenderCross failed to read position vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderCross failed to read ARGB value");
        return false;
    }
    float fSize;
    if (!ReadFloat(fSize, false)) {

        ASURA_ASSERT(false, "RenderCross failed to read size value");
        return false;
    }
    Asura_Vector_3 xXAxis(fSize, 0.0f, 0.0f);
    Asura_Vector_3 xYAxis(0.0f, fSize, 0.0f);
    Asura_Vector_3 xZAxis(0.0f, 0.0f, fSize);


    Asura_Render::RenderLine(xPosition + xXAxis, xPosition - xXAxis, uARGB);
    Asura_Render::RenderLine(xPosition + xYAxis, xPosition - xYAxis, uARGB);
    Asura_Render::RenderLine(xPosition + xZAxis, xPosition - xZAxis, uARGB);

    return true;
}
// match: 0x0115FC50
bool RenderOBB(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xCentre;
    if (!ReadVector(xCentre, false)) {

        ASURA_ASSERT(false, "RenderOBB failed to read centre vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderOBB failed to read orient quaternion");
        return false;
    }
    Asura_Vector_3 xHalfExtents;
    if (!ReadVector(xHalfExtents, false)) {

        ASURA_ASSERT(false, "RenderOBB failed to read half extents vector");
        return false;
    }

    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderOBB failed to read ARGB value");
        return false;
    }

    const float fX = xHalfExtents.x;
    const float fY = xHalfExtents.y;
    const float fZ = xHalfExtents.z;
    Asura_AMatrix3x3 xOrientation;
    xQuat.ToMatrix(xOrientation);
    Asura_AVector3 xCentreA(xCentre);

    Asura_AVector3 axVertices[8];


    for (unsigned int u = 0; u < 8; ++u) {

        Asura_AVector3 xVertex((u & 1) == 0 ? fX : -fX, (u & 2) == 0 ? fY : -fY, (u & 4) == 0 ? fZ : -fZ);
        axVertices[u] = xVertex * xOrientation + xCentreA;
    }


    Asura_Render::RenderLine(axVertices[0], axVertices[1], uARGB);
    Asura_Render::RenderLine(axVertices[1], axVertices[3], uARGB);
    Asura_Render::RenderLine(axVertices[3], axVertices[2], uARGB);
    Asura_Render::RenderLine(axVertices[2], axVertices[0], uARGB);

    Asura_Render::RenderLine(axVertices[4], axVertices[5], uARGB);
    Asura_Render::RenderLine(axVertices[5], axVertices[7], uARGB);
    Asura_Render::RenderLine(axVertices[7], axVertices[6], uARGB);
    Asura_Render::RenderLine(axVertices[6], axVertices[4], uARGB);

    Asura_Render::RenderLine(axVertices[0], axVertices[4], uARGB);
    Asura_Render::RenderLine(axVertices[1], axVertices[5], uARGB);
    Asura_Render::RenderLine(axVertices[2], axVertices[6], uARGB);
    Asura_Render::RenderLine(axVertices[3], axVertices[7], uARGB);

    return true;
}
// match: 0x01160430
bool RenderAxis(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition, false)) {

        ASURA_ASSERT(false, "RenderAxis failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderAxis failed to read orient quaternion");
        return false;
    }
    float fSize;
    if (!ReadFloat(fSize, false)) {

        ASURA_ASSERT(false, "RenderAxis failed to read size value");
        return false;
    }
    float fAlpha;
    if (!ReadFloat(fAlpha, false)) {

        ASURA_ASSERT(false, "RenderAxis failed to read alpha value");
        return false;
    }
    Asura_Matrix_3x3 xOrient;
    xQuat.ToMatrix(xOrient);
    Asura_Render::RenderAxes(xPosition, xOrient, fSize, fAlpha);

    return true;
}
// match: 0x01160770
bool RenderBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xMin;
    if (!ReadVector(xMin, false)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read min vector");
        return false;
    }
    Asura_Vector_3 xMax;
    if (!ReadVector(xMax, false)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read max vector");
        return false;
    }
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition, false)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read orient quaternion");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read ARGB value");
        return false;
    }


    const unsigned short ausIndices[24] = {
        0, 2, 2, 3, 3, 1, 1, 0,
        0, 4, 2, 6, 3, 7, 1, 5,
        4, 6, 6, 7, 7, 5, 5, 4
    };

    Asura_Vector_3 axVertices[8];

    Asura_Bounding_Box xBB;
    xBB.MinX = xMin.x;
    xBB.MinY = xMin.y;
    xBB.MinZ = xMin.z;
    xBB.MaxX = xMax.x;
    xBB.MaxY = xMax.y;
    xBB.MaxZ = xMax.z;

    Asura_Matrix_3x3 xOrientation;
    xQuat.ToMatrix(xOrientation);


    for (unsigned int u = 0; u < 8; ++u) {

        axVertices[u][0] = (u & 1) == 0 ? xBB.MinX : xBB.MaxX;
        axVertices[u][1] = (u & 2) == 0 ? xBB.MinY : xBB.MaxY;
        axVertices[u][2] = (u & 4) == 0 ? xBB.MinZ : xBB.MaxZ;

        axVertices[u] = axVertices[u] * xOrientation + xPosition;
    }


    for (unsigned int u = 0; u < 24; u += 2) {

        const Asura_Vector_3 &xStart = axVertices[ausIndices[u]];
        const Asura_Vector_3 &xEnd = axVertices[ausIndices[u + 1]];

        Asura_Render::RenderLine(xStart, xEnd, uARGB);
    }

    return true;
}
// match: 0x01160FB0
bool RenderEllipsoid(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xCentre;
    if (!ReadVector(xCentre, false)) {

        ASURA_ASSERT(false, "RenderEllipsoid failed to read centre vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderEllipsoid failed to read orient quaternion");
        return false;
    }
    Asura_Vector_3 xRadii;
    if (!ReadVector(xRadii, false)) {

        ASURA_ASSERT(false, "RenderEllipsoid failed to read radii vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderEllipsoid failed to read ARGB value");
        return false;
    }
    unsigned int uNumSegments;
    if (!ReadUint(uNumSegments, false)) {

        ASURA_ASSERT(false, "RenderEllipsoid failed to read num segments value");
        return false;
    }
    unsigned int uNumSlices;
    if (!ReadUint(uNumSlices, false)) {

        ASURA_ASSERT(false, "RenderEllipsoid failed to read num slices value");
        return false;
    }
    if (!uNumSegments || (!uNumSlices && bWorldSpace)) {

        return true;
    }

    // RULE-EXCEPTION: R17, lines 1037 and 1041 branch around an unconditional jump to the final return.
    if (!bWorldSpace) {


    } else {



        for (unsigned int uSlice = 1; uSlice < uNumSlices; ++uSlice) {

            const float xSliceAngle = uSlice * Asura_Maths::Deg180 / uNumSlices;
            const float fY = xRadii.GetY() * Asura_Maths::Cosine(xSliceAngle);

            Asura_Vector_3 xLastVertex;
            for (unsigned int uSegment = 0; uSegment <= uNumSegments; ++uSegment) {

                const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;
                const float fSliceRadiusX = xRadii.GetX() * Asura_Maths::Sine(xSliceAngle);
                const float fSliceRadiusZ = xRadii.GetZ() * Asura_Maths::Sine(xSliceAngle);
                const float fX = Asura_Maths::Sine(xAngle) * fSliceRadiusX;
                const float fZ = Asura_Maths::Cosine(xAngle) * fSliceRadiusZ;
                Asura_Vector_3 xThisVertex(fX, fY, fZ);
                xThisVertex = xQuat.RotateVector(xThisVertex);
                xThisVertex += xCentre;

                if (uSegment > 0) {

                    Asura_Render::RenderLine(xLastVertex, xThisVertex, uARGB);
                }
                xLastVertex = xThisVertex;
            }
        }


        for (unsigned int uSegment = 0; uSegment < uNumSegments; ++uSegment) {

            Asura_Vector_3 xLastVertex;
            for (unsigned int uSlice = 0; uSlice <= uNumSlices; ++uSlice) {

                const float xSliceAngle = uSlice * Asura_Maths::Deg180 / uNumSlices;
                const float fSliceRadiusX = xRadii.GetX() * Asura_Maths::Sine(xSliceAngle);
                const float fSliceRadiusZ = xRadii.GetZ() * Asura_Maths::Sine(xSliceAngle);
                const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;

                const float fX = Asura_Maths::Sine(xAngle) * fSliceRadiusX;
                const float fY = xRadii.GetY() * Asura_Maths::Cosine(xSliceAngle);
                const float fZ = Asura_Maths::Cosine(xAngle) * fSliceRadiusZ;
                Asura_Vector_3 xThisVertex(fX, fY, fZ);
                xThisVertex = xQuat.RotateVector(xThisVertex);
                xThisVertex += xCentre;

                if (uSlice > 0) {

                    Asura_Render::RenderLine(xLastVertex, xThisVertex, uARGB);
                }
                xLastVertex = xThisVertex;
            }
        }
    }

    return true;
}
// match: 0x01161A00
bool RenderFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    float fNearPlane;
    if (!ReadFloat(fNearPlane, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read near plane value");
        return false;
    }
    float fFarPlane;
    if (!ReadFloat(fFarPlane, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read far plane value");
        return false;
    }
    float fTanHorizontalFOV;
    if (!ReadFloat(fTanHorizontalFOV, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read tan horizontal FOV");
        return false;
    }
    float fTanVerticalFOV;
    if (!ReadFloat(fTanVerticalFOV, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read tan vertical FOV");
        return false;
    }
    Asura_Frustum xFrustum;
    xFrustum.SetForFOV(fNearPlane, fFarPlane, fTanHorizontalFOV, fTanVerticalFOV);

    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read orient quaternion");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read ARGB value");
        return false;
    }

    Asura_Vector_3 axVertices[Asura_Frustum::MAX_VERTICES];


    xFrustum.GenerateVertices(axVertices, xPosition, xQuat);


    Asura_Render::RenderLine(axVertices[Asura_Frustum::TOP_LEFT_NEAR], axVertices[Asura_Frustum::TOP_RIGHT_NEAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::TOP_RIGHT_NEAR], axVertices[Asura_Frustum::BOTTOM_RIGHT_NEAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::BOTTOM_RIGHT_NEAR], axVertices[Asura_Frustum::BOTTOM_LEFT_NEAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::BOTTOM_LEFT_NEAR], axVertices[Asura_Frustum::TOP_LEFT_NEAR], uARGB);

    Asura_Render::RenderLine(axVertices[Asura_Frustum::TOP_LEFT_FAR], axVertices[Asura_Frustum::TOP_RIGHT_FAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::TOP_RIGHT_FAR], axVertices[Asura_Frustum::BOTTOM_RIGHT_FAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::BOTTOM_RIGHT_FAR], axVertices[Asura_Frustum::BOTTOM_LEFT_FAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::BOTTOM_LEFT_FAR], axVertices[Asura_Frustum::TOP_LEFT_FAR], uARGB);

    Asura_Render::RenderLine(axVertices[Asura_Frustum::TOP_LEFT_NEAR], axVertices[Asura_Frustum::TOP_LEFT_FAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::TOP_RIGHT_NEAR], axVertices[Asura_Frustum::TOP_RIGHT_FAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::BOTTOM_LEFT_NEAR], axVertices[Asura_Frustum::BOTTOM_LEFT_FAR], uARGB);
    Asura_Render::RenderLine(axVertices[Asura_Frustum::BOTTOM_RIGHT_NEAR], axVertices[Asura_Frustum::BOTTOM_RIGHT_FAR], uARGB);

    return true;
}
// match: 0x01162160
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool RenderCylinder(const bool bWorldSpace, const bool bIgnoreZBuffer) {
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition, false)) {

        ASURA_ASSERT(false, "RenderCylinder failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderCylinder failed to read orient quaternion");
        return false;
    }
    float fHeight;
    if (!ReadFloat(fHeight, false)) {

        ASURA_ASSERT(false, "RenderCylinder failed to read height float");
        return false;
    }
    float fRadius;
    if (!ReadFloat(fRadius, false)) {

        ASURA_ASSERT(false, "RenderCylinder failed to read radius float");
        return false;
    }
    unsigned int uNumSegments = 16;
    if (!ReadUint(uNumSegments, false)) {

        ASURA_ASSERT(false, "RenderCylinder failed to read num segments u_int");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderCylinder failed to read ARGB value");
        return false;
    }

    Asura_AVector3 xOldBottomVertex(0.0f, 0.0f, fRadius);
    Asura_AVector3 xOldTopVertex(0.0f, fHeight, fRadius);

    Asura_AVector3 xTransformedOldBottomVertex;
    Asura_AVector3 xTransformedOldTopVertex;


    xTransformedOldBottomVertex = xQuat.RotateVector(xOldBottomVertex);
    xTransformedOldTopVertex = xQuat.RotateVector(xOldTopVertex);

    xTransformedOldBottomVertex += Asura_AVector3(xPosition);
    xTransformedOldTopVertex += Asura_AVector3(xPosition);

    for (unsigned int uSegment = 1; uSegment <= uNumSegments; ++uSegment) {

        const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;
        const float fX = Asura_Maths::Sine(xAngle) * fRadius;
        const float fZ = Asura_Maths::Cosine(xAngle) * fRadius;

        Asura_AVector3 xNewBottomVertex(fX, 0.0f, fZ);
        Asura_AVector3 xNewTopVertex(fX, fHeight, fZ);

        Asura_AVector3 xTransformedNewBottomVertex;
        Asura_AVector3 xTransformedNewTopVertex;

        xTransformedNewBottomVertex = xQuat.RotateVector(xNewBottomVertex);
        xTransformedNewTopVertex = xQuat.RotateVector(xNewTopVertex);

        xTransformedNewBottomVertex += Asura_AVector3(xPosition);
        xTransformedNewTopVertex += Asura_AVector3(xPosition);

        Asura_Render::RenderLine(xTransformedOldBottomVertex, xTransformedNewBottomVertex, uARGB);
        Asura_Render::RenderLine(xTransformedNewBottomVertex, xTransformedNewTopVertex, uARGB);
        Asura_Render::RenderLine(xTransformedNewTopVertex, xTransformedOldTopVertex, uARGB);


        xTransformedOldBottomVertex = xTransformedNewBottomVertex;
        xTransformedOldTopVertex = xTransformedNewTopVertex;
    }

    return true;
}
// match: 0x01162A50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool RenderCapsule(const bool bWorldSpace, const bool bIgnoreZBuffer) {
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition, false)) {

        ASURA_ASSERT(false, "RenderCapsule failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat, false)) {

        ASURA_ASSERT(false, "RenderCapsule failed to read orient quaternion");
        return false;
    }
    Asura_Vector_3 xExtents;
    if (!ReadVector(xExtents, false)) {

        ASURA_ASSERT(false, "RenderCapsule failed to read extents vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderCapsule failed to read ARGB value");
        return false;
    }

    const unsigned int uNumSlices = 4;

    const unsigned int uNumSegments = 8;
    const float fRadius = xExtents.x;
    const float fHalfCylinderLength = Asura_Maths::Max(0.0f, xExtents.z - fRadius);

    Asura_AVector3 xOldBottomVertex(0.0f, fRadius, -fHalfCylinderLength);
    Asura_AVector3 xOldTopVertex(0.0f, fRadius, fHalfCylinderLength);

    Asura_AVector3 xTransformedOldBottomVertex;
    Asura_AVector3 xTransformedOldTopVertex;





    xTransformedOldBottomVertex = xQuat.RotateVector(xOldBottomVertex);
    xTransformedOldTopVertex = xQuat.RotateVector(xOldTopVertex);

    xTransformedOldBottomVertex += Asura_AVector3(xPosition);
    xTransformedOldTopVertex += Asura_AVector3(xPosition);

    for (unsigned int uSegment = 1; uSegment <= uNumSegments; ++uSegment) {

        const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;
        const float fX = Asura_Maths::Sine(xAngle) * fRadius;
        const float fY = Asura_Maths::Cosine(xAngle) * fRadius;

        Asura_AVector3 xNewBottomVertex(fX, fY, -fHalfCylinderLength);
        Asura_AVector3 xNewTopVertex(fX, fY, fHalfCylinderLength);

        Asura_AVector3 xTransformedNewBottomVertex;
        Asura_AVector3 xTransformedNewTopVertex;

        xTransformedNewBottomVertex = xQuat.RotateVector(xNewBottomVertex);
        xTransformedNewTopVertex = xQuat.RotateVector(xNewTopVertex);

        xTransformedNewBottomVertex += Asura_AVector3(xPosition);
        xTransformedNewTopVertex += Asura_AVector3(xPosition);

        Asura_Render::RenderLine(xTransformedOldBottomVertex, xTransformedNewBottomVertex, uARGB);
        Asura_Render::RenderLine(xTransformedNewBottomVertex, xTransformedNewTopVertex, uARGB);
        Asura_Render::RenderLine(xTransformedNewTopVertex, xTransformedOldTopVertex, uARGB);


        xTransformedOldBottomVertex = xTransformedNewBottomVertex;
        xTransformedOldTopVertex = xTransformedNewTopVertex;
    }







    for (unsigned int uSlice = 1; uSlice < uNumSlices; ++uSlice) {

        const float xSliceAngle = uSlice * Asura_Maths::Deg90 / uNumSlices;
        const float fSliceRadius = Asura_Maths::Sine(xSliceAngle) * fRadius;
        const float fZ = Asura_Maths::Cosine(xSliceAngle) * fRadius + fHalfCylinderLength;
        const float fZ2 = -fHalfCylinderLength - Asura_Maths::Cosine(xSliceAngle) * fRadius;

        Asura_Vector_3 xLastVertex[2];
        for (unsigned int uSegment = 0; uSegment <= uNumSegments; ++uSegment) {

            const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;
            const float fX = Asura_Maths::Sine(xAngle) * fSliceRadius;
            const float fY = Asura_Maths::Cosine(xAngle) * fSliceRadius;

            for (unsigned int n = 0; n < 2; ++n) {

                Asura_Vector_3 xThisVertex(fX, fY, n == 0 ? fZ : fZ2);

                if (uSegment > 0) {

                    Asura_AVector3 xTransformed[2];

                    xTransformed[0] = xQuat.RotateVector(xLastVertex[n]);
                    xTransformed[1] = xQuat.RotateVector(xThisVertex);

                    xTransformed[0] += Asura_AVector3(xPosition);
                    xTransformed[1] += Asura_AVector3(xPosition);

                    Asura_Render::RenderLine(xTransformed[0], xTransformed[1], uARGB);
                }
                xLastVertex[n] = xThisVertex;
            }
        }
    }


    for (unsigned int uSegment = 0; uSegment < uNumSegments; ++uSegment) {

        Asura_Vector_3 xLastVertex[2];
        for (unsigned int uSlice = 0; uSlice <= uNumSlices; ++uSlice) {

            const float xSliceAngle = uSlice * Asura_Maths::Deg90 / uNumSlices;
            const float fSliceRadius = Asura_Maths::Sine(xSliceAngle) * fRadius;
            const float xAngle = uSegment * Asura_Maths::Deg360 / uNumSegments;

            const float fX = Asura_Maths::Sine(xAngle) * fSliceRadius;
            const float fY = Asura_Maths::Cosine(xAngle) * fSliceRadius;

            for (unsigned int n = 0; n < 2; ++n) {

                float fZ;

                if (n == 0) {

                    fZ = Asura_Maths::Cosine(xSliceAngle) * fRadius + fHalfCylinderLength;

                } else {

                    fZ = -fHalfCylinderLength - Asura_Maths::Cosine(xSliceAngle) * fRadius;
                }

                Asura_Vector_3 xThisVertex(fX, fY, fZ);

                if (uSlice > 0) {

                    Asura_AVector3 xTransformed[2];

                    xTransformed[0] = xQuat.RotateVector(xLastVertex[n]);
                    xTransformed[1] = xQuat.RotateVector(xThisVertex);

                    xTransformed[0] += Asura_AVector3(xPosition);
                    xTransformed[1] += Asura_AVector3(xPosition);

                    Asura_Render::RenderLine(xTransformed[0], xTransformed[1], uARGB);
                }
                xLastVertex[n] = xThisVertex;
            }
        }
    }

    return true;
}

// match: 0x01163A00
bool RenderRectangle(const bool bWorldSpace, const bool bIgnoreZBuffer)
{

    ASURA_ASSERT(!bWorldSpace, "Worldspace rectangles not supported");

    Asura_Vector_3 xStart, xEnd;
    unsigned int uARGB = 0;

    if (!ReadVector(xStart, false)) {

        ASURA_ASSERT(false, "Failed to read vector");
        return false;
    }
    if (!ReadVector(xEnd, false)) {

        ASURA_ASSERT(false, "Failed to read vector");
        return false;
    }
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "Failed to read argb");
        return false;
    }

    const float fLeft = xStart.x;
    const float fTop = xStart.y;
    const float fHeight = xEnd.y - xStart.y;
    const float fWidth = xEnd.x - xStart.x;

    Asura_Render::Overlay.SetRectXY(fLeft, fTop, fWidth, fHeight);
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.Colour = uARGB;
    Asura_Render::Overlay.Render(true);
    Asura_Render::FlushDisplay();

    return true;
}

// match: 0x01163D50
bool RenderQuad(const bool bWorldSpace, const bool bIgnoreZBuffer)
{

    ASURA_ASSERT(!bWorldSpace, "Worldspace quads not supported");

    Asura_Vector_3 xTopLeft, xTopRight, xBottomRight, xBottomLeft;
    unsigned int uARGB = 0;

    if (!ReadVector(xTopLeft, false)) {

        ASURA_ASSERT(false, "Failed to read vector");
        return false;
    }
    if (!ReadVector(xTopRight, false)) {

        ASURA_ASSERT(false, "Failed to read vector");
        return false;
    }
    if (!ReadVector(xBottomRight, false)) {

        ASURA_ASSERT(false, "Failed to read vector");
        return false;
    }
    if (!ReadVector(xBottomLeft, false)) {

        ASURA_ASSERT(false, "Failed to read vector");
        return false;
    }
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "Failed to read argb");
        return false;
    }

    Asura_Render::Overlay.X[0] = xTopLeft.x;
    Asura_Render::Overlay.Y[0] = xTopLeft.y;

    Asura_Render::Overlay.X[1] = xTopRight.x;
    Asura_Render::Overlay.Y[1] = xTopRight.y;

    Asura_Render::Overlay.X[2] = xBottomRight.x;
    Asura_Render::Overlay.Y[2] = xBottomRight.y;

    Asura_Render::Overlay.X[3] = xBottomLeft.x;
    Asura_Render::Overlay.Y[3] = xBottomLeft.y;

    Asura_Render::Overlay.m_bNonRotated = true;

    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.Colour = uARGB;
    Asura_Render::Overlay.Render(true);
    Asura_Render::FlushDisplay();

    return true;
}

// match: 0x01164320
bool RenderConsoleString(const unsigned int uNumBytes)
{
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderConsoleString failed to read ARGB value");
        return false;
    }
    const unsigned int uStringLen = uNumBytes - s_auPrimMemSize[ASURA_DO_CONSOLE_STRING];
    const char *szString = NULL;
    if (!ReadString(szString, uStringLen, false)) {

        ASURA_ASSERT(false, "RenderConsoleString failed to read string data");
        return false;
    }

    RenderStringScreenInternal(szString, uARGB, s_xConsoleCurrentPos);
    s_xConsoleCurrentPos += s_xConsoleLineSize;

    return true;
}
// match: 0x01164500
bool RenderDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes)
{
    Asura_Vector_3 xPos3D;
    if (!ReadVector(xPos3D, false)) {

        ASURA_ASSERT(false, "RenderDebugString failed to read pos value");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderDebugString failed to read ARGB value");
        return false;
    }
    const unsigned int uStringLen = uNumBytes - s_auPrimMemSize[ASURA_DO_DEBUG_STRING];
    const char *szString = NULL;
    if (!ReadString(szString, uStringLen, false)) {

        ASURA_ASSERT(false, "RenderDebugString failed to read string data");
        return false;
    }

    if (!bWorldSpace) {

        Asura_Vector_2 xPos2D(xPos3D.x, xPos3D.y);
        RenderStringScreenInternal(szString, uARGB, xPos2D);

    } else {

        RenderStringWorldInternal(szString, uARGB, xPos3D);
    }

    return true;
}
// match: 0x011647D0
bool RenderFontString(const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes)
{
    Asura_Vector_3 xPos3D;
    if (!ReadVector(xPos3D, false)) {

        ASURA_ASSERT(false, "RenderFontString failed to read pos value");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB, false)) {

        ASURA_ASSERT(false, "RenderFontString failed to read ARGB value");
        return false;
    }
    int iFontHandle;
    if (!ReadHandle(iFontHandle, false)) {

        ASURA_ASSERT(false, "RenderFontString failed to read font-handle value");
        return false;
    }
    float fScale;
    if (!ReadFloat(fScale, false)) {

        ASURA_ASSERT(false, "RenderFontString failed to read scale value");
        return false;
    }
    unsigned int uFormat;
    if (!ReadUint(uFormat, false)) {

        ASURA_ASSERT(false, "RenderFontString failed to read format value");
        return false;
    }
    const unsigned int uStringLen = uNumBytes - s_auPrimMemSize[ASURA_DO_FONT_STRING];
    const char *szString = NULL;
    if (!ReadString(szString, uStringLen, false)) {

        ASURA_ASSERT(false, "RenderFontString failed to read string data");
        return false;
    }

    bool bRender;

    if (bWorldSpace) {

        const Asura_Vector_3 *pxPosition = Asura_Camera::GetPosition();
        Asura_Vector_3 xDirection = xPos3D - *pxPosition;
        Asura_Vector_3 xForwards;



        Asura_Camera::GetForwardVector(xForwards, false);
        xDirection.Normalise();
        float fDot = xDirection * xForwards;

        if (fDot > 0.0f) {

            Asura_Camera::ProjectWorldCoordsToScreenSpace(xPos3D, true);
            bRender = true;

        } else {

            bRender = false;
        }

    } else {

        bRender = true;
    }

    if (bRender) {

        Asura_Font_System::SetFont(iFontHandle);
        Asura_Font_System::Print(xPos3D[0], xPos3D[1], fScale, uARGB, uFormat, szString);
        Asura_Render::FlushDisplay();
    }
    return true;
}

// match: 0x01164D70
void RenderStringScreenInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_2 &xPos)
{
    if (!szString) {

        return;
    }


    const float fFontWidth = Asura_Primitive_Render::GetUseVectorFont() ? Asura_Primitive_Render::GetVectorFontWidth() / Asura_Viewport::GetWidth() : Asura_Primitive_Render::GetDebugFontWidth();

    const float fFontHeight = Asura_Primitive_Render::GetUseVectorFont() ? fFontWidth / Asura_Primitive_Render::GetVectorFontWHRatio() : Asura_Primitive_Render::GetDebugFontHeight();
    Asura_Vector_2 xScale(fFontWidth, fFontHeight);

    RenderStringInternal(xPos, xScale, szString, uARGB);
}


// match: 0x01164EE0
void RenderStringWorldInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_3 &xPos)
{
    if (!szString) {

        return;
    }


    const float fFontWidth = Asura_Primitive_Render::GetUseVectorFont() ? Asura_Primitive_Render::GetVectorFontWidth() / Asura_Viewport::GetWidth() : Asura_Primitive_Render::GetDebugFontWidth();

    const float fFontHeight = Asura_Primitive_Render::GetUseVectorFont() ? fFontWidth / Asura_Primitive_Render::GetVectorFontWHRatio() : Asura_Primitive_Render::GetDebugFontHeight();


    Asura_Vector_3 xScreenPos(xPos);
    Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenPos, false);
    if (0.0f >= xScreenPos.z) {

        return;
    }

    const float fDelta = 0.001f;

    Asura_Vector_3 xWorldX = xPos + Asura_Vector_3(fDelta, 0.0f, 0.0f);
    Asura_Vector_3 xScreenX(xWorldX);
    Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenX, false);
    xScreenX -= xScreenPos;

    Asura_Vector_3 xWorldY = xPos + Asura_Vector_3(0.0f, fDelta, 0.0f);
    Asura_Vector_3 xScreenY(xWorldY);
    Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenY, false);
    xScreenY -= xScreenPos;

    Asura_Vector_3 xWorldZ = xPos + Asura_Vector_3(0.0f, 0.0f, fDelta);
    Asura_Vector_3 xScreenZ(xWorldZ);
    Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenZ, false);
    xScreenZ -= xScreenPos;

    Asura_Vector_3 xScreenXdir(xScreenX.GetX(), xScreenY.GetX(), xScreenZ.GetX());
    Asura_Vector_3 xScreenYdir(xScreenX.GetY(), xScreenY.GetY(), xScreenZ.GetY());


    const float fScale = 6.0f;
    const float fXscale = xScreenXdir.Magnitude() / fDelta * fScale;
    const float fYscale = xScreenYdir.Magnitude() / fDelta * fScale;

    Asura_Vector_2 xScale(fFontWidth * fXscale, fFontHeight * fYscale);

    Asura_Vector_2 xCurrentPos(xScreenPos.x, xScreenPos.y);
    RenderStringInternal(xCurrentPos, xScale, szString, uARGB);
}
// match: 0x01165410
void RenderStringInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const char *const szString, const unsigned int uARGB)
{
    if (Asura_Primitive_Render::GetUseVectorFont()) {

        const unsigned int uLen = Asura_StringUtil::GetLength(szString);
        Asura_Vector_2 xCurrentPos(xPos.x, xPos.y);

        for (unsigned int u = 0; u < uLen; ++u) {

            unsigned char ucChar = szString[u];
            if (ucChar > 127) {

                ucChar = 0;
            }

            const Asura_DebugOverlay_Alphabet::Asura_AlphaCharacter &xChar = Asura_DebugOverlay_Alphabet::pxChars[ucChar];
            if (xChar.m_uNumCoords1 > 0) {

                RenderLineStripInternal(xCurrentPos, xScale, xChar.m_pfCoords1, xChar.m_uNumCoords1, uARGB);
            }
            if (xChar.m_uNumCoords2 > 0) {

                RenderLineStripInternal(xCurrentPos, xScale, xChar.m_pfCoords2, xChar.m_uNumCoords2, uARGB);
            }

            xCurrentPos.x += xScale.x;
        }

    } else {


        const unsigned int uScreenWidth = Asura_Viewport::GetWidth();
        const unsigned int uScreenHeight = Asura_Viewport::GetHeight();
        const float fScreenWidth = static_cast<float>(uScreenWidth);
        const float fScreenHeight = static_cast<float>(uScreenHeight);
        const int iX = Asura_Maths::FloatToInt(fScreenWidth * xPos.x / 10.0f);
        const int iY = Asura_Maths::FloatToInt(fScreenHeight * xPos.y / 14.0f);

        Asura_DebugText::AddTextBlock(iX, iY, uARGB, 0, szString);
    }

}
// match: 0x011656A0
void RenderLineStripInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const float *const pfCoords, const unsigned int uNumPoints, const unsigned int uARGB)
{
    const unsigned int uScreenWidth = Asura_Viewport::GetWidth();
    const unsigned int uScreenHeight = Asura_Viewport::GetHeight();
    const float fScreenWidth = static_cast<float>(uScreenWidth);
    const float fScreenHeight = static_cast<float>(uScreenHeight);



    const float *pfXValues = pfCoords;
    const float *pfYValues = pfCoords + 1;
    const unsigned int uNumLines = uNumPoints - 1;

    Asura_Vector_2 xScreenScale(fScreenWidth, fScreenHeight);
    Asura_Vector_2 xPointScale(xScreenScale.x * xScale.x, xScreenScale.y * xScale.y);

    Asura_Vector_2 xOrigin(xPos.x * xScreenScale.x, xPos.y * xScreenScale.y);
    Asura_Vector_2 xLineStartPoint(*pfXValues, *pfYValues);
    pfXValues += 2;
    pfYValues += 2;

    Asura_Vector_2 xFrom = xOrigin + Asura_Vector_2(xLineStartPoint.x * xPointScale.x, xLineStartPoint.y * xPointScale.y);

    for (unsigned int u = 0; u < uNumLines; ++u) {

        Asura_Vector_2 xPoint(*pfXValues, *pfYValues);
        pfXValues += 2;
        pfYValues += 2;

        Asura_Vector_2 xTo = xOrigin + Asura_Vector_2(xPoint.x * xPointScale.x, xPoint.y * xPointScale.y);

        Asura_Render::Render2DLine(xFrom, xTo, uARGB);
        xFrom = xTo;
    }
}

// match: 0x01165A50
bool CanAdd(ASURA_DO_COMMAND eCommand, bool bAddToStaticData)
{
    const unsigned char *pucListNext = bAddToStaticData ? s_pucStaticListNext : s_pucListNext;
    const unsigned char *pucListEnd = bAddToStaticData ? s_pucStaticListEnd : s_pucListEnd;

    const int iMemSize = s_auPrimMemSize[eCommand];
    if (pucListNext + iMemSize > pucListEnd) {

        return false;
    }
    return true;
}

// match: 0x01165B10
bool CanAdd(unsigned int uNumBytes, bool bAddToStaticData)
{
    const unsigned char *pucListNext = bAddToStaticData ? s_pucStaticListNext : s_pucListNext;
    const unsigned char *pucListEnd = bAddToStaticData ? s_pucStaticListEnd : s_pucListEnd;

    if (pucListNext + uNumBytes > pucListEnd) {

        return false;
    }
    return true;
}

// match: 0x01165BC0
bool AddData(const void *const pData, const unsigned int uNumBytes, bool bAddToStaticData)
{
    unsigned char **pucListNext = bAddToStaticData ? &s_pucStaticListNext : &s_pucListNext;
    unsigned char **pucListEnd = bAddToStaticData ? &s_pucStaticListEnd : &s_pucListEnd;

    const unsigned char *const pucNewListNext = *pucListNext + uNumBytes;
    if (pucNewListNext > *pucListEnd) {
        return false;
    }
    Asura_Mem::Copy(*pucListNext, pData, uNumBytes);
    *pucListNext += uNumBytes;
    return true;
}
// match: 0x01165CB0
bool AddFloat(const float fValue, bool bAddToStaticData)
{
    return AddData(&fValue, sizeof(fValue), bAddToStaticData);
}
// match: 0x01165D10
bool AddUint(const unsigned int uValue, bool bAddToStaticData)
{
    return AddData(&uValue, sizeof(uValue), bAddToStaticData);
}
// match: 0x01165D70
bool AddHandle(const int iValue, bool bAddToStaticData)
{
    return AddData(&iValue, sizeof(iValue), bAddToStaticData);
}
// match: 0x01165DD0
bool AddBool(const bool bValue, bool bAddToStaticData)
{
    return AddData(&bValue, sizeof(bValue), bAddToStaticData);
}
// match: 0x01165E30
bool AddVector(const Asura_Vector_3 &xVector, bool bAddToStaticData)
{
    if (!AddFloat(xVector.x, bAddToStaticData)) {

        return false;
    }
    if (!AddFloat(xVector.y, bAddToStaticData)) {

        return false;
    }
    if (!AddFloat(xVector.z, bAddToStaticData)) {

        return false;
    }
    return true;
}
// match: 0x01165EF0
bool AddQuat(const Asura_Quat &xQuat, bool bAddToStaticData)
{
    if (!AddFloat(xQuat.x, bAddToStaticData)) {

        return false;
    }
    if (!AddFloat(xQuat.y, bAddToStaticData)) {

        return false;
    }
    if (!AddFloat(xQuat.z, bAddToStaticData)) {

        return false;
    }
    if (!AddFloat(xQuat.w, bAddToStaticData)) {

        return false;
    }
    return true;
}
// match: 0x01165FE0
bool AddRGBA(const Asura_RGBA &xColour, bool bAddToStaticData)
{
    const unsigned int uColour = xColour.ToUIntARGB(true);
    return AddARGB(uColour, bAddToStaticData);
}
// match: 0x01166050
bool AddARGB(const unsigned int uARGB, bool bAddToStaticData)
{
    return AddData(&uARGB, sizeof(uARGB), bAddToStaticData);
}
// match: 0x011660B0
bool AddString(const char *const szString, const unsigned int uNumBytes, bool bAddToStaticData)
{
    return AddData(szString, uNumBytes, bAddToStaticData);
}

// match: 0x01166110
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer, float fTime, bool bAddToStaticData)
{

    ASURA_ASSERTF(((eCommand != ASURA_DO_CONSOLE_STRING) && (eCommand != ASURA_DO_DEBUG_STRING) && (eCommand != ASURA_DO_FONT_STRING)), "AddHeader wrong eCommand %d", eCommand);
    const unsigned int uNumBytes = s_auPrimMemSize[eCommand];
    return AddHeader(eCommand, bWorldSpace, bIgnoreZBuffer, uNumBytes, fTime, bAddToStaticData);
}

// match: 0x01166220
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes, float fTime, bool bAddToStaticData)
{
    const unsigned char *const *pucListNext = bAddToStaticData ? &s_pucStaticListNext : &s_pucListNext;
    const unsigned char *const *pucListEnd = bAddToStaticData ? &s_pucStaticListEnd : &s_pucListEnd;

    const unsigned char *const pucNewListNext = *pucListNext + uNumBytes;
    if (pucNewListNext > *pucListEnd) {

        ASURA_ASSERTF(false, "AddHeader not enough memory adding eCommand %d uNumBytes %d", eCommand, uNumBytes);
        return false;
    }

    if (!AddUint(uNumBytes, bAddToStaticData)) {

        ASURA_ASSERTF(false, "AddHeader failed to add command size eCommand %d uNumBytes %d", eCommand, uNumBytes);
        return false;
    }
    unsigned int uHeader = eCommand & 0xffff;
    uHeader |= bWorldSpace ? 0x10000 : 0;
    uHeader |= bIgnoreZBuffer ? 0x20000 : 0;
    if (!AddUint(uHeader, bAddToStaticData)) {

        ASURA_ASSERTF(false, "AddHeader failed to add header eCommand %d uNumBytes %d", eCommand, uNumBytes);
        return false;
    }

    float fEndTime = Asura_Timers::GetLocalScaledTime() + fTime;

    if (!AddFloat(fEndTime, bAddToStaticData)) {

        ASURA_ASSERTF(false, "AddHeader failed to add end time to header");
        return false;
    }
    return true;
}

// match: 0x011665B0
bool ReadData(void *const pData, const unsigned int uNumBytes, bool bReadFromStaticData)
{
    unsigned char **pucListNext = bReadFromStaticData ? &s_pucStaticListNext : &s_pucListNext;
    unsigned char **pucListEnd = bReadFromStaticData ? &s_pucStaticListEnd : &s_pucListEnd;

    const unsigned char *const pucNewListNext = *pucListNext + uNumBytes;
    if (pucNewListNext > *pucListEnd) {

        return false;
    }
    Asura_Mem::Copy(pData, *pucListNext, uNumBytes);
    *pucListNext += uNumBytes;
    return true;
}
// match: 0x011666A0
bool ReadFloat(float &fValue, bool bReadFromStaticData)
{
    return ReadData(&fValue, sizeof(fValue), bReadFromStaticData);
}
// match: 0x01166700
bool ReadUint(unsigned int &uValue, bool bReadFromStaticData)
{
    return ReadData(&uValue, sizeof(uValue), bReadFromStaticData);
}
// match: 0x01166760
bool ReadHandle(int &iValue, bool bReadFromStaticData)
{
    return ReadData(&iValue, sizeof(iValue), bReadFromStaticData);
}
// match: 0x011667C0
bool ReadBool(bool &bValue, bool bReadFromStaticData)
{
    return ReadData(&bValue, sizeof(bValue), bReadFromStaticData);
}
// match: 0x01166820
bool ReadVector(Asura_Vector_3 &xVector, bool bReadFromStaticData)
{
    if (!ReadFloat(xVector.x, bReadFromStaticData)) {

        return false;
    }
    if (!ReadFloat(xVector.y, bReadFromStaticData)) {

        return false;
    }
    if (!ReadFloat(xVector.z, bReadFromStaticData)) {

        return false;
    }
    return true;
}
// match: 0x011668E0
bool ReadQuat(Asura_Quat &xQuat, bool bReadFromStaticData)
{
    if (!ReadFloat(xQuat.x, bReadFromStaticData)) {

        return false;
    }
    if (!ReadFloat(xQuat.y, bReadFromStaticData)) {

        return false;
    }
    if (!ReadFloat(xQuat.z, bReadFromStaticData)) {

        return false;
    }
    if (!ReadFloat(xQuat.w, bReadFromStaticData)) {

        return false;
    }
    return true;
}
// match: 0x011669C0
bool ReadRGBA(Asura_RGBA &xColour, bool bReadFromStaticData)
{
    unsigned int uColour = 0;
    if (!ReadARGB(uColour, bReadFromStaticData)) {

        return false;
    }

    xColour.FromUIntARGB(uColour);
    return true;
}
// match: 0x01166A80
bool ReadARGB(unsigned int &uARGB, bool bReadFromStaticData)
{
    return ReadData(&uARGB, sizeof(uARGB), bReadFromStaticData);
}
// match: 0x01166AE0
bool ReadString(const char *&szString, const unsigned int uNumBytes, bool bReadFromStaticData)
{
    unsigned char **pucListNext = bReadFromStaticData ? &s_pucStaticListNext : &s_pucListNext;
    unsigned char **pucListEnd = bReadFromStaticData ? &s_pucStaticListEnd : &s_pucListEnd;

    const unsigned char *const pucNewListNext = *pucListNext + uNumBytes;
    if (pucNewListNext > *pucListEnd) {

        return false;
    }
    // RULE-EXCEPTION: R4, a string in the byte stream is read in place.
    szString = reinterpret_cast<const char *>(*pucListNext);
    *pucListNext += uNumBytes;
    return true;
}

// match: 0x01166BB0
bool ReadHeader(unsigned int &uNumBytes, ASURA_DO_COMMAND &eCommand, bool &bWorldSpace, bool &bIgnoreZBuffer, float &fEndTime, bool bReadFromStaticData)
{
    if (!ReadUint(uNumBytes, bReadFromStaticData)) {

        ASURA_ASSERT(false, "ReadHeader failed reading command size");
        return false;
    }
    unsigned int uHeader = 0;
    if (!ReadUint(uHeader, bReadFromStaticData)) {

        ASURA_ASSERT(false, "ReadHeader failed reading header");
        return false;
    }
    eCommand = static_cast<ASURA_DO_COMMAND>(uHeader & 0xffff);
    bWorldSpace = (uHeader & 0x10000) ? true : false;
    bIgnoreZBuffer = (uHeader & 0x20000) ? true : false;
    if (!ReadFloat(fEndTime, bReadFromStaticData)) {

        ASURA_ASSERT(false, "ReadHeader failed reading time");
        return false;
    }

    return true;
}




}

using namespace Asura_Primitive_Render_Data;







// match: 0x01166FD0
static bool ConsoleCmd_Activate(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"PrimitiveRender.Activate: activate/de-activate the primitive render system");

    } else {

        Asura_Primitive_Render::SetActive(Asura_Primitive_Render::IsActive() ^ true);
    }
    return true;
}

// data: 0x01BD1EF5
bool Asura_Primitive_Render::s_bActive = false;
// data: 0x01BD1EF6
bool Asura_Primitive_Render::s_bUseVectorFont = false;
// data: 0x01A2FF30
float Asura_Primitive_Render::s_fVectorFontWidth = 12.0f;
// data: 0x01A2FF34
float Asura_Primitive_Render::s_fVectorFontWHRatio = 0.5f;
// data: 0x01BD1F7C
Asura_TemplateHashTree<bool> Asura_Primitive_Render::s_xCategoryTree;
// data: 0x01BD1EF8
unsigned int Asura_Primitive_Render::s_uCurrentCategoryHash = 0;
// data: 0x01BD1EFC
float Asura_Primitive_Render::s_fTime = 0.0f;
// data: 0x01A2FF38
bool Asura_Primitive_Render::s_bUseZBuffer = true;
// data: 0x01A2FF3C
int Asura_Primitive_Render::s_iFontHandle = -1;

// match: 0x01166E00
void Asura_Primitive_Render::Initialise()
{
    const char *const szFontName = "\\Fonts\\Arial_11_Bold";
    const int iMemorySize = 64 * 1024;


    if (!Asura_Font_System::IsFontLoaded(szFontName)) {

        Asura_Texture_Management::LoadAsuraFileUsingResetGroup("Fonts\\PrimitiveRenderFonts.asr", 1);
    }
    s_iFontHandle = Asura_Font_System::GetFontHandle(szFontName);


    if (!Asura_Primitive_Render_Data::Initialise(iMemorySize)) {

        ASURA_ASSERTF(false, "Asura_Primitive_Render failed to initialise with memory size of %dKB", iMemorySize / 1024);
        return;
    }



    Asura_CommandConsole::AddCmd(L"PrimitiveRender.Activate", ConsoleCmd_Activate);
    Asura_CommandConsole::AddVar(L"PrimitiveRender.UseVectorFont", &s_bUseVectorFont);
    Asura_CommandConsole::AddVar(L"PrimitiveRender.VectorFontWidth", &s_fVectorFontWidth, 1.0f, 32.0f);
    Asura_CommandConsole::AddVar(L"PrimitiveRender.VectorFontWHRatio", &s_fVectorFontWHRatio, 0.1f, 2.0f);



    SetRenderParams(0.0f, 0, true);

    Reset();
}

// match: 0x01167090
void Asura_Primitive_Render::Shutdown()
{
    Reset();
    Asura_Primitive_Render_Data::Shutdown();
    s_xCategoryTree.Reset();
    s_iFontHandle = -1;

}

// match: 0x01167100
void Asura_Primitive_Render::Reset()
{
    Asura_Primitive_Render_Data::Reset();

}

// match: 0x01167150
unsigned int Asura_Primitive_Render::RegisterCategory(const char *szCategoryName, bool bEnabled)
{
    unsigned int uHashId = Asura_GetHashID(szCategoryName);

    bool *pbCategoryEnabled = s_xCategoryTree.AddNode(uHashId);

    if (pbCategoryEnabled) {

        *pbCategoryEnabled = bEnabled;

        wchar_t wszCommandConsoleString[256];

        Asura_PrintfToBfr(wszCommandConsoleString, L"%S%S", 256, true, "PrimitiveRender.", szCategoryName);
        Asura_CommandConsole::AddVar(wszCommandConsoleString, pbCategoryEnabled);
    }


    return uHashId;
}

// match: 0x01167280
void Asura_Primitive_Render::EnableCategory(unsigned int uHashId, bool bFlag)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(uHashId);

    ASURA_ASSERT(pbCategoryEnabled, "Category hash not found in tree.");

    if (pbCategoryEnabled) {

        *pbCategoryEnabled = bFlag;
    }
}
// match: 0x01167350
bool Asura_Primitive_Render::IsCategoryActive(unsigned int uHashId)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(uHashId);

    return pbCategoryEnabled && *pbCategoryEnabled;
}

// match: 0x011673E0
void Asura_Primitive_Render::Render()
{
    if (s_bActive == true) {

        Asura_Primitive_Render_Data::Render();
    }


    Asura_Primitive_Render_Data::ResetCommandList();

    Asura_Render::FlushDisplay();


}

// match: 0x01167440
void Asura_Primitive_Render::Update()
{

    if (!s_bActive) {

        return;
    }

    Asura_Primitive_Render_Data::Update();

}

// match: 0x011674A0
void Asura_Primitive_Render::DrawTextScreen(const Asura_Vector_2 &xPos, const unsigned int uARGB, const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;
    Asura_Vector_3 xPos3D(xPos.x, xPos.y, 0.0f);
    Internal_AddDebugString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos3D, uARGB);
}

// match: 0x01167640
void Asura_Primitive_Render::DrawTextScreenAbs(const Asura_Vector_2 &xPosition, const unsigned int uARGB, const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    const float fNormX = 1.0f / (float)Asura_Viewport::GetWidth() * xPosition.x;
    const float fNormY = 1.0f / (float)Asura_Viewport::GetHeight() * xPosition.y;
    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;
    Asura_Vector_3 xPos3D(fNormX, fNormY, 0.0f);
    Internal_AddDebugString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos3D, uARGB);



}


// match: 0x01167840
void Asura_Primitive_Render::DrawTextWorld(const Asura_Vector_3 &xPos, const unsigned int uARGB, const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = true;
    const unsigned int uFormat = 0x12000;
    const float fScale = 1.0f;
    Internal_AddFontString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos, uARGB, s_iFontHandle, fScale, uFormat);

}
// match: 0x011679E0
void Asura_Primitive_Render::DrawTextWorld(const Asura_Vector_3 &xPos, const unsigned int uARGB, const float fScale, const unsigned int uFormat, const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = true;
    Internal_AddFontString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos, uARGB, s_iFontHandle, fScale, uFormat);
}
// match: 0x01167B50
void Asura_Primitive_Render::DrawTextWorld(const Asura_Vector_3 &xPos, const unsigned int uARGB, const int iFontHandle, const float fScale, const unsigned int uFormat, const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = true;
    Internal_AddFontString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos, uARGB, iFontHandle, fScale, uFormat);
}
// match: 0x01167CC0
void Asura_Primitive_Render::DrawConsoleText(const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    Internal_AddConsoleString(xBuffer.GetString(), s_uDefaultConsoleColour);
}
// match: 0x01167E00
void Asura_Primitive_Render::DrawConsoleText(const unsigned int uARGB, const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    Internal_AddConsoleString(xBuffer.GetString(), uARGB);

}
// match: 0x01167F40
void Asura_Primitive_Render::Printf(const char *const szFmtText, ...)
{
    bool *pbCategoryEnabled = s_xCategoryTree.GetDataByHash(s_uCurrentCategoryHash);

    if (!s_bActive || (pbCategoryEnabled && !*pbCategoryEnabled)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);

    __Asura_OutputToDebugger("%s\n", xBuffer.GetString());


}

// match: 0x01168080
void Asura_Primitive_Render::Internal_AddSphere(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xCentre, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_SPHERE, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_SPHERE, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddSphere failed to add the header");
        return;
    }
    if (!AddVector(xCentre, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddSphere failed to add centre");
        return;
    }
    if (!AddFloat(fRadius, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddSphere failed to add radius");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddSphere failed to add ARGB");
        return;
    }
    if (!AddUint(uNumSegments, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddSphere failed to add num segments");
        return;
    }
    if (!AddUint(uNumSlices, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddSphere failed to add num slices");
    }



}

// match: 0x01168450
void Asura_Primitive_Render::Internal_AddLine(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_LINE, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_LINE, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddLine failed to add header");
        return;
    }
    if (!AddVector(xStart, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddLine failed to add start");
        return;
    }
    if (!AddVector(xEnd, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddLine failed to add end");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddLine failed to add ARGB");
    }



}

// match: 0x01168710
void Asura_Primitive_Render::Internal_AddArrow(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_ARROW, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_ARROW, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddArrow failed to add header");
        return;
    }
    if (!AddVector(xStart, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddArrow failed to add start");
        return;
    }
    if (!AddVector(xEnd, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddArrow failed to add end");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddArrow failed to add ARGB");
        return;
    }
    if (!AddFloat(fHeadProportion, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddArrow failed to add head proportion");
        return;
    }
    if (!AddFloat(fCrossSize, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddArrow failed to add head cross size");
    }

}
// match: 0x01168AE0
void Asura_Primitive_Render::Internal_AddCross(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_CROSS, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_CROSS, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCross failed to add header");
        return;
    }
    if (!AddVector(xPosition, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCross failed to add position");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddLine failed to add ARGB");
        return;
    }
    if (!AddFloat(fSize, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddLine failed to add size");
    }



}
// match: 0x01168DA0
void Asura_Primitive_Render::Internal_AddOBB(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_OBB &xOBB, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_OBB, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_OBB, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddOBB failed to add header");
        return;
    }
    Asura_AVector3 xCentreA = xOBB.GetCentre();
    Asura_AMatrix3x3 xOrientA = xOBB.GetOrientation();
    Asura_AVector3 xHalfExtentsA = xOBB.GetHalfExtents();

    Asura_Vector_3 xCentre(xCentreA);
    if (!AddVector(xCentre, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddOBB failed to add centre");
        return;
    }
    Asura_Quat xQuat;
    xQuat.FromMatrix(xOrientA);
    if (!AddQuat(xQuat, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddOBB failed to add orientation");
        return;
    }
    Asura_Vector_3 xHalfExtents(xHalfExtentsA);
    if (!AddVector(xHalfExtents, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddOBB failed to add half extents");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddOBB failed to add ARGB");
    }



}
// match: 0x01169270
void Asura_Primitive_Render::Internal_AddAxis(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fSize, const float fAlpha)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_AXIS, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_AXIS, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddAxis failed to add header");
    }
    if (!AddVector(xPosition, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddAxis failed to add position");
        return;
    }
    if (!AddQuat(xOrientation, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddAxis failed to add orientation");
        return;
    }
    if (!AddFloat(fSize, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddAxis failed to add size");
        return;
    }
    if (!AddFloat(fAlpha, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddAxis failed to add alpha");
    }



}

// match: 0x011695B0
void Asura_Primitive_Render::Internal_AddBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer, Asura_Vector_3 xMin, Asura_Vector_3 xMax, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_BOUNDING_BOX, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_BOUNDING_BOX, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddBoundingBox failed to add header");
    }

    if (!AddVector(xMin, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddBoundingBox failed to add min");
        return;
    }

    if (!AddVector(xMax, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddBoundingBox failed to add max");
        return;
    }
    if (!AddVector(xPosition, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddBoundingBox failed to add position");
        return;
    }
    if (!AddQuat(xOrientation, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddBoundingBox failed to add orientation");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddBoundingBox failed to add ARGB");
    }



}







// match: 0x01169970
void Asura_Primitive_Render::Internal_AddEllipsoid(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xCentre, const Asura_Quat &xOrientation, const Asura_Vector_3 &xRadii, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_ELLIPSOID, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_ELLIPSOID, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddEllipsoid failed to add the header");
        return;
    }
    if (!AddVector(xCentre, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddEllipsoid failed to add centre");
        return;
    }
    if (!AddQuat(xOrientation, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add orientation");
        return;
    }
    if (!AddVector(xRadii, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddEllipsoid failed to add radii");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddEllipsoid failed to add ARGB");
        return;
    }
    if (!AddUint(uNumSegments, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddEllipsoid failed to add num segments");
        return;
    }
    if (!AddUint(uNumSlices, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddEllipsoid failed to add num slices");
    }



}
// match: 0x01169DC0
void Asura_Primitive_Render::Internal_AddFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Frustum &xFrustum, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_FRUSTUM, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_FRUSTUM, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add header");
    }
    const float fNearPlane = xFrustum.GetNearPlane();
    if (!AddFloat(fNearPlane, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add near plane");
        return;
    }
    const float fFarPlane = xFrustum.GetFarPlane();
    if (!AddFloat(fFarPlane, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add far plane");
        return;
    }
    const float fTanHorizontalFOV = xFrustum.GetTanHorizontalFOV();
    if (!AddFloat(fTanHorizontalFOV, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add tan horizontal FOV");
        return;
    }
    const float fTanVerticalFOV = xFrustum.GetTanVerticalFOV();
    if (!AddFloat(fTanVerticalFOV, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add tan vertical FOV");
        return;
    }
    if (!AddVector(xPosition, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add position");
        return;
    }
    if (!AddQuat(xOrientation, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add orientation");
        return;
    }

    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddFrustum failed to add ARGB");
    }


}
// match: 0x0116A2D0
void Asura_Primitive_Render::Internal_AddCylinder(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fHeight, float fRadius, unsigned int uNumSegments, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_CYLINDER, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_CYLINDER, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add header");
    }
    if (!AddVector(xPosition, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add position");
        return;
    }
    if (!AddQuat(xOrientation, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add orientation");
        return;
    }
    if (!AddFloat(fHeight, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add orientation");
        return;
    }
    if (!AddFloat(fRadius, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add radius");
        return;
    }
    if (!AddUint(uNumSegments, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add num segments");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCylinder failed to add ARGB");
    }


}
// match: 0x0116A720
void Asura_Primitive_Render::Internal_AddCapsule(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const Asura_Vector_3 &xExtents, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_CAPSULE, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_CAPSULE, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCapsule failed to add header");
    }
    if (!AddVector(xPosition, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCapsule failed to add position");
        return;
    }
    if (!AddQuat(xOrientation, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCapsule failed to add orientation");
        return;
    }
    if (!AddVector(xExtents, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCapsule failed to add extents");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddCapsule failed to add ARGB");
    }


}

// match: 0x0116AA60
void Asura_Primitive_Render::Internal_AddRectangle(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_RECTANGLE, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_RECTANGLE, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddRectangle failed to add header");
    }
    if (!AddVector(Asura_Vector_3(xStart.x, xStart.y, 0.0f), bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddRectangle failed to add vector");
        return;
    }
    if (!AddVector(Asura_Vector_3(xEnd.x, xEnd.y, 0.0f), bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddRectangle failed to add vector");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddRectangle failed to add ARGB");
    }


}

// match: 0x0116AD70
void Asura_Primitive_Render::Internal_AddQuad(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_2 &xTopLeft, const Asura_Vector_2 &xTopRight, const Asura_Vector_2 &xBottomRight, const Asura_Vector_2 &xBottomLeft, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    if (!CanAdd(ASURA_DO_QUAD, bUseStaticData)) {

        return;
    }

    if (!AddHeader(ASURA_DO_QUAD, bWorldSpace, bIgnoreZBuffer, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddQuad failed to add header");
    }
    if (!AddVector(Asura_Vector_3(xTopLeft.x, xTopLeft.y, 0.0f), bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddQuad failed to add vector");
        return;
    }
    if (!AddVector(Asura_Vector_3(xTopRight.x, xTopRight.y, 0.0f), bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddQuad failed to add vector");
        return;
    }
    if (!AddVector(Asura_Vector_3(xBottomRight.x, xBottomRight.y, 0.0f), bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddQuad failed to add vector");
        return;
    }
    if (!AddVector(Asura_Vector_3(xBottomLeft.x, xBottomLeft.y, 0.0f), bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddQuad failed to add vector");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddQuad failed to add ARGB");
    }


}
// match: 0x0116B1E0
void Asura_Primitive_Render::Internal_AddConsoleString(const char *const szText, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    const int iStringLen = Asura_StringUtil::GetLength(szText) + 1;
    const unsigned int uNumBytes = s_auPrimMemSize[ASURA_DO_CONSOLE_STRING] + iStringLen;



    if (!CanAdd(uNumBytes, bUseStaticData)) {

        return;
    }
    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;

    if (!AddHeader(ASURA_DO_CONSOLE_STRING, bWorldSpace, bIgnoreZBuffer, uNumBytes, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddConsoleString failed to add header");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddConsoleString failed to add colour");
        return;
    }
    if (!AddString(szText, iStringLen, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddConsoleString failed to add string");
    }

}
// match: 0x0116B450
void Asura_Primitive_Render::Internal_AddDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const char *const szText, const Asura_Vector_3 &xPos, const unsigned int uARGB)
{
    bool bUseStaticData = s_fTime > 0.0f;


    const int iStringLen = Asura_StringUtil::GetLength(szText) + 1;
    const unsigned int uNumBytes = s_auPrimMemSize[ASURA_DO_DEBUG_STRING] + iStringLen;



    if (!CanAdd(uNumBytes, bUseStaticData)) {

        return;
    }
    if (!AddHeader(ASURA_DO_DEBUG_STRING, bWorldSpace, bIgnoreZBuffer, uNumBytes, s_fTime, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddDebugString failed to add header");
        return;
    }
    if (!AddVector(xPos, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddDebugString failed to add pos");
        return;
    }
    if (!AddARGB(uARGB, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddDebugString failed to add colour");
        return;
    }
    if (!AddString(szText, iStringLen, bUseStaticData)) {

        ASURA_ASSERT(false, "Internal_AddDebugString failed to add string");
    }

}
// match: 0x0116B740
void Asura_Primitive_Render::Internal_AddFontString(const bool bWorldSpace, const bool bIgnoreZBuffer, const char *const szText, const Asura_Vector_3 &xPos, const unsigned int uARGB, const int iFontHandle, const float fScale, const unsigned int uFormat)
{
    bool bUseStaticData = s_fTime > 0.0f;


    const int iStringLen = Asura_StringUtil::GetLength(szText) + 1;
    const unsigned int uNumBytes = s_auPrimMemSize[ASURA_DO_FONT_STRING] + iStringLen;



    if (CanAdd(uNumBytes, bUseStaticData)) {

        if (!AddHeader(ASURA_DO_FONT_STRING, bWorldSpace, bIgnoreZBuffer, uNumBytes, s_fTime, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add header");
        }
        else if (!AddVector(xPos, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add pos");
        }
        else if (!AddARGB(uARGB, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add colour");
        }
        else if (!AddHandle(iFontHandle, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add font-handle");
        }
        else if (!AddFloat(fScale, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add scale");
        }
        else if (!AddUint(uFormat, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add format");
        }
        else if (!AddString(szText, iStringLen, bUseStaticData)) {

            ASURA_ASSERT(false, "Internal_AddFontString failed to add string");
        }
    }




}
// match: 0x0116BBC0
void Asura_Primitive_Render::DrawLineScreenRelative(const Asura_Vector_2 &xStart, const Asura_Vector_2 &xEnd, const unsigned int uARGB)
{
    const float fWidth = static_cast<float>(Asura_Viewport::GetWidth());
    const float fHeight = static_cast<float>(Asura_Viewport::GetHeight());
    Asura_Vector_2 xViewportStart(xStart.x * fWidth, xStart.y * fHeight);
    Asura_Vector_2 xViewportEnd(xEnd.x * fWidth, xEnd.y * fHeight);
    DrawLineScreen(xViewportStart, xViewportEnd, uARGB);
}














// match: 0x0116BD10
float Asura_Primitive_Render::GetDebugFontWidth()
{
    return 10.0f;
}
// match: 0x0116BD50
float Asura_Primitive_Render::GetDebugFontHeight()
{
    return 14.0f;
}

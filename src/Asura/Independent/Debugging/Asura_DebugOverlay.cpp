#include "Debugging/Asura_DebugOverlay.h"
#include "Debugging/Asura_DebugOverlay_Modes.h"
#include "Debugging/Asura_DebugOverlay_Alphabet.h"
#include "Rendering/Asura_Colour.h"
#include "Collections/Deprecated/Asura_FixedArray.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"
#include "Debugging/Asura_Logfile.h"
#include "Rendering/Asura_Frustum.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Debugging/Asura_DebugText.h"
#include "Camera/Asura_Camera.h"























namespace Asura_DebugOverlayData {

enum ASURA_DO_COMMAND {
    ASURA_DO_SPHERE,
    ASURA_DO_LINE,
    ASURA_DO_ARROW,
    ASURA_DO_CROSS,
    ASURA_DO_OBB,
    ASURA_DO_AXIS,
    ASURA_DO_BOUNDING_BOX,
    ASURA_DO_FRUSTUM,
    ASURA_DO_CONSOLE_STRING,
    ASURA_DO_DEBUG_STRING,
    ASURA_DO_NUM_PRIMS
};

// data: 0x01A2D278
static unsigned int s_auPrimMemSize[ASURA_DO_NUM_PRIMS] = {
    36, 36, 44, 28, 52, 44, 64, 56, 12, 24
};

















































// data: 0x01B9B5E8
static unsigned int s_uModeTextColour;
// data: 0x01B9B5EC
static unsigned int s_uDefaultConsoleColour;
// data: 0x01B9B5F0
static int s_iNumModes;
// data: 0x01B9B5F4
static unsigned char *s_pucListStart;
// data: 0x01B9B5F8
static unsigned char *s_pucListEnd;
// data: 0x01B9B5FC
static unsigned char *s_pucListNext;
// data: 0x01B9B600
static unsigned int s_uBufferUsedLastFrame;
// data: 0x01B9B604
static unsigned int s_uPeakBufferUsed;


// data: 0x01B9B678
static Asura_FixedArray<Asura_DebugOverlayMode, 16> s_xModes;
// data: 0x01B9BB38
static Asura_Vector_2 s_xConsoleStartPos(0.05f, 0.21f);
// data: 0x01B9BB40
static Asura_Vector_2 s_xConsoleLineSize(0.0f, 0.025f);
// data: 0x01B9BB48
static Asura_Vector_2 s_xConsoleCurrentPos(0.0f, 0.0f);










void RenderCommandList(const unsigned char *const pucListEnd, const bool bDrawIgnoreZBuffer);
void Render();
bool RenderSphere(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderFlatLine(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderArrow(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderCross(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderOBB(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderAxis(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer);
bool RenderConsoleString(const unsigned int uNumBytes);
bool RenderDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes);
void RenderStringScreenInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_2 &xPos);
void RenderStringWorldInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_3 &xPos);
void RenderStringInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const char *const szString, const unsigned int uARGB);
void RenderLineStripInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const float *const pfCoords, const unsigned int uNumPoints, const unsigned int uARGB);
bool CanAdd(ASURA_DO_COMMAND eCommand);
bool AddData(const void *const pData, const unsigned int uNumBytes);
bool AddFloat(const float fValue);
bool AddUint(const unsigned int uValue);
bool AddVector(const Asura_Vector_3 &xVector);
bool AddQuat(const Asura_Quat &xQuat);
bool AddRGBA(const Asura_RGBA &xColour);
bool AddARGB(const unsigned int uARGB);
bool AddString(const char *const szString, const unsigned int uNumBytes);
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer);
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes);
bool ReadData(void *const pData, const unsigned int uNumBytes);
bool ReadFloat(float &fValue);
bool ReadUint(unsigned int &uValue);
bool ReadVector(Asura_Vector_3 &xVector);
bool ReadQuat(Asura_Quat &xQuat);
bool ReadRGBA(Asura_RGBA &xColour);
bool ReadARGB(unsigned int &uARGB);
bool ReadString(const char *&szString, const unsigned int uNumBytes);
bool ReadHeader(unsigned int &uNumBytes, ASURA_DO_COMMAND &eCommand, bool &bWorldSpace, bool &bIgnoreZBuffer);
void SortModeList();



















// match: 0x00D570B0
void Asura_DebugOverlayMode::Initialise()
{
    m_iMode = ASURA_DO_RESERVED;
    m_pDoDebugFunc = NULL;
    m_pxUserData = NULL;
    m_xName.MakeBlank();
}


// match: 0x00D57130
bool Initialise(const int iMemorySize)
{
    s_pucListEnd = NULL;
    s_pucListNext = NULL;
    s_uBufferUsedLastFrame = 0;
    s_uPeakBufferUsed = 0;
    s_pucListStart = new unsigned char[iMemorySize];
    if (s_pucListStart == NULL) {

        return false;
    }
    s_pucListEnd = s_pucListStart + iMemorySize;
    s_pucListNext = s_pucListStart;

    for (int i = 0; i < 16; ++i) {

        s_xModes[i].Initialise();
    }
    s_iNumModes = 0;

    Asura_RGBA xDefaultConsoleColour(150.0f / 255.0f, 1.0f, 180.0f / 255.0f, 1.0f);
    s_uDefaultConsoleColour = xDefaultConsoleColour.ToUIntARGB(false);

    Asura_RGBA xModeTextColour(200.0f / 255.0f, 50.0f / 255.0f, 100.0f / 255.0f, 1.0f);
    s_uModeTextColour = xModeTextColour.ToUIntARGB(false);

    return true;
}

// match: 0x00D573E0
bool Shutdown()
{
    delete[] s_pucListStart;
    s_pucListStart = NULL;
    s_pucListEnd = NULL;
    s_pucListNext = NULL;
    return true;
}
// match: 0x00D57470
void ResetCommandList()
{

    s_uBufferUsedLastFrame = s_pucListNext - s_pucListStart;
    s_uPeakBufferUsed = Asura_Maths::Max(s_uBufferUsedLastFrame, s_uPeakBufferUsed);

    s_pucListNext = s_pucListStart;
    s_xConsoleCurrentPos = s_xConsoleStartPos;
}

// match: 0x00D57510
void Reset()
{
    ResetCommandList();
}
// match: 0x00D57560
void RenderCommandList(const unsigned char *const pucListEnd, const bool bDrawIgnoreZBuffer)
{
    while (s_pucListNext < pucListEnd) {

        unsigned int uNumBytes;
        ASURA_DO_COMMAND eCommand;
        bool bWorldSpace;
        bool bIgnoreZBuffer;

        if (!ReadHeader(uNumBytes, eCommand, bWorldSpace, bIgnoreZBuffer)) {

            ASURA_ASSERT(false, "RenderCommandList ReadHeader failed");
            return;
        }

        if (bDrawIgnoreZBuffer != bIgnoreZBuffer) {


            s_pucListNext += uNumBytes - sizeof(unsigned int) * 2;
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
        case ASURA_DO_FRUSTUM: {

            bOK = RenderFrustum(bWorldSpace, bIgnoreZBuffer);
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




















































        default: {

            ASURA_ASSERTF(false, "RenderCommandList unknown eCommand %d\n", eCommand);
        }
        }

        if (!bOK) {



            s_pucListNext = const_cast<unsigned char *>(pucListEnd);
        }
    }
}
// match: 0x00D57940
int FindModeIndex(const int iMode)
{
    for (int i = 0; i < s_iNumModes; ++i) {

        if (s_xModes[i].m_iMode == iMode) {

            return i;
        }
    }
    return -1;
}
// match: 0x00D579D0
void Update()
{

    const int iModeIndex = FindModeIndex(Asura_DebugOverlay::GetCurrentMode());
    if (iModeIndex < 0) {

        return;
    }


    Asura_DebugOverlayMode &xMode = s_xModes[iModeIndex];
    if (xMode.m_pDoDebugFunc != NULL) {

        xMode.m_pDoDebugFunc(xMode.m_pxUserData);
    }
}





// match: 0x00D57AB0
void Render()
{

    const char *szDebugLevel = "None";
    const int iModeIndex = FindModeIndex(Asura_DebugOverlay::GetCurrentMode());
    if (iModeIndex >= 0) {

        szDebugLevel = s_xModes[iModeIndex].m_xName.GetString();
    }

    s_xConsoleCurrentPos = s_xConsoleStartPos;


    const float fFontHeight = Asura_DebugOverlay::GetUseVectorFont() ? Asura_DebugOverlay::GetVectorFontWidth() / Asura_DebugOverlay::GetVectorFontWHRatio() : 14.0f;
    s_xConsoleLineSize.y = fFontHeight / Asura_Viewport::GetHeight();


    Asura_StringBuffer<256> xDebugTitle("Debug Mode: %s (%d) Buffer usage: %.02f%%", ASURA_FORMATSTRING,
                                       szDebugLevel, Asura_DebugOverlay::GetCurrentMode(),
                                       Asura_Maths::FtoD(s_uBufferUsedLastFrame * 100.0f / (s_pucListEnd - s_pucListStart)));

    RenderStringScreenInternal(xDebugTitle.GetString(), s_uModeTextColour, s_xConsoleCurrentPos);
    s_xConsoleCurrentPos += s_xConsoleLineSize;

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



// match: 0x00D58050
bool RenderSphere(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xCentre;
    if (!ReadVector(xCentre)) {

        ASURA_ASSERT(false, "RenderSphere failed to read centre vector");
        return false;
    }
    float fRadius;
    if (!ReadFloat(fRadius)) {

        ASURA_ASSERT(false, "RenderSphere failed to read radius value");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

        ASURA_ASSERT(false, "RenderSphere failed to read ARGB value");
        return false;
    }
    unsigned int uNumSegments;
    if (!ReadUint(uNumSegments)) {

        ASURA_ASSERT(false, "RenderSphere failed to read num segments value");
        return false;
    }
    unsigned int uNumSlices;
    if (!ReadUint(uNumSlices)) {

        ASURA_ASSERT(false, "RenderSphere failed to read num slices value");
        return false;
    }
    if (uNumSegments == 0 || uNumSlices == 0) {

        return true;
    }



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

    return true;
}
// match: 0x00D58960
bool RenderFlatLine(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xStart;
    if (!ReadVector(xStart)) {

        ASURA_ASSERT(false, "RenderLine failed to read start vector");
        return false;
    }
    Asura_Vector_3 xEnd;
    if (!ReadVector(xEnd)) {

        ASURA_ASSERT(false, "RenderLine failed to read end vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

        ASURA_ASSERT(false, "RenderLine failed to read ARGB value");
        return false;
    }
    Asura_Render::RenderLine(xStart, xEnd, uARGB);

    return true;
}
// match: 0x00D58BB0
bool RenderArrow(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xStart;
    if (!ReadVector(xStart)) {

        ASURA_ASSERT(false, "RenderArrow failed to read start vector");
        return false;
    }
    Asura_Vector_3 xEnd;
    if (!ReadVector(xEnd)) {

        ASURA_ASSERT(false, "RenderArrow failed to read end vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

        ASURA_ASSERT(false, "RenderArrow failed to read ARGB value");
        return false;
    }
    float fHeadProportion;
    if (!ReadFloat(fHeadProportion)) {

        ASURA_ASSERT(false, "RenderArrow failed to read head proportion value");
        return false;
    }
    float fCrossSize;
    if (!ReadFloat(fCrossSize)) {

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
    }
    else {

        xXAxis = xDirection ^ Asura_Vector_3(0.0f, 1.0f, 0.0f);
        xYAxis = xXAxis ^ xDirection;
    }


    if (fCrossSize > 0.0f) {

        Asura_Render::RenderLine(xStart - xDirection * fCrossSize, xEnd, uARGB);

        Asura_Vector_3 xXHalfCross = xXAxis * fCrossSize;
        Asura_Render::RenderLine(xStart - xXHalfCross, xStart + xXHalfCross, uARGB);
        Asura_Vector_3 xYHalfCross = xYAxis * fCrossSize;
        Asura_Render::RenderLine(xStart - xYHalfCross, xStart + xYHalfCross, uARGB);
    }
    else {

        Asura_Render::RenderLine(xStart, xEnd, uARGB);
    }

    const float fHeadSize = fLength * fHeadProportion;
    Asura_Vector_3 xXHalfHead = xXAxis * fHeadSize;
    Asura_Render::RenderLine(xHeadStart + xXHalfHead, xEnd, uARGB);
    Asura_Render::RenderLine(xHeadStart - xXHalfHead, xEnd, uARGB);
    // NOTE: the second pair also uses the X axis.
    Asura_Vector_3 xYHalfHead = xXAxis * fHeadSize;
    Asura_Render::RenderLine(xHeadStart + xYHalfHead, xEnd, uARGB);
    Asura_Render::RenderLine(xHeadStart - xYHalfHead, xEnd, uARGB);

    return true;
}
// match: 0x00D595D0
bool RenderCross(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition)) {

        ASURA_ASSERT(false, "RenderCross failed to read position vector");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

        ASURA_ASSERT(false, "RenderCross failed to read ARGB value");
        return false;
    }
    float fSize;
    if (!ReadFloat(fSize)) {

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
// match: 0x00D59980
bool RenderOBB(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xCentre;
    if (!ReadVector(xCentre)) {

        ASURA_ASSERT(false, "RenderOBB failed to read centre vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat)) {

        ASURA_ASSERT(false, "RenderOBB failed to read orient quaternion");
        return false;
    }
    Asura_Vector_3 xHalfExtents;
    if (!ReadVector(xHalfExtents)) {

        ASURA_ASSERT(false, "RenderOBB failed to read half extents vector");
        return false;
    }

    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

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
// match: 0x00D5A050
bool RenderAxis(const bool bWorldSpace, const bool bIgnoreZBuffer)
{
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition)) {

        ASURA_ASSERT(false, "RenderAxis failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat)) {

        ASURA_ASSERT(false, "RenderAxis failed to read orient quaternion");
        return false;
    }
    float fSize;
    if (!ReadFloat(fSize)) {

        ASURA_ASSERT(false, "RenderAxis failed to read size value");
        return false;
    }
    float fAlpha;
    if (!ReadFloat(fAlpha)) {

        ASURA_ASSERT(false, "RenderAxis failed to read alpha value");
        return false;
    }
    Asura_Matrix_3x3 xOrient;
    xQuat.ToMatrix(xOrient);
    Asura_Render::RenderAxes(xPosition, xOrient, fSize, fAlpha);

    return true;
}

// match: 0x00D5A380
bool RenderBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer) {
    Asura_Vector_3 xMin;
    if (!ReadVector(xMin)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read min vector");
        return false;
    }
    Asura_Vector_3 xMax;
    if (!ReadVector(xMax)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read max vector");
        return false;
    }
    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat)) {

        ASURA_ASSERT(false, "RenderBoundingBox failed to read orient quaternion");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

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
// match: 0x00D5ABB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool RenderFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer) {
    float fNearPlane;
    if (!ReadFloat(fNearPlane)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read near plane value");
        return false;
    }
    float fFarPlane;
    if (!ReadFloat(fFarPlane)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read far plane value");
        return false;
    }
    float fTanHorizontalFOV;
    if (!ReadFloat(fTanHorizontalFOV)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read tan horizontal FOV");
        return false;
    }
    float fTanVerticalFOV;
    if (!ReadFloat(fTanVerticalFOV)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read tan vertical FOV");
        return false;
    }
    Asura_Frustum xFrustum;
    xFrustum.SetForFOV(fNearPlane, fFarPlane, fTanHorizontalFOV, fTanVerticalFOV);

    Asura_Vector_3 xPosition;
    if (!ReadVector(xPosition)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read position vector");
        return false;
    }
    Asura_Quat xQuat;
    if (!ReadQuat(xQuat)) {

        ASURA_ASSERT(false, "RenderFrustum failed to read orient quaternion");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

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
// match: 0x00D5B380
bool RenderConsoleString(const unsigned int uNumBytes)
{
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

        ASURA_ASSERT(false, "RenderConsoleString failed to read ARGB value");
        return false;
    }
    const unsigned int uStringLen = uNumBytes - s_auPrimMemSize[ASURA_DO_CONSOLE_STRING];
    const char *szString = NULL;
    if (!ReadString(szString, uStringLen)) {

        ASURA_ASSERT(false, "RenderConsoleString failed to read string data");
        return false;
    }

    RenderStringScreenInternal(szString, uARGB, s_xConsoleCurrentPos);
    s_xConsoleCurrentPos += s_xConsoleLineSize;

    return true;
}
// match: 0x00D5B560
bool RenderDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes)
{
    Asura_Vector_3 xPos3D;
    if (!ReadVector(xPos3D)) {

        ASURA_ASSERT(false, "RenderDebugString failed to read pos value");
        return false;
    }
    unsigned int uARGB;
    if (!ReadARGB(uARGB)) {

        ASURA_ASSERT(false, "RenderDebugString failed to read ARGB value");
        return false;
    }
    const unsigned int uStringLen = uNumBytes - s_auPrimMemSize[ASURA_DO_DEBUG_STRING];
    const char *szString = NULL;
    if (!ReadString(szString, uStringLen)) {

        ASURA_ASSERT(false, "RenderDebugString failed to read string data");
        return false;
    }

    if (!bWorldSpace) {

        Asura_Vector_2 xPos2D(xPos3D.x, xPos3D.y);
        RenderStringScreenInternal(szString, uARGB, xPos2D);
    }
    else {

        RenderStringWorldInternal(szString, uARGB, xPos3D);
    }

    return true;
}

// match: 0x00D5B830
void RenderStringScreenInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_2 &xPos)
{
    if (szString == NULL) {

        return;
    }

    const float fFontWidth = Asura_DebugOverlay::GetUseVectorFont() ?
        Asura_DebugOverlay::GetVectorFontWidth() / Asura_Viewport::GetWidth() : 10.0f;
    const float fFontHeight = Asura_DebugOverlay::GetUseVectorFont() ?
        fFontWidth / Asura_DebugOverlay::GetVectorFontWHRatio() : 14.0f;
    Asura_Vector_2 xScale(fFontWidth, fFontHeight);

    RenderStringInternal(xPos, xScale, szString, uARGB);
}


// match: 0x00D5B9A0
void RenderStringWorldInternal(const char *const szString, const unsigned int uARGB, const Asura_Vector_3 &xPos)
{
    if (szString == NULL) {

        return;
    }

    const float fFontWidth = Asura_DebugOverlay::GetUseVectorFont() ?
        Asura_DebugOverlay::GetVectorFontWidth() / Asura_Viewport::GetWidth() : 10.0f;
    const float fFontHeight = Asura_DebugOverlay::GetUseVectorFont() ?
        fFontWidth / Asura_DebugOverlay::GetVectorFontWHRatio() : 14.0f;


    Asura_Vector_3 xScreenPos(xPos);
    Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenPos, false);
    if (xScreenPos.z <= 0.0f) {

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
// match: 0x00D5BEE0
void RenderStringInternal(const Asura_Vector_2 &xPos, const Asura_Vector_2 &xScale, const char *const szString, const unsigned int uARGB)
{
    if (Asura_DebugOverlay::GetUseVectorFont()) {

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
    }
    else {

        const unsigned int uScreenWidth = Asura_Viewport::GetWidth();
        const unsigned int uScreenHeight = Asura_Viewport::GetHeight();
        const float fScreenWidth = static_cast<float>(uScreenWidth);
        const float fScreenHeight = static_cast<float>(uScreenHeight);
        const int iX = Asura_Maths::FloatToInt(fScreenWidth * xPos.x / 10.0f);
        const int iY = Asura_Maths::FloatToInt(fScreenHeight * xPos.y / 14.0f);
        Asura_DebugText::AddTextBlock(iX, iY, uARGB, 0, szString);
    }
}
// match: 0x00D5C170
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
    Asura_Vector_2 xFirstPoint(*pfXValues, *pfYValues);
    pfXValues += 2;
    pfYValues += 2;

    Asura_Vector_2 xFrom = xOrigin + Asura_Vector_2(xFirstPoint.x * xPointScale.x, xFirstPoint.y * xPointScale.y);

    for (unsigned int u = 0; u < uNumLines; ++u) {

        Asura_Vector_2 xPoint(*pfXValues, *pfYValues);
        pfXValues += 2;
        pfYValues += 2;

        Asura_Vector_2 xTo = xOrigin + Asura_Vector_2(xPoint.x * xPointScale.x, xPoint.y * xPointScale.y);

        Asura_Render::Render2DLine(xFrom, xTo, uARGB);
        xFrom = xTo;
    }
}

// match: 0x00D5C5B0
bool CanAdd(ASURA_DO_COMMAND eCommand)
{
    const int iMemSize = s_auPrimMemSize[eCommand];
    if (s_pucListNext + iMemSize > s_pucListEnd) {

        return false;
    }
    return true;
}

// match: 0x00D5C610
bool AddData(const void *const pData, const unsigned int uNumBytes)
{
    const unsigned char *const pucNewListNext = s_pucListNext + uNumBytes;
    if (pucNewListNext > s_pucListEnd) {

        return false;
    }
    Asura_Mem::Copy(s_pucListNext, pData, uNumBytes);
    s_pucListNext += uNumBytes;
    return true;
}
// match: 0x00D5C7B0
bool AddFloat(const float fValue) {
    return AddData(&fValue, sizeof(fValue));
}
// match: 0x00D5C800
bool AddUint(const unsigned int uValue)
{
    return AddData(&uValue, sizeof(uValue));
}
// match: 0x00D5C850
bool AddVector(const Asura_Vector_3 &xVector)
{
    if (!AddFloat(xVector.x)) {

        return false;
    }
    if (!AddFloat(xVector.y)) {

        return false;
    }
    if (!AddFloat(xVector.z)) {

        return false;
    }
    return true;
}
// match: 0x00D5C900
bool AddQuat(const Asura_Quat &xQuat)
{
    if (!AddFloat(xQuat.x)) {

        return false;
    }
    if (!AddFloat(xQuat.y)) {

        return false;
    }
    if (!AddFloat(xQuat.z)) {

        return false;
    }
    if (!AddFloat(xQuat.w)) {

        return false;
    }
    return true;
}
// match: 0x00D5C9D0
bool AddRGBA(const Asura_RGBA &xColour)
{
    const unsigned int uColour = xColour.ToUIntARGB(true);
    return AddARGB(uColour);
}
// match: 0x00D5CA30
bool AddARGB(const unsigned int uARGB)
{
    return AddData(&uARGB, sizeof(uARGB));
}
// match: 0x00D5CA80
bool AddString(const char *const szString, const unsigned int uNumBytes)
{
    return AddData(szString, uNumBytes);
}

// match: 0x00D5CAE0
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer)
{

    ASURA_ASSERTF(( ( eCommand != ASURA_DO_CONSOLE_STRING ) && ( eCommand != ASURA_DO_DEBUG_STRING ) ), "AddHeader wrong eCommand %d", eCommand);
    const unsigned int uNumBytes = s_auPrimMemSize[eCommand];
    return AddHeader(eCommand, bWorldSpace, bIgnoreZBuffer, uNumBytes);
}

// match: 0x00D5CBD0
bool AddHeader(ASURA_DO_COMMAND eCommand, const bool bWorldSpace, const bool bIgnoreZBuffer, const unsigned int uNumBytes)
{
    const unsigned char *const pucNewListNext = s_pucListNext + uNumBytes;
    if (pucNewListNext > s_pucListEnd) {

        ASURA_ASSERTF(false, "AddHeader not enough memory adding eCommand %d uNumBytes %d", eCommand, uNumBytes);
        return false;
    }

    if (!AddUint(uNumBytes)) {

        ASURA_ASSERTF(false, "AddHeader failed to add command size eCommand %d uNumBytes %d", eCommand, uNumBytes);
        return false;
    }
    unsigned int uHeader = eCommand & 0xffff;
    uHeader |= bWorldSpace ? 0x10000 : 0;
    uHeader |= bIgnoreZBuffer ? 0x20000 : 0;
    if (!AddUint(uHeader)) {

        ASURA_ASSERTF(false, "AddHeader failed to add header eCommand %d uNumBytes %d", eCommand, uNumBytes);
        return false;
    }
    return true;
}

// match: 0x00D5CE40
bool ReadData(void *const pData, const unsigned int uNumBytes)
{
    const unsigned char *const pucNewListNext = s_pucListNext + uNumBytes;
    if (pucNewListNext > s_pucListEnd) {

        return false;
    }
    Asura_Mem::Copy(pData, s_pucListNext, uNumBytes);
    s_pucListNext += uNumBytes;
    return true;
}
// match: 0x00D5CED0
bool ReadFloat(float &fValue) {
    return ReadData(&fValue, sizeof(fValue));
}
// match: 0x00D5CF20
bool ReadUint(unsigned int &uValue)
{
    return ReadData(&uValue, sizeof(uValue));
}
// match: 0x00D5CF70
bool ReadVector(Asura_Vector_3 &xVector)
{
    if (!ReadFloat(xVector.x)) {

        return false;
    }
    if (!ReadFloat(xVector.y)) {

        return false;
    }
    if (!ReadFloat(xVector.z)) {

        return false;
    }
    return true;
}
// match: 0x00D5D010
bool ReadQuat(Asura_Quat &xQuat)
{
    if (!ReadFloat(xQuat.x)) {

        return false;
    }
    if (!ReadFloat(xQuat.y)) {

        return false;
    }
    if (!ReadFloat(xQuat.z)) {

        return false;
    }
    if (!ReadFloat(xQuat.w)) {

        return false;
    }
    return true;
}
// match: 0x00D5D0D0
bool ReadRGBA(Asura_RGBA &xColour)
{
    unsigned int uColour = 0;
    if (!ReadARGB(uColour)) {

        return false;
    }

    xColour.FromUIntARGB(uColour);
    return true;
}
// match: 0x00D5D180
bool ReadARGB(unsigned int &uARGB)
{
    return ReadData(&uARGB, sizeof(uARGB));
}
// match: 0x00D5D1D0
bool ReadString(const char *&szString, const unsigned int uNumBytes)
{
    const unsigned char *const pucNewListNext = s_pucListNext + uNumBytes;
    if (pucNewListNext > s_pucListEnd) {

        return false;
    }
    // RULE-EXCEPTION: R4, the string is stored directly in the unsigned byte stream.
    szString = reinterpret_cast<const char *>(s_pucListNext);
    s_pucListNext += uNumBytes;
    return true;
}

// match: 0x00D5D240
bool ReadHeader(unsigned int &uNumBytes, ASURA_DO_COMMAND &eCommand, bool &bWorldSpace, bool &bIgnoreZBuffer)
{
    if (!ReadUint(uNumBytes)) {

        ASURA_ASSERT(false, "ReadHeader failed reading command size");
        return false;
    }
    unsigned int uHeader = 0;
    if (!ReadUint(uHeader)) {

        ASURA_ASSERT(false, "ReadHeader failed reading header");
        return false;
    }
    eCommand = static_cast<ASURA_DO_COMMAND>(uHeader & 0xffff);
    bWorldSpace = (uHeader & 0x10000) ? true : false;
    bIgnoreZBuffer = (uHeader & 0x20000) ? true : false;

    return true;
}

// match: 0x00D5D400
bool RegisterMode(const char *const szName, const int iMode, void (__cdecl *pCallbackFn)(void *const), void *const pxUserData)
{
    for (int i = 0; i < 16; ++i) {

        const int iFoundMode = s_xModes[i].m_iMode;
        if (iFoundMode == ASURA_DO_RESERVED) {

            s_xModes[i].m_iMode = iMode;
            s_xModes[i].m_pDoDebugFunc = pCallbackFn;
            s_xModes[i].m_pxUserData = pxUserData;
            s_xModes[i].m_xName = szName;
            SortModeList();
            return true;
        }
    }
    return false;
}
// match: 0x00D5D500
void SortModeList()
{


    for (int i = 0; i < 15; ++i) {

        for (int j = i + 1; j < 16; ++j) {

            const int iMode = s_xModes[i].m_iMode;
            const int jMode = s_xModes[j].m_iMode;

            if (iMode == ASURA_DO_RESERVED || jMode < iMode) {

                if (jMode != ASURA_DO_RESERVED) {


                    Asura_DebugOverlayMode xTemp = s_xModes[i];
                    s_xModes[i] = s_xModes[j];
                    s_xModes[j] = xTemp;
                }
            }
        }
    }


    s_iNumModes = 0;
    for (int i = 0; i < 16; ++i) {

        const int iMode = s_xModes[i].m_iMode;
        if (iMode != ASURA_DO_RESERVED) {


            ASURA_ASSERT(i == s_iNumModes, "");
            ++s_iNumModes;
        }
    }
}

}




using namespace Asura_DebugOverlayData;










// match: 0x00D5D960
static bool ConsoleCmd_Activate(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"DebugOverlay.Activate: activate/de-activate the debug overlay system");
    }
    else {

        Asura_DebugOverlay::SetActive(Asura_DebugOverlay::IsActive() ^ true);
    }
    return true;
}
// match: 0x00D5DA60
static bool ConsoleCmd_SelectMode(int iMode, bool bInterrogate, bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"DebugOverlay.SelectMode: select a specific debug overlay mode (integer)");
    }
    else if (bInterrogate) {

        const int iCurrentMode = Asura_DebugOverlay::GetCurrentMode();
        int iModeIndex = FindModeIndex(iCurrentMode);
        if (iModeIndex >= 0) {

            Asura_CommandConsole::Printf(L"    current mode is %d '%s'", iCurrentMode, s_xModes[iModeIndex].m_xName.GetString());
        }
    }
    else {

        Asura_DebugOverlay::SelectMode(iMode);
    }
    return true;
}
// match: 0x00D5DB30
static bool ConsoleCmd_PrevMode(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"DebugOverlay.PrevMode: select the previous debug overlay mode");
    }
    else {

        Asura_DebugOverlay::CycleDebugMode(-1);
    }
    return true;
}
// match: 0x00D5DBA0
static bool ConsoleCmd_NextMode(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf(L"DebugOverlay.NextMode: select the next debug overlay mode");
    }
    else {

        Asura_DebugOverlay::CycleDebugMode(1);
    }
    return true;
}



// data: 0x01B9B63C
int Asura_DebugOverlay::s_iCurrentMode = ASURA_DO_NONE;
// data: 0x01B9B63A
bool Asura_DebugOverlay::s_bActive = false;
// data: 0x01A2D2A0
bool Asura_DebugOverlay::s_bUseVectorFont = true;
// data: 0x01A2D2A4
float Asura_DebugOverlay::s_fVectorFontWidth = 12.0f;
// data: 0x01A2D2A8
float Asura_DebugOverlay::s_fVectorFontWHRatio = 0.5f;



// match: 0x00D5D7A0
void Asura_DebugOverlay::Initialise()
{
    const int iMemorySize = 32 * 1024;
    if (!Asura_DebugOverlayData::Initialise(iMemorySize)) {

        ASURA_ASSERTF(false, "Asura_DebugOverlay failed to initialise with memory size of %dKB", iMemorySize / 1024);
        return;
    }


    Asura_CommandConsole::AddCmd(L"DebugOverlay.Activate", ConsoleCmd_Activate);
    Asura_CommandConsole::AddCmd(L"DebugOverlay.SelectMode", ConsoleCmd_SelectMode);
    Asura_CommandConsole::AddCmd(L"DebugOverlay.PrevMode", ConsoleCmd_PrevMode);
    Asura_CommandConsole::AddCmd(L"DebugOverlay.NextMode", ConsoleCmd_NextMode);
    Asura_CommandConsole::AddVar(L"DebugOverlay.UseVectorFont", &s_bUseVectorFont);
    Asura_CommandConsole::AddVar(L"DebugOverlay.VectorFontWidth", &s_fVectorFontWidth, 1.0f, 32.0f);
    Asura_CommandConsole::AddVar(L"DebugOverlay.VectorFontWHRatio", &s_fVectorFontWHRatio, 0.1f, 2.0f);


    Reset();
}

// match: 0x00D5DC10
void Asura_DebugOverlay::Shutdown()
{
    Reset();
    Asura_DebugOverlayData::Shutdown();

}

// match: 0x00D5DC60
void Asura_DebugOverlay::Reset()
{
    Asura_DebugOverlayData::Reset();
    s_iCurrentMode = ASURA_DO_NONE;

}

// match: 0x00D5DCC0
bool Asura_DebugOverlay::RegisterMode(const char *const szName, const int iMode, void (__cdecl *pCallbackFn)(void *const), void *const pxUserData)
{
    if (iMode == ASURA_DO_RESERVED) {

        ASURA_ASSERTF(false, "RegisterMode '%s' ERROR iMode value %d is reserved for the debug overlay system\n", szName, iMode);
        return false;
    }

    const bool bReturn = Asura_DebugOverlayData::RegisterMode(szName, iMode, pCallbackFn, pxUserData);
    ASURA_ASSERTF(bReturn, "RegisterMode ERROR couldn't add mode '%s' to list", szName);
    return bReturn;
}

// match: 0x00D5DE40
bool Asura_DebugOverlay::SelectMode(const int iMode)
{
    const int iIndex = FindModeIndex(iMode);
    if (iIndex < 0) {

        ASURA_OUTPUT_TO_DEBUGGER("SelectMode can't find mode %d", iMode);

        return false;
    }
    s_iCurrentMode = iMode;

    ASURA_OUTPUT_TO_DEBUGGER("SelectMode '%s' Index %d Mode %d\n", s_xModes[iIndex].m_xName.GetString(), iIndex, s_iCurrentMode);
    return true;
}

// match: 0x00D5DF00
void Asura_DebugOverlay::CycleDebugMode(const int iIncrement)
{
    int iIndex = FindModeIndex(s_iCurrentMode);
    iIndex += iIncrement;

    if (iIndex >= s_iNumModes) {

        iIndex = 0;
    }
    if (iIndex < 0) {

        iIndex = s_iNumModes - 1;
    }
    s_iCurrentMode = s_xModes[iIndex].m_iMode;


    ASURA_OUTPUT_TO_DEBUGGER("CycleDebugMode %d '%s' Index %d Mode %d\n", iIncrement, s_xModes[iIndex].m_xName.GetString(), iIndex, s_iCurrentMode);
}

// match: 0x00D5DFF0
void Asura_DebugOverlay::Render()
{
    if (s_bActive == true) {

        Asura_DebugOverlayData::Render();
    }


    ResetCommandList();


}

// match: 0x00D5E050
void Asura_DebugOverlay::Update()
{

    if (!s_bActive) {

        return;
    }

    Asura_DebugOverlayData::Update();

}
// match: 0x00D5E0B0
bool Asura_DebugOverlay::ModeIsRegistered(const int iMode)
{
    return FindModeIndex(iMode) != -1;
}

// match: 0x00D5E110
void Asura_DebugOverlay::DrawTextScreen(const int iMode, const Asura_Vector_2 &xPos, const unsigned int uARGB, const char *const szFmtText, ...)
{
    if (!s_bActive || (iMode != ASURA_DO_GLOBAL && iMode != s_iCurrentMode)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);
    // NOTE: original omitted va_end.
    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;
    Asura_Vector_3 xPos3D(xPos.x, xPos.y, 0.0f);
    AddDebugString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos3D, uARGB);
}

// match: 0x00D5E2A0
void Asura_DebugOverlay::DrawTextWorld(const int iMode, const Asura_Vector_3 &xPos, const unsigned int uARGB, const char *const szFmtText, ...)
{
    if (!s_bActive || (iMode != ASURA_DO_GLOBAL && iMode != s_iCurrentMode)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);
    // NOTE: original omitted va_end.
    const bool bWorldSpace = true;
    const bool bIgnoreZBuffer = true;
    AddDebugString(bWorldSpace, bIgnoreZBuffer, xBuffer.GetString(), xPos, uARGB);
}
// match: 0x00D5E3E0
void Asura_DebugOverlay::DrawConsoleText(const int iMode, const char *const szFmtText, ...)
{
    if (!s_bActive || (iMode != ASURA_DO_GLOBAL && iMode != s_iCurrentMode)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;
    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);
    // NOTE: original omitted va_end.
    AddConsoleString(xBuffer.GetString(), s_uDefaultConsoleColour);
}
// match: 0x00D5E510
void Asura_DebugOverlay::DrawConsoleText(const int iMode, const unsigned int uARGB, const char *const szFmtText, ...)
{
    if (!s_bActive || (iMode != ASURA_DO_GLOBAL && iMode != s_iCurrentMode)) {

        return;
    }
    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;

    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);
    // NOTE: original omitted va_end.
    AddConsoleString(xBuffer.GetString(), uARGB);
}
// match: 0x00D5E630
void Asura_DebugOverlay::Printf(const int iMode, const char *const szFmtText, ...)
{
    if (!s_bActive || (iMode != ASURA_DO_GLOBAL && iMode != s_iCurrentMode)) {

        return;
    }

    Asura_StringBuffer<2048> xBuffer;
    va_list xArgs;

    va_start(xArgs, szFmtText);
    xBuffer.VPrint(szFmtText, xArgs);
    // NOTE: original omitted va_end.
    ASURA_OUTPUT_TO_DEBUGGER("%s\n", xBuffer.GetString());
}

// match: 0x00D5E750
void Asura_DebugOverlay::AddSphere(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xCentre, const float fRadius, const unsigned int uARGB, const unsigned int uNumSegments, const unsigned int uNumSlices)
{

    if (!CanAdd(ASURA_DO_SPHERE)) {

        return;
    }

    if (!AddHeader(ASURA_DO_SPHERE, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddSphere failed to add the header");
        return;
    }
    if (!AddVector(xCentre)) {

        ASURA_ASSERT(false, "AddSphere failed to add centre");
        return;
    }
    if (!AddFloat(fRadius)) {

        ASURA_ASSERT(false, "AddSphere failed to add radius");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddSphere failed to add ARGB");
        return;
    }
    if (!AddUint(uNumSegments)) {

        ASURA_ASSERT(false, "AddSphere failed to add num segments");
        return;
    }
    if (!AddUint(uNumSlices)) {

        ASURA_ASSERT(false, "AddSphere failed to add num slices");
    }



}

// match: 0x00D5EAB0
void Asura_DebugOverlay::AddLine(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB)
{

    if (!CanAdd(ASURA_DO_LINE)) {

        return;
    }

    if (!AddHeader(ASURA_DO_LINE, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddLine failed to add header");
        return;
    }
    if (!AddVector(xStart)) {

        ASURA_ASSERT(false, "AddLine failed to add start");
        return;
    }
    if (!AddVector(xEnd)) {

        ASURA_ASSERT(false, "AddLine failed to add end");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddLine failed to add ARGB");
    }



}

// match: 0x00D5ED80
void Asura_DebugOverlay::AddArrow(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xStart, const Asura_Vector_3 &xEnd, const unsigned int uARGB, const float fHeadProportion, const float fCrossSize)
{

    if (!CanAdd(ASURA_DO_ARROW)) {

        return;
    }

    if (!AddHeader(ASURA_DO_ARROW, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddArrow failed to add header");
        return;
    }
    if (!AddVector(xStart)) {

        ASURA_ASSERT(false, "AddArrow failed to add start");
        return;
    }
    if (!AddVector(xEnd)) {

        ASURA_ASSERT(false, "AddArrow failed to add end");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddArrow failed to add ARGB");
        return;
    }
    if (!AddFloat(fHeadProportion)) {

        ASURA_ASSERT(false, "AddArrow failed to add head proportion");
        return;
    }
    if (!AddFloat(fCrossSize)) {

        ASURA_ASSERT(false, "AddArrow failed to add head cross size");
    }

}
// match: 0x00D5F0E0
void Asura_DebugOverlay::AddCross(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const unsigned int uARGB, const float fSize)
{

    if (!CanAdd(ASURA_DO_CROSS)) {

        return;
    }

    if (!AddHeader(ASURA_DO_CROSS, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddCross failed to add header");
        return;
    }
    if (!AddVector(xPosition)) {

        ASURA_ASSERT(false, "AddCross failed to add position");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddLine failed to add ARGB");
        return;
    }
    if (!AddFloat(fSize)) {

        ASURA_ASSERT(false, "AddLine failed to add size");
    }



}
// match: 0x00D5F340
void Asura_DebugOverlay::AddOBB(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_OBB &xOBB, const unsigned int uARGB)
{

    if (!CanAdd(ASURA_DO_OBB)) {

        return;
    }

    if (!AddHeader(ASURA_DO_OBB, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddOBB failed to add header");
        return;
    }
    Asura_AVector3 xCentreA = xOBB.GetCentre();
    Asura_AMatrix3x3 xOrientA = xOBB.GetOrientation();
    Asura_AVector3 xHalfExtentsA = xOBB.GetHalfExtents();

    Asura_Vector_3 xCentre(xCentreA);
    if (!AddVector(xCentre)) {

        ASURA_ASSERT(false, "AddOBB failed to add centre");
        return;
    }
    Asura_Quat xQuat;
    xQuat.FromMatrix(xOrientA);
    if (!AddQuat(xQuat)) {

        ASURA_ASSERT(false, "AddOBB failed to add orientation");
        return;
    }
    Asura_Vector_3 xHalfExtents(xHalfExtentsA);
    if (!AddVector(xHalfExtents)) {

        ASURA_ASSERT(false, "AddOBB failed to add half extents");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddOBB failed to add ARGB");
    }



}
// match: 0x00D5F7A0
void Asura_DebugOverlay::AddAxis(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const float fSize, const float fAlpha)
{

    if (!CanAdd(ASURA_DO_AXIS)) {

        return;
    }

    if (!AddHeader(ASURA_DO_AXIS, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddAxis failed to add header");
    }
    if (!AddVector(xPosition)) {

        ASURA_ASSERT(false, "AddAxis failed to add position");
        return;
    }
    if (!AddQuat(xOrientation)) {

        ASURA_ASSERT(false, "AddAxis failed to add orientation");
        return;
    }
    if (!AddFloat(fSize)) {

        ASURA_ASSERT(false, "AddAxis failed to add size");
        return;
    }
    if (!AddFloat(fAlpha)) {

        ASURA_ASSERT(false, "AddAxis failed to add alpha");
    }



}
// match: 0x00D5FA80
void Asura_DebugOverlay::AddBoundingBox(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Bounding_Box &xBB, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB)
{

    if (!CanAdd(ASURA_DO_BOUNDING_BOX)) {

        return;
    }

    if (!AddHeader(ASURA_DO_BOUNDING_BOX, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddBoundingBox failed to add header");
    }
    Asura_Vector_3 xMin = xBB.GetMin();
    if (!AddVector(xMin)) {

        ASURA_ASSERT(false, "AddBoundingBox failed to add min");
        return;
    }
    Asura_Vector_3 xMax = xBB.GetMax();
    if (!AddVector(xMax)) {

        ASURA_ASSERT(false, "AddBoundingBox failed to add max");
        return;
    }
    if (!AddVector(xPosition)) {

        ASURA_ASSERT(false, "AddBoundingBox failed to add position");
        return;
    }
    if (!AddQuat(xOrientation)) {

        ASURA_ASSERT(false, "AddBoundingBox failed to add orientation");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddBoundingBox failed to add ARGB");
    }



}
// match: 0x00D5FE40
void Asura_DebugOverlay::AddFrustum(const bool bWorldSpace, const bool bIgnoreZBuffer, const Asura_Frustum &xFrustum, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, const unsigned int uARGB)
{

    if (!CanAdd(ASURA_DO_FRUSTUM)) {

        return;
    }

    if (!AddHeader(ASURA_DO_FRUSTUM, bWorldSpace, bIgnoreZBuffer)) {

        ASURA_ASSERT(false, "AddFrustum failed to add header");
    }
    const float fNearPlane = xFrustum.GetNearPlane();
    if (!AddFloat(fNearPlane)) {

        ASURA_ASSERT(false, "AddFrustum failed to add near plane");
        return;
    }
    const float fFarPlane = xFrustum.GetFarPlane();
    if (!AddFloat(fFarPlane)) {

        ASURA_ASSERT(false, "AddFrustum failed to add far plane");
        return;
    }
    const float fTanHorizontalFOV = xFrustum.GetTanHorizontalFOV();
    if (!AddFloat(fTanHorizontalFOV)) {

        ASURA_ASSERT(false, "AddFrustum failed to add tan horizontal FOV");
        return;
    }
    const float fTanVerticalFOV = xFrustum.GetTanVerticalFOV();
    if (!AddFloat(fTanVerticalFOV)) {

        ASURA_ASSERT(false, "AddFrustum failed to add tan vertical FOV");
        return;
    }
    if (!AddVector(xPosition)) {

        ASURA_ASSERT(false, "AddFrustum failed to add position");
        return;
    }
    if (!AddQuat(xOrientation)) {

        ASURA_ASSERT(false, "AddFrustum failed to add orientation");
        return;
    }

    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddFrustum failed to add ARGB");
    }


}
// match: 0x00D603D0
void Asura_DebugOverlay::AddConsoleString(const char *const szText, const unsigned int uARGB)
{

    const int iStringLen = Asura_StringUtil::GetLength(szText) + 1;
    const unsigned int uNumBytes = s_auPrimMemSize[ASURA_DO_CONSOLE_STRING] + iStringLen;


    if (s_pucListNext + uNumBytes > s_pucListEnd) {

        return;
    }
    const bool bWorldSpace = false;
    const bool bIgnoreZBuffer = true;

    if (!AddHeader(ASURA_DO_CONSOLE_STRING, bWorldSpace, bIgnoreZBuffer, uNumBytes)) {

        ASURA_ASSERT(false, "AddConsoleString failed to add header");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddConsoleString failed to add colour");
        return;
    }
    if (!AddString(szText, iStringLen)) {

        ASURA_ASSERT(false, "AddConsoleString failed to add string");
    }

}
// match: 0x00D605E0
void Asura_DebugOverlay::AddDebugString(const bool bWorldSpace, const bool bIgnoreZBuffer, const char *const szText, const Asura_Vector_3 &xPos, const unsigned int uARGB)
{

    const int iStringLen = Asura_StringUtil::GetLength(szText) + 1;
    const unsigned int uNumBytes = s_auPrimMemSize[ASURA_DO_DEBUG_STRING] + iStringLen;


    if (s_pucListNext + uNumBytes > s_pucListEnd) {

        return;
    }
    if (!AddHeader(ASURA_DO_DEBUG_STRING, bWorldSpace, bIgnoreZBuffer, uNumBytes)) {

        ASURA_ASSERT(false, "AddDebugString failed to add header");
        return;
    }
    if (!AddVector(xPos)) {

        ASURA_ASSERT(false, "AddDebugString failed to add pos");
        return;
    }
    if (!AddARGB(uARGB)) {

        ASURA_ASSERT(false, "AddDebugString failed to add colour");
        return;
    }
    if (!AddString(szText, iStringLen)) {

        ASURA_ASSERT(false, "AddDebugString failed to add string");
    }

}

#include "Core/Asura_Graph.h"
#include "Rendering/Asura_Colour.h"


















// match: 0x00C9FDB0
// Asura_Graph<float>::GetZeroElement
template <>
float Asura_Graph<float>::GetZeroElement() const
{
    return 0.0f;
}


// match: 0x00C9FDF0
// Asura_Graph<Asura_Vector_2>::GetZeroElement
template <>
Asura_Vector_2 Asura_Graph<Asura_Vector_2>::GetZeroElement() const
{
    return Asura_Vector_2(0.0f, 0.0f);
}


// match: 0x00C9FE60
// Asura_Graph<Asura_Vector_3>::GetZeroElement
template <>
Asura_Vector_3 Asura_Graph<Asura_Vector_3>::GetZeroElement() const
{
    return Asura_Vector_3(0.0f, 0.0f, 0.0f);
}


// match: 0x00C9FED0
// Asura_Graph<Asura_RGBA>::GetZeroElement
template <>
Asura_RGBA Asura_Graph<Asura_RGBA>::GetZeroElement() const
{
    return Asura_RGBA(0.0f, 0.0f, 0.0f, 0.0f);
}



// match: 0x00C9FF50
// Asura_Graph<float>::ClampToMinimum
template <>
void Asura_Graph<float>::ClampToMinimum(float &fValue, float fClampMinimum) const
{
    fValue = Asura_Maths::Max(fValue, fClampMinimum);
}


// match: 0x00C9FFC0
// Asura_Graph<float>::ClampToMaximum
template <>
void Asura_Graph<float>::ClampToMaximum(float &fValue, float fClampMaximum) const
{
    fValue = Asura_Maths::Min(fValue, fClampMaximum);
}


// match: 0x00CA0030
// Asura_Graph<Asura_Vector_2>::ClampToMinimum
template <>
void Asura_Graph<Asura_Vector_2>::ClampToMinimum(Asura_Vector_2 &xValue, float fClampMinimum) const
{
    xValue.x = Asura_Maths::Max(xValue.x, fClampMinimum);
    xValue.y = Asura_Maths::Max(xValue.y, fClampMinimum);
}


// match: 0x00CA00B0
// Asura_Graph<Asura_Vector_2>::ClampToMaximum
template <>
void Asura_Graph<Asura_Vector_2>::ClampToMaximum(Asura_Vector_2 &xValue, float fClampMaximum) const
{
    xValue.x = Asura_Maths::Min(xValue.x, fClampMaximum);
    xValue.y = Asura_Maths::Min(xValue.y, fClampMaximum);
}


// match: 0x00CA0130
// Asura_Graph<Asura_Vector_3>::ClampToMinimum
template <>
void Asura_Graph<Asura_Vector_3>::ClampToMinimum(Asura_Vector_3 &xValue, float fClampMinimum) const
{
    xValue.x = Asura_Maths::Max(xValue.x, fClampMinimum);
    xValue.y = Asura_Maths::Max(xValue.y, fClampMinimum);
    xValue.z = Asura_Maths::Max(xValue.z, fClampMinimum);
}


// match: 0x00CA01D0
// Asura_Graph<Asura_Vector_3>::ClampToMaximum
template <>
void Asura_Graph<Asura_Vector_3>::ClampToMaximum(Asura_Vector_3 &xValue, float fClampMaximum) const
{
    xValue.x = Asura_Maths::Min(xValue.x, fClampMaximum);
    xValue.y = Asura_Maths::Min(xValue.y, fClampMaximum);
    xValue.z = Asura_Maths::Min(xValue.z, fClampMaximum);
}


// match: 0x00CA0270
// Asura_Graph<Asura_RGBA>::ClampToMinimum
template <>
void Asura_Graph<Asura_RGBA>::ClampToMinimum(Asura_RGBA &xValue, float fClampMinimum) const
{
    xValue.m_fA = Asura_Maths::Max(xValue.m_fA, fClampMinimum);
    xValue.m_fR = Asura_Maths::Max(xValue.m_fR, fClampMinimum);
    xValue.m_fG = Asura_Maths::Max(xValue.m_fG, fClampMinimum);
    xValue.m_fB = Asura_Maths::Max(xValue.m_fB, fClampMinimum);
}


// match: 0x00CA0330
// Asura_Graph<Asura_RGBA>::ClampToMaximum
template <>
void Asura_Graph<Asura_RGBA>::ClampToMaximum(Asura_RGBA &xValue, float fClampMaximum) const
{
    xValue.m_fA = Asura_Maths::Min(xValue.m_fA, fClampMaximum);
    xValue.m_fR = Asura_Maths::Min(xValue.m_fR, fClampMaximum);
    xValue.m_fG = Asura_Maths::Min(xValue.m_fG, fClampMaximum);
    xValue.m_fB = Asura_Maths::Min(xValue.m_fB, fClampMaximum);
}

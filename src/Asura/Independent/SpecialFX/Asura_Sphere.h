#pragma once

#include "Core/Asura_Maths.h"

// guess: subdivision and array bounds from the five rings in each hemisphere.
#define SPHERE_SUBDIVISIONS 5
#define SPHERE_FACES (8 * SPHERE_SUBDIVISIONS * SPHERE_SUBDIVISIONS)
#define SPHERE_VERTICES (SPHERE_FACES / 2 + 2)
#define SPHERE_OCTANT_VERTICES ((SPHERE_SUBDIVISIONS + 1) * (SPHERE_SUBDIVISIONS + 2) / 2)

struct TRI_FACE {
    int v[3];
};























class Asura_Sphere_Vertex {
public:
    float x;
    float y;
    float z;
    int Colour;
    float U;
    float V;

    // The operator is recorded as a procedure but omitted from the class field list.
    void operator=(const Asura_Vector_3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

extern unsigned short SphereIndices[SPHERE_FACES * 3];
extern Asura_Sphere_Vertex SphereVertex[SPHERE_VERTICES];
extern TRI_FACE SphereFace[SPHERE_FACES];
extern Asura_Vector_3 OctantVertex[SPHERE_OCTANT_VERTICES];

void Generate_Sphere();

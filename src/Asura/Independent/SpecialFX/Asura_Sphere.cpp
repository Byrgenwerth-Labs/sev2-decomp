#include "SpecialFX/Asura_Sphere.h"



















// data: 0x01BEC868
unsigned short SphereIndices[SPHERE_FACES * 3];
// data: 0x01BECD18
Asura_Sphere_Vertex SphereVertex[SPHERE_VERTICES];
// data: 0x01BED6A8
TRI_FACE SphereFace[SPHERE_FACES];

// data: 0x01BEE008
Asura_Vector_3 OctantVertex[SPHERE_OCTANT_VERTICES];

// guess: each group of stores and its pointer advance share one source line.
#define OCTANT_VERTEX(X, Y, Z) { o->x = (X); o->y = (Y); o->z = (Z); ++o; }
#define SPHERE_FACE(A, B, C) { f->v[0] = (A); f->v[1] = (B); f->v[2] = (C); ++f; }




// match: 0x011E7D80
static void Generate_SphereOctant()
{
    float i, j;

    Asura_Vector_3 *o = OctantVertex;


    OCTANT_VERTEX(0.0f, 0.0f, 1.0f);


    for (i = 1; i < SPHERE_SUBDIVISIONS; i++) {
        float cosPhi, sinPhi;

        {
            float phi = (Pi / 2 / SPHERE_SUBDIVISIONS) * i;
            cosPhi = Asura_Maths::Cosine(phi);
            sinPhi = Asura_Maths::Sine(phi);
        }



        OCTANT_VERTEX(sinPhi, 0.0f, cosPhi);

        for (j = 1; j < i; j++) {
            float cosTheta, sinTheta;

            {
                float theta = Pi / 2 * j / i;
                cosTheta = Asura_Maths::Cosine(theta);
                sinTheta = Asura_Maths::Sine(theta);
            }


            OCTANT_VERTEX(cosTheta * sinPhi, sinTheta * sinPhi, cosPhi);
        }


        OCTANT_VERTEX(0.0f, sinPhi, cosPhi);
    }


    OCTANT_VERTEX(1.0f, 0.0f, 0.0f);

    for (j = 1; j < SPHERE_SUBDIVISIONS; j++) {
        float cosTheta, sinTheta;

        {
            float theta = (Pi / 2 / SPHERE_SUBDIVISIONS) * j;
            cosTheta = Asura_Maths::Cosine(theta);
            sinTheta = Asura_Maths::Sine(theta);
        }

        OCTANT_VERTEX(cosTheta, sinTheta, 0.0f);
    }


    OCTANT_VERTEX(0.0f, 1.0f, 0.0f);
}
// match: 0x011E7250
void Generate_Sphere()
{
    {
        int i, j;

        Asura_Sphere_Vertex *v = SphereVertex;
        Asura_Vector_3 *o = OctantVertex;

        Generate_SphereOctant();


        *v++ = *o;
        for (i = 0; ++i <= SPHERE_SUBDIVISIONS;) {

            o += i;

            for (j = i; --j >= 0; o++, v++) {

                *v = *o;
            }

            for (j = i; --j >= 0; o--, v++) {

                v->x = -o->x;
                v->y = o->y;
                v->z = o->z;
            }

            for (j = i; --j >= 0; o++, v++) {

                v->x = -o->x;
                v->y = -o->y;
                v->z = o->z;
            }

            for (j = i; --j >= 0; o--, v++) {

                v->x = o->x;
                v->y = -o->y;
                v->z = o->z;
            }
        }
        while (--i > 1) {

            o -= i;

            for (j = i; --j > 0; o++, v++) {

                v->x = o->x;
                v->y = o->y;
                v->z = -o->z;
            }

            for (j = i; --j > 0; o--, v++) {

                v->x = -o->x;
                v->y = o->y;
                v->z = -o->z;
            }

            for (j = i; --j > 0; o++, v++) {

                v->x = -o->x;
                v->y = -o->y;
                v->z = -o->z;
            }

            for (j = i; --j > 0; o--, v++) {

                v->x = o->x;
                v->y = -o->y;
                v->z = -o->z;
            }
        }
        o--;

        v->x = -o->x;
        v->y = -o->y;
        v->z = -o->z;
    }

    {

        TRI_FACE *f = SphereFace;
        int kv, kw, ko, kv0, kw0, i, j;
        // RULE-EXCEPTION: R35, paired ring starts share one expression (EAX then ECX).
        kv = 0, kw = 1;

        for (i = 0; i < SPHERE_SUBDIVISIONS; i++) {

            kv0 = kv, kw0 = kw;
            for (ko = 1; ko <= 3; ko++) {

                for (j = i; ; j--) {

                    SPHERE_FACE(kv, kw, ++kw);
                    if (j == 0) { break; }
                    SPHERE_FACE(kv, kw, ++kv);
                }
            }
            for (j = i; ; j--) {

                if (j == 0) {

                    SPHERE_FACE(kv0, kw, kw0);
                    ++kv;
                    ++kw;
                    break;
                }
                SPHERE_FACE(kv, kw, ++kw);
                if (j == 1) {
                    SPHERE_FACE(kv, kw, kv0);
                } else {
                    SPHERE_FACE(kv, kw, ++kv);
                }
            }
        }
        while (--i >= 0) {

            kv0 = kv, kw0 = kw;
            for (ko = 5; ko <= 7; ko++) {

                for (j = i; ; j--) {

                    SPHERE_FACE(kv, kw, ++kv);
                    if (j == 0) { break; }
                    SPHERE_FACE(kv, kw, ++kw);
                }
            }
            for (j = i; ; j--) {

                if (j == 0) {

                    SPHERE_FACE(kv, kw0, kv0);
                    ++kv;
                    ++kw;
                    break;
                }
                SPHERE_FACE(kv, kw, ++kv);
                if (j == 1) {
                    SPHERE_FACE(kv, kw, kw0);
                } else {
                    SPHERE_FACE(kv, kw, ++kw);
                }
            }
        }
    }
    {
        int i;
        Asura_Sphere_Vertex *vSphere = SphereVertex;
        for (i = 0; i < SPHERE_VERTICES; i++, vSphere++) {


            SphereVertex[i].U = (Asura_Maths::ArcCosine(vSphere->y) / (2 * Pi) + 0.5f) * 16;
            SphereVertex[i].V = (Asura_Maths::ArcTangent(vSphere->z, vSphere->x) / (2 * Pi) + 0.5f) * 16;
            SphereVertex[i].Colour = 0x3fffffff;

        }
        for (i = 0; i < SPHERE_FACES; i++) {

            for (int n = 0; n < 3; n++) {
                SphereIndices[i * 3 + n] = static_cast<unsigned short>(SphereFace[i].v[n]);
            }
        }
    }
}

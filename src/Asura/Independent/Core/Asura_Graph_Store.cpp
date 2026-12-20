#include "Core/Asura_Graph_Store.h"
#include "Rendering/Asura_Colour.h"





















// match: 0x00CA04D0
template <> float Asura_GraphStoreNode_Graph<float>::GetDefaultValue() { return 0.0f; }
// match: 0x00CA0500
template <> Asura_Vector_2 Asura_GraphStoreNode_Graph<Asura_Vector_2>::GetDefaultValue() { return Asura_Maths::ZeroVector2; }
// match: 0x00CA0560
template <> Asura_Vector_3 Asura_GraphStoreNode_Graph<Asura_Vector_3>::GetDefaultValue() { return Asura_Maths::ZeroVector3; }
// match: 0x00CA05C0
template <> Asura_RGBA Asura_GraphStoreNode_Graph<Asura_RGBA>::GetDefaultValue() { return Asura_RGBA(0.0f, 0.0f, 0.0f, 0.0f); }























































// match: 0x00CA0630
void Asura_Graph_Store::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uNumberOfGraphs;
    xStream >> uNumberOfGraphs;

    while (uNumberOfGraphs--) {

        unsigned int uGraphID;
        xStream >> uGraphID;

        int iGraphType;
        xStream >> iGraphType;
        Asura_GraphStoreNode *pxNode = CreateGraphNode(iGraphType, xStream);
        if (pxNode) {






            AddGraph(pxNode, uGraphID);
        }
    }
}
// match: 0x00CA08E0
int Asura_GraphStoreNode::GetNodeDataType() const
{
    return ASURA_GRAPHTYPE_NULL;
}
// match: 0x00CA0920
template <> int Asura_GraphStoreNode_Graph<float>::GetNodeDataType() const
{
    return ASURA_GRAPHTYPE_FLOAT;
}
// match: 0x00CA0960
template <> int Asura_GraphStoreNode_Graph<Asura_Vector_2>::GetNodeDataType() const
{
    return ASURA_GRAPHTYPE_VECTOR2;
}
// match: 0x00CA09A0
template <> int Asura_GraphStoreNode_Graph<Asura_Vector_3>::GetNodeDataType() const
{
    return ASURA_GRAPHTYPE_VECTOR3;
}
// match: 0x00CA09E0
template <> int Asura_GraphStoreNode_Graph<Asura_RGBA>::GetNodeDataType() const
{
    return ASURA_GRAPHTYPE_RGBA;
}
// match: 0x00CA0A20
Asura_GraphStoreNode *Asura_Graph_Store::CreateGraphNode(int iGraphType, Asura_Chunk_Stream &xStream)
{
    Asura_GraphStoreNode *pxNewNode = NULL;

    switch (iGraphType) {

        case ASURA_GRAPHTYPE_FLOAT: {

            pxNewNode = new Asura_GraphStoreNode_Graph<float>(xStream);
            break;
        }

        case ASURA_GRAPHTYPE_VECTOR2: {

            pxNewNode = new Asura_GraphStoreNode_Graph<Asura_Vector_2>(xStream);
            break;
        }

        case ASURA_GRAPHTYPE_VECTOR3: {

            pxNewNode = new Asura_GraphStoreNode_Graph<Asura_Vector_3>(xStream);
            break;
        }

        case ASURA_GRAPHTYPE_RGBA: {

            pxNewNode = new Asura_GraphStoreNode_Graph<Asura_RGBA>(xStream);
            break;
        }





        default: {
            ASURA_ASSERTF(0, "Unknown graph type in node (%d)\n", iGraphType);
            break;
        }
    }


    return pxNewNode;
}

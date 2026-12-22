#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Graph.h"
#include "Rendering/asura_colour.h"
enum Asura_Graph_Type {
    ASURA_GRAPHTYPE_NULL = 0,
    ASURA_GRAPHTYPE_FLOAT = 1,
    ASURA_GRAPHTYPE_VECTOR2 = 2,
    ASURA_GRAPHTYPE_VECTOR3 = 3,
    ASURA_GRAPHTYPE_RGBA = 4,
    ASURA_GRAPHTYPE_FIRSTPROJECTDEFINED = 256
};




























// vtable: 0x019331B4
class Asura_GraphStoreNode {
public:
    // match: 0x00CA13D0
    virtual ~Asura_GraphStoreNode() { }
    virtual int GetNodeDataType() const;
};





















// vtable: 0x01933164
// vtable: 0x01933178
// vtable: 0x0193318C
// vtable: 0x019331A0
template <typename T>
class Asura_GraphStoreNode_Graph : public Asura_GraphStoreNode {
public:
    Asura_GraphStoreNode_Graph(const Asura_Graph<T> &);
    // match: 0x00CA0D00
    Asura_GraphStoreNode_Graph(Asura_Chunk_Stream &xStream)
        : m_xGraph(xStream)
    {
    }
    // match: 0x00FFB630
    Asura_GraphStoreNode_Graph()
    {
        m_xGraph.Initialise(32, GetDefaultValue(), GetDefaultValue(), 0.0f, 1.0f);
    }
    // match: 0x00CA1360
    virtual ~Asura_GraphStoreNode_Graph() { }

    T GetCorrespondingValue(float) const;
    // match: 0x00CA0D80
    virtual const Asura_Graph<T> *GetGraph() const { return &m_xGraph; }
    virtual Asura_Graph<T> *GetGraph() { return &m_xGraph; } // match: 0x00CA0DC0
    virtual int GetNodeDataType() const;

    static T GetDefaultValue();

protected:
    Asura_Graph<T> m_xGraph;

private:
    Asura_GraphStoreNode_Graph(const Asura_GraphStoreNode_Graph &);
    Asura_GraphStoreNode_Graph &operator=(const Asura_GraphStoreNode_Graph &);
};











































// vtable: 0x01924C4C
class Asura_Graph_Store {
public:
    // match: 0x00C05F80
    Asura_Graph_Store() {}




    // match: 0x00C06060
    virtual ~Asura_Graph_Store()
    {
        Reset();
    }
    // match: 0x00C060D0
    void Reset()
    {
        Asura_TemplateHashTree_Iterator<Asura_GraphStoreNode *> xIt(m_xGraphTree);
        while (!xIt.Done()) {
            Asura_GraphStoreNode **ppxNode = xIt.GetCurrent();
            if (ppxNode != NULL && *ppxNode != NULL) {
                delete *ppxNode;
                *ppxNode = NULL;
            }
            xIt.Next();
        }
        m_xGraphTree.Reset();
    }

    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
















































    // match: 0x00CA0780
    bool AddGraph(Asura_GraphStoreNode *pxNode, unsigned int uGraphID)
    {
        ASURA_ASSERT(pxNode, "Attempting to add graph to graph store, but no GraphStoreNode passed in.\n");
        if (!pxNode) { return false; }

        Asura_GraphStoreNode **ppxAddedNode = m_xGraphTree.AddNode(uGraphID, pxNode);
        if (!ppxAddedNode) {

            ASURA_ASSERTF(0, "Graph with hash ID 0x%08x already in graph store\n", uGraphID);
            return false;
        }

        *ppxAddedNode = pxNode;
        return true;
    }

    // match: 0x00C07F20
    Asura_GraphStoreNode *GetGraphStoreNode(unsigned int uGraphID)
    {
        Asura_GraphStoreNode **ppxNode = m_xGraphTree.GetDataByHash(uGraphID, true);
        if (ppxNode != NULL) {
            return *ppxNode;
        }
        return NULL;
    }

    const Asura_GraphStoreNode *GetGraphStoreNode(unsigned int) const;
    Asura_GraphStoreNode *RemoveGraph(unsigned int);










    // match: 0x013C4850
    template <typename T> Asura_Graph<T> *GetGraph(Asura_GraphStoreNode_Graph<T> *pxNode)
    {
        ASURA_ASSERT(pxNode, "Asking for a graph from a graph store node and passing in NULL is probably a bad idea!\n");
        if (pxNode != NULL) {

            return pxNode->GetGraph();
        }

        return NULL;
    }











    // match: 0x013C36E0
    template <typename T> Asura_Graph<T> *GetGraph(unsigned int uGraphID)
    {
        Asura_GraphStoreNode *pxNode = GetGraphStoreNode(uGraphID);


        Asura_GraphStoreNode_Graph<T> xTemporary;
        if (pxNode != NULL && xTemporary.GetNodeDataType() != pxNode->GetNodeDataType()) {

            ASURA_ASSERT(0, "Attempting to get a graph of one type from a graph node of a different type; returning NULL, to be safe, but this is REALLY bad and will probably lead to memory overwrites in a release build.\n");
            return NULL;
        }

        Asura_GraphStoreNode_Graph<T> *pxGraph = static_cast<Asura_GraphStoreNode_Graph<T> *>(pxNode);
        return GetGraph<T>(pxGraph);
    }
    const Asura_TemplateHashTree<Asura_GraphStoreNode *> &GetTree() const;
    Asura_TemplateHashTree<Asura_GraphStoreNode *> &GetTree();

protected:
    Asura_GraphStoreNode *CreateGraphNode(int iGraphType, Asura_Chunk_Stream &xStream);
    Asura_TemplateHashTree<Asura_GraphStoreNode *> m_xGraphTree;
};

#pragma once

struct Asura_StaticMessage;
class Asura_Chunk_Stream;























































class Asura_StaticMessage_Base {
public:
    void Initialise(Asura_StaticMessage *);

    static bool UseStructSizeForDataSize() { return true; }
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return 0; }
};































class Asura_StaticMessageNode {
public:


    // match: 0x00F432B0
    Asura_StaticMessageNode(int iMessageID) : m_iMessageID(iMessageID) {}

    // match: 0x00F433C0
    virtual ~Asura_StaticMessageNode() {}  // pdbx: line 104

    // match: 0x00F43310
    virtual int GetMessageID() const { return m_iMessageID; }  // pdbx: line 106
    virtual void ReadMessageFromChunkStream(Asura_Chunk_Stream &, Asura_StaticMessage *) const = 0;
    virtual int GetDataSize(Asura_StaticMessage *) const = 0;
    virtual void InitialiseMessageData(Asura_StaticMessage *) const = 0;
protected:
    int m_iMessageID;
};

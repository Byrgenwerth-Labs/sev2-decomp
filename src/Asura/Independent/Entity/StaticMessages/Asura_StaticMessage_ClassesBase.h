#pragma once
#include "Entity/Asura_StaticMessage_System.h"
struct Asura_StaticMessage;
class Asura_Chunk_Stream;























































class Asura_StaticMessage_Base {
public:
    void Initialise(Asura_StaticMessage *);
    // match: 0x00F43A60
    static bool UseStructSizeForDataSize() { return true; }
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return 0; } // match: 0x00F43A90
};






























// vtable: 0x01964E00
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
// vtable: 0x01964E18
// vtable: 0x01964E30
// vtable: 0x01964E48
// vtable: 0x01964E60
// vtable: 0x01964E78
// vtable: 0x01964E90
// vtable: 0x01964EA8
// vtable: 0x01964EC0
// vtable: 0x01964ED8
// vtable: 0x01964EF0
// vtable: 0x01964F08
// vtable: 0x01964F20
// vtable: 0x01964F38
// vtable: 0x01964F50
// vtable: 0x01964F68
// vtable: 0x01964F80
template<class T>
class Asura_StaticMessageDesc : public Asura_StaticMessageNode {
    typedef Asura_StaticMessageNode PARENT;
public:

    // match: 0x01516980
    Asura_StaticMessageDesc(int iMessageID, const char *szNameOverride) : PARENT(iMessageID), m_szNameOverride(szNameOverride) {}
    virtual ~Asura_StaticMessageDesc() {} // match: 0x00F4DEC0







    // match: 0x015169F0
    virtual int GetDataSize(Asura_StaticMessage *pxStaticMessage) const
    {
        if (T::UseStructSizeForDataSize()) {

            return sizeof(T);

        } else {

            T *pxMessageData = static_cast<T *>(pxStaticMessage->m_pData);
            if (pxMessageData != NULL) {

                return pxMessageData->GetDataSize(pxStaticMessage);

            } else {


                T xMessage;
                xMessage.Initialise(NULL);
                return xMessage.GetDataSize(pxStaticMessage);
            }
        }
    }
    // match: 0x01516B10
    virtual void ReadMessageFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) const
    {
        T *pxMessageData = static_cast<T *>(pxStaticMessage->m_pData);
        if (pxMessageData != NULL) {

            pxMessageData->ReadFromChunkStream(xStream, pxStaticMessage);
        }
    }









    // match: 0x01516B80
    virtual void InitialiseMessageData(Asura_StaticMessage *pxStaticMessage) const
    {
        if (pxStaticMessage->m_pData == NULL) {

            pxStaticMessage->AllocateMessageData(sizeof(T), true);
        }

        T *pxMessageData = static_cast<T *>(pxStaticMessage->m_pData);
        if (pxMessageData != NULL) {

            pxMessageData->Initialise(pxStaticMessage);
        }
    }
private:
    const char *m_szNameOverride;
};
























































// vtable: 0x01964DE8
class Asura_StaticMessageDesc_NoData : public Asura_StaticMessageNode {
    typedef Asura_StaticMessageNode PARENT;
public:
    // match: 0x00F43240
    Asura_StaticMessageDesc_NoData(int iMessageID, const char *szName) : PARENT(iMessageID), m_szName(szName) {}
    // match: 0x00F43570
    virtual ~Asura_StaticMessageDesc_NoData() {}  // pdbx: line 267

    // match: 0x00F43400
    virtual int GetMessageID() const { return m_iMessageID; }  // pdbx: line 269
    // match: 0x00F43440
    virtual void ReadMessageFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage) const {}  // pdbx: line 270
    // match: 0x00F43480
    virtual int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return 0; }  // pdbx: line 271
    // match: 0x00F434C0
    virtual void InitialiseMessageData(Asura_StaticMessage *pxStaticMessage) const {}  // pdbx: line 272
private:
    const char *m_szName;
};

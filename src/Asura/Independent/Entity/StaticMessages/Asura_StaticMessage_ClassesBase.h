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
// vtable: 0x01964E18, 0x01964E30, 0x01964E48, 0x01964E60, 0x01964E78, 0x01964E90, 0x01964EA8
// vtable: 0x01964EC0, 0x01964ED8, 0x01964EF0, 0x01964F08, 0x01964F20, 0x01964F38, 0x01964F50, 0x01964F68
// vtable: 0x01964F80, 0x01964F98, 0x01964FB0, 0x01964FC8, 0x01964FE0, 0x01964FF8, 0x01965010
// vtable: 0x01965028, 0x01965040, 0x01965058, 0x01965070, 0x01965088, 0x019650A0, 0x019650B8, 0x019650D0
// vtable: 0x019650E8, 0x01965100, 0x01965118, 0x01965130, 0x01965148, 0x01965160, 0x01965178
// vtable: 0x01965190, 0x019651A8, 0x019651C0, 0x019651D8, 0x019651F0, 0x01965208, 0x01965220, 0x01965238
// vtable: 0x01965250, 0x01965268, 0x01965280, 0x01965298, 0x019652B0, 0x019652C8, 0x019652E0
// vtable: 0x019652F8, 0x01965310, 0x01965328, 0x01965340, 0x01965358, 0x01965370, 0x01965388, 0x019653A0
// vtable: 0x019653B8, 0x019653D0, 0x019653E8, 0x01965400, 0x01965418, 0x01965430, 0x01965448
// vtable: 0x01965460, 0x01965478, 0x01965490, 0x019654A8, 0x019654C0, 0x019DC6D8, 0x019DC6F0, 0x019DC708
// vtable: 0x019DC720, 0x019DC738, 0x019DC750, 0x019DC768, 0x019DC780, 0x019DC798, 0x019DC7B0
// vtable: 0x019DC7C8, 0x019DC7E0, 0x019DC7F8, 0x019DC810, 0x019DC828, 0x019DC840, 0x019DC858, 0x019DC870
// vtable: 0x019DC888, 0x019DC8A0, 0x019DC8B8, 0x019DC8D0, 0x019DC8E8, 0x019DC900, 0x019DC918
// vtable: 0x019DC930, 0x019DC948, 0x019DC960, 0x019DC978, 0x019DC990, 0x019DC9A8, 0x019DC9C0, 0x019DC9D8
// vtable: 0x019DC9F0, 0x019DCA08, 0x019DCA20, 0x019DCA38, 0x019DCA50, 0x019DCA68, 0x019DCA80
// vtable: 0x019DCA98, 0x019DCAB0, 0x019DCAC8, 0x019DCAE0, 0x019DCAF8, 0x019DCB10, 0x019DCB28, 0x019DCB40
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

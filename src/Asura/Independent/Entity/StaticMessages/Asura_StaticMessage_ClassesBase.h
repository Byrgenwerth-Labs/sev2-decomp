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
















template<class T>
class Asura_StaticMessageDesc : public Asura_StaticMessageNode {
    typedef Asura_StaticMessageNode PARENT;
public:

    // match: 0x01516980
    Asura_StaticMessageDesc(int iMessageID, const char *szNameOverride) : PARENT(iMessageID), m_szNameOverride(szNameOverride) {}
    virtual ~Asura_StaticMessageDesc() {}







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

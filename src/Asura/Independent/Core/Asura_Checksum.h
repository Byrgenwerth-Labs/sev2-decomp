#pragma once




































class Asura_Checksum {
public:
    enum { CHECKSUM_LENGTH = 16 };

    // match: 0x00C8DE80
    Asura_Checksum()
    { Initialise(); }

    void Initialise();
    void Update(const unsigned char *pucInputBuffer, unsigned int uInputLen);
    void Finalise(unsigned char aucOutput[CHECKSUM_LENGTH]);
    static void EncodeFromBuffer(const unsigned char *pucBuffer, unsigned int uDataLength, unsigned char aucOutput[CHECKSUM_LENGTH]);
    static bool Compare(const unsigned char aucChecksum1[CHECKSUM_LENGTH], const unsigned char aucChecksum2[CHECKSUM_LENGTH]);

private:
    struct Context {
        unsigned int uState[4];
        unsigned int uCount[2];
        unsigned char ucBuffer[64];
    };

    Context m_xContext;

    void Transform(unsigned int auState[4], const unsigned char *ucBlock);
    void Encode(unsigned char *pucOutput, const unsigned int *puInput, unsigned int uLength);
    void Decode(unsigned int *puOutput, const unsigned char *pucInput, unsigned int uLength);
};

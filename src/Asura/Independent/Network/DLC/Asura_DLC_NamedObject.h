#pragma once

class Asura_Chunk_Stream;

class Asura_DLC_NamedObject {
public:
    Asura_DLC_NamedObject();
    virtual ~Asura_DLC_NamedObject() = 0;
    const wchar_t *GetUserFriendlyName() const;
    unsigned int GetHashID() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

private:
    unsigned int m_uTextStringHash;
    unsigned int m_uTextPageHash;
};

#pragma once

class Asura_Chunk_Stream;
// vtable: 0x01991C28
class Asura_DLC_NamedObject {
public:
    Asura_DLC_NamedObject();
    virtual ~Asura_DLC_NamedObject() = 0;
    const wchar_t *GetUserFriendlyName() const;




















    // match: 0x014E3790
    unsigned int GetHashID() const { return m_uTextStringHash; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);

private:
    unsigned int m_uTextStringHash;
    unsigned int m_uTextPageHash;
};

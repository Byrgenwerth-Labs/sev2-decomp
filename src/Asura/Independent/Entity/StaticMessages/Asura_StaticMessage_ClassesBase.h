#pragma once

struct Asura_StaticMessage;
























































class Asura_StaticMessage_Base {
public:
    void Initialise(Asura_StaticMessage *);

    static bool UseStructSizeForDataSize() { return true; }
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return 0; }
};

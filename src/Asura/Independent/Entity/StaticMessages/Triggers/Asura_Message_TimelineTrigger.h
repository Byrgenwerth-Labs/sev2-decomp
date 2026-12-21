#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;






















































class Asura_Message_TimelineTrigger : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *);
    void ReadFromChunkStream(Asura_Chunk_Stream &, Asura_StaticMessage *);
    void SetMessageHash(unsigned int);
    // match: 0x00E8DD10
    unsigned int GetMessageHash() const { return m_uMessageHash; }

    static void EditEnableMessage(Asura_StaticMessage *);

protected:
    static void EditEnableMessageCallback(void *);

private:
    unsigned int m_uMessageHash;

    enum {
        CURRENT_VERSION = 0
    };
};

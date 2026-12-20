#pragma once

#include "Core/Asura_String.h"

class Asura_Animation;
class Asura_Animation_IK_Solver;
class Asura_Animation_IK_Template_Chain;
class Asura_Chunk_Stream;

class Asura_Animation_IK_Template {
public:
    Asura_Animation_IK_Template(const char *);
    ~Asura_Animation_IK_Template();
    const char *GetName() const;
    // match: 0x00BDFC80
    // Asura_Animation_IK_Template::GetHashID
    unsigned int GetHashID() const { return m_uHashID; }
    void SetupIKSolver(Asura_Animation_IK_Solver *, Asura_Animation *) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
private:
    unsigned int m_uHashID;
    Asura_String m_xName;
    unsigned int m_uNumIKChains;
    Asura_Animation_IK_Template_Chain **m_ppxIKChains;
    unsigned int m_uSkinID;
};

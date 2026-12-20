#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_FacialAnimation_Face;
class Asura_FacialAnimation_FaceAnimation;

class Asura_Chunk_FacialAnimation_Face : public Asura_Chunk_Header {
public:
    bool Process(const int);
    static void Create(const unsigned int, const Asura_FacialAnimation_Face &, Asura_Chunk_Stream &);
    typedef Asura_Chunk_Header PARENT;

private:
    static const unsigned int s_uChunkVersion;
    Asura_Chunk_FacialAnimation_Face();
    Asura_Chunk_FacialAnimation_Face(const Asura_Chunk_FacialAnimation_Face &);
    ~Asura_Chunk_FacialAnimation_Face();
    Asura_Chunk_FacialAnimation_Face &operator=(const Asura_Chunk_FacialAnimation_Face &);
};

class Asura_Chunk_FacialAnimation_FaceAnimation : public Asura_Chunk_Header {
public:
    bool Process(const int);
    static void Create(const unsigned int, const Asura_FacialAnimation_FaceAnimation &, Asura_Chunk_Stream &);
    typedef Asura_Chunk_Header PARENT;

private:
    static const unsigned int s_uChunkVersion;
    Asura_Chunk_FacialAnimation_FaceAnimation();
    Asura_Chunk_FacialAnimation_FaceAnimation(const Asura_Chunk_FacialAnimation_FaceAnimation &);
    ~Asura_Chunk_FacialAnimation_FaceAnimation();
    Asura_Chunk_FacialAnimation_FaceAnimation &operator=(const Asura_Chunk_FacialAnimation_FaceAnimation &);
};

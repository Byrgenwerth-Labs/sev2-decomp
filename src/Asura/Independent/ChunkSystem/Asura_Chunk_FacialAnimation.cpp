#include "ChunkSystem/Asura_Chunk_FacialAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FacialAnimation/Asura_FacialAnimation_System.h"
#include "FacialAnimation/Asura_FacialAnimation_Face.h"
#include "FacialAnimation/Asura_FacialAnimation_FaceAnimation.h"

// data: 0x01928B64
const unsigned int Asura_Chunk_FacialAnimation_Face::s_uChunkVersion = 1;
// data: 0x01928B68
const unsigned int Asura_Chunk_FacialAnimation_FaceAnimation::s_uChunkVersion = 1;

















































// match: 0x00C27E30
bool Asura_Chunk_FacialAnimation_Face::Process(const int iFileHandle)
{
    switch (Version)
    {
    case s_uChunkVersion:
        {
            Asura_Chunk_File_Stream xStream(iFileHandle);
            unsigned int uHash;

            xStream >> uHash;
            Asura_FacialAnimation_System::CreateFace(uHash, xStream);
            return true;
        }

    default:
        {
            ASURA_ASSERT(false, "Unexpected chunk-version found for this Tools facial-animation face.");
            return false;
        }
    }
}









// match: 0x00C27FB0
void Asura_Chunk_FacialAnimation_Face::Create(const unsigned int uHash, const Asura_FacialAnimation_Face &xFace, Asura_Chunk_Stream &xStream)
{
    xStream.WriteChunk_Start(ASURA_CHUNK_FACIALANIMATION_FACE, s_uChunkVersion, 0);

    xStream << uHash;
    xFace.WriteToChunkStream(xStream);

    xStream.WriteChunk_End();
}













// match: 0x00C28030
bool Asura_Chunk_FacialAnimation_FaceAnimation::Process(const int iFileHandle)
{
    switch (Version)
    {
    case s_uChunkVersion:
        {
            Asura_Chunk_File_Stream xStream(iFileHandle);
            unsigned int uHash;

            xStream >> uHash;
            Asura_FacialAnimation_System::CreateFaceAnimation(uHash, xStream);
            return true;
        }

    default:
        {
            ASURA_ASSERT(false, "Unexpected chunk-version found for this Tools facial-animation face-animation.");
            return false;
        }
    }
}












// match: 0x00C281B0
void Asura_Chunk_FacialAnimation_FaceAnimation::Create(const unsigned int uHash, const Asura_FacialAnimation_FaceAnimation &xFaceAnimation, Asura_Chunk_Stream &xStream)
{
    xStream.WriteChunk_Start(ASURA_CHUNK_FACIALANIMATION_FACEANIMATION, s_uChunkVersion, 0);

    xStream << uHash;
    xFaceAnimation.WriteToChunkStream(xStream);

    xStream.WriteChunk_End();
}

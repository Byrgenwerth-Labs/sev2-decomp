#include "ChunkSystem/Asura_Chunk_ResourceFileList.h"
#include "FileAccess/Asura_FileAccess.h"


























// match: 0x00C56080
bool Asura_Chunk_ResourceFileList::Process(int hFile) const
{



















    Asura_FileAccess::SkipData(hFile, Size - sizeof(*this), false);

    return true;

}

#include "game/download_images.h"
#include "game/rom_header.h"
#include <nitro/fs.h>

#include "game/file_system.h"

#define MIN_BUFFER_SIZE 0x10000

/* How much memory a game for download play needs: both programs of its file and 0x268 bytes, but at
 * least 64 KB. Without a file it is the game that runs. 0 if the header cannot be read. */
unsigned int Mb_GetGameBufferSize(FsFile *file) {
    unsigned int header[24]; /* the first 0x60 bytes of a RomHeader */
    RomHeader *rom = 0;
    unsigned int result = 0;
    int old;
    if (file) {
        old = file->open.file.position - file->open.file.top;
        if ((unsigned int)FS_ReadFile(file, header, sizeof(header)) >= sizeof(header)) {
            rom = (RomHeader *)header;
        }
        FS_SeekFile(file, old, 0);
    } else {
        rom = RUNNING_ROM_HEADER;
    }
    if (rom) {
        result = rom->arm9.size + 0x268 + rom->arm7.size;
        if (result < MIN_BUFFER_SIZE) {
            result = MIN_BUFFER_SIZE;
        }
    }
    return result;
}

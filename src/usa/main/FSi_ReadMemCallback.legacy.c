#include "../game/file_system.h"

extern void func_02094688(const void *src, void *dst, unsigned int size); /* copies bytes */

/* The read function of an archive whose image is in memory. */
int FSi_ReadMemCallback(FSArchive *archive, void *dst, unsigned int offset, int size) {
    func_02094688((char *)archive->mapBase + offset, dst, size);
    return FS_RESULT_OK;
}

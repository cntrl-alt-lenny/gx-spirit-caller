#include "../game/file_system.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size); /* copies bytes */

/* The write function of an archive whose image is in memory. */
int FSi_WriteMemCallback(FSArchive *archive, const void *src, unsigned int offset, int size) {
    MI_CpuCopyBytes(src, (char *)archive->mapBase + offset, size);
    return FS_RESULT_OK;
}

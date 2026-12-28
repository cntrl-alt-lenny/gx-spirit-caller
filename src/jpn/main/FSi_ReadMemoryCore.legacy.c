#include "../game/file_system.h"

extern void func_02094688(const void *src, void *dst, unsigned int size); /* copies bytes */

/* Reads a table that was loaded to memory: `offset` is its address. */
int FSi_ReadMemoryCore(FSArchive *archive, void *dst, unsigned int offset, int size) {
    func_02094688((const void *)offset, dst, size);
    return FS_RESULT_OK;
}

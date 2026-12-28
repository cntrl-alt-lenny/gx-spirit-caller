#include "ov004_wifi.h"
#include <nitro/fs.h>
#include <nitro/mi.h>

extern char gOv004_PackedSuffix[];

/* Reads a file from the card. One whose name ends with ".l" is packed: it is read to the end of the
 * heap and unpacked. The caller frees it with Ov004_FreeFile. */
void *Ov004_LoadFile(const char *path, u32 *outSize, int align) {
    void *data;
    CardFile file;
    int size;
    int dataAlign;
    void *unpacked;

    Ov004_TakeFromPool(gOv004_Files->pool);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        OS_HaltForever();
    }
    size = file.bottom - file.top;
    if (outSize) {
        *outSize = size;
    }
    dataAlign = Ov004_HasSuffix(path, gOv004_PackedSuffix, 2) ? -4 : align;
    data = Ov004_AllocMemory(size, dataAlign);
    FS_ReadFile(&file, data, size);
    FS_CloseFile(&file);
    if (dataAlign > 0) {
        return data;
    }
    size = *(u32 *)data >> 8;
    if (outSize) {
        *outSize = size;
    }
    unpacked = Ov004_AllocMemory(size, align);
    MI_UncompressLZ8(data, unpacked);
    Ov004_FreeAndClear(&data);
    return unpacked;
}

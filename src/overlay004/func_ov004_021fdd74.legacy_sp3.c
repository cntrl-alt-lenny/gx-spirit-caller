#include "ov004_wifi.h"
#include <nitro/fs.h>
#include <nitro/mi.h>

extern char data_ov004_0220b4ac[];

void *func_ov004_021fdd74(const char *path, u32 *size, int align) {
    void *buf;
    CardFile file;
    int len;
    int a;
    void *out;

    func_ov004_021fe914(data_ov004_02293c70->pool);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        func_02093bfc();
    }
    len = file.bottom - file.top;
    if (size) {
        *size = len;
    }
    a = func_ov004_021fdccc(path, data_ov004_0220b4ac, 2) ? -4 : align;
    buf = func_ov004_021ff9a0(len, a);
    FS_ReadFile(&file, buf, len);
    FS_CloseFile(&file);
    if (a > 0) {
        return buf;
    }
    len = *(u32 *)buf >> 8;
    if (size) {
        *size = len;
    }
    out = func_ov004_021ff9a0(len, align);
    MI_UncompressLZ8(buf, out);
    func_ov004_021ff92c(&buf);
    return out;
}

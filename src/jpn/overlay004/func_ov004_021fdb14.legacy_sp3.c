#include "ov004_wifi.h"
#include <nitro/fs.h>
#include <nitro/mi.h>

extern char data_ov004_0220b24c[];

void *func_ov004_021fdb14(const char *path, u32 *size, int align) {
    void *buf;
    CardFile file;
    int len;
    int a;
    void *out;

    func_ov004_021fe6b4(data_ov004_02293a10->pool);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        func_02093b08();
    }
    len = file.bottom - file.top;
    if (size) {
        *size = len;
    }
    a = func_ov004_021fda6c(path, data_ov004_0220b24c, 2) ? -4 : align;
    buf = func_ov004_021ff740(len, a);
    FS_ReadFile(&file, buf, len);
    FS_CloseFile(&file);
    if (a > 0) {
        return buf;
    }
    len = *(u32 *)buf >> 8;
    if (size) {
        *size = len;
    }
    out = func_ov004_021ff740(len, align);
    MI_UncompressLZ8(buf, out);
    func_ov004_021ff6cc(&buf);
    return out;
}

#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char data_020c6980[];
extern int  func_0202b060(void);
extern void func_02038a84(void *strm, void *buf, int len);

void func_0202b30c(int unused, int *out) {
    unsigned char strm[0x48];
    int off;
    off = func_0202b060() << 3;
    out[1] = 0;
    out[0] = 0;
    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c6980);
    FS_SeekFile(strm, off, 0);
    func_02038a84(strm, out, 8);
    FS_CloseFile(strm);
    DC_StoreRange(out, 8);
}

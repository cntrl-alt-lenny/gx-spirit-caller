#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char data_020c6a60[];
extern int  func_0202b0b4(int);
extern void func_02038ad4(void *strm, void *buf, int len);

void func_0202b360(int arg0, int *out) {
    unsigned char strm[0x48];
    int off;
    off = func_0202b0b4(arg0) << 3;
    out[1] = 0;
    out[0] = 0;
    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c6a60);
    FS_SeekFile(strm, off, 0);
    func_02038ad4(strm, out, 8);
    FS_CloseFile(strm);
    DC_StoreRange(out, 8);
}

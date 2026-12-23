#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int *data_0219a93c;
extern char data_020c6a24[];
extern char data_020c6a38[];
extern int data_0219a948[];
extern int func_0202b100(int a);
extern int func_0202b0b4(int a);
extern void func_02038ad4(char *b, void *p, int n);

int *func_0202b1a8(int a) {
    char buf[0x48];
    int n;
    int start;
    int len;
    if (*data_0219a93c != 0) {
        return (int *)func_0202b100(a);
    }
    n = func_0202b0b4(a) << 3;
    FS_InitFile(buf);
    FS_OpenFile(buf, data_020c6a24);
    FS_SeekFile(buf, n, 0);
    DC_FlushRange(data_0219a948, 0x200);
    func_02038ad4(buf, data_0219a948, 12);
    FS_CloseFile(buf);
    start = data_0219a948[0];
    len = data_0219a948[2] - start;
    FS_InitFile(buf);
    FS_OpenFile(buf, data_020c6a38);
    FS_SeekFile(buf, start, 0);
    DC_FlushRange(data_0219a948, 0x200);
    func_02038ad4(buf, data_0219a948, len);
    FS_CloseFile(buf);
    return data_0219a948;
}

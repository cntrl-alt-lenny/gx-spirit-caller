#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int *data_0219a85c;
extern char data_020c6944[];
extern char data_020c6958[];
extern int data_0219a868[];
extern int func_0202b0ac(int a);
extern int func_0202b060(int a);
extern void func_02038a84(char *b, void *p, int n);

int *func_0202b154(int a) {
    char buf[0x48];
    int n;
    int start;
    int len;
    if (*data_0219a85c != 0) {
        return (int *)func_0202b0ac(a);
    }
    n = func_0202b060(a) << 3;
    FS_InitFile(buf);
    FS_OpenFile(buf, data_020c6944);
    FS_SeekFile(buf, n, 0);
    DC_FlushRange(data_0219a868, 0x200);
    func_02038a84(buf, data_0219a868, 12);
    FS_CloseFile(buf);
    start = data_0219a868[0];
    len = data_0219a868[2] - start;
    FS_InitFile(buf);
    FS_OpenFile(buf, data_020c6958);
    FS_SeekFile(buf, start, 0);
    DC_FlushRange(data_0219a868, 0x200);
    func_02038a84(buf, data_0219a868, len);
    FS_CloseFile(buf);
    return data_0219a868;
}

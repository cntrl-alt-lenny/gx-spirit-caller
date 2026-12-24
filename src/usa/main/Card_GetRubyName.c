#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern int *gCardData;
extern char data_020c6944[];
extern char data_020c6958[];
extern int data_0219a868[];
extern int Card_GetName(int a);
extern int Card_GetIndex(int a);
extern int File_Read(char *b, void *p, int n);

int *Card_GetRubyName(int a) {
    char buf[0x48];
    int n;
    int start;
    int len;
    if (*gCardData != 0) {
        return (int *)Card_GetName(a);
    }
    n = Card_GetIndex(a) << 3;
    FS_InitFile(buf);
    FS_OpenFile(buf, data_020c6944);
    FS_SeekFile(buf, n, 0);
    DC_FlushRange(data_0219a868, 0x200);
    File_Read(buf, data_0219a868, 12);
    FS_CloseFile(buf);
    start = data_0219a868[0];
    len = data_0219a868[2] - start;
    FS_InitFile(buf);
    FS_OpenFile(buf, data_020c6958);
    FS_SeekFile(buf, start, 0);
    DC_FlushRange(data_0219a868, 0x200);
    File_Read(buf, data_0219a868, len);
    FS_CloseFile(buf);
    return data_0219a868;
}

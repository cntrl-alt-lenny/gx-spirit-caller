/* An open file: FS_InitFile clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
extern unsigned short func_0202b0b4(int id);
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern int func_02038ad4(File *file, void *buf, int len);
extern char data_020c6aa0[]; /* "card/CARD_5bg26.bin" */
extern unsigned char data_02105eb8[];
void *func_0202be4c(int id) {
    File file;
    int off;
    int index = func_0202b0b4(id);
    int size;
    int base;
    void *buf;
    if (index > 0) base = 0x20c;
    else base = 0;
    off = index * 0x434;
    size = index > 0 ? 0x434 : 0x640;
    FS_InitFile(&file);
    FS_OpenFile(&file, data_020c6aa0);
    buf = (void *)Task_PostLocked((void *)size, 4, 0);
    FS_SeekFile(&file, off + base, 0);
    func_02038ad4(&file, buf, size);
    FS_CloseFile(&file);
    DC_StoreRange(buf, size);
    data_02105eb8[index] |= 2;
    return buf;
}

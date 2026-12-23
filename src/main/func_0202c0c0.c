/* func_0202c0c0: the game text with the given number. While the text files are
 * in memory it is found through their offset table; otherwise its two offsets
 * and then the text itself are read from the card into data_0219a948. */

/* An open file: FS_InitFile clears it, and lo, hi and cur are its first,
 * last and current position on the card. */
#include <nitro/fs.h>
#include <nitro/os_cache.h>

typedef struct { int state[8]; char pad20[4]; int lo, hi, cur; char pad30[0x18]; } File;
typedef struct { char pad[0x18]; int *offsets; char *text; } Texts;

extern Texts *data_0219a93c;
extern int data_0219a948[];
extern char data_020c6af4[]; /* "bin/GAME_Indx_#.bin" */
extern char data_020c6b08[]; /* "bin/GAME_Text_#.bin" */
extern int func_0202b12c(void *file, const char *name);
extern int func_02038ad4(File *file, void *buf, int len);

char *func_0202c0c0(int id) {
    File file;
    unsigned int offset, size;

    if (data_0219a93c->text == 0) {
        offset = id * 4;
        FS_InitFile(&file);
        func_0202b12c(&file, data_020c6af4);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(data_0219a948, 0x400);
        func_02038ad4(&file, data_0219a948, 8);
        FS_CloseFile(&file);

        offset = data_0219a948[0];
        size = data_0219a948[1] - offset;
        FS_InitFile(&file);
        func_0202b12c(&file, data_020c6b08);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(data_0219a948, 0x400);
        func_02038ad4(&file, data_0219a948, size);
        FS_CloseFile(&file);
        return (char *)data_0219a948;
    }
    return data_0219a93c->text + data_0219a93c->offsets[id];
}

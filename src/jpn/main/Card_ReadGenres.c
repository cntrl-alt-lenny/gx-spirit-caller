#include <nitro/fs.h>
#include <nitro/os_cache.h>

extern char data_020c6980[];
extern int  Card_GetIndex(int);
extern int File_Read(void *strm, void *buf, int len);

void Card_ReadGenres(int arg0, int *out) {
    unsigned char strm[0x48];
    int off;
    off = Card_GetIndex(arg0) << 3;
    out[1] = 0;
    out[0] = 0;
    FS_InitFile(strm);
    FS_OpenFile(strm, data_020c6980);
    FS_SeekFile(strm, off, 0);
    File_Read(strm, out, 8);
    FS_CloseFile(strm);
    DC_StoreRange(out, 8);
}

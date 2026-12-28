#include <nitro/fs.h>

struct Buf_207dca8 {
    char _pad8[8];
    int *f8;     /* +0x8 -> ptr */
    char _pad24[0x24 - 0x8 - 4];
    int  f24;    /* +0x24 */
    char _tail[0x4c - 0x24 - 4];
};

int Archive_GetFileAddress(int arg)
{
    struct Buf_207dca8 buf;
    int result;

    result = 0;
    FS_InitFile(&buf);
    if (FS_OpenFile(&buf, arg) != 0) {
        result = buf.f8[0x64 / 4] + buf.f24;
        FS_CloseFile(&buf);
    }
    return result;
}

#include <nitro/fs.h>

typedef struct {
    unsigned int size24 : 24;
    unsigned int flag : 8;
} field1c_t;

typedef struct {
    char _pad_00[0x4];
    void *field_4;
    int field_8;
    char _pad_0c[0x1c - 0xc];
    field1c_t field_1c;
    char _pad_20[0x2c - 0x20];
} info_t;

typedef struct {
    int a, b;
} pair_t;

extern int FS_LoadOverlayInfo(void *info, int processor, int id);
extern pair_t FS_GetOverlayFileID(const info_t *info);
extern int FS_OpenFileFast(void *self, pair_t p);
extern void FS_ClearOverlayImage(info_t *info);
extern int File_Read(void *file, void *dst, int length);
extern void FS_StartOverlay(info_t *info);

int Overlay_LoadAndStart(int type) {
    info_t info;
    info_t *ip = &info;
    unsigned char strm[0x48];
    int size;
    int n;

    if (!FS_LoadOverlayInfo(ip, 0, type)) {
        return 0;
    }
    FS_InitFile(strm);
    if (!FS_OpenFileFast(strm, FS_GetOverlayFileID(ip))) {
        return 0;
    }
    if (ip->field_1c.flag & 1) {
        size = ip->field_1c.size24;
    } else {
        size = ip->field_8;
    }
    FS_ClearOverlayImage(ip);
    n = File_Read(strm, ip->field_4, size);
    FS_CloseFile(strm);
    if (n != size) {
        return 0;
    }
    FS_StartOverlay(ip);
    return 1;
}

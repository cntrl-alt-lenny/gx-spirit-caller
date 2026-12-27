#include <nitro/os_lock.h>

typedef struct {
    unsigned int offset;
    unsigned int length;
} RomRegion;

extern unsigned int data_021a8320;
extern int data_021a831c;
extern RomRegion data_021a8324;
extern RomRegion data_021a832c;
extern char data_021a8334[];
extern char data_021024b8[];
extern void CARD_Init(void);
extern void FS_InitArchive(void *self);
extern int FS_RegisterArchiveName(void *archive, const char *name, int length);
extern void FS_SetArchiveProc(void *arc, int (*proc)(void *archive, int command), unsigned int flags);
extern int FS_LoadArchive(void *archive, unsigned int image, unsigned int fatOffset,
        unsigned int fatSize, unsigned int nameOffset, unsigned int nameSize, int (*cb_a)(),
        int (*cb_b)());
extern int FSi_EmptyArchiveProc(void *archive, int command);
extern int func_02098620(void);
extern int FSi_RomArchiveProc(void *archive, int cmd);
extern int func_020986b8(void);
extern int FSi_ReadRomCallback(int a0, int a1, int a2, int a3);

static inline const RomRegion *getRomRegionFNT(void) {
    return (const RomRegion *)0x027ffe40;
}

static inline const RomRegion *getRomRegionFAT(void) {
    return (const RomRegion *)0x027ffe48;
}

void func_02098478(unsigned int dmaNo) {
    data_021a8320 = dmaNo;
    data_021a831c = OS_GetLockID();
    data_021a8324.offset = 0;
    data_021a8324.length = 0;
    data_021a832c.offset = 0;
    data_021a832c.length = 0;
    CARD_Init();
    FS_InitArchive(data_021a8334);
    FS_RegisterArchiveName(data_021a8334, data_021024b8, 3);
    if (*(unsigned short *)0x027ffc40 == 2) {
        data_021a8324.offset = 0xffffffff;
        data_021a8324.length = 0;
        data_021a832c.offset = 0xffffffff;
        data_021a832c.length = 0;
        FS_SetArchiveProc(data_021a8334, FSi_EmptyArchiveProc, 0xffffffff);
        FS_LoadArchive(data_021a8334, 0, 0, 0, 0, 0, func_02098620, func_020986b8);
    } else {
        const RomRegion *const fnt = getRomRegionFNT();
        const RomRegion *const fat = getRomRegionFAT();
        FS_SetArchiveProc(data_021a8334, FSi_RomArchiveProc, 0x602);
        if (fnt->offset != 0xffffffff && fnt->offset != 0 && fat->offset != 0xffffffff && fat->offset != 0) {
            FS_LoadArchive(data_021a8334, 0, fat->offset, fat->length, fnt->offset, fnt->length, FSi_ReadRomCallback, func_020986b8);
        }
    }
}

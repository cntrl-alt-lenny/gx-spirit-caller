#include <nitro/os_lock.h>
#include "../game/file_system.h"

typedef struct {
    unsigned int offset;
    unsigned int length;
} RomRegion;

/* 2 when the program did not start from the game card (guess: from download play). */
#define BOOT_SOURCE (*(unsigned short *)0x027ffc40)
#define BOOT_WITHOUT_CARD 2

extern unsigned int gFsDefaultDmaNo;
extern int gRomArchiveLockId;
extern RomRegion gFsArm9OverlayTable;
extern RomRegion gFsArm7OverlayTable;
extern FSArchive gFsRomArchive;
extern char gFsRomArchiveName[]; /* "rom" */
extern void CARD_Init(void);
extern void FS_InitArchive(FSArchive *archive);
extern int FS_RegisterArchiveName(FSArchive *archive, const char *name, int length);
extern int Fs_RejectEmptyArchiveRead(void);
extern int Fs_RejectRomWrite(void);

/* The two tables, in the copy of the ROM header. */
static inline const RomRegion *GetRomNameTable(void) {
    return (const RomRegion *)0x027ffe40;
}

static inline const RomRegion *GetRomFileTable(void) {
    return (const RomRegion *)0x027ffe48;
}

/* Sets up "rom:", the archive of the game card. Without a card every access to it fails. */
void Fs_InitRomArchive(unsigned int dmaNo) {
    gFsDefaultDmaNo = dmaNo;
    gRomArchiveLockId = OS_GetLockID();
    gFsArm9OverlayTable.offset = 0;
    gFsArm9OverlayTable.length = 0;
    gFsArm7OverlayTable.offset = 0;
    gFsArm7OverlayTable.length = 0;
    CARD_Init();
    FS_InitArchive(&gFsRomArchive);
    FS_RegisterArchiveName(&gFsRomArchive, gFsRomArchiveName, 3);
    if (BOOT_SOURCE == BOOT_WITHOUT_CARD) {
        gFsArm9OverlayTable.offset = 0xffffffff;
        gFsArm9OverlayTable.length = 0;
        gFsArm7OverlayTable.offset = 0xffffffff;
        gFsArm7OverlayTable.length = 0;
        FS_SetArchiveProc(&gFsRomArchive, FSi_EmptyArchiveProc, 0xffffffff); /* every command */
        FS_LoadArchive(&gFsRomArchive, 0, 0, 0, 0, 0, Fs_RejectEmptyArchiveRead,
            Fs_RejectRomWrite);
    } else {
        const RomRegion *const fnt = GetRomNameTable();
        const RomRegion *const fat = GetRomFileTable();

        FS_SetArchiveProc(&gFsRomArchive, FSi_RomArchiveProc,
            (1 << FS_COMMAND_WRITE) | (1 << FS_COMMAND_BEGIN) | (1 << FS_COMMAND_END));
        if (fnt->offset != 0xffffffff && fnt->offset != 0 && fat->offset != 0xffffffff
            && fat->offset != 0) {
            FS_LoadArchive(&gFsRomArchive, 0, fat->offset, fat->length, fnt->offset, fnt->length,
                FSi_ReadRomCallback, Fs_RejectRomWrite);
        }
    }
}

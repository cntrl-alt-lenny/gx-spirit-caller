#include "../game/file_system.h"

extern int gRomArchiveLockId;
extern void CARD_UnlockRom(unsigned short lockId);
extern void CARD_LockRom(unsigned short lockId);

/* The function of the card's archive: holds the card's lock from BEGIN to END. */
int FSi_RomArchiveProc(FsFile *file, int command) {
    switch (command) {
    case FS_COMMAND_BEGIN:
        CARD_LockRom(gRomArchiveLockId);
        return 0;
    case FS_COMMAND_END:
        CARD_UnlockRom(gRomArchiveLockId);
        return 0;
    case FS_COMMAND_WRITE:
        return 4;
    default:
        return 8;
    }
}

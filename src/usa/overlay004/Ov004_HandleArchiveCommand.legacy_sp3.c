#include "ov004_wifi.h"

/* The file system's numbers for what it wants. */
enum {
    ARCHIVE_WRITE = 1,
    ARCHIVE_BEGIN = 9,
    ARCHIVE_END = 10
};

/* The answers to it. */
enum {
    ARCHIVE_DONE = 0,
    ARCHIVE_REFUSED = 4,
    ARCHIVE_NOT_HANDLED = 8
};

extern void CARD_UnlockRom(u16 lockId);
extern void CARD_LockRom(u16 lockId);

/* Holds the card's lock while the file system works on the archive. Nothing can be written. */
int Ov004_HandleArchiveCommand(struct FsFile *file, int command) {
    switch (command) {
    case ARCHIVE_BEGIN:
        CARD_LockRom(gOv004_Files->lockId);
        return ARCHIVE_DONE;
    case ARCHIVE_END:
        CARD_UnlockRom(gOv004_Files->lockId);
        return ARCHIVE_DONE;
    case ARCHIVE_WRITE:
        return ARCHIVE_REFUSED;
    }
    return ARCHIVE_NOT_HANDLED;
}

/* FS_GetOverlayFileID: the archive and number of an overlay's file. */
typedef struct {
    void *archive;
    unsigned int file;
} FileId;

typedef struct {
    char pad0[0x18];
    unsigned int file;
} OverlayInfo;

extern char data_021a8334[];    /* the archive of the game card */

FileId FS_GetOverlayFileID(const OverlayInfo *info) {
    FileId id;

    id.archive = data_021a8334;
    id.file = info->file;
    return id;
}

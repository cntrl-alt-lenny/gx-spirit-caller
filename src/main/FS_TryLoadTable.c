struct FSArchive;
extern unsigned int FS_LoadArchiveTables(struct FSArchive *archive, void *tables, unsigned int limit);
extern struct FSArchive gFsRomArchive;

int FS_TryLoadTable(void *buffer, int size) {
    return FS_LoadArchiveTables(&gFsRomArchive, buffer, size);
}

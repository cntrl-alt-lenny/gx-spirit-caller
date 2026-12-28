extern unsigned FS_LoadArchiveTables(void *archive, void *tables, unsigned int limit);
extern char gFsRomArchive[];

int FS_TryLoadTable(void *buffer, int size) {
    return FS_LoadArchiveTables(gFsRomArchive, buffer, size);
}

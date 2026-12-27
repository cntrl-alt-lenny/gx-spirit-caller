extern int FS_LoadArchiveTables(void *d, int a0, int limit);
extern char data_021a8254[];

int FS_TryLoadTable(int buffer, int size) {
    return FS_LoadArchiveTables(data_021a8254, buffer, size);
}

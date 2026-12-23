extern int FS_LoadArchiveTables(void *d, int a0, int a1);
extern char data_021a8334[];

int FS_TryLoadTable(int a0, int a1) {
    return FS_LoadArchiveTables(data_021a8334, a0, a1);
}

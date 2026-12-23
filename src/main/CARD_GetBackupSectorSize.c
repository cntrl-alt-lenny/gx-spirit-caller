/* CARD_GetBackupSectorSize: 2-deref read of word at offset 0x1c. */

extern char *data_021a84c0;
int CARD_GetBackupSectorSize(void) {
    return *(int *)(data_021a84c0 + 0x1c);
}

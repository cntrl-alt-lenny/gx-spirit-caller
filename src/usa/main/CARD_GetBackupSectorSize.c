/* CARD_GetBackupSectorSize: 2-deref read of word at offset 0x1c. */

extern char *gCartridgeState;

int CARD_GetBackupSectorSize(void) {
    return *(int *)(gCartridgeState + 0x1c);
}

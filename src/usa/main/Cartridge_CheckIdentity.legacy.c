/* Cartridge_CheckIdentity: does the slot still show the codes of the cartridge from start-up? Once it does
 * not, the answer stays 0. */
#include "../game/cartridge_slot.h"

#define CARTRIDGE_ROM ((CartridgeHeader *)0x08000000)
/* Read in place of the header's moduleId when the fixed value is missing. */
#define CARTRIDGE_OTHER_MODULE_ID (*(unsigned short *)0x0801fffe)

int Cartridge_CheckIdentity(void) {
    CartridgeLock lock;
    CartridgeAccessCycle previous;
    CartridgeInfo *info = CARTRIDGE_INFO;
    CartridgeHeader *rom = CARTRIDGE_ROM;
    int result = 1;

    if (info->moduleId == 0xffff) {
        return 0;
    }
    if (info->wasPulledOut == 1) {
        return 0;
    }
    Cartridge_WaitForLock(gCtrdgInitState.lockId, &lock);
    CTRDGi_ChangeLatestAccessCycle((int *)&previous);
    if ((rom->fixedValue == CARTRIDGE_FIXED_VALUE && info->moduleId != rom->moduleId) ||
        (rom->fixedValue != CARTRIDGE_FIXED_VALUE &&
            info->moduleId != CARTRIDGE_OTHER_MODULE_ID) ||
        (info->gameCode != rom->gameCode && info->isCartridge)) {
        result = 0;
        info->wasPulledOut = 1;
    }
    CTRDGi_RestoreAccessCycle(&previous);
    CTRDGi_UnlockByProcessor(gCtrdgInitState.lockId, (int *)&lock);
    return result;
}

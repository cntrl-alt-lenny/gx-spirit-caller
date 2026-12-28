#include "../game/save_io.h"
#include <nitro/os_lock.h>

#include "../game/deck.h"
#include <nitro/os_cache.h>

extern void Recipe_SetAvailable(int group, int index, int available);

extern void ErrorScreen_HaltOnWrite(void);

int Save_WriteRecipe(int slot, const NamedDeck *recipe) {
    int lock;
    u32 address;
    u32 header[2];
    int status;
    int zero;

    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            address = RECIPE_ADDRESS(slot);
            Cartridge_LockBackup((u16)lock);
            if (recipe != 0 && recipe->name[0] != 0) {
                header[0] = RECIPE_MAGIC;
                header[1] = Save_GetChecksum(recipe, sizeof(NamedDeck));
                DC_StoreRange(header, 8);
                DC_StoreRange(recipe, sizeof(NamedDeck));
                gSaveState.error |= !readSaveData(0, &status, 4);
                if (gSaveState.error == 0) {
                    gSaveState.error |= !writeSaveData(address, header, 8);
                    if (gSaveState.error == 0) {
                        gSaveState.error |= !writeSaveData(address + 8, recipe, sizeof(NamedDeck));
                    }
                }
            } else {
                zero = 0;
                gSaveState.error |= !writeSaveData(address, &zero, 4);
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID((u32)lock << 16 >> 16);
        }
    }
    if (gSaveState.error == 0) {
        Recipe_SetAvailable(0, slot, 1);
    }
    if (Save_HasError() != 0) {
        ErrorScreen_HaltOnWrite();
    }
    return gSaveState.error == 0;
}

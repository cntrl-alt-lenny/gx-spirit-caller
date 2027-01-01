#include "game/save_io.h"
#include <nitro/os_lock.h>

#include "game/deck.h"
#include <nitro/os_cache.h>

int Save_WriteRecipe(int slot, const NamedDeck *recipe) {
    int lock;
    u32 address;
    u32 header[2];
    int status;
    int zero;

    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != NO_LOCK_ID) {
            address = RECIPE_ADDRESS(slot);
            Cartridge_LockBackup((u16)lock);
            if (recipe != 0 && recipe->name[0] != 0) {
                header[0] = RECIPE_MAGIC;
                header[1] = Save_GetChecksum(recipe, sizeof(NamedDeck));
                DC_StoreRange(header, sizeof(header));
                DC_StoreRange(recipe, sizeof(NamedDeck));
                SAVE_STATE.error |= !readSaveData(0, &status, 4);
                if (SAVE_STATE.error == 0) {
                    SAVE_STATE.error |= !writeSaveData(address, header, sizeof(header));
                    if (SAVE_STATE.error == 0) {
                        SAVE_STATE.error |= !writeSaveData(address + sizeof(header), recipe,
                            sizeof(NamedDeck));
                    }
                }
            } else {
                zero = 0;
                SAVE_STATE.error |= !writeSaveData(address, &zero, 4);
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID((u32)lock << 16 >> 16);
        }
    }
    if (SAVE_STATE.error == 0) {
        Recipe_SetAvailable(0, slot, 1);
    }
    if (Save_HasError() != 0) {
        ErrorScreen_HaltOnWrite();
    }
    return SAVE_STATE.error == 0;
}

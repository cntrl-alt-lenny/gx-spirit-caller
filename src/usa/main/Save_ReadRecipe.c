#include "../game/save_io.h"
#include <nitro/os_lock.h>

#include "../game/deck.h"
#include <nitro/os_cache.h>

extern void ErrorScreen_HaltOnRead(void);

int Save_ReadRecipe(int slot, NamedDeck *recipe) {
    int result = 0;
    int lock;
    u32 address;
    u32 header[2];
    int zero;

    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != -3) {
            address = RECIPE_ADDRESS(slot);
            Cartridge_LockBackup((u16)lock);
            DC_FlushRange(header, 8);
            DC_FlushRange(recipe, sizeof(NamedDeck));
            gSaveState.error |= !readSaveData(address, header, 8);
            if (gSaveState.error == 0 && header[0] == RECIPE_MAGIC) {
                gSaveState.error |= !readSaveData(address + 8, recipe, sizeof(NamedDeck));
                if (gSaveState.error == 0) {
                    if (recipe->name[0] && recipe->deck.count <= 80 &&
                        recipe->deck.fusionCount <= 30 && recipe->deck.sideCount <= 15 &&
                        Save_GetChecksum(recipe, sizeof(NamedDeck)) == header[1]) {
                        result = 1;
                    } else {
                        zero = 0;
                        writeSaveData(address, &zero, 4);
                    }
                }
            }
            Cartridge_UnlockBackup(lock & 0xffff);
            OS_ReleaseLockID((u32)lock << 16 >> 16);
        }
    }
    if (Save_HasError() != 0) {
        ErrorScreen_HaltOnRead();
    }
    return result;
}

#include "game/save_io.h"
#include <nitro/os_lock.h>

#include "game/deck.h"
#include <nitro/os_cache.h>

/* A recipe with more cards than the game allows is erased. */
enum { MOST_CARDS = 80, MOST_FUSION_CARDS = 30, MOST_SIDE_CARDS = 15 };

int Save_ReadRecipe(int slot, NamedDeck *recipe) {
    int result = 0;
    int lock;
    u32 address;
    u32 header[2];
    int zero;

    if (CARD_IsEnabled() != 0) {
        lock = OS_GetLockID();
        if (lock != NO_LOCK_ID) {
            address = RECIPE_ADDRESS(slot);
            Cartridge_LockBackup((u16)lock);
            DC_FlushRange(header, sizeof(header));
            DC_FlushRange(recipe, sizeof(NamedDeck));
            SAVE_STATE.error |= !readSaveData(address, header, sizeof(header));
            if (SAVE_STATE.error == 0 && header[0] == RECIPE_MAGIC) {
                SAVE_STATE.error |= !readSaveData(address + sizeof(header), recipe,
                    sizeof(NamedDeck));
                if (SAVE_STATE.error == 0) {
                    if (recipe->name[0] && recipe->deck.count <= MOST_CARDS &&
                        recipe->deck.fusionCount <= MOST_FUSION_CARDS &&
                        recipe->deck.sideCount <= MOST_SIDE_CARDS &&
                        Save_GetChecksum(recipe, sizeof(NamedDeck)) == header[1]) {
                        result = 1;
                    } else {
                        zero = 0;
                        writeSaveData(address, &zero, sizeof(zero));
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

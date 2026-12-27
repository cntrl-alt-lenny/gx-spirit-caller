#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

/* The chain workspace holds the outstanding IDs and a ring of selected copies. */
typedef struct {
    char pad0[0x494];
    int start;
    u16 copies[128];
    char pad598[0x10c];
    int required;
    int unk6a8;
    u32 chosen;
    int unk6b0;
    int ids[3];
} MaterialSelection;
extern MaterialSelection data_ov002_022ce1a8;
#define MATERIALS data_ov002_022ce1a8

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotProhibited(int, int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_IsZoneUsable(int side, int slot);

int Ov002_FilterExtraDeckSummonMaterial(int player, int area, int index) {
    int cardId;
    int i;
    int slot = area + index;
    if (slot > FIELD_SLOT) {
        return 0;
    }
    if (player != SUMMON.player) {
        return 0;
    }
    cardId = Ov002_GetSlotCardId(player, slot);
    if (cardId == 0) {
        return 0;
    }
    if (Ov002_IsSlotProhibited(player, slot) != 0) {
        return 0;
    }
    if (SUMMON.count == 0) {
        if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
            if (Ov002_IsZoneUsable(player, slot) == 0) {
                return 0;
            }
        }
    }
    for (i = 0; i < MATERIALS.required; i++) {
        if (cardId == MATERIALS.ids[i]) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}

#include "game/ov002_choice_ids.h"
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
extern u16 data_ov002_022ce640[];
typedef struct {
    u32 phase : 8, shuffleMask : 8, : 16;
} MaterialStep;
#define MATERIAL_STEP (*(MaterialStep *)&data_ov002_022cd238)
enum {
    X_HEAD_CANNON = 0x1580,
    Y_DRAGON_HEAD = 0x15b0,
    ELEMENTAL_HERO_NEOS = 0x19fd,
    NEO_SPACIAN_AQUA_DOLPHIN = 0x1a70
};

extern int func_0202ecb0(int card);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FindCard(int copy);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_ov002_021de4e4(int, int, int);
extern int func_ov002_021de958(int, int slot, int, u16 val);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterExtraDeckSummonMaterial(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, int filter);

/* Clear each chosen ID, then process one stored copy per call in reverse order. */
int Ov002_ChooseExtraDeckSummonMaterials(void) {
    int i, j, copyOrLocation, player, slot, card, location;
    switch (SUMMON.phase) {
    case 0:
        SUMMON.part1 = 0;
        MATERIALS.required = 2;
        switch (SUMMON.card) {
        case XY_DRAGON_CANNON:
            MATERIALS.ids[0] = X_HEAD_CANNON;
            MATERIALS.ids[1] = Y_DRAGON_HEAD;
            break;
        case XYZ_DRAGON_CANNON:
            MATERIALS.ids[0] = X_HEAD_CANNON;
            MATERIALS.ids[1] = Y_DRAGON_HEAD;
            MATERIALS.ids[2] = Z_METAL_TANK;
            MATERIALS.required = 3;
            break;
        case XZ_TANK_CANNON:
            MATERIALS.ids[0] = X_HEAD_CANNON;
            MATERIALS.ids[1] = Z_METAL_TANK;
            break;
        case YZ_TANK_DRAGON:
            MATERIALS.ids[0] = Y_DRAGON_HEAD;
            MATERIALS.ids[1] = Z_METAL_TANK;
            break;
        case 0x1953:
            MATERIALS.ids[0] = 0x1947;
            MATERIALS.ids[1] = 0x194b;
            break;
        case 0x1954:
            MATERIALS.ids[0] = 0x1953;
            MATERIALS.ids[1] = XYZ_DRAGON_CANNON;
            break;
        case 0x1a6d:
            MATERIALS.ids[0] = ELEMENTAL_HERO_NEOS;
            MATERIALS.ids[1] = 0x1a74;
            break;
        case ELEMENTAL_HERO_AQUA_NEOS:
            MATERIALS.ids[0] = ELEMENTAL_HERO_NEOS;
            MATERIALS.ids[1] = NEO_SPACIAN_AQUA_DOLPHIN;
            break;
        case 0x1a6f:
            MATERIALS.ids[0] = ELEMENTAL_HERO_NEOS;
            MATERIALS.ids[1] = 0x1a75;
            break;
        case 0x1b4c:
            MATERIALS.ids[0] = ELEMENTAL_HERO_NEOS;
            MATERIALS.ids[1] = 0x1a73;
            break;
        case 0x1b4d:
            MATERIALS.ids[0] = ELEMENTAL_HERO_NEOS;
            MATERIALS.ids[1] = 0x1a71;
            break;
        case 0x1b4e:
            MATERIALS.ids[0] = ELEMENTAL_HERO_NEOS;
            MATERIALS.ids[1] = 0x1a72;
            break;
        }
        MATERIALS.chosen = 0;
        if (func_0202ecb0(SUMMON.card)) {
            Ov002_ShowPrompt(SUMMON.player, MSG_MONSTER_TO_DECK);
        } else {
            Ov002_ShowPrompt(SUMMON.player, 0x46);
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(
                    SUMMON.player, SUMMON.card, (int)Ov002_FilterExtraDeckSummonMaterial);
        } else {
            func_ov002_02259204((int)Ov002_FilterExtraDeckSummonMaterial);
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            player = DUEL.selectedPlayer;
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            card = Ov002_GetSlotCardId(player, slot);
            copyOrLocation = COPY(SLOT(player, slot).card);
            for (i = 0; i < MATERIALS.required; i++) {
                if (card == MATERIALS.ids[i]) {
                    MATERIALS.ids[i] = 0;
                }
            }
            /* Reload the count after clearing the matched ID. */
            data_ov002_022ce640[(MATERIALS.start + *(volatile u32 *)&MATERIALS.chosen) & 0x7f] =
                    copyOrLocation;
            MATERIALS.chosen++;
            if (MATERIALS.chosen < MATERIALS.required) {
                data_ov002_022cd238.phase--;
            } else {
                data_ov002_022cd238.phase++;
            }
            return 0;
        }
        SUMMON.phase = 0;
        return 0;
    case 3:
        if (MATERIALS.chosen == MATERIALS.required) {
            for (i = 0; i < MATERIALS.required - 1; i++) {
                location = Ov002_FindCard(MATERIALS.copies[(MATERIALS.start + i) & 0x7f]);
                for (j = 1; j < MATERIALS.required; j++) {
                    copyOrLocation = Ov002_FindCard(MATERIALS.copies[(MATERIALS.start + j) & 0x7f]);
                    if ((u32)((u16)location >> 8 & 0xff) > (u32)((u16)copyOrLocation >> 8 & 0xff)) {
                        u16 swapCopy;
                        location = copyOrLocation;
                        swapCopy = MATERIALS.copies[(MATERIALS.start + i) & 0x7f];
                        MATERIALS.copies[(MATERIALS.start + i) & 0x7f] =
                                MATERIALS.copies[(MATERIALS.start + j) & 0x7f];
                        MATERIALS.copies[(MATERIALS.start + j) & 0x7f] = swapCopy;
                    }
                }
            }
        }
        MATERIALS.chosen--;
        copyOrLocation =
                Ov002_FindCard(data_ov002_022ce640[(MATERIALS.start + MATERIALS.chosen) & 0x7f]);
        slot = ((u16)copyOrLocation >> 8 & 0xff) + (u16)((u32)copyOrLocation >> 16);
        if (slot <= FIELD_SLOT) {
            if (func_0202ecb0(SUMMON.card)) {
                player = SUMMON.player;
                MATERIAL_STEP.shuffleMask |= 1 << SLOT(player, slot).card.player;
                func_ov002_021de958(player, slot, 0, 0);
            } else {
                func_ov002_021de4e4(SUMMON.player, slot, 0);
            }
        }
        if (MATERIALS.chosen == 0) {
            for (i = 0; i < 2; i++) {
                player = DUEL.turnPlayer ^ i;
                if ((SUMMON.part1 >> player) & 1) {
                    Ov002_QueueDeckShuffle(player);
                }
            }
            data_ov002_022cd238.phase++;
        }
        return 0;
    }
    return 1;
}

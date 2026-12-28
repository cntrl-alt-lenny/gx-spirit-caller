#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_summon.h"

/* gOv002_Chain while materials are chosen: the chosen copies go into the ring of extra targets. */
typedef struct {
    char pad0[0x494];
    int nextExtraTarget;            /* 0x494: place in the ring of the first copy chosen */
    u16 extraTargets[128];          /* 0x498 */
    char pad598[0x10c];
    int required;                   /* 0x6a4 */
    int unk6a8;
    u32 chosen;                     /* 0x6ac */
    int unk6b0;
    int ids[3];                     /* 0x6b4: materials still missing, 0 once chosen */
} MaterialSelection;
extern MaterialSelection gOv002_Chain;
#define MATERIALS gOv002_Chain
typedef struct {
    u32 phase : 8, shuffleMask : 8, : 16;
} MaterialStep;
#define MATERIAL_STEP (*(MaterialStep *)&gOv002_Summon_Phase)
enum {
    X_HEAD_CANNON = 0x1580,
    Y_DRAGON_HEAD = 0x15b0,
    ELEMENTAL_HERO_NEOS = 0x19fd,
    NEO_SPACIAN_AQUA_DOLPHIN = 0x1a70
};
enum { PHASE_PREPARE = 0, PHASE_ASK, PHASE_PICK, PHASE_REMOVE };

extern int Card_IsInNeosGroup(int card);
extern void Ov002_ShowPrompt(int player, int text);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern int Ov002_ReturnSlotToDeckByCardId(int p, int slot, int q, u16 val);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterExtraDeckSummonMaterial(int player, int area, int index);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

/* Lets the summoning player pick the listed materials, then takes one card off the field per call, in
 * reverse order. Returns 1 when done. */
int Ov002_ChooseExtraDeckSummonMaterials(void) {
    int i, j, copyOrLocation, player, slot, cardId, location;
    switch (SUMMON.phase) {
    case PHASE_PREPARE:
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
        if (Card_IsInNeosGroup(SUMMON.card)) {
            Ov002_ShowPrompt(SUMMON.player, MSG_MONSTER_TO_DECK);
        } else {
            Ov002_ShowPrompt(SUMMON.player, 0x46);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case PHASE_ASK:
        if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(
                    SUMMON.player, SUMMON.card, Ov002_FilterExtraDeckSummonMaterial);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterExtraDeckSummonMaterial);
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case PHASE_PICK:
        if (Ov002_IsTargetPicked()) {
            player = DUEL.selectedPlayer;
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            cardId = Ov002_GetSlotCardId(player, slot);
            copyOrLocation = COPY(SLOT(player, slot).card);
            for (i = 0; i < MATERIALS.required; i++) {
                if (cardId == MATERIALS.ids[i]) {
                    MATERIALS.ids[i] = 0;
                }
            }
            /* volatile: the count is loaded again after the loop, as in the original */
            gOv002_ExtraTargets.raw[(MATERIALS.nextExtraTarget + *(volatile u32 *)&MATERIALS.chosen) & 0x7f] =
                    copyOrLocation;
            MATERIALS.chosen++;
            if (MATERIALS.chosen < MATERIALS.required) {
                gOv002_Summon_Phase.phase--;
            } else {
                gOv002_Summon_Phase.phase++;
            }
            return 0;
        }
        SUMMON.phase = PHASE_PREPARE;
        return 0;
    case PHASE_REMOVE:
        if (MATERIALS.chosen == MATERIALS.required) {
            /* sort the copies by area, on the first call only */
            for (i = 0; i < MATERIALS.required - 1; i++) {
                location = Ov002_FindCard(MATERIALS.extraTargets[(MATERIALS.nextExtraTarget + i) & 0x7f]);
                for (j = 1; j < MATERIALS.required; j++) {
                    copyOrLocation =
                            Ov002_FindCard(MATERIALS.extraTargets[(MATERIALS.nextExtraTarget + j) & 0x7f]);
                    if ((u32)((u16)location >> 8 & 0xff) > (u32)((u16)copyOrLocation >> 8 & 0xff)) {
                        u16 swapCopy;
                        location = copyOrLocation;
                        swapCopy = MATERIALS.extraTargets[(MATERIALS.nextExtraTarget + i) & 0x7f];
                        MATERIALS.extraTargets[(MATERIALS.nextExtraTarget + i) & 0x7f] =
                                MATERIALS.extraTargets[(MATERIALS.nextExtraTarget + j) & 0x7f];
                        MATERIALS.extraTargets[(MATERIALS.nextExtraTarget + j) & 0x7f] = swapCopy;
                    }
                }
            }
        }
        MATERIALS.chosen--;
        copyOrLocation = Ov002_FindCard(
                gOv002_ExtraTargets.raw[(MATERIALS.nextExtraTarget + MATERIALS.chosen) & 0x7f]);
        slot = ((u16)copyOrLocation >> 8 & 0xff) + (u16)((u32)copyOrLocation >> 16);
        if (slot <= FIELD_SLOT) {
            if (Card_IsInNeosGroup(SUMMON.card)) {
                player = SUMMON.player;
                MATERIAL_STEP.shuffleMask |= 1 << SLOT(player, slot).card.player;
                Ov002_ReturnSlotToDeckByCardId(player, slot, 0, 0);
            } else {
                Ov002_RemoveOwnSlotFromPlay(SUMMON.player, slot, 0);
            }
        }
        if (MATERIALS.chosen == 0) {
            for (i = 0; i < 2; i++) {
                player = DUEL.turnPlayer ^ i;
                if ((SUMMON.part1 >> player) & 1) {
                    Ov002_QueueDeckShuffle(player);
                }
            }
            gOv002_Summon_Phase.phase++;
        }
        return 0;
    }
    return 1;
}

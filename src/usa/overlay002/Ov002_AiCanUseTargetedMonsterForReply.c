#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_CountSpellsAndTraps(int);

int Ov002_AiCanUseTargetedMonsterForReply(Ov002Effect *effect, Ov002Effect *previous) {
    int i;
    int side, slot;
    int pair;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        pair = Ov002_GetTargetSlot(previous, i);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        if (side == effect->player && slot <= 4 && Ov002_EffectFitsSlot((int)effect, side,
                slot) != 0) {
            switch (effect->id) {
            case NINJITSU_ART_OF_TRANSFORMATION:
                if (Ov002_CountListableCards(effect->player, effect->id, Ov002_GetSlotLevel(side,
                        slot) + 3) == 0) {
                    return 0;
                }
                break;
            case 0x1a98:
                if (Ov002_CountListableCards(effect->player, effect->id, Ov002_GetSlotLevel(side,
                        slot)) == 0) {
                    return 0;
                }
                break;
            case 0x1a9a:
                if (Ov002_CountSpellsAndTraps(1 - effect->player) == 0) {
                    return 0;
                }
                break;
            }
            return 1;
        }
    }
    return 0;
}

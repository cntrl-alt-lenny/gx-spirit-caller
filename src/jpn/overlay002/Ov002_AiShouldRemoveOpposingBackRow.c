#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_AiIsFirstTargetOrBroadThreat(Ov002Effect *effect, Ov002Effect *previous);
extern unsigned int Card_GetIcon(int id);
extern int Card_GetDeckLimit(int id);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);

int Ov002_AiShouldRemoveOpposingBackRow(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (Ov002_CountSpellsAndTrapsWithFilters(1 - effect->player, 0, 1, 1)) {
        if (previous->id == HEAVY_STORM) {
            return 0;
        }
        if (Ov002_AiIsFirstTargetOrBroadThreat(effect, previous)) {
            return 1;
        }
    }
    if (previous->slot > FIELD_SLOT) {
        return 0;
    }
    switch (Card_GetIcon(previous->id)) {
    case 2:
    case 3:
        if (previous->id == SNATCH_STEAL && DUEL.phase == 1) {
            return 0;
        }
        return 1;
    case 4: {
        int player;
        int value;
        u16 id;
        Ov002Slot *row;
        player = previous->player & 1;
        row = &DUEL.players[player].slots[previous->slot];
        id = *(u32 *)&row->card << 3;
        id >>= 3;
        value = Card_GetDeckLimit(id);
        if (value < 3) {
            return 1;
        }
        player = previous->player & 1;
        if (Ov002_AiIsPriorityCard(DUEL.players[player].slots[previous->slot].card.id, 1)) {
            return 1;
        }
        break;
    }
    }
    return 0;
}

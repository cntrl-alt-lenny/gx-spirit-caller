#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern void Ov002_RemoveEffectsByKindAndPair(int index, int pair, int kind, int removeAll);
extern void Ov002_ClearBattleEffects(void);

/* If bit 0 is set, remove kind 1 Hero Spirit effects from both players. */
void Ov002_CommandEndBattleCalculation(void) {
    if (DUEL.flags & 1) {
        Ov002_RemoveEffectsByKindAndPair(DUEL.players[0].slots[PLAYER_EFFECTS].chain, HERO_SPIRIT, 1, 1);
        Ov002_RemoveEffectsByKindAndPair(DUEL.players[1].slots[PLAYER_EFFECTS].chain, HERO_SPIRIT, 1, 1);
    }
    DUEL.flags &= ~1;
    Ov002_ClearBattleEffects();
    COMMAND_QUEUE.active = 0;
}

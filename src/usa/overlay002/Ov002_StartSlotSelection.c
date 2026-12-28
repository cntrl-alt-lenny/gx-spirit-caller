#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern void Ov002_AiPickFilteredEffectTarget(int player, int effectId, Ov002SlotTest filter);

void Ov002_StartSlotSelection(int player, int selectionCard, int filter) {
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        Ov002_AiPickFilteredEffectTarget(player, selectionCard, (Ov002SlotTest)filter);
    } else {
        DUEL.selectionKind = 8;
        DUEL.selectionFilter = filter;
        DUEL.actionRunning = 0;
        DUEL.selectionDone = 0;
        DUEL.selectionPlayer = player;
        DUEL.selectionCard = selectionCard;
    }
}

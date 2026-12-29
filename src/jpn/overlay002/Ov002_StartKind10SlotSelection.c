#include "../game/ov002_turn_view.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_ai.h"

void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter) {
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        Ov002_AiPickFilteredEffectTarget(player, selectionCard, filter);
        return;
    }
    TURN.selectionKind = 10;
    TURN.slotTest = filter;
    TURN.actionRunning = 0;
    TURN.selectionDone = 0;
    TURN.selectionPlayer = player;
    TURN.selectionCard = selectionCard;
}

#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

/* The original uses the label 0x1000 bytes into the duel for these stores. */
typedef struct {
    char pad0[0xd48];
    int selectionKind;
    char padd4c[0x38];
    int selectionFilter;
} SelectionView;
#define SELECTION (*(SelectionView *)&TURN)

extern void Ov002_AiPickFilteredEffectTarget(int player, int effectId, Ov002SlotTest filter);

void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter) {
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        Ov002_AiPickFilteredEffectTarget(player, selectionCard, filter);
        return;
    }
    SELECTION.selectionKind = 10;
    SELECTION.selectionFilter = (int)filter;
    TURN.actionRunning = 0;
    TURN.selectionDone = 0;
    TURN.selectionPlayer = player;
    TURN.selectionCard = selectionCard;
}

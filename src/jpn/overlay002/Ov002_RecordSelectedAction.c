#include "../game/ov002_turn.h"

/* The original uses the label 0x1000 bytes into the duel for these stores. */
typedef struct {
    char pad0[0xd48];
    int selectionKind;
} SelectionView;
#define SELECTION (*(SelectionView *)&TURN)

extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetSlotCardId(int player, int slot);

void Ov002_RecordSelectedAction(int player, int area, int index, int action) {
    Ov002CardWord *idEntry;
    Ov002CardWord *playerEntry;
    Ov002CardWord *indexEntry;

    TURN.selectedPlayer = player;
    TURN.selectedArea = area;
    TURN.selectedIndex = index;
    TURN.selectedAction = action;
    TURN.selectionDone = 1;
    TURN.actionState = 0;

    /* The original looks up each part of the card word separately. */
    idEntry = Ov002_GetCardWord(player, area, index);
    TURN.selectedId = idEntry->id;

    playerEntry = Ov002_GetCardWord(player, area, index);
    indexEntry = Ov002_GetCardWord(player, area, index);

    TURN.selectedCopy = playerEntry->player + (indexEntry->index << 1);
    SELECTION.selectionKind = 0;

    if (area <= LAST_MONSTER_SLOT) {
        TURN.selectedId = Ov002_GetSlotCardId(player, area + index);
    }
}

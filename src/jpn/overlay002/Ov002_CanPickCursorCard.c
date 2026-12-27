#include "../game/ov002_markers.h"

extern int Ov002_GetActiveSelectionKind(void);
extern int func_ov002_022ae5dc(void *active);
extern u32 data_ov002_022cd65c[];
extern u16 data_ov002_022d19bc;

int Ov002_CanPickCursorCard(Ov002BoardMarkers *self) {
    int selectionKind = Ov002_GetActiveSelectionKind();
    Ov002Cursor *cursor;

    switch (selectionKind) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return 0;
    }
    cursor = &self->cursor;
    if (cursor->area <= FIELD_SLOT) {
        return (self->selectable[cursor->player] >> cursor->area) & 1;
    }
    if (cursor->area == HAND) {
        return (self->selectable[cursor->player] >> (cursor->index -
                self->entries.hands[cursor->player].first + HAND_MASK_SHIFT)) & 1;
    }
    if (data_ov002_022cd65c[1] != cursor->player || cursor->area != DECK) {
        return 0;
    }
    return func_ov002_022ae5dc(&data_ov002_022d19bc);
}

#include "../game/ov002_view.h"
#include "../game/ov002_markers.h"

extern int Ov002_GetActiveSelectionKind(void);
extern int Ov002_IsKind1SelectionActive(unsigned short *active);
extern u32 gOv002_DuelInfo[];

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
    if (gOv002_DuelInfo[1] != cursor->player || cursor->area != DECK) {
        return 0;
    }
    return Ov002_IsKind1SelectionActive(&gOv002_ActionMenu.active);
}

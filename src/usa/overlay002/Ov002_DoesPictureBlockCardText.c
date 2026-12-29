#include "../game/ov002_effect_areas.h"
#include "../game/ov002_view.h"
#include "../game/ov002_animation.h"
#include "../game/script_objects.h"
#include "../game/script_player.h"

/* Ov002_StartScreenCommand writes this cursor as an Ov002BoardLocation. */
extern struct { char pad0[0x90]; Ov002Selection cursor; } data_ov002_022d1830;
extern Ov002BoardView gOv002_BoardView;

/* Whether the card picture at the board cursor is busy, or its value 0 has bit 0x100. */
int Ov002_DoesPictureBlockCardText(Ov002Animation *effects) {
    Ov002Selection cursor;
    int pictureIndex;
    void *picture;
    Ov002BoardEntries *board = &gOv002_BoardView.entries;

    cursor.raw = data_ov002_022d1830.cursor.raw;
    if (cursor.location.area == HAND) {
        pictureIndex = (cursor.location.index - board->hands[cursor.location.player].first) % 3;
    } else {
        pictureIndex = gOv002_AreaNeighbours[cursor.location.area].pictureIndex;
    }
    picture = Script_FindObject((Script *)effects->main, 3, pictureIndex + 0x2e);
    if (Script_IsModelBusy(
                Script_FindObject((Script *)effects->main, 3, pictureIndex + 0x2e)) ||
            (ScriptObject_GetValueThunk(picture, 0) & 0x100)) {
        return 1;
    }
    return 0;
}

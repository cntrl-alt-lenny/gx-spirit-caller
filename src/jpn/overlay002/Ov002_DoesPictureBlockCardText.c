#include "../game/ov002_board_selection.h"
#include "../game/ov002_effect_areas.h"
#include "../game/ov002_view.h"
#include "../game/ov002_animation.h"
#include "../game/script_objects.h"
#include "../game/script_player.h"

/* Whether the card picture at the board cursor is busy, or its value 0 has bit 0x100. */
int Ov002_DoesPictureBlockCardText(Ov002Animation *effects) {
    Ov002Selection cursor;
    int pictureIndex;
    void *picture;
    Ov002BoardEntries *board = &gOv002_BoardView.entries;

    cursor.raw = gOv002_BoardView_MarkersBase.cursor.raw;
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

#include "../game/ov006_core.h"

/* Returns 1 when the page ends with the pack at the cursor. */
int Ov006_ChoosePack(PackPage *page) {
    int isChosen = 0;

    if (page->place == 0) {
        if (CHOSEN_PACK(page) < page->rowCount) {
            isChosen = 1;
            page->result = PACK_RESULT_SHOW;
            page->pack = page->rows[CHOSEN_PACK(page)].id;
        }
    }
    if (isChosen) {
        PLAY_SOUND(SOUND_DECIDE);
    } else if (isChosen) {                      /* never */
        PLAY_SOUND(SOUND_DECIDE2);
    } else {
        PLAY_SOUND(SOUND_UNABLE);
    }
    return isChosen;
}

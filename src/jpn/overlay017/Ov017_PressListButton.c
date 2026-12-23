#include "../game/ov017_core.h"

/* Does what the chosen button says and closes the list; OK does not work with a spirit that is
 * asleep. When another spirit is chosen, the one before it has to rest: 14 to 21, which
 * func_0201ad70 counts down. */
int Ov017_PressListButton(ChoiceList *list) {
    int choice;

    switch (list->button) {
    case LIST_OK:
        Ov017_TryChoice(list);
        if (list->kind == CHOOSE_SPIRIT) {
            choice = CHOICE_AT_CURSOR(list);
            if (list->before != choice && list->before > 0) {
                if (data_02104e6c.spiritStates[choice - 1].rest == 0) {
                    func_020a985c(data_02103fcc.frame);
                    (data_02104e6c.spiritStates + list->before - 1)->rest =
                        func_020a9828() % 8 + 14;
                } else {
                    PLAY_SOUND(SOUND_UNABLE);
                    return 0;
                }
            }
        }
        list->state = LIST_GOING;
        list->timer = 0;
        PLAY_SOUND(SOUND_DECIDE);
        break;
    case LIST_BACK:
        choice = CHOICE_AT_CURSOR(list);
        if (list->before != choice) {
            Ov017_RestoreChoice(list);
        }
        list->state = LIST_GOING;
        list->timer = 0;
        PLAY_SOUND(SOUND_RETURN);
        break;
    }
    return 1;
}

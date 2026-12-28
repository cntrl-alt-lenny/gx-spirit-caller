#include "../game/ov017_core.h"

/* Puts what is under the cursor on the player, so that the upper screen shows it. */
int Ov017_TryChoice(ChoiceList *list) {
    u32 choice;

    switch (list->kind) {
    case CHOOSE_CLOTHES:
        choice = CHOICE_AT_CURSOR(list);
        if (gOv017_Player.clothes != choice) {
            gOv017_Player.clothes = choice;
            gOv017_Player.changed = CHANGED_CLOTHES;
            list->chosen = list->top + list->cursor;
            PLAY_SOUND(SOUND_CURSOR);
        }
        break;
    case CHOOSE_DISK:
        choice = CHOICE_AT_CURSOR(list);
        if (gOv017_Player.disk != choice) {
            gOv017_Player.disk = choice;
            gOv017_Player.changed = CHANGED_DISK;
            list->chosen = list->top + list->cursor;
            PLAY_SOUND(SOUND_CURSOR);
        }
        break;
    case CHOOSE_SPIRIT:
        choice = CHOICE_AT_CURSOR(list);
        if (gOv017_Player.spirit != choice) {
            gOv017_Player.spirit = choice;
            gOv017_Player.changed = CHANGED_SPIRIT;
            Ov017_DrawSpiritEffect(list);
            list->chosen = list->top + list->cursor;
            PLAY_SOUND(SOUND_CURSOR);
        }
        break;
    case CHOOSE_TITLE:
        choice = CHOICE_AT_CURSOR(list);
        if (gOv017_Player.title != choice) {
            gOv017_Player.title = choice;
            gOv017_Player.changed = CHANGED_TITLE;
            list->chosen = list->top + list->cursor;
            PLAY_SOUND(SOUND_CURSOR);
        }
        break;
    }
    return 1;
}

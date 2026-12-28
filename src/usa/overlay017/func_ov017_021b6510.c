#include "../game/ov017_core.h"

/* Gives the player back what they had when the list was opened. */
int Ov017_RestoreChoice(ChoiceList *list) {
    switch (list->kind) {
    case CHOOSE_CLOTHES:
        gOv017_Player.clothes = list->before;
        gOv017_Player.changed = CHANGED_CLOTHES;
        break;
    case CHOOSE_DISK:
        gOv017_Player.disk = list->before;
        gOv017_Player.changed = CHANGED_DISK;
        break;
    case CHOOSE_SPIRIT:
        gOv017_Player.spirit = list->before;
        gOv017_Player.changed = CHANGED_SPIRIT;
        break;
    case CHOOSE_TITLE:
        gOv017_Player.title = list->before;
        gOv017_Player.changed = CHANGED_TITLE;
        break;
    }
    return 1;
}

#include "../game/ov011_core.h"

/* Who the next duel is against, its kind, and where. */
void Ov011_SetDuel(int opponent, int kind, int field) {
    SCRIPT_WORK()->duelist = opponent;
    SCRIPT_WORK()->duelKind = kind;
    SCRIPT_WORK()->duelPlace = field;
}

#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

/* In Main Phase 1, needs two face-up attack position monsters of type 18 (one is enough for the
 * Spell/Trap table event). */
int Ov002_CanActivateMagiciansUnite(Ov002Effect *effect) {
    int i;
    int count = 0;
    int offset;

    if (TURN.phase != MAIN_PHASE_1) {
        return 0;
    }

    for (i = 0, offset = 0; i <= LAST_MONSTER_SLOT; i++, offset += sizeof(Ov002Slot)) {
        int player = effect->player;
        char *row = (char *)&DUEL + PLAYER_OFFSET(player) + offset;

        if (CURSOR_SLOT(row).card.id == 0) {
            continue;
        }
        if (CURSOR_SLOT(row).faceUp == 0) {
            continue;
        }
        if (CURSOR_SLOT(row).battlePosition != 0) {
            continue;
        }
        if (Ov002_GetSlotType(player, i) == 18) {
            count++;
        }
    }

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return (count > 0) ? 1 : 0;
    }
    return (count >= 2) ? 1 : 0;
}

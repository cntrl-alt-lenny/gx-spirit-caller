#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"

extern int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);

/* Counts the player's monsters with slot flag bit 8 that the effect fits and that are priority
 * cards for the computer. */
int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2) {
    int slot;
    int count = 0;
    char *row = ROW_BYTES(player);
    Ov002CardWord *card = &CURSOR_SLOT(row).card;

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += (int)sizeof(Ov002Slot),
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot))) {
        if (((CURSOR_SLOT(row).flags >> 8) & 1) != 0) {
            if (Ov002_EffectFitsSlot(effect, player, slot) != 0) {
                if (Ov002_AiIsPriorityCard(card->id, 0) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}

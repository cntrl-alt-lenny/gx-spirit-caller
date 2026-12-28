#include "../game/ov002_ai.h"
#include "../game/ov002_effects.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

/* Category 0 uses the duplicate rule. Otherwise a face-down monster with flag bit 8 is needed. */
int Ov002_AiUsesShiftingShadows(Ov002Effect *effect, Ov002Effect *previous) {
    int i;
    Ov002Slot *slot;
    unsigned offset;
    int side;
    unsigned int player;

    if (effect->category == 0) {
        return Ov002_AiAcceptsFieldDuplicate(effect, previous);
    }
    side = effect->player;
    player = (unsigned int)&DUEL.players[side & 1];
    slot = ((Ov002Player *)player)->slots;
    for (i = 0, offset = 0; i < MONSTER_SLOTS; i++, slot++, offset += sizeof(Ov002Slot)) {
        if (slot->card.id) {
            char *row;
            row = (char *)(player + offset);
            if (CURSOR_SLOT(row).faceUp == 0 && ((CURSOR_SLOT(row).flags >> 8) & 1)) {
                return 1;
            }
        }
    }
    return 0;
}

#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesShiftingShadows(Ov002Effect *effect, Ov002Effect *previous) {
    int i;
    Ov002Slot *cards;
    unsigned offset;
    int side;
    unsigned int player;

    if (effect->category == 0) {
        return Ov002_AiAcceptsFieldDuplicate(effect, previous);
    }
    side = effect->player;
    player = (unsigned int)&DUEL.players[side & 1];
    cards = ((Ov002Player *)player)->slots;
    for (i = 0, offset = 0; i < MONSTER_SLOTS; i++, cards++, offset += sizeof(Ov002Slot)) {
        if (cards->card.id) {
            char *row;
            row = (char *)(player + offset);
            if (*(unsigned short *)(row + 0x38) == 0 && ((*(unsigned *)(row + 0x40) >> 8) & 1)) {
                return 1;
            }
        }
    }
    return 0;
}

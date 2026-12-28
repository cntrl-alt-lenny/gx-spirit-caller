#include "../game/ov002_effect.h"
#include "game/ov002_card_word.h"

extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_IsActivationProhibited(Ov002Effect *effect);

int Ov002_CheckSlotActivationProhibition(int player, int slot, int index) {
    Ov002CardWord *card;
    Ov002Effect effect;
    u16 controller;
    int *words;

    if (slot <= 4) {
        return 0;
    }
    card = Ov002_GetCardWord(player, slot, index);
    controller = player;
    words = (int *)&effect;
    words[0] = 0;
    effect.player = controller;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    words[4] = 0;
    words[5] = 0;
    effect.slot = slot;
    effect.id = card->id;
    effect.copy = card->player + (card->index << 1);
    effect.category = 0;
    return Ov002_IsActivationProhibited(&effect);
}

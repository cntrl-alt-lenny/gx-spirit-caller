#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_DrawCards(int player, int count);

/* All chosen cards must still be in the grave. unk7 counts them: return the last one on each call
 * and count down, then shuffle the deck and draw two cards. */
int Ov002_ResolvePotOfAvarice(Ov002Effect *effect) {
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        for (i = 0; i < effect->unk7; i++) {
            if (Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect, i)) < 0) {
                return 0;
            }
        }
        return 0x7f;
    case 0x7f:
        if (effect->unk7) {
            i = Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect, effect->unk7 - 1));
            if (i >= 0) {
                Ov002CardWord *grave = DUEL.players[effect->player & 1].grave;

                Ov002_QueueMoveCopyGraveToDeck(effect->player, COPY(grave[i]), 1);
            }
            effect->unk7--;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(effect->player);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(effect->player, 2);
        return 0;
    }
    return 0;
}

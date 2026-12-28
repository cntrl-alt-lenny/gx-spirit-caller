#include "../game/ov002_effect.h"

typedef unsigned short u16;
typedef unsigned int u32;

#include "../game/ov002_duel.h"
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_QueueGraveToOtherHandOrExtra(Ov002Effect *self, u32 player, Ov002CardWord *card);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveGraverobber(Ov002Effect *effect) {
    int graveIndex;
    Ov002CardWord *grave;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount == 1) {
        graveIndex = Ov002_FindInGrave(1 - effect->player, Ov002_GetTargetCopy(effect, 0));
        if (graveIndex >= 0) {
            grave = gOv002_Duel.players[(1 - effect->player) & 1].grave;
            Ov002_QueueGraveToOtherHandOrExtra(effect, 1 - effect->player, &grave[graveIndex]);
            card = &grave[graveIndex];
            Ov002_AddPlayerEffect(effect->player, effect->id, 1,
                                (u16)(card->player + (card->index << 1)));
        }
    }
    return 0;
}

#include "../game/ov002_effect_steps.h"

extern int Ov002_FindCard(int copy);
extern int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
extern int Card_IsFusion(int id);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveShuffleGraveTargetsIntoDeck(Ov002Effect *effect) {
    int copy, packed, player, index;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
    case 0x7f:
        if (effect->unk7 != 0) {
            copy = Ov002_GetTargetCopy(effect, effect->unk7 - 1);
            packed = Ov002_FindCard(copy);
            player = (unsigned char)packed;
            index = (u16)((u32)packed >> 16);
            if (index >= 0) {
                Ov002_QueueMoveCopyGraveToDeck(player, copy, 1);
                if (Card_IsFusion(DUEL.records[copy].id) == 0) {
                    EFFECTS.targetIndex |= 1 << player;
                }
            }
            effect->unk7--;
            return 0x7f;
        }
        if (EFFECTS.targetIndex & (1 << effect->player)) {
            Ov002_QueueDeckShuffle(effect->player);
        }
        if (EFFECTS.targetIndex & (1 << (1 - effect->player))) {
            Ov002_QueueDeckShuffle(1 - effect->player);
        }
        return 0;
    default:
        return 0;
    }
}

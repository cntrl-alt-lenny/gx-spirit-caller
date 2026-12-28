#include "../game/ov002_effect_steps.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_QueueMoveCopyRemovedToGrave(u32 arg0, u32 arg1);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveRestoreRemovedCopyOrBury(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;
    int packed = Ov002_FindCard(effect->copy);
    int side = (unsigned char)packed;
    int index = (u16)((u32)packed >> 16);

    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if ((unsigned char)((u16)packed >> 8) == 15 && Ov002_CanSpecialSummonFromRemoved(player, side, index) != 0) {
        if (Ov002_CountFreeMonsterZones(player) != 0) {
            u16 id = effect->id;
            int mode = 2;
            if (id == 0x16be) {
                mode = 0;
            }
            Ov002_StartSpecialSummon(player, &DUEL.players[side & 1].removed[index], 1, mode, (u32)id <<
                    16);
        } else {
            if (Ov002_GoesToGrave(effect->copy) != 0) {
                Ov002_QueueMoveCopyRemovedToGrave(side, effect->copy);
            }
        }
    }
    return 0;
}

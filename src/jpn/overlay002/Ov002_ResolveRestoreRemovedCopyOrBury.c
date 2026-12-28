#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_QueueMoveCopyRemovedToGrave(u32 player, u32 copy);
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
    if ((unsigned char)((u16)packed >> 8) == REMOVED && Ov002_CanSpecialSummonFromRemoved(player,
            side, index) != 0) {
        if (Ov002_CountFreeMonsterZones(player) != 0) {
            u16 id = effect->id;
            int position = ASK_POSITION;
            if (id == 0x16be) {
                position = SUMMON_ATTACK;
            }
            Ov002_StartSpecialSummon(player, &DUEL.players[side & 1].removed[index], 1, position,
                    (u32)id << 16);
        } else {
            if (Ov002_GoesToGrave(effect->copy) != 0) {
                Ov002_QueueMoveCopyRemovedToGrave(side, effect->copy);
            }
        }
    }
    return 0;
}

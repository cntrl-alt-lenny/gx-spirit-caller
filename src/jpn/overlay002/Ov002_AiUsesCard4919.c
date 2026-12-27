#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int func_ov002_021be2a4(int, int, int);
extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);

int Ov002_AiUsesCard4919(Ov002Effect *effect) {
    int i;
    int stats[AI_STAT_WORDS];
    int stat;

    if (Ov002_CanStillEnterBattlePhase(effect->player) != 0 && func_ov002_021be2a4(effect->player,
            effect->slot, 1) != 0) {
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            int opponent = 1 - effect->player;
            Ov002Slot *slot = (Ov002Slot *)((char *)&DUEL + (opponent & 1) *
                    (int)sizeof(Ov002Player) +
                    0x30 + i * 20);
            if (slot->card.id != 0) {
                Ov002_ComputeCardStats(opponent, i, stats);
                slot = (Ov002Slot *)(i * 20 + ((char *)&DUEL + ((1 - effect->player) & 1) *
                        (int)sizeof(Ov002Player)) + 0x30);
                stat = slot->battlePosition != 0 ? stats[AI_STAT_DEFENCE] : stats[AI_STAT_ATTACK];
                if (stat >= 1000 && stat < 2000) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

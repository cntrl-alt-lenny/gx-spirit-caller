#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiUsesDestinyHeroDasher(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    {
        int player = effect->player;
        int slot = effect->slot;
        if (DUEL.players[player & 1].slots[slot].battlePosition != 0) {
            return 0;
        }
        return Ov002_AiFindPreferredTribute(player, 0) >= 0;
    }
}

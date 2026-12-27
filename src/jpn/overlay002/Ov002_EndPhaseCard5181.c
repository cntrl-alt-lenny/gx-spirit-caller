#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_QueueSetLifePoints(int player, int lifePoints);

int Ov002_EndPhaseCard5181(int player) {
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, 0x143d) != 0) {
        Ov002_QueueShowCardEffect(player, 0x143d);
        {
            int lifePoints = DUEL.players[player & 1].lifePoints;
            Ov002_QueueSetLifePoints(player, (lifePoints + 5) / 10);
        }
    }
    return 1;
}

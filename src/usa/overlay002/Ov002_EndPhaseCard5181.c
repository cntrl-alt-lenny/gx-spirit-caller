#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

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

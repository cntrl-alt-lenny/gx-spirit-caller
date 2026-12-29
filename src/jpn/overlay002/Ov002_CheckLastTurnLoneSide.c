#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CheckLastTurnLoneSide(int player) {
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, LAST_TURN) != 0 &&
            Ov002_CountMonsters(player) != 0) {
        if (Ov002_CountMonsters(1 - player) == 0) {
            Ov002_QueueShowCardEffect(player, LAST_TURN);
            Ov002_QueueAddPlayerEffect(player, LAST_TURN, 5, 0);
            return 0;
        }
    }
    return 1;
}

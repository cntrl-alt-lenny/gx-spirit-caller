#include "game/card_ids.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"

int Ov002_TriggerDestinyHeroDiamondDudeEffect(int player, int cardId, int copy) {
    unsigned packed;
    int result;

    packed = ((unsigned)(player << 31) & 0x80000000) | (0x46400000 | (GRAVE << 16)) | (u16)cardId;
    result = Ov002_TryTriggerEffect(packed, (u16)copy, 0);
    if (result == 0) {
        return 0;
    }
    Ov002_QueueUpdateEffectNodeToClear(player, PLAYER_EFFECTS, DESTINY_HERO_DIAMOND_DUDE, copy);
    return 1;
}

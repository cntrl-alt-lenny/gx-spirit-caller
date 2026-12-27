#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

enum { MARIE_THE_FALLEN_ONE = 0x1459 };

extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_StandbyMarieTheFallenOne(int player) {
    u32 index;
    Ov002CardWord *card;
    u32 packed;
    if (DUEL.scanIndex != 0) {
        return 1;
    }
    index = 0;
    if (DUEL.players[player & 1].graveCount > index) {
        card = DUEL.players[player & 1].grave;
        packed = (((u32)player << 31) & 0x80000000) |
                 ((EVENT_STANDBY << 25) | 0x400000 | (GRAVE << 16));
        do {
            if (card->id == MARIE_THE_FALLEN_ONE && card->used == 0) {
                Ov002_TryTriggerEffect(packed | (u16)card->id, (u16)(COPY_AT(card)), 0);
            }
            index++;
            card++;
        } while (index < DUEL.players[player & 1].graveCount);
    }
    DUEL.scanIndex++;
    return 0;
}

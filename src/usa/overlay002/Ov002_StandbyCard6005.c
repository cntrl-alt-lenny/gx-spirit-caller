#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_IsCardEffectNegated(Ov002Effect *self);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_StandbyCard6005(u32 turnPlayer) {
    u32 index;
    Ov002CardWord *card;
    u32 trigger;
    Ov002Player *row;
    index = 0;
    if (DUEL.players[turnPlayer & 1].graveCount > index) {
        row = &DUEL.players[turnPlayer & 1];
        card = row->grave;
        trigger = ((turnPlayer << 31) & 0x80000000) | (0x400000 | (GRAVE << 16)) |
                  (EVENT_STANDBY << 25);
        do {
            if (card->id == 0x1775 && card->used == 0) {
                Ov002Effect effect = {0};
                effect.id = 0x1775;
                effect.player = (u16)turnPlayer;
                effect.category = 2;
                effect.slot = GRAVE;
                effect.event = EVENT_STANDBY;
                effect.copy = (u16)(COPY_AT(card));
                if (Ov002_IsCardEffectNegated(&effect) == 0) {
                    if (Ov002_TryTriggerEffect(trigger | (u16)card->id, (u16)(COPY_AT(card)), 0) !=
                            0) {
                        return 0;
                    }
                }
            }
            index++;
            card++;
        } while (index < row->graveCount);
    }
    return 1;
}

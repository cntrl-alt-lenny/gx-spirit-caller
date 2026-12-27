#include "../game/ov002_turn.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_TryTriggerEffect(unsigned int trigger, unsigned int copy, int value);

int Ov002_TriggerUnusedStandbyGraveCard(u32 player, int cardId) {
    u32 index;
    Ov002CardWord *card;
    u32 trigger;
    Ov002Player *row;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, cardId) == 0) {
        index = 0;
        if (DUEL.players[player & 1].graveCount > index) {
            row = &DUEL.players[player & 1];
            card = row->grave;
            trigger = ((player << 31) & 0x80000000) | (0x400000 | (GRAVE << 16)) |
                      (EVENT_STANDBY << 25);

            do {
                if (card->id == cardId && card->used == 0) {
                    if (Ov002_TryTriggerEffect(trigger | (u16)card->id, (u16)(COPY_AT(card)), 0) !=
                            0) {
                        return 0;
                    }
                }
                index++;
                card++;
            } while (index < row->graveCount);
        }
    }
    return 1;
}

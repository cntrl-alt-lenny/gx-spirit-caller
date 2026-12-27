#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsSpirit(int id);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_EndPhaseSpiritMonsters(int turnPlayer) {
    int side;
    if (Ov002_CountActiveCards(SPIRITUAL_ENERGY_SETTLE_MACHINE)) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int slot;
        int id;
        char *row = (char *)&DUEL.players[player & 1];
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += sizeof(Ov002Slot)) {
            id = Ov002_GetSlotCardId(player, slot);
            if (Card_IsSpirit(id)) {
                unsigned flags = ((Ov002Slot *)(row + 0x30))->flags;
                if (((flags >> 16) & 1) || ((flags >> 17) & 1) || ((flags >> 19) & 1)) {
                    unsigned faceUp = ((Ov002Slot *)(row + 0x30))->faceUp;
                    faceUp &= ~((flags >> 6) & 1);
                    if (faceUp & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                        unsigned packed = ((unsigned)(player << 31) & 0x80000000) |
                                          TRIGGER_BITS(EVENT_END_PHASE) |
                                          ((slot << 16) & 0x1f0000) | (u16)id;
                        Ov002_TryTriggerEffect(packed, (u16)(COPY(SLOT(player, slot).card)), 0);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

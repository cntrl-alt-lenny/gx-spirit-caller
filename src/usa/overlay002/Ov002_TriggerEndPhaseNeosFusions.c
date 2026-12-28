#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsFusion(int id);
extern int Card_IsInNeosGroup(int card);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_TriggerEndPhaseNeosFusions(int turnPlayer, int effectValue) {
    unsigned i;
    for (i = DUEL.scanIndex; i < 2 * MONSTER_SLOTS; i = ++DUEL.scanIndex) {
        int player;
        unsigned slot = i % MONSTER_SLOTS;
        player = turnPlayer ^ (i / MONSTER_SLOTS);
        unsigned card;
        Ov002Player *base = &DUEL.players[player & 1];
        Ov002Slot *slots = base->slots;
        card = slots[slot].card.id;
        int id = Ov002_GetSlotCardId(player, slot);
        if (Card_IsFusion(card) && Card_IsInNeosGroup(id)) {
            unsigned flags = base->slots[slot].flags;
            unsigned faceUp = base->slots[slot].faceUp;
            faceUp &= ~((flags >> 6) & 1);
            if (faceUp & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                unsigned slotBits;
                unsigned playerBits;
                Ov002CardWord *word = &slots[slot].card;
                u16 copy;
                playerBits = player << 31;
                slotBits = slot << 16;
                unsigned packed;
                playerBits &= 0x80000000;
                playerBits |= TRIGGER_BITS(EVENT_END_PHASE);
                slotBits &= 0x1f0000;
                packed = (u16)id | (playerBits | slotBits);
                copy = COPY_AT(word);
                if (Ov002_TryTriggerEffect(packed, (u16)copy, effectValue)) {
                    ++DUEL.scanIndex;
                    return 0;
                }
            }
        }
    }
    return 1;
}

#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueChangeUncappedCounters(int a, int b, int c);

int Ov002_UpdateMiracleJurassicEgg(void) {
    int player, slot, pass;
    char *base, *cursor;
    unsigned int flags;

    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        base = ROW_BYTES(player);
        cursor = base;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
            if (Ov002_GetSlotCardId(player, slot) == MIRACLE_JURASSIC_EGG &&
                    ((CURSOR_SLOT(cursor).flags >> 5) & 1)) {
                Ov002_QueueSetSlotFlag(player, slot, 5, 0);
                flags = CURSOR_SLOT(cursor).flags;
                if (CURSOR_SLOT(cursor).faceUp & ~((flags >> 6) & 1) &
                        ~(((flags >> 1) | (flags >> 2)) & 1)) {
                    Ov002CardWord *card = (Ov002CardWord *)(base + 0x30 + slot * sizeof(Ov002Slot));
                    Ov002_QueueCardActivation(player, slot, COPY_AT(card));
                    Ov002_QueueChangeUncappedCounters(player, slot, 2);
                    return 1;
                }
            }
        }
    }
    return 0;
}

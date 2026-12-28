#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

void Ov002_TriggerMysteriousPuppeteer(int summonPlayer, int summonSlot) {
    int pass, player, slot;
    Ov002Slot *entry;

    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        entry = DUEL.players[player & 1].slots;
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if ((player != summonPlayer || slot != summonSlot) &&
                    Ov002_IsCardActiveAt(player, slot, MYSTERIOUS_PUPPETEER)) {
                Ov002_TryTriggerEffect(((player << 31) & 0x80000000) | 0x200000 |
                                               (((u32)slot << 16) & 0x1f0000) |
                                               MYSTERIOUS_PUPPETEER,
                        (unsigned short)(COPY(entry->card)), 0);
            }
            entry++;
        }
    }
}

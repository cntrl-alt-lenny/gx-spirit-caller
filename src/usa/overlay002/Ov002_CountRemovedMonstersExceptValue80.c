#include "../game/ov002_field.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"

/* Monsters among the player's removed cards whose removedValues low byte is not 0x80. */
int Ov002_CountRemovedMonstersExceptValue80(int player) {
    u32 i;
    int count = 0;

    for (i = 0; i < DUEL.players[player & 1].removedCount; i++) {
        u32 value = DUEL.players[player & 1].removedValues[i] & 0xff;

        if (value == 0x40 || value != 0x80) {
            if (Card_IsMonster(DUEL.players[player & 1].removed[i].id) != 0) {
                count++;
            }
        }
    }
    return count;
}

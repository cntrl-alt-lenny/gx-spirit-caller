#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountMonsters(int player);
extern int Card_GetFlipKind(int id);

int Ov002_AiRepliesWithUltimateOffering(Ov002Effect *effect, Ov002Effect *previous) {
    u32 i;
    u32 count;

    if (previous != 0) {
        return 0;
    }
    switch (effect->event) {
    case 0x12:
    case 0x13:
        if (Ov002_CountMonsters(effect->player) == 0) {
            return 1;
        }
        if (Ov002_CountMonsters(effect->player) >= 3) {
            for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
                switch (DUEL.players[effect->player & 1].hand[i].id) {
                case OBELISK_THE_TORMENTOR:
                case SLIFER_THE_SKY_DRAGON:
                case THE_WINGED_DRAGON_OF_RA:
                case MOISTURE_CREATURE:
                case GILFORD_THE_LIGHTNING:
                case DARK_DREADROUTE:
                    return 1;
                }
            }
        }
        break;
    case 0x17:
        count = DUEL.players[effect->player & 1].handCount;
        for (i = 0; i < count; i++) {
            if (Card_GetFlipKind(DUEL.players[effect->player & 1].hand[i].id) != 0) {
                return 1;
            }
            count = DUEL.players[effect->player & 1].handCount;
        }
        break;
    }
    return 0;
}

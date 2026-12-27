#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"

extern int func_ov002_021c1e10(Ov002Effect *card, int side, int slot);
extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_CountInDeck(int self, int);

int Ov002_AiRepliesWithChainDestruction(Ov002Effect *effect) {
    unsigned int i;

    for (i = 0; i < EFFECTS.eventCount; i++) {
        switch (EFFECTS.events[i]) {
        case 6:
        case 7:
        case 8:
            if (effect->player != data_ov002_022ce7a4[i].player &&
                    DUEL.players[data_ov002_022ce7a4[i].player &
                    1].slots[data_ov002_022ce7a4[i].slot].faceUp != 0 && func_ov002_021c1e10(effect,
                    data_ov002_022ce7a4[i].player, data_ov002_022ce7a4[i].slot) != 0 &&
                    Ov002_GetSlotAttack(data_ov002_022ce7a4[i].player,
                    data_ov002_022ce7a4[i].slot) <= 2000 &&
                    Ov002_CountInDeck(data_ov002_022ce7a4[i].player,
                    (u16)DUEL.players[data_ov002_022ce7a4[i].player &
                    1].slots[data_ov002_022ce7a4[i].slot].card.id) != 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

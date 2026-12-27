#include "../game/ov002_ai.h"

extern int Ov002_AiPickDiscard(int player, void *filter, int flag, int excludeFallback);
extern int func_ov002_0227c588(int player, int priority, int id);
extern int Ov002_AiAcceptHandSpell(int player, int area, int index);

int func_ov002_022819d8(int player) {
    int index;
    Ov002CardWord *entry;
    unsigned short cardId;

    index = Ov002_AiPickDiscard(player, (void *)Ov002_AiAcceptHandSpell, 1, 1);
    if (index < 0) {
        return 0;
    }
    entry = &DUEL.players[player & 1].hand[index];
    cardId = (unsigned short)entry->id;
    return func_ov002_0227c588(player, 1, cardId) == 0 ? 1 : 0;
}

#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptAnyHandCard(void);
extern int Ov002_AiPickDiscard(int player, void *filter, int flag, int excludeFallback);
extern int func_ov002_0227c588(int player, int priority, unsigned short id);

int func_ov002_02281964(int player) {
    int index;
    Ov002CardWord *entry;

    index = Ov002_AiPickDiscard(player, (void *)Ov002_AiAcceptAnyHandCard, 1, 1);
    if (index < 0) {
        return 0;
    }
    entry = &DUEL.players[player & 1].hand[index];
    return func_ov002_0227c588(player, 1, (unsigned short)entry->id) == 0;
}

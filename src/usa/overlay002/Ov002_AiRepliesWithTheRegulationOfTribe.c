#include "../game/ov002_duel.h"

struct Card {
    unsigned short pad0;
    unsigned short player : 1;
    unsigned short rest : 15;
};

extern int func_ov002_02280870(int arg0);
extern int Ov002_CountMonstersWithFilters(unsigned int player, int a, int b);
int Ov002_AiRepliesWithTheRegulationOfTribe(struct Card *p)
{
    if (data_ov002_022cf08c.turnPlayer == 1 - p->player && data_ov002_022cf08c.phase == 0) {
        if (func_ov002_02280870(p->player) <= 0) {
            if (Ov002_CountMonstersWithFilters(1 - p->player, 1, 1)) return 1;
        }
        return 0;
    }
    return 0;
}

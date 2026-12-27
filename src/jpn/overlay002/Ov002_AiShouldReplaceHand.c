#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int func_ov002_0227c588(int player, int priority, int id);
extern int func_ov002_02281494(int id, int excludeConditional);

extern char data_ov002_022cf098[];

int Ov002_AiShouldReplaceHand(Ov002Effect *effect) {
    unsigned int i;
    unsigned int handCount;
    unsigned int player;
    unsigned int side;
    int offset;

    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    player = effect->player;
    side = player & 1;
    offset = side * (int)sizeof(Ov002Player);
    handCount = *(unsigned int *)(data_ov002_022cf098 + offset);
    if (handCount <= 3) {
        return 0;
    }
    i = 0;
    if (i < handCount) {
        do {
            unsigned int id = ((Ov002CardWord *)((char *)&DUEL + offset + 0x120 + i * 4))->id;
            if (func_ov002_0227c588(player, 1, (unsigned short)id) != 0) {
                return 0;
            }
            if (func_ov002_02281494(id, 0) != 0) {
                return 0;
            }
            i++;
            player = effect->player;
            side = player & 1;
            offset = side * (int)sizeof(Ov002Player);
        } while (i < *(unsigned int *)((char *)&DUEL + offset + 0xc));
    }
    return 1;
}

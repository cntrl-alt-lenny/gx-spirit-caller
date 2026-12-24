#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_IsSpecialSummonOnly(int a);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_CountInGrave(int player, int id);
extern int Ov002_FindInHandById(int player, int arg1);
extern int func_ov002_0227c588(int player, int level, int id);
extern int func_ov002_0227da20(int id, int flag, int enabled);
extern int func_ov002_0228c2c4(int player, int target);

int func_ov002_0228d434(int player, int (*check)(int, int, int), int flag, int last) {
    int i;
    int best = -1;
    int special2 = -1;
    int special1 = -1;
    int normal = -1;
    int other = -1;
    int id;

    i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].handCount) {
        do {
            if (!check(player, 11, i))
                continue;
            id = data_ov002_022cf08c.players[player & 1].hand[i].id;
            if ((int)Card_GetLevel(id) > 4 && Card_IsSpecialSummonOnly(id) == 0) {
                if (best < 0 ||
                    (int)Card_GetLevel(id) > (int)Card_GetLevel(data_ov002_022cf08c.players[player & 1].hand[best].id))
                    best = i;
            }
            switch (id) {
            case 0x1181:
                special1 = i;
                break;
            case 0x179a:
                special2 = i;
                break;
            case 0x197f:
            case 0x19fe:
            case 0x1aaa:
            case 0x1b2a:
                return i;
            default:
                if (func_ov002_0227da20(id, flag, 1))
                    return i;
                break;
            }
            if (func_ov002_0227c588(player, 1, (u16)id) == 0 && Card_GetDeckLimit(id) == 3) {
                if (normal < 0 || Ov002_Random(2))
                    normal = i;
            } else {
                if (other < 0 || Ov002_Random(2))
                    other = i;
            }
        } while (++i < data_ov002_022cf08c.players[player & 1].handCount);
    }
    if (Ov002_FindInHandById(player, 0x12ea) > -1 || Ov002_FindInHandById(player, 0x1366) > -1 ||
        Ov002_FindInHandById(player, 0x1a12) > -1 || func_ov002_0228c2c4(player, 0x137d)) {
        if (best >= 0)
            return best;
    }
    if (Ov002_CountInGrave(player, 0x179a) && data_ov002_022cf08c.phase != 5) {
        if (special2 >= 0)
            return special2;
    }
    if (special1 >= 0)
        return special1;
    if (normal >= 0)
        return normal;
    if (last)
        other = -1;
    return other;
}

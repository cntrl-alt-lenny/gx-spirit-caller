#include "../game/ov002_selection.h"

extern char data_ov002_022cf0c8[];

extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsCardActiveAt(int player, int sum, int id);
extern int func_ov002_021c37e4(int bit0, int top9);

int func_ov002_02271620(int player, int a, int b) {
    int sum = a + b;

    if (data_ov002_022cd220.player != player) {
        return 0;
    }
    if (sum < 5) {
        return 0;
    }
    if (sum >= 10) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x13f2) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, sum, 0x19b2) == 0) {
        goto ret0;
    }
    {
        int cmp7 = func_ov002_021c37e4(data_ov002_022cd220.player, data_ov002_022cd220.index);
        int limit = (cmp7 >= 7 ? 1 : 0) + 1;
        int row = (data_ov002_022cd220.player & 1) * 0x868;
        int val = *(int *)(data_ov002_022cf0c8 + row + sum * 20);
        if ((unsigned int)val >= (unsigned int)limit) {
            return 0x800;
        }
    }
ret0:
    return 0;
}

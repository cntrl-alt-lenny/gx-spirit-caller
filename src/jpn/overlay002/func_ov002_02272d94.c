#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd664[];

extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_02270ab0(int player, int a, int b);
extern int func_ov002_02271708(int player, int arg1, int arg2);
extern void func_ov002_022903f0(int player, int kind, int (*callback)());
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int func_ov002_0226d724(int id);
static inline int addTarget(Ov002Selection *state, u16 *list, int player, int slot) {
    list[state->count] = (u8)player | ((u8)slot << 8);
    return ++state->count >= func_ov002_0226d724(state->card);
}
int func_ov002_02272d94(void) {
    int selection = data_ov002_022cd220.card;
    int (*callback)(int, int, int) = func_ov002_02270ab0;
    switch (selection) { case 0x1a65: callback = func_ov002_02271708; break; }
    switch (data_ov002_022cd220.phase) {
    case 0:
        data_ov002_022cd220.count = 0;
        func_ov002_021ae320(data_ov002_022cd220.player, 0x12);
        data_ov002_022cd220.phase++;
        return 0;
    case 1:
        if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
            func_ov002_022903f0(data_ov002_022cd220.player, selection, callback);
        else
            func_ov002_02259204((int)callback);
        data_ov002_022cd220.phase++;
        return 0;
    case 2:
        if (func_ov002_0225930c()) {
            int player = data_ov002_022cf08c.selectedPlayer;
            int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            func_ov002_0229acd0(0x28, player, sum,
                data_ov002_022cf08c.players[player & 1].slots[sum].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[sum].card.player);
            if (addTarget(&data_ov002_022cd220, data_ov002_022cd220.list, player, sum))
                return 1;
            data_ov002_022cd220.phase--;
            return 0;
        }
        func_ov002_0229acd0(0x29, 0, 0, 0);
        return -1;
    }
    return 0;
}

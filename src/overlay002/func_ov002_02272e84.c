#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int data_ov002_022cd744[];

extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270ba0(int player, int a, int b);
extern int func_ov002_022717f8(int player, int arg1, int arg2);
extern void Ov002_AiPickTarget(int player, int kind, int (*callback)());
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int func_ov002_0226d814(int id);
static inline int addTarget(Ov002Selection *state, u16 *list, int player, int slot) {
    list[state->count] = (u8)player | ((u8)slot << 8);
    return ++state->count >= func_ov002_0226d814(state->card);
}
int func_ov002_02272e84(void) {
    int selection = data_ov002_022cd300.card;
    int (*callback)(int, int, int) = func_ov002_02270ba0;
    switch (selection) { case 0x1a65: callback = func_ov002_022717f8; break; }
    switch (data_ov002_022cd300.phase) {
    case 0:
        data_ov002_022cd300.count = 0;
        func_ov002_021ae400(data_ov002_022cd300.player, 0x12);
        data_ov002_022cd300.phase++;
        return 0;
    case 1:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, selection, callback);
        else
            func_ov002_022592ec((int)callback);
        data_ov002_022cd300.phase++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            int player = data_ov002_022cf16c.selectedPlayer;
            int sum = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            func_ov002_0229ade0(0x28, player, sum,
                data_ov002_022cf16c.players[player & 1].slots[sum].card.index * 2 + data_ov002_022cf16c.players[player & 1].slots[sum].card.player);
            if (addTarget(&data_ov002_022cd300, data_ov002_022cd300.list, player, sum))
                return 1;
            data_ov002_022cd300.phase--;
            return 0;
        }
        func_ov002_0229ade0(0x29, 0, 0, 0);
        return -1;
    }
    return 0;
}

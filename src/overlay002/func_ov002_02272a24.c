#include "game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
struct Global { char pad[0xd44]; int done; };
extern struct Phase data_ov002_022cd318;
extern struct Global data_ov002_022d016c;
extern int data_ov002_022cd744[];
extern int func_ov002_0226eb5c(int a, int b, int c, int d);
extern int func_ov002_021ae4bc(int self, int idx);
extern void func_ov002_021df680(int arg0, int arg1);
extern int func_ov002_02271ab4(void);
int func_ov002_02272a24(void) {
    int mask;
    switch (data_ov002_022cd300.phase) {
    case 0:
        mask = data_ov002_022cd300.mode ? 0x40 : 0x10;
        if ((mask & func_ov002_0226eb5c(data_ov002_022cd300.player, data_ov002_022cd300.index, 2, data_ov002_022cd300.option)) > 0) {
            if ((mask & func_ov002_0226eb5c(data_ov002_022cd300.player, data_ov002_022cd300.index, 0, data_ov002_022cd300.option)) > 0) {
                if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                    data_ov002_022d016c.done = 1;
                else
                    func_ov002_021ae4bc(0x72, data_ov002_022cd300.index);
            } else {
                data_ov002_022d016c.done = 1;
            }
            data_ov002_022cd318.phase++;
            return 0;
        }
        break;
    case 1:
        if (data_ov002_022d016c.done) {
            data_ov002_022cd300.count = 0;
            data_ov002_022cd300.savedCard = 0x1aa3;
            func_ov002_021df680(data_ov002_022cd300.player, 0x1aa3);
            return 1;
        }
        data_ov002_022cd300.phase = 0;
        break;
    }
    return func_ov002_02271ab4();
}

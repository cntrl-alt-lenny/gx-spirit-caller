#include "game/ov002_selection.h"

extern struct { u32 phase:8; u32 rest:24; } data_ov002_022cd318;
extern int data_ov002_022cd744[];
extern struct { char pad[0xd44]; int result; } data_ov002_022d016c;
extern int func_ov002_0226eb5c(int a, int b, int c, int d);
extern int func_ov002_021ae4bc(int self, int idx);
extern int func_ov002_02271ab4(void);
extern void func_ov002_021ae400(int a, int b);
int func_ov002_02274454(void) {
    int mask;
    switch (data_ov002_022cd300.phase) {
    case 0:
        mask = data_ov002_022cd300.mode ? 0x40 : 0x10;
        if ((mask & func_ov002_0226eb5c(data_ov002_022cd300.player, data_ov002_022cd300.index, 2, data_ov002_022cd300.option)) > 0) {
            if ((mask & func_ov002_0226eb5c(data_ov002_022cd300.player, data_ov002_022cd300.index, 0, data_ov002_022cd300.option)) > 0) {
                if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                    data_ov002_022d016c.result = 1;
                else
                    func_ov002_021ae4bc(0x13f, data_ov002_022cd300.index);
            } else {
                func_ov002_021ae400(data_ov002_022cd300.player, 0x12);
                data_ov002_022d016c.result = 1;
            }
        } else data_ov002_022d016c.result = 0;
        data_ov002_022cd318.phase++;
        return 0;
    case 1:
        if (data_ov002_022d016c.result) {

            data_ov002_022cd300.savedCard = data_ov002_022cd300.card;
            data_ov002_022cd300.phase = 0xb;
        }
        else {
            data_ov002_022cd300.savedCard = 0;
            data_ov002_022cd300.phase = 0;
        }
    }
    return func_ov002_02271ab4();
}


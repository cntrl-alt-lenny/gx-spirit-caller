#include "../game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
struct Global { char pad[0xd44]; int done; };
extern struct Phase data_ov002_022cd238;
extern struct Global data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern int func_ov002_0226ea6c(int a, int b, int c, int d);
extern int func_ov002_021ae3dc(int self, int idx);
extern void func_ov002_021df590(int arg0, int arg1);
extern int func_ov002_022719c4(void);
int func_ov002_02272934(void) {
    int mask;
    switch (data_ov002_022cd220.phase) {
    case 0:
        mask = data_ov002_022cd220.mode ? 0x40 : 0x10;
        if ((mask & func_ov002_0226ea6c(data_ov002_022cd220.player, data_ov002_022cd220.index, 2, data_ov002_022cd220.option)) > 0) {
            if ((mask & func_ov002_0226ea6c(data_ov002_022cd220.player, data_ov002_022cd220.index, 0, data_ov002_022cd220.option)) > 0) {
                if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
                    data_ov002_022d008c.done = 1;
                else
                    func_ov002_021ae3dc(0x72, data_ov002_022cd220.index);
            } else {
                data_ov002_022d008c.done = 1;
            }
            data_ov002_022cd238.phase++;
            return 0;
        }
        break;
    case 1:
        if (data_ov002_022d008c.done) {
            data_ov002_022cd220.count = 0;
            data_ov002_022cd220.savedCard = 0x1aa3;
            func_ov002_021df590(data_ov002_022cd220.player, 0x1aa3);
            return 1;
        }
        data_ov002_022cd220.phase = 0;
        break;
    }
    return func_ov002_022719c4();
}

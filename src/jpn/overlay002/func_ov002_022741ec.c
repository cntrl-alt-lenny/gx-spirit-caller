#include "../game/ov002_selection.h"

extern struct { u32 phase:8; u32 rest:24; } data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern struct { char pad[0xd44]; int result; } data_ov002_022d008c;
extern int func_ov002_0226ea6c(int a, int b, int c, int d);
extern int func_ov002_021ae3dc(int self, int idx);
extern int func_ov002_022719c4(void);
int func_ov002_022741ec(void) {
    int mask;
    switch (data_ov002_022cd220.phase) {
    case 0:
        mask = data_ov002_022cd220.mode ? 0x40 : 0x10;
        if ((mask & func_ov002_0226ea6c(data_ov002_022cd220.player, data_ov002_022cd220.index, 2, data_ov002_022cd220.option)) > 0) {
            if ((mask & func_ov002_0226ea6c(data_ov002_022cd220.player, data_ov002_022cd220.index, 0, data_ov002_022cd220.option)) > 0) {
                if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
                    data_ov002_022d008c.result = 1;
                else
                    func_ov002_021ae3dc(0x72, data_ov002_022cd220.index);
            } else data_ov002_022d008c.result = 1;
        } else data_ov002_022d008c.result = 0;
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (data_ov002_022d008c.result) {
            data_ov002_022cd220.count = 0;
            data_ov002_022cd220.savedCard = data_ov002_022cd220.card;
            return 1;
        }
        data_ov002_022cd220.phase = 0;
    }
    return func_ov002_022719c4();
}

#include "../game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
struct Global { char pad[0xd44]; int done; };
struct Slot { unsigned int id:13; unsigned int lo:1; unsigned int mid:8; unsigned int hi:8; unsigned int top:2; };
extern struct Phase data_ov002_022cd238;
extern struct Global data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern int func_ov002_0226ea6c(int a, int b, int c, int d);
extern int func_ov002_021ae3dc(int self, int idx);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021df53c(int arg0, int arg1, int idx);
extern void func_ov002_021e267c(int self, int a, int b, int c);
extern int func_ov002_022719c4(void);
int func_ov002_02272324(void) {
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
        } else {
            data_ov002_022d008c.done = 0;
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (data_ov002_022d008c.done) {
            int selected = 0;
            int i;
            data_ov002_022cd220.count = 0;
            data_ov002_022cd220.savedCard = 0x197f;
            for (i = *(int *)(data_ov002_022cf0a0 + (data_ov002_022cd220.player & 1) * 0x868) - 1; i >= 0; i--) {
                if (((struct Slot *)(data_ov002_022cf08c + (data_ov002_022cd220.player & 1) * 0x868 + 0x418))[i].id == 0x197f) {
                    if (!func_ov002_021b3ef8(data_ov002_022cd220.player, 11, 0x197f, ((struct Slot *)(data_ov002_022cf08c + (data_ov002_022cd220.player & 1) * 0x868 + 0x418))[i].hi * 2 + ((struct Slot *)(data_ov002_022cf08c + (data_ov002_022cd220.player & 1) * 0x868 + 0x418))[i].lo)) {
                        selected = ((struct Slot *)(data_ov002_022cf08c + (data_ov002_022cd220.player & 1) * 0x868 + 0x418))[i].hi * 2 + ((struct Slot *)(data_ov002_022cf08c + (data_ov002_022cd220.player & 1) * 0x868 + 0x418))[i].lo;
                        break;
                    }
                }
            }
            func_ov002_021df53c(data_ov002_022cd220.player, 14, selected);
            func_ov002_021e267c(data_ov002_022cd220.player, 0x197f, 5, (unsigned short)selected);
            return 1;
        }
        data_ov002_022cd220.phase = 0;
        break;
    }
    return func_ov002_022719c4();
}

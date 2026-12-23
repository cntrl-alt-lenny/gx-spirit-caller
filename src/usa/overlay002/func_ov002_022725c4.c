#include "../game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
struct Global { char pad[0xd44]; int done; char pad2[0x28]; int player; int base; int offset; };
struct Slot { unsigned int id:13; unsigned int lo:1; unsigned int mid:8; unsigned int hi:8; unsigned int top:2; char pad[16]; };
extern struct Phase data_ov002_022cd238;
extern struct Global data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[];
extern int func_0202b0ac(int a0);
extern int func_0202effc(int x);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ae3dc(int self, int idx);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021b96f4(int a, unsigned int b);
extern int func_ov002_021bc538(int arg0);
extern void func_ov002_021dea38(int a, int b);
extern void func_ov002_021df53c(int arg0, int arg1, int idx);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_0226ea6c(int a,int b,int c,int d);
extern int func_ov002_02271620(int player,int a,int b);
extern int func_ov002_022719c4(void);
extern void func_ov002_022903f0(int player,int selection,int (*callback)(int,int,int));
extern void func_ov002_0229cd4c(char *dst,int format,int text);
int func_ov002_022725c4(void) {
    char message[256];
    int mask;
    switch (data_ov002_022cd220.phase) {
    case 0:
        mask = data_ov002_022cd220.mode ? 0x40 : 0x10;
        if ((mask & func_ov002_0226ea6c(data_ov002_022cd220.player,data_ov002_022cd220.index,2,data_ov002_022cd220.option)) > 0) {
            if ((mask & func_ov002_0226ea6c(data_ov002_022cd220.player,data_ov002_022cd220.index,0,data_ov002_022cd220.option)) > 0) {
                if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
                    data_ov002_022d008c.done = 1;
                else
                    func_ov002_021ae3dc(0xfa,func_ov002_021b96f4(data_ov002_022cd220.player,0x19b2));
            } else data_ov002_022d008c.done = 1;
        } else data_ov002_022d008c.done = 0;
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (!data_ov002_022d008c.done) {
            if (!data_ov002_022cd220.mode && func_0202effc(data_ov002_022cd220.card) && func_ov002_021b3ef8(data_ov002_022cd220.player,11,0x19ad,data_ov002_022cd220.index) && func_ov002_021bc538(data_ov002_022cd220.player)) {
                data_ov002_022cd220.count = 0;
                return 1;
            }
            data_ov002_022cd220.phase = 0;
            break;
        }
        func_ov002_0229cd4c(message,0x13,func_0202b0ac(0x19b2));
        func_ov002_021ae320(data_ov002_022cd220.player,(int)message);
        if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
            func_ov002_022903f0(data_ov002_022cd220.player,1,func_ov002_02271620);
        else
            func_ov002_02259204((int)func_ov002_02271620);
        data_ov002_022cd238.phase++;
        return 0;
    case 2: {
        int player;
        int sum;
        struct Slot *slot;
        if (!func_ov002_0225930c()) return -1;
        player = data_ov002_022d008c.player;
        sum = data_ov002_022d008c.base + data_ov002_022d008c.offset;
        slot = (struct Slot *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30);
        func_ov002_021df53c(player,sum,slot[sum].hi * 2 + slot[sum].lo);
        func_ov002_021dea38(player,sum);
        data_ov002_022cd238.phase++;
        return 0;
    }
    case 3:
        data_ov002_022cd220.count = 0;
        data_ov002_022cd220.savedCard = 0x19b2;
        return 1;
    }
    return func_ov002_022719c4();
}

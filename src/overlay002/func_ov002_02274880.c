typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct State {
    u32 player:1;
    u32 pad0:7;
    u32 card:15;
    u32 pad1:9;
    u16 pad4;
    u16 saved;
    u8 count;
    char pad9[7];
    u16 list[3];
    u16 flag0:1;
    u16 enabled:1;
    u16 flagrest:14;
    u32 phase:8;
    u32 phaserest:24;
};
struct Slot { u32 id:13; u32 lo:1; u32 mid:8; u32 hi:8; u32 top:2; char pad[16]; };
struct Global { char pad[0xd44]; int result; char pad2[0x28]; int player; int base; int offset; };
extern struct State data_ov002_022cd300;
extern int data_ov002_022cd744[];
struct Player { char pad0[0x30]; struct Slot slots[11]; char pad10c[0x75c]; };
extern struct Player data_ov002_022cf16c[];
extern struct Global data_ov002_022d016c;
extern int func_ov002_021ae484(int x);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02271608(int arg0, int arg1, int arg2);
extern int func_ov002_02271ab4(void);
extern void func_ov002_02290500(int player, int kind, int (*callback)());
extern int func_ov002_0229ade0(int a, int b, int c, int d);

int func_ov002_02274880(void) {
    if (data_ov002_022cd300.enabled) {
        switch (data_ov002_022cd300.phase) {
        case 0:
            data_ov002_022cd300.phase++;
        case 1:
            if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                data_ov002_022d016c.result = 1;
            else
                func_ov002_021ae484(1);
            data_ov002_022cd300.count = 0;
            data_ov002_022cd300.phase++;
            return 0;
        case 2:
            if (data_ov002_022d016c.result == 0) return -1;
            if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                func_ov002_02290500(data_ov002_022cd300.player, data_ov002_022cd300.card, func_ov002_02271608);
            else
                func_ov002_022592ec((int)func_ov002_02271608);
            data_ov002_022cd300.phase++;
            return 0;
        case 3:
            if (func_ov002_022593f4()) {
                int player = data_ov002_022d016c.player;
                int sum = data_ov002_022d016c.base + data_ov002_022d016c.offset;
                func_ov002_0229ade0(0x28, player, sum, data_ov002_022cf16c[player & 1].slots[sum].hi * 2 + data_ov002_022cf16c[player & 1].slots[sum].lo);
                data_ov002_022cd300.list[data_ov002_022cd300.count++] = (u8)player | ((u8)sum << 8);
                data_ov002_022cd300.phase++;
                data_ov002_022cd300.saved = data_ov002_022cd300.card;
                return 1;
            }
            func_ov002_0229ade0(0x29, 0, 0, 0);
            data_ov002_022cd300.phase = 1;
            return 0;
        }
        return 0;
    }
    return func_ov002_02271ab4();
}

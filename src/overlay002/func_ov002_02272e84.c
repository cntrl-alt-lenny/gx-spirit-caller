typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct State {
    u32 player:1;
    u32 pad1:7;
    u32 selection:15;
    u32 pad2:9;
    int pad4;
    u8 count;
    char pad9[7];
    u16 list[3];
    u16 pad16;
    u32 phase:8;
    u32 phaserest:24;
};
struct Card { u32 id:13; u32 lo:1; u32 mid:8; u32 hi:8; u32 top:2; };
struct Slot { struct Card card; char pad[16]; };
struct Player { char pad[0x30]; struct Slot slots[11]; char rest[0x75c]; };
struct Global { char pad[0xd70]; int player; int base; int offset; };
extern struct State data_ov002_022cd300;
extern int data_ov002_022cd744[];
extern struct Player data_ov002_022cf16c[];
extern struct Global data_ov002_022d016c;
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02270ba0(int player, int a, int b);
extern int func_ov002_022717f8(int player, int arg1, int arg2);
extern void func_ov002_02290500(int player, int kind, int (*callback)());
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int func_ov002_0226d814(int id);
static inline int addTarget(struct State *state, u16 *list, int player, int slot) {
    list[state->count] = (u8)player | ((u8)slot << 8);
    return ++state->count >= func_ov002_0226d814(state->selection);
}
int func_ov002_02272e84(void) {
    int selection = data_ov002_022cd300.selection;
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
            func_ov002_02290500(data_ov002_022cd300.player, selection, callback);
        else
            func_ov002_022592ec((int)callback);
        data_ov002_022cd300.phase++;
        return 0;
    case 2:
        if (func_ov002_022593f4()) {
            int player = data_ov002_022d016c.player;
            int sum = data_ov002_022d016c.base + data_ov002_022d016c.offset;
            func_ov002_0229ade0(0x28, player, sum,
                data_ov002_022cf16c[player & 1].slots[sum].card.hi * 2 + data_ov002_022cf16c[player & 1].slots[sum].card.lo);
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

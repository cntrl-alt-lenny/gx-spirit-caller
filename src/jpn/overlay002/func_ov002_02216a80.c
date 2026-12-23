struct Self022013d4 {
    unsigned short id;
    unsigned short b0:1;
    unsigned short rest:15;
    unsigned short :2;
    unsigned short blocked:1;
    unsigned short :13;
};
struct Card { unsigned id:13; unsigned rest:19; };
struct Player { unsigned pad0[3]; unsigned count; char pad10[272]; struct Card cards[466]; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];
struct Result { char pad[0xd44]; unsigned found; };
extern struct Result data_ov002_022d008c;
extern struct Player data_ov002_022cf08c[];
struct Count { unsigned count; char pad[0x864]; };
extern struct Count data_ov002_022cf098[];
extern int func_ov002_022012e4(struct Self022013d4 *self, int arg1);
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_0226ac6c(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0227da20(int id, int flag, int enabled);
int func_ov002_02216a80(struct Self022013d4 *self, int arg1) {
    int player = self->b0;
    unsigned i, count;
    if (self->blocked) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.count = 3;
        return 0x7d;
    case 0x7f:
        if (data_ov002_022ce1a8.count == 0) return 0;
        if (func_ov002_022012e4(self, arg1) == 0) return 0;
        if (data_ov002_022cd664[player] == 1) {
            data_ov002_022d008c.found = 0;
            count = data_ov002_022cf098[player & 1].count;
            for (i=0; i < count; i++) {
                if (func_ov002_0227da20(data_ov002_022cf08c[player & 1].cards[i].id, 0, 0))
                    data_ov002_022d008c.found = 1;
                count = data_ov002_022cf08c[player & 1].count;
            }
        } else {
            func_ov002_021ae3a4(0x28);
        }
        return 0x7e;
    case 0x7e:
        return data_ov002_022d008c.found ? 0x7d : 0;
    case 0x7d:
        func_ov002_0226ac6c(player, 1, 1, 0);
        --data_ov002_022ce1a8.count;
        return 0x7f;
    }
    return 0;
}

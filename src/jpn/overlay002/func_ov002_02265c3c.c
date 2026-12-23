typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { unsigned a:13; unsigned flag:1; unsigned b:8; unsigned id:8; unsigned c:2; } Flags;
typedef struct { Flags flags; int other; u16 active; char pad[10]; } Entry;
typedef struct { char pad[0x30]; Entry entry[5]; char tail[0x7d4]; } Bank;
typedef struct { u32 flags; char pad[0x864]; } Status;
extern Status data_ov002_022cf1a8[];
extern Bank data_ov002_022cf08c[];
extern int data_ov002_022cd664[];
extern struct State { char pad0[0xcec]; int player; char pad1[8]; u32 mode; char pad2[0x24]; u32 state; int f24; int f28; int step; int sub; int done; char pad3[0xc]; int choice; int f48; int f4c; int pending; int back; char pad4[0xc]; int reason; } data_ov002_022d008c;
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_02299b8c(void);
extern void func_ov002_022591d0(int arg);
extern int func_ov002_02259e8c(int x);
extern int func_ov002_02259ff8(int x);
extern int func_ov002_021ae4f4(int x);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_02259fb0(int player);
extern void func_ov002_02244efc(int a, u32 b);
extern int func_ov002_022626c4(int a);
extern int func_ov002_021b9dec(int player, int slot);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02265c3c(void) {
    int i;
    int player = data_ov002_022d008c.player;
    int flag = (data_ov002_022cf1a8[player & 1].flags >> 24) & 1;
    int check = func_ov002_021b3dec(player, 11, 0x13b1);
    switch (data_ov002_022d008c.state) {
    case 0:
        data_ov002_022d008c.done = 0;
        if (flag != 0) return 1;
        if (check) { data_ov002_022d008c.state = 10; return 0; }
        func_ov002_021d46ac((player ? 0x8000 : 0) | 14, 0, 0, 0);
        data_ov002_022d008c.pending = 0;
        data_ov002_022d008c.state++;
        return 0;
    case 1:
        data_ov002_022d008c.state++;
    case 2:
        if (data_ov002_022cd664[player] == 1) {
            if (func_ov002_02299b8c()) data_ov002_022d008c.state = 30;
            return 0;
        }
        func_ov002_022591d0(2);
        data_ov002_022d008c.state++;
        return 0;
    case 3:
        if (data_ov002_022d008c.pending) {
            data_ov002_022d008c.back = 1;
            data_ov002_022d008c.state--;
            return 0;
        }
        switch (data_ov002_022d008c.reason - 13) {
        case 3:
            if (func_ov002_02259e8c(player)) {
                data_ov002_022d008c.done = 0;
                data_ov002_022d008c.step = 0;
                data_ov002_022d008c.state = 21;
                return 0;
            }
            break;
        case 5:
            if (func_ov002_02259ff8(player)) {
                data_ov002_022d008c.state = 30;
                return 0;
            }
            break;
        }
        {
            int a = func_ov002_02259ff8(player) ? 32 : 0;
            int b = func_ov002_02259e8c(player) ? 8 : 0;
            b |= 1 << data_ov002_022d008c.mode;
            b |= a;
            func_ov002_021ae4f4(b);
        }
        data_ov002_022d008c.state = 20;
        return 0;
    case 10:
        if (data_ov002_022cd664[player] == 1) {
            if (func_ov002_02259e8c(player)) data_ov002_022d008c.choice = 3;
            else data_ov002_022d008c.choice = 5;
            data_ov002_022d008c.state = 20;
        } else {
            func_ov002_021ae320(player, 0x135);
            data_ov002_022d008c.state++;
        }
        return 0;
    case 11:
        {
            int a;
            if (!func_ov002_02259fb0(player) && func_ov002_02259e8c(player)) a = 8;
            else a = 0;
            { int b = func_ov002_02259ff8(player) ? 32 : 0;
              b |= a;
              func_ov002_021ae4f4(b); }
        }
        data_ov002_022d008c.state = 20;
        return 0;
    case 20:
        switch (data_ov002_022d008c.choice) {
        case 3:
            if (func_ov002_02259e8c(player)) {
                data_ov002_022d008c.done = 0;
                data_ov002_022d008c.step = 0;
                data_ov002_022d008c.state++;
                return 0;
            }
            break;
        case 5:
            data_ov002_022d008c.state = 30;
            return 0;
        }
        data_ov002_022d008c.state = 2;
        return 0;
    case 21:
        if (data_ov002_022d008c.mode == 2 || data_ov002_022d008c.mode == 4) func_ov002_02244efc(3, 0);
        data_ov002_022d008c.state++;
        return 0;
    case 22:
        if (func_ov002_022626c4(player)) {
            if (data_ov002_022d008c.done) return 1;
            func_ov002_021d46ac((player ? 0x8000 : 0) | 16, 0, 0, 0);
            data_ov002_022d008c.state = 2;
        }
        return 0;
    case 30:
        if (data_ov002_022d008c.mode == 2 || data_ov002_022d008c.mode == 4) {
            Bank *bank = &data_ov002_022cf08c[player & 1];

            for (i = 0; i <= 4; i++) {
                int id = func_ov002_021b9dec(player, i);
                if (id == 0x1954 && bank->entry[i].active) {
                    Flags *f = &bank->entry[i].flags;
                    u32 packed = ((u32)(player << 31) & 0x80000000) | 0x600000 | (((u32)i << 16) & 0x1f0000) | (u16)id;
                    if (func_ov002_021e2fc4(packed, (u16)(f->id * 2 + f->flag), 0)) return 0;
                }
            }
            func_ov002_02244efc(4, 0);
        }
        return 1;
    }
    return 0;
}






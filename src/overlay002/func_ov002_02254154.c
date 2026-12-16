typedef unsigned int u32;
typedef unsigned short u16;
struct Bits { u32 id:13; u32 rest:19; };
struct Slot { struct Bits card; u16 strength; u16 active; u16 present; u16 pad3a; u32 w3c; u32 flags; };
struct Maxima { int v[5][2]; };
struct Ctx { char pad[0xcec]; int player; };
extern struct Maxima data_ov002_022be184;
extern const int data_ov002_022be170[5];
struct Player { char pad[0x30]; struct Slot cards[10]; char tail[0x770]; };
extern struct Player data_ov002_022cf16c[];
extern struct Ctx data_ov002_022d016c;
extern int func_ov002_021b9ecc(int a, int b);
extern int func_ov002_021c1d28(int a, int b, int c);
extern int func_ov002_021c1e20(int a, int b, int c);
/* This caller sets only r0 and r1; the thunk overwrites r2. */
extern int func_ov002_021c84e0();
/* This caller sets only r0 and r1; the thunk overwrites r2. */
extern int func_ov002_021c8940();
extern int func_ov002_021d6870(int player, int idx, int active, int limit, int self, int other);
extern void func_ov002_021df680(int a, int b);
extern void func_ov002_021e2bd4(void);
extern void func_ov002_021e2c5c(int unused);
int func_ov002_02254154(void)
{
    struct Maxima maxima = data_ov002_022be184;
    int chosen[2][5];
    int result = 0;
    int count = 0;
    unsigned int kind;
    int player, slot, side, best, id, value, valid, n;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            u32 f = data_ov002_022cf16c[player & 1].cards[slot].flags;
            int a = (f >> 6) & 1;
            int b = ((f >> 1) | (f >> 2)) & 1;
            int h = data_ov002_022cf16c[player & 1].cards[slot].present;
            int r = h & ~a;
            if (r & ~b) {
                if (func_ov002_021b9ecc(player, slot) == 0x1704) {
                    count++;
                    maxima.v[4][player] = maxima.v[4][player] > data_ov002_022cf16c[player & 1].cards[slot].strength ? maxima.v[4][player] : data_ov002_022cf16c[player & 1].cards[slot].strength;
                }
            }
        }
        for (slot = 5; slot < 10; slot++) {
            u32 f = data_ov002_022cf16c[player & 1].cards[slot].flags;
            int a = (f >> 6) & 1;
            int b = ((f >> 1) | (f >> 2)) & 1;
            int h = data_ov002_022cf16c[player & 1].cards[slot].present;
            int r = h & ~a;
            if (r & ~b) {
                for (kind = 0; kind < 4; kind++) {
                    if (data_ov002_022be170[kind] == func_ov002_021b9ecc(player, slot)) {
                        count++;
                        maxima.v[kind][player] = maxima.v[kind][player] > data_ov002_022cf16c[player & 1].cards[slot].strength ? maxima.v[kind][player] : data_ov002_022cf16c[player & 1].cards[slot].strength;
                    }
                }
            }
        }
    }
    if (count == 0) return 0;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (data_ov002_022cf16c[player & 1].cards[slot].card.id != 0 && data_ov002_022cf16c[player & 1].cards[slot].present != 0 && !((data_ov002_022cf16c[player & 1].cards[slot].flags >> 1 | data_ov002_022cf16c[player & 1].cards[slot].flags >> 2) & 1)) {
                chosen[player][slot] = 0;
                best = -1;
                for (kind = 0; kind < 5; kind++) {
                    id = data_ov002_022be170[kind];
                    for (side = 0; side < 2; side++) {
                        value = maxima.v[kind][side];
                        if (value > best) {
                            valid = 0;
                            switch (id) {
                            case 0x15fb:
                                valid = func_ov002_021c1e20(player, slot, player != side) == 0;
                                break;
                            case 0x10ef:
                                valid = func_ov002_021c1e20(player, slot, player != side) == 0 && func_ov002_021c8940(player, slot) == 1;
                                break;
                            case 0x17a6:
                                valid = func_ov002_021c1d28(player, slot, player != side) == 0 && func_ov002_021c84e0(player, slot) >= 4;
                                break;
                            case 0x197b:
                                valid = func_ov002_021c1e20(player, slot, player != side) == 0 && func_ov002_021c84e0(player, slot) <= 3;
                                break;
                            case 0x1704:
                                valid = func_ov002_021c1e20(player, slot, player != side) == 0 && player != side && func_ov002_021c8940(player, slot) == 10;
                                break;
                            }
                            if (valid) { best = value; chosen[player][slot] = id; }
                        }
                    }
                }
            }
        }
    }
    for (kind = 0; kind < 5; kind++) {
        if (maxima.v[kind][0] >= 0 || maxima.v[kind][1] >= 0) {
            n = 0;
            for (side = 0; side < 2; side++) {
                player = data_ov002_022d016c.player ^ side;
                for (slot = 0; slot <= 4; slot++) {
                    if (data_ov002_022cf16c[player & 1].cards[slot].card.id != 0 && data_ov002_022cf16c[player & 1].cards[slot].present != 0 && data_ov002_022be170[kind] == chosen[player][slot]) {
                        valid = 0;
                        switch (data_ov002_022be170[kind]) {
                        case 0x10ef: case 0x17a6: valid = data_ov002_022cf16c[player & 1].cards[slot].active == 0; break;
                        case 0x1704: case 0x15fb: case 0x197b: valid = data_ov002_022cf16c[player & 1].cards[slot].active; break;
                        }
                        if (valid) {
                            if (n++ == 0) func_ov002_021df680(-1, data_ov002_022be170[kind]);
                            func_ov002_021e2bd4();
                            func_ov002_021e2c5c(func_ov002_021d6870(player, slot, 0, 0, data_ov002_022be170[kind], maxima.v[kind][1-player] >= 0));
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}

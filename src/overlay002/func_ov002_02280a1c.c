typedef unsigned short u16;
struct Slot { unsigned id:13; unsigned rest:19; int pad4; u16 flag; u16 padA; int padC; int pad10; };
struct Player { char pad[48]; struct Slot cards[5]; char tail[2004]; };
struct Info { int pad[5]; int atk; int def; int rest[4]; };
extern struct Player data_ov002_022cf16c[];
extern void func_ov002_0227b090(int player, int slot, struct Info *info);

static inline int max(int a, int b) {
    return a > b ? a : b;
}

void func_ov002_02280a1c(int player, int *out1, int *out2, int flag) {
    struct Info info;
    int i;

    *out1 = *out2 = 0;
    for (i = 0; i < 5; i++) {
        if (data_ov002_022cf16c[player & 1].cards[i].id && (data_ov002_022cf16c[player & 1].cards[i].flag || !flag)) {
            func_ov002_0227b090(player, i, &info);
            *out1 = max(*out1, info.atk);
            *out2 = max(*out2, info.def);
        }
    }
}

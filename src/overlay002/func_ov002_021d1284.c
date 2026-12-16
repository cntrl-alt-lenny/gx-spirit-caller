typedef struct Card {
    unsigned id:13;
    unsigned side:1;
    unsigned other:6;
    unsigned b20:1;
    unsigned rest:11;
} Card;

typedef struct Slot {
    unsigned f0;
    unsigned pad[4];
} Slot;

typedef struct Player {
    char pad0[0x14];
    unsigned cntA;
    unsigned pad18;
    unsigned cntB;
    char pad20[0x20];
    Slot slots[12];
    char pad130[0x2e8];
    Card wa[110];
    Card wb[100];
    char padEnd[0x108];
} Player;

typedef struct Duel {
    char pad[0xd0];
    unsigned fd0;
} Duel;

typedef struct Misc {
    unsigned short flags;
    char pad[0x80a];
    int f80c;
} Misc;

extern Misc data_ov002_022ce950;
extern Player data_ov002_022cf16c[];
extern Duel data_ov002_022d016c;
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern void func_ov002_021b27f8(void);

void func_ov002_021d1284(void) {
    int p;
    int i;

    func_ov002_0229ade0(0x48, (data_ov002_022ce950.flags & 0x8000) ? 1 : 0, 0, 0);
    for (p = 0; p < 2; p++) {
        for (i = 0; i <= 11; i++) {
            data_ov002_022cf16c[p & 1].slots[i].f0 = (unsigned short)data_ov002_022cf16c[p & 1].slots[i].f0;
        }
    }
    data_ov002_022d016c.fd0 = (unsigned short)data_ov002_022d016c.fd0;
    for (p = 0; p < 2; p++) {
        for (i = 0; i < data_ov002_022cf16c[p & 1].cntA; i++) {
            data_ov002_022cf16c[p & 1].wa[i].b20 = 1;
        }
        for (i = 0; i < data_ov002_022cf16c[p & 1].cntB; i++) {
            data_ov002_022cf16c[p & 1].wb[i].b20 = 1;
        }
    }
    func_ov002_021b27f8();
    data_ov002_022ce950.f80c = 0;
}

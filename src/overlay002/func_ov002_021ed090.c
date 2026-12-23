typedef struct {
    unsigned short id;
    unsigned short flag : 1;
    unsigned short rest : 15;
} Self;

typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
    char pad[0x10];
} Slot;

typedef struct {
    char pad0[0x30];
    Slot slots[11];
    char pad[0x868 - 0x30 - 11 * 0x14];
} Player;

extern Player data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1a2[];

int func_ov002_021ed090(Self *self, int a1, int a2) {
    unsigned int cnt = data_ov002_022cf16c[a1 & 1].slots[a2].id;

    if (a1 != 1 - self->flag) {
        return 0;
    }
    if (a2 >= 5) {
        return 0;
    }
    if (cnt == 0) {
        return 0;
    }
    if (*(unsigned short *)(data_ov002_022cf1a4 + (a1 & 1) * 0x868 + a2 * 0x14) != 0) {
        return 0;
    }
    return *(unsigned short *)(data_ov002_022cf1a2 + (a1 & 1) * 0x868 + a2 * 0x14) != 0;
}

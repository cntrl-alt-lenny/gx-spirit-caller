typedef unsigned short u16;

struct Self {
    u16 f0;
    u16 b0 : 1;
};

struct Entry {
    unsigned int id : 13;
    unsigned int rest : 19;
    char pad[16];
};
struct Player {
    char pad[0x30];
    struct Entry cards[5];
    char tail[0x868 - 0x30 - 100];
};
struct Half {
    u16 v;
    char pad[18];
};
struct HalfPlayer {
    struct Half s[5];
    char tail[0x868 - 100];
};

extern struct Player data_ov002_022cf16c[];
extern struct HalfPlayer data_ov002_022cf1a2[];
extern struct HalfPlayer data_ov002_022cf1a4[];

int func_ov002_021ee668(struct Self *self, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (data_ov002_022cf16c[player & 1].cards[idx].id == 0) {
        return 0;
    }
    if (player == self->b0) {
        return 0;
    }
    if (data_ov002_022cf1a4[player & 1].s[idx].v == 0) {
        return 0;
    }
    return data_ov002_022cf1a2[player & 1].s[idx].v == 0;
}

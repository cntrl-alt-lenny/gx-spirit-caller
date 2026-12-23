typedef unsigned short u16;

struct Event {
    u16 id;
    u16 player : 1;
    u16 idx : 5;
    u16 rest : 10;
    u16 pad : 6;
    u16 value : 9;
    u16 pad3 : 1;
};

struct Word {
    unsigned int id : 13;
    unsigned int half : 1;
    unsigned int pad : 8;
    unsigned int level : 8;
    unsigned int pad2 : 2;
};

struct Entry {
    struct Word info;
    char pad[16];
};

struct Player {
    char pad[0x30];
    struct Entry cards[5 + 6];
    char tail[0x868 - 0x30 - 11 * 0x14];
};

struct Slot {
    u16 value;
    char pad[18];
};

struct Side {
    struct Slot slots[11];
    char tail[0x868 - 11 * 0x14];
};

extern struct Player data_ov002_022cf16c[];
extern struct Side data_ov002_022cf1a4[];
extern int func_ov002_0222196c(void *self, struct Event *event);

int func_ov002_02221e3c(struct Event *self, struct Event *event) {
    int player = self->player;
    int idx = self->idx;
    struct Word *w = &data_ov002_022cf16c[player & 1].cards[idx].info;

    if (self->value != w->level * 2 + w->half) {
        return 0;
    }
    if (data_ov002_022cf1a4[player & 1].slots[idx].value == 0) {
        return 0;
    }
    return func_ov002_0222196c(self, event);
}

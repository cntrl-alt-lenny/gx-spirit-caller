typedef unsigned short u16;

struct Self {
    u16 f0;
    u16 side:1;
    u16 slot:5;
    u16 pad:6;
    u16 mode:2;
    u16 rest:2;
    u16 pad4:6;
    u16 key:9;
    u16 rest4:1;
};

struct Row {
    unsigned id:13;
    unsigned bit13:1;
    unsigned pad:8;
    unsigned fieldA:8;
    unsigned rest:2;
};

struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];

/* Like func_ov002_02237c48, this caller forwards r1. The callee ignores it. */
extern int func_ov002_02237c70(struct Self *self, int arg);
extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_RemoveSlotsFromPlay(int a, int b, int c);
extern unsigned int func_ov002_021b4538(unsigned int x);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

int func_ov002_0222e4f4(struct Self *self, int arg) {
    if (self->mode == 1)
        return func_ov002_02237c70(self, arg);

    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.count = func_ov002_021b4538(
            Ov002_RemoveSlotsFromPlay((int)self, Ov002_GetFittingSlots(self), 2));
        return 0x7f;
    case 0x7f: {
        char *base = data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x30;
        struct Row *row = (struct Row *)(base + self->slot * 20);

        if (self->key != row->fieldA * 2 + row->bit13)
            return 0;
        if (*(u16 *)(data_ov002_022cf0c4 + (self->side & 1) * 0x868 + self->slot * 20) == 0)
            return 0;
        Ov002_QueueAddSlotEffect(self->side, self->slot, self->f0, 3,
                            (u16)(data_ov002_022ce1a8.count * 300));
        return 0;
    }
    }
    return 0;
}

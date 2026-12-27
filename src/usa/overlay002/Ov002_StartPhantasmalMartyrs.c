struct F021fae7c_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short kind   : 6;
    unsigned short rest   : 4;
};
struct F021fae7c_Self {
    unsigned short f0;
    struct F021fae7c_F2 f2;
};
struct F021fae7c_State {
    char pad[0x5b4];
    int step;
};

extern struct F021fae7c_State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];

extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);

int Ov002_StartPhantasmalMartyrs(struct F021fae7c_Self *self) {
    unsigned int idx;
    unsigned int off;
    if (self->f2.kind == 0x23) {
        return 1;
    }
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        idx = self->f2.bit0;
        off = (idx & 1) * 0x868;
        if (*(int *)(data_ov002_022cf098 + off) != 0) {
            Ov002_SendHandCardToGrave(idx, data_ov002_022cf08c + off + 0x120, 0);
            return 0;
        }
        func_ov002_021e2b6c();
        data_ov002_022ce1a8.step++;
        return 0;
    }
    return 1;
}

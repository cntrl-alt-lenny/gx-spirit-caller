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

extern struct F021fae7c_State gOv002_Chain;
extern char gOv002_Duel[];
extern char gOv002_HandCounts[];

extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_StartPhantasmalMartyrs(struct F021fae7c_Self *self) {
    unsigned int idx;
    unsigned int off;
    if (self->f2.kind == 0x23) {
        return 1;
    }
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_BeginEventGroup();
        gOv002_Chain.step++;
        return 0;
    case 1:
        idx = self->f2.bit0;
        off = (idx & 1) * 0x868;
        if (*(int *)(gOv002_HandCounts + off) != 0) {
            Ov002_SendHandCardToGrave(idx, gOv002_Duel + off + 0x120, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        gOv002_Chain.step++;
        return 0;
    }
    return 1;
}

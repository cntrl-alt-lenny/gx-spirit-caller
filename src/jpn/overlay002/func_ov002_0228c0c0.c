typedef struct Record {
    unsigned int cardId;
    int (*handler)(void *, void *);
} Record;
struct State {
    unsigned char pad[0x5d4];
    int active;
    unsigned char pad2[4];
    unsigned char mode;
};
extern void *data_ov002_022cd444;
extern struct State data_ov002_022ce1a8;
extern unsigned short data_ov002_022c852e[];
extern unsigned short data_ov002_022c8500[];
extern const Record data_ov002_022c8890[];
extern int func_ov002_02288990(void *, void *);
extern int func_ov002_02289cec(void *, void *);
extern int func_ov002_0228bbc0(void *, const Record *, void *);
extern int func_ov002_02297bf8(void *thing);

int func_ov002_0228c0c0(void *player, void *arg1) {
    Record rec;
    unsigned int i;
    const Record *p;
    data_ov002_022cd444 = player;
    if (data_ov002_022ce1a8.active != 0) {
        switch (data_ov002_022ce1a8.mode) {
        case 0x12:
        case 0x13:
            rec.handler = func_ov002_02288990;
            for (i = 0; i < 0x3d; i++) {
                rec.cardId = data_ov002_022c852e[i];
                if (func_ov002_0228bbc0(player, &rec, arg1)) return 1;
            }
            break;
        case 0x14:
            rec.handler = func_ov002_02289cec;
            for (i = 0; i < 0x17; i++) {
                rec.cardId = data_ov002_022c8500[i];
                if (func_ov002_0228bbc0(player, &rec, arg1)) return 1;
            }
            break;
        }
    }
    p = data_ov002_022c8890;
    for (i = 0; i < 0xca; i++, p++) {
        if (func_ov002_0228bbc0(player, p, arg1)) return 1;
    }
    if (arg1 == 0) {
        if (func_ov002_02297bf8(player)) return 1;
    }
    return 0;
}

typedef struct {
    char _pad0[4];
    unsigned short _pad_bits : 2;
    unsigned short flag : 1;
} S_t;

extern char data_ov002_022cf0c2[];

extern int Ov002_IsTargetStillThere(S_t *self, int idx, int *out);
extern int Ov002_TryChangePosition(S_t *self, int player, int idx, int b2, int b3);

int Ov002_ResolveBlockAttack(S_t *a) {
    int val;

    if (a->flag) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(a, 0, &val)) {
        int byte0 = val & 0xff;
        int bit0 = byte0 & 1;
        int byte1 = ((int)(unsigned short)val >> 8) & 0xff;
        int row = bit0 * 0x868;
        unsigned short cell = *(unsigned short *)(data_ov002_022cf0c2 + row + byte1 * 20);
        if (cell == 0) {
            Ov002_TryChangePosition(a, byte0, byte1, 0, 0);
        }
    }
    return 0;
}

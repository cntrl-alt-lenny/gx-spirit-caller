typedef struct {
    char pad_00[0x4];
    unsigned char timers[4];
} Ov004State_02293bd4;

extern Ov004State_02293bd4 *data_ov004_02293bd4;

extern void func_ov004_021f1728(void);

void func_ov004_021f0378(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (data_ov004_02293bd4->timers[i] != 0) {
            data_ov004_02293bd4->timers[i]--;
            if (data_ov004_02293bd4->timers[i] == 0) {
                func_ov004_021f1728();
            }
        }
    }
}

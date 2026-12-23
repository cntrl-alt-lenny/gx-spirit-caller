typedef struct { int values[20]; } AnimationTable;
extern const AnimationTable data_ov008_021b22bc;
extern int *data_ov008_021b25ec;
extern int func_0208e0e4(void);

void func_ov008_021b1be4(int enabled) {
    AnimationTable table = data_ov008_021b22bc;
    int selected;
    unsigned short *dst;
    int row, col;

    selected = table.values[(unsigned int)(data_ov008_021b25ec[9] / 4) % 20];
    dst = (unsigned short *)(func_0208e0e4() + 0x4f6);
    if (enabled == 0 || selected < 0) {
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 5; col++) {
                *dst++ = 0;
            }
            dst += 27;
        }
    } else {
        enabled = selected * 15 + 0x290;
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 5; col++) {
                *dst++ = enabled++ | 0x4000;
            }
            dst += 27;
        }
    }
}




/* func_02011778: 2-bound check (0, 99) + table lookup stride 4. */

typedef struct {
    unsigned short field0;
    unsigned short field1;
} Record020b4bd4;

extern const Record020b4bd4 data_020b4ae0[];

unsigned int func_02011778(int i) {
    if (i == 0) return 0;
    if (i >= 0x63) return 0;
    return data_020b4ae0[i - 1].field0;
}

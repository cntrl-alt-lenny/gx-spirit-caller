extern char data_ov008_021b2660[];
typedef struct { unsigned short first; char pad[166]; unsigned short count; } State;
extern State data_ov008_021b2cc4;
extern int func_ov008_021aecd8(int thr);
extern int func_ov008_021aed30(int thr);
extern void func_ov008_021aeeb0(int row, int slot);
extern void func_ov008_021aef84(int index, int slot);
void func_ov008_021af214(void) {
    unsigned short start, slot;
    int count, i, n, bit, row;
    if (data_ov008_021b2cc4.first == 0) {

        for (i = 0; i < 4; i++) {

            func_ov008_021aeeb0(func_ov008_021aecd8(i), i);
            bit = func_ov008_021aed30(i);
            row = func_ov008_021aecd8(i);
            if (((unsigned int *)(data_ov008_021b2660 + row * 52 + 60))[func_ov008_021aed30(i) / 32] & (1 << (bit % 32))) {
                func_ov008_021aef84(i, i);
            }
        }
    } else {
        start = data_ov008_021b2cc4.first - 1;
        n = data_ov008_021b2cc4.count - start;



        if (n > 5) n = 5;
        count = (unsigned short)n;
        i = 0;
        while (i < count) {
            slot = start % 5;

            func_ov008_021aeeb0(func_ov008_021aecd8(start), slot);
            bit = func_ov008_021aed30(start);
            row = func_ov008_021aecd8(start);
            if (((unsigned int *)(data_ov008_021b2660 + row * 52 + 60))[func_ov008_021aed30(start) / 32] & (1 << (bit % 32))) {
                func_ov008_021aef84(start, slot);
            }
            start++;
            i++;
        }
    }
}







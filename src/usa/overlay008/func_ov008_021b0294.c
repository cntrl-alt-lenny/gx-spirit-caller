typedef struct {
    unsigned short first, selected, active;
    char pad[0xa2];
    unsigned short count;
} State;
extern State data_ov008_021b2cc4;
extern unsigned int data_ov008_021b269c[][13];
extern void func_ov008_021abf8c(int x, int *out, int a2);
extern int func_ov008_021aecd8(int thr);
extern int func_ov008_021aed30(int thr);
extern void func_ov008_021af030(int count, int direction);
extern void func_ov008_021af214(void);
void func_ov008_021b0294(int x) {
    int pos = data_ov008_021b2cc4.first;
    int old, delta;
    int bit, row, word;
    func_ov008_021abf8c(x, &pos, data_ov008_021b2cc4.count - 3);
    if (pos == data_ov008_021b2cc4.first) return;
    old = data_ov008_021b2cc4.first;
    data_ov008_021b2cc4.first = pos;
    pos = old;
    delta = data_ov008_021b2cc4.first - pos;
    if ((delta >= 0 ? delta : -delta) >= 5) {
        func_ov008_021af214();
    } else if (data_ov008_021b2cc4.first > pos) {
        func_ov008_021af030(delta, 1);
    } else {
        func_ov008_021af030(pos - data_ov008_021b2cc4.first, 0);
    }
    bit = func_ov008_021aed30(data_ov008_021b2cc4.first + data_ov008_021b2cc4.selected);
    row = func_ov008_021aecd8(data_ov008_021b2cc4.first + data_ov008_021b2cc4.selected);
    word = func_ov008_021aed30(data_ov008_021b2cc4.first + data_ov008_021b2cc4.selected);
    if ((data_ov008_021b269c[row][word / 32] & (1 << (bit % 32))) == 0)
        data_ov008_021b2cc4.active = 0;
}


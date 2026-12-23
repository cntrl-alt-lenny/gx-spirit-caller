extern unsigned int func_ov008_021aa3c0(unsigned int x);
typedef struct {
    char pad0[8];
    unsigned short count;
    char pad1[6];
    unsigned int a;
    unsigned int b;
    char pad2[28];
} Item;
typedef struct { char pad[6]; unsigned short lo : 8; unsigned short hi : 8; } Selection;
typedef struct { char pad[12]; unsigned int a; unsigned int b; } Special;
extern Item data_ov008_021b2670[];
extern Selection data_ov008_021b2ca0;
extern Special data_ov008_021b2ca8;
int func_ov008_021ad8e8(void) {
    int i;
    int sum = 0;
    int n;
    Item *p = data_ov008_021b2670;
    int a, b;
    for (i = 0; i < 26; i++, p++) {
        n = p->count;
        if (i == data_ov008_021b2ca0.lo) {
            a = func_ov008_021aa3c0(data_ov008_021b2ca8.a);
            b = func_ov008_021aa3c0(data_ov008_021b2ca8.b);
        } else {
            a = func_ov008_021aa3c0(p->a);
            b = func_ov008_021aa3c0(p->b);
        }
        a += b;
        sum += a * n;
    }
    return sum;
}





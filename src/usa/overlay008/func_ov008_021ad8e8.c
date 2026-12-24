extern unsigned int Ov008_CountBits(unsigned int x);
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
extern Selection gOv008_PackList;
extern Special gOv008_CopiesPage;
int Ov008_GetTotalPrice(void) {
    int i;
    int sum = 0;
    int n;
    Item *p = data_ov008_021b2670;
    int a, b;
    for (i = 0; i < 26; i++, p++) {
        n = p->count;
        if (i == gOv008_PackList.lo) {
            a = Ov008_CountBits(gOv008_CopiesPage.a);
            b = Ov008_CountBits(gOv008_CopiesPage.b);
        } else {
            a = Ov008_CountBits(p->a);
            b = Ov008_CountBits(p->b);
        }
        a += b;
        sum += a * n;
    }
    return sum;
}





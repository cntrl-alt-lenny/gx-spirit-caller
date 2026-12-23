typedef unsigned char u8;

typedef struct {
    u8 v[4];
} Table;

typedef struct {
    void *background;
    void *slotSprites[3];
} ConnectionMenu;

extern const Table data_ov004_022096f4;
extern const Table data_ov004_022096f8;
extern u8 data_ov004_02293bf0;
extern ConnectionMenu *data_ov004_02293bf4;
extern void func_ov004_021f7178(void *a, int b, int c);
extern u8 func_ov004_021f86a8(int a);
extern void func_ov004_021fe330(void *, int, int, int);

void func_ov004_021f42b4(void)
{
    Table a = data_ov004_022096f4;
    Table b = data_ov004_022096f8;
    int n;

    if (data_ov004_02293bf0 > 3) {
        return;
    }
    func_ov004_021f7178(data_ov004_02293bf4->background, a.v[data_ov004_02293bf0], a.v[data_ov004_02293bf0]);
    if (data_ov004_02293bf0 == 3) {
        return;
    }
    n = func_ov004_021f86a8(data_ov004_02293bf0);
    if (n > 2) {
        n = 3;
    }
    func_ov004_021fe330(data_ov004_02293bf4->slotSprites[data_ov004_02293bf0], -1, 0, b.v[n]);
}

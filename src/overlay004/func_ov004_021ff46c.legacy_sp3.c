typedef struct {
    unsigned char _pad00[0x0c];
} Item;

typedef struct {
    Item items[2];             /* 0x000 */
    unsigned char _pad18[0x788 - 0x18];
    void *unk788;              /* 0x788 */
    int unk78c[2];             /* 0x78c */
    unsigned char _pad794[0x798 - 0x794];
} Work;

extern Work *data_ov004_02293c84;
extern char *data_ov004_0220b4d8[];
extern void *func_ov004_021ff9a0(int size, int align);
extern void *func_ov004_021fe9f0(int count, void *buf, int size);
extern int func_ov004_021fdd74(char *name, int *size, int align);
extern void func_0208016c(Item *p, int arg1);

void func_ov004_021ff46c(void) {
    Work *work;
    int i;

    work = (Work *)func_ov004_021ff9a0(0x798, 4);
    data_ov004_02293c84 = work;
    data_ov004_02293c84->unk788 = func_ov004_021fe9f0(0x20, (char *)work + 0x18, 0x38);
    for (i = 0; i < 2; i++) {
        data_ov004_02293c84->unk78c[i] = func_ov004_021fdd74(data_ov004_0220b4d8[i], 0, 4);
        func_0208016c(&data_ov004_02293c84->items[i], data_ov004_02293c84->unk78c[i]);
    }
}

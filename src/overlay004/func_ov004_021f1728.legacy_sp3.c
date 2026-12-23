typedef unsigned short u16;

typedef struct {
    char pad0[0x8];
    u16 *map;
    char padC[0x8];
    void *window;
} Ov004Screen;

extern u16 data_ov004_02293bd0;
extern Ov004Screen *data_ov004_02293bd4;
extern u16 data_ov004_0220964c[];

extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021f0e64(void);
extern void func_ov004_021f1438(int item, int row);
extern void func_ov004_021f158c(int item, int row);
extern void func_ov004_021f7214(u16 *src, int offset, int width, int height);
extern void func_ov004_021f726c(void);
extern void func_ov004_021fedac(void *obj);
extern void func_ov004_021fee74(void *obj, int arg);

void func_ov004_021f1728(void)
{
    int first = func_0208bde0(data_ov004_02293bd0, 0x1d);
    int index;
    int i;

    func_ov004_021fee74(data_ov004_02293bd4->window, 0);
    for (index = first, i = 0; i < 5; i++, index++) {
        func_ov004_021f158c(index, i);
    }
    func_ov004_021f7214(data_ov004_02293bd4->map + data_ov004_0220964c[first], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++) {
        func_ov004_021f1438(first, i);
        first++;
    }
    func_ov004_021f726c();
    func_ov004_021fedac(data_ov004_02293bd4->window);
    func_ov004_021f0e64();
}

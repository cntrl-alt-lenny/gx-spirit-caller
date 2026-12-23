typedef unsigned short u16;

typedef struct BgText BgText;

extern void *data_ov004_02293b5c;
extern u16 data_ov004_02208fb8[];
extern u16 data_ov004_02208fd8[][2];
extern u16 data_ov004_02208fda[][2];

extern BgText *func_ov004_021ff18c(int engine, int font);
extern int func_ov004_021e7f04(void *table, int index);
extern int func_ov004_021e3924(void);
extern unsigned char func_ov004_021e78d0(void);
extern void func_ov004_021fee8c(BgText *text, int x, int y, int w, int h, int color, int flags, int str);
extern void func_ov004_021fefd0(BgText *text, int x, int y, int color, int flags, int str);
extern void func_ov004_021fedac(BgText *text);

void func_ov004_021e3944(int a, int b) {
    BgText *text = func_ov004_021ff18c(0, 0);
    int str = func_ov004_021e7f04(data_ov004_02293b5c, b);

    func_ov004_021fee8c(text, data_ov004_02208fb8[0], data_ov004_02208fb8[1], data_ov004_02208fb8[2],
                        data_ov004_02208fb8[3], 2, func_ov004_021e3924(), str);
    func_ov004_021fefd0(text, data_ov004_02208fd8[func_ov004_021e78d0()][0],
                        data_ov004_02208fda[func_ov004_021e78d0()][0], 2, 0x209, a);
    func_ov004_021fedac(text);
}

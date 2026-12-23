typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short width;
    unsigned short height;
} Ov004Rect;

extern Ov004Rect data_ov004_02208fb0;
extern void *data_ov004_02293b5c;
extern void *func_ov004_021ff18c(int a0, int a1);
extern int func_ov004_021e7f04(void *table, int index);
extern int func_ov004_021e3924(void);
extern void func_ov004_021fee8c(void *self, int a1, int a2, int a3, int a4, int a5, int flags, int x0);
extern void func_ov004_021fedac(void *arg);

void func_ov004_021e3a0c(int index) {
    void *window;
    int text;

    window = func_ov004_021ff18c(0, 0);
    text = func_ov004_021e7f04(data_ov004_02293b5c, index);
    func_ov004_021fee8c(window, data_ov004_02208fb0.x, data_ov004_02208fb0.y,
                        data_ov004_02208fb0.width, data_ov004_02208fb0.height,
                        2, func_ov004_021e3924(), text);
    func_ov004_021fedac(window);
}

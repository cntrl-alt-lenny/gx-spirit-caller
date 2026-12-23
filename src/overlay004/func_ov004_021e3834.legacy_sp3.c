typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;

extern u8 data_ov004_02293acc;
extern char data_ov004_0220a40c[];
extern void *data_ov004_02293b5c;
extern Rect data_ov004_02208fa0;

extern void func_0208fc60(void);
extern void func_ov004_021e3b10(void *path, void (*copy)(void));
extern void *func_ov004_021ff18c(int screen, int index);
extern int func_ov004_021e7ec8(void *table, int id, int pos, int value);
extern int func_ov004_021e3924(void);
extern void func_ov004_021fee8c(void *win, int x, int y, int w, int h, int a, int b, int c);
extern void func_ov004_021fedac(void *win);

int func_ov004_021e3834(int id, int pos, int value)
{
    void *win;
    int text;

    if (data_ov004_02293acc != 0) {
        return 0;
    }
    func_ov004_021e3b10(data_ov004_0220a40c, func_0208fc60);
    *(volatile int *)0x04001010 = 0x01920000;
    win = func_ov004_021ff18c(1, 0);
    text = func_ov004_021e7ec8(data_ov004_02293b5c, id, pos, value);
    func_ov004_021fee8c(win, data_ov004_02208fa0.x, data_ov004_02208fa0.y, data_ov004_02208fa0.w,
                        data_ov004_02208fa0.h, 2, func_ov004_021e3924(), text);
    func_ov004_021fedac(win);
    data_ov004_02293acc = 1;
    return 1;
}

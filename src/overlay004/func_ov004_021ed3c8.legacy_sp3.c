typedef struct {
    unsigned char pad[0x54];
    unsigned char mode;
} State_021ed3c8;

extern State_021ed3c8 *data_ov004_02293bb4;
extern int func_ov004_021fed24(int screen);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e36c4(void);
extern int func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*task)(void));
extern void func_ov004_021ed1a4(void);

void func_ov004_021ed3c8(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293bb4->mode != 0) {
        func_ov004_021e36c4();
    } else {
        func_ov004_021e3620();
    }
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x1d, 8);
    func_ov004_021e7958(func_ov004_021ed1a4);
}

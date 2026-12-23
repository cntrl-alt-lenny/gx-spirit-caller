typedef struct {
    unsigned short pad[2];
    unsigned short value : 8;
    unsigned short upper : 8;
} State;
extern State data_ov008_021b2ca0;
extern char data_02103fcc[];
extern char data_ov008_021b2660[];
extern unsigned short data_ov008_021b2b60[];
extern void func_ov008_021ab3a4(int x, int y, int row, int col, int cell, int scale, int priority, int mode);
extern void func_ov008_021ac710(void);
extern void func_ov008_021abbfc(void);
extern void func_ov008_021ac934(int value, int max);
extern void func_ov008_021ac4b0(int a0);
void func_ov008_021aca9c(void) {
    int blink = (*(int *)(data_02103fcc + 0x38) >> 4) & 1;
    func_ov008_021ac710();
    if (data_ov008_021b2ca0.value) {
        func_ov008_021ab3a4(1 - blink, 62, 0, 0, 31, 2, 1024, 0);
    }
    if (data_ov008_021b2b60[45] > 6 && data_ov008_021b2b60[45] - 6 > data_ov008_021b2ca0.value) {
        func_ov008_021ab3a4(blink + 239, 62, 0, 0, 32, 2, 1024, 0);
    }
    func_ov008_021ab3a4(46, 164, 0, 0, (*(unsigned int *)(data_ov008_021b2660 + 0x634) & 4) ? 3 : 2, 2, 1024, 0);
    func_ov008_021ab3a4(74, 164, 0, 0, (*(unsigned int *)(data_ov008_021b2660 + 0x634) & 8) ? 5 : 4, 2, 1024, 0);
    func_ov008_021ac934(data_ov008_021b2ca0.value, data_ov008_021b2b60[45] - 6);
    func_ov008_021ac4b0(data_ov008_021b2ca0.upper);
    func_ov008_021abbfc();
}

extern void func_ov004_021f8b84(void);
/* no parameter list: the definition takes a pointer, but 7 is passed here */
extern int func_ov004_021f8be8();
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021ec230(void);
extern unsigned char data_ov004_02293b9c;

void func_ov004_021ebfb4(void) {
    func_ov004_021f8b84();
    func_ov004_021f8be8(7);
    data_ov004_02293b9c = 0;
    func_ov004_021e7958(func_ov004_021ec230);
}

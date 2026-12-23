/* func_02073fdc: tear down: run func_0207404c, release the two lock objects
 * and clear the three state words. */
extern char data_0219efd8[];
extern char data_0219f098[];
extern int data_0219ee40;
extern int data_0219ee44;
extern volatile unsigned int data_0219ee48;
extern void func_0207404c(void);
extern void func_02091a0c(void *p);
extern void func_02091a74(void *p);
extern void func_020743b0(int a);

void func_02073fdc(void) {
    func_0207404c();
    func_02091a0c(data_0219efd8);
    func_02091a74(data_0219f098);
    data_0219ee40 = 0;
    func_020743b0(0);
    data_0219ee44 = 0;
    data_0219ee48 = 0;
}

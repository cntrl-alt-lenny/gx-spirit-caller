/* The original passes data pointers to five callees whose current C definitions take no arguments. */
extern int func_ov006_021caf94(int *arr);
extern int func_ov006_021cab24(void *p);
extern int func_ov006_021c9de8(void *p);
extern int func_ov006_021c7470(void *p);
extern int func_ov006_021c6884(void *p);
extern int func_ov006_021c1490(void *p);
extern int func_ov006_021b9f90(void *selfv);
extern int func_ov006_021b30d0(void);
extern int data_ov006_0225c3bc[];
extern int data_ov006_0225e018[];
extern char data_ov006_0225dfe0[];
extern char data_ov006_0225df48[];
extern char data_ov006_0225de1c[];
extern char data_ov006_0225dd50[];
extern char data_ov006_0225ca3c[];
extern int data_ov006_0224f090[];
int func_ov006_021b3218(void) {
    int mode = data_ov006_0225c3bc[17];
    func_ov006_021caf94(data_ov006_0225e018);
    func_ov006_021cab24(data_ov006_0225dfe0);
    func_ov006_021c9de8(data_ov006_0225df48);
    func_ov006_021c7470(data_ov006_0225de1c);
    func_ov006_021c6884(data_ov006_0225dd50);
    func_ov006_021c1490(data_ov006_0225ca3c);
    func_ov006_021b9f90(data_ov006_0225c3bc);
    func_ov006_021b30d0();
    if (!(mode == 0 || (mode != 2 && mode != 3))) {
        data_ov006_0224f090[3] = 0;
        data_ov006_0224f090[0] = 1;
    } else {
        data_ov006_0224f090[3] = 1;
        data_ov006_0224f090[0] = 1;
    }
    return 1;
}


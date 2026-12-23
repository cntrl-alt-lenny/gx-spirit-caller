extern int func_ov006_021c6b20(void *);
extern int func_ov006_021c4fb8(void *);
extern int func_ov006_021b51d0(void);
extern int data_ov006_0225db14[];
extern char data_ov006_0225dd94[];
extern int data_ov006_0224f210[];
int func_ov006_021b52d4(void) {
    int state = data_ov006_0225db14[17];
    int value = data_ov006_0225db14[18];
    func_ov006_021c6b20(data_ov006_0225dd94);
    func_ov006_021c4fb8(data_ov006_0225db14);
    func_ov006_021b51d0();
    switch (state) {
    case 1:
        data_ov006_0224f210[4] = value;
        data_ov006_0224f210[0] = 5;
        break;
    case 0:
    default:
        data_ov006_0224f210[0] = 1;
        break;
    }
    return 1;
}



extern int func_ov006_021c9de8(void *);
extern int func_ov006_021c18d8(void *);
extern int func_ov006_021b44f8(void);
extern unsigned int data_ov006_0225ca98[];
extern char data_ov006_0225df48[];
extern int data_ov006_0224f170[];
int func_ov006_021b45fc(void) {
    unsigned int state = data_ov006_0225ca98[20];
    unsigned int value = data_ov006_0225ca98[21];
    func_ov006_021c9de8(data_ov006_0225df48);
    func_ov006_021c18d8(data_ov006_0225ca98);
    func_ov006_021b44f8();
    switch (state) {
    case 3:
        data_ov006_0224f170[5] = (unsigned short)(value >> 16);
        data_ov006_0224f170[6] = (unsigned short)value;
        data_ov006_0224f170[0] = 5;
        break;
    case 4:
        data_ov006_0224f170[5] = (unsigned short)(value >> 16);
        data_ov006_0224f170[6] = (unsigned short)value;
        data_ov006_0224f170[0] = 1;
        break;
    case 5:
        data_ov006_0224f170[5] = -1;
        data_ov006_0224f170[6] = -1;
        data_ov006_0224f170[0] = 1;
        break;
    case 0:
    case 1:
    case 2:
    default:
        data_ov006_0224f170[0] = 1;
        break;
    }
    return 1;
}


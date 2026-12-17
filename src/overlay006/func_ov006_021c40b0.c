typedef unsigned int u32;
typedef enum { FIRST, SECOND } Selection;
/* Copy32's assembly definition omits its three arguments. */
extern void Copy32(const void *src, void *dst, int size);
extern int func_ov006_021b5fe4(char *base);
extern int func_ov006_021b79ac(void *p, int slot);
extern int func_ov006_021b7a20(void *self, int idx);
extern int func_ov006_021b7aa0(char *p, int mode, int slot);
extern int func_ov006_021b7b48(void *p);
extern int func_ov006_021b7b78(void *p);
extern int func_02037208(int a0, int a1, int a2, int a3);
extern int func_ov006_021ca264(void *obj, int a, int b);
extern int func_ov006_021ca3e0(void *obj, int a, int b);
extern int func_ov006_021ca3f0(void *obj, int a, int b);
extern char data_ov006_0224f448[];
extern char data_ov006_0225e068[];
int func_ov006_021c40b0(char *self) {
    int command[3];
    char *base;
    char *obj;
    int *cmd;
    int value;
    int result;
    Selection side;
    int index;
    char *rec;
    cmd = command;
    base = data_ov006_0224f448;
    obj = data_ov006_0225e068;
    index = *(int *)(self + 0x64);
    side = !index ? FIRST : SECOND;
    rec = self + index * 16;
    value = *(int *)(rec + 0xa0) + *(int *)(rec + 0x9c);
    result = 0;
    Copy32(self + 0x7c, cmd, 12);
    *(int *)(self + 0x7c) = 0;
    *(int *)(self + 0x80) = 0;
    *(int *)(self + 0x84) = 0;
    switch(cmd[0]) {
    case 1:
        func_ov006_021b5fe4(base);
        func_ov006_021b7a20(base, value);
        if (*(int *)(self + 0x58) == 6) {
            *(int *)(self + 0x50) = 4;
            *(u32 *)(self + 0x54) = (unsigned short)value | ((u32)(unsigned short)side << 16);
            *(int *)(self + 0x74) = 1;
        }
        result = 1;
        *(int *)(self + 0x78) = 1;
        break;
    case 2:
        func_ov006_021b7aa0(base, side, value);
        result = 1;
        *(int *)(self + 0x74) = 1;
        break;
    case 3:
        func_02037208(0x85, -1, 0, 1);
        func_ov006_021b5fe4(base);
        func_ov006_021b79ac(base, value);
        result = 1;
        *(int *)(self + 0x78) = 1;
        break;
    case 4:
        *(int *)(self + 0x50) = 4;
        *(u32 *)(self + 0x54) = (unsigned short)value | ((u32)(unsigned short)side << 16);
        result = 1;
        *(int *)(self + 0x74) = 1;
        break;
    case 5:
        func_ov006_021b7b48(base);
        result = 1;
        break;
    case 6:
        func_ov006_021b7b78(base);
        result = 1;
        break;
    case 7:
        func_ov006_021ca3e0(obj, 0x322, 9);
        func_ov006_021ca3f0(obj, 2, 10);
        func_ov006_021ca264(obj, cmd[1], cmd[2]);
        break;
    }
    return result;
}

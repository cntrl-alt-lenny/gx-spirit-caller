#include "ov004_wifi.h"

typedef struct {
    u8 mode : 4;
    u8 flags : 4;
    u8 count;
    u16 values[10];
} Input;

typedef struct {
    u8 flag;
    u8 mode;
    u8 type;
    u8 value;
    u16 name[10];
    u16 length;
    u8 pad[0x54 - 0x1a];
} Config;

extern void func_020939a4(u8 *out);
extern void func_020a1e3c(int callback);
extern int func_020a3e34(int arg0, int arg1);
extern int func_020a3f48(u32 address, Input *input, u32 arg2, u32 arg3, u32 arg4);

void func_ov004_021fb790(u32 arg0, u32 arg1) {
    Input input;
    Config config;

    func_020939a4((u8 *)&config);
    input.mode = config.mode;
    input.count = config.length;
    func_02094688(config.name, input.values, config.length << 1);
    input.flags = 0;
    {
        ParentStatus status = {0};
        data_ov004_02293c48->status = status;
    }
    data_ov004_02293c48->commWorkPtr = data_ov004_02293c48->commWork;
    if (func_020a3f48((u32)data_ov004_02293c48->commWorkPtr, &input, arg0, arg1, 2)) {
        func_02093bfc();
    }
    func_020a3e34(0x100, 1);
    func_020a1e3c((int)func_ov004_021fae34);
    func_ov004_021fae20(1);
}

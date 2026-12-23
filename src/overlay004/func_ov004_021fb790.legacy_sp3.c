typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 mode : 4;
    u8 flags : 4;
    u8 count;
    u16 values[10];
} Input;

typedef struct {
    u16 values[7];
} Header;

typedef struct {
    u8 flag;
    u8 mode;
    u8 type;
    u8 value;
    u16 name[10];
    u16 length;
    u8 pad[0x54 - 0x1a];
} Config;

typedef struct {
    Header header;
    u8 pad0[0x1b140 - 0xe];
    u8 *buffer;
} Work;

extern Work *data_ov004_02293c48;
extern void func_020939a4(u8 *out);
extern void func_02093bfc(void);
extern void func_02094688(const void *src, void *dst, u32 size);
extern void func_020a1e3c(int arg);
extern int func_020a3e34(int arg0, int arg1);
extern int func_020a3f48(u32 address, Input *input, u32 arg2, u32 arg3, u32 arg4);
extern void func_ov004_021fae20(u16 value);
extern void func_ov004_021fae34(void);

void func_ov004_021fb790(u32 arg0, u32 arg1) {
    Input input;
    Config config;

    func_020939a4((u8 *)&config);
    input.mode = config.mode;
    input.count = config.length;
    func_02094688(config.name, input.values, config.length << 1);
    input.flags = 0;
    {
        Header header = {0};
        data_ov004_02293c48->header = header;
    }
    data_ov004_02293c48->buffer = (u8 *)data_ov004_02293c48 + 0x10040;
    if (func_020a3f48((u32)data_ov004_02293c48->buffer, &input, arg0, arg1, 2)) {
        func_02093bfc();
    }
    func_020a3e34(0x100, 1);
    func_020a1e3c((int)func_ov004_021fae34);
    func_ov004_021fae20(1);
}

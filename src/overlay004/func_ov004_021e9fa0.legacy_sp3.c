typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Rect;

typedef struct {
    u16 value;
    u16 pad[3];
} Entry;

extern const Rect data_ov004_02209478[];
extern Entry data_ov004_02209490[];
extern Entry data_ov004_02209492[];
extern Entry data_ov004_02209494[];
extern Entry data_ov004_02209496[];
extern u8 data_ov004_02293b6c;

extern int func_ov004_021ffc50(const Rect *rect);
extern void func_ov004_021e3690(int a);
extern void func_ov004_021e3bf8(int a, int b, int c, int d);
extern int func_ov004_021ffd70(int mask);
extern int func_ov004_021ffd4c(int mask);
extern void func_ov004_021e9c78(int a);

void func_ov004_021e9fa0(void)
{
    int i;

    for (i = 0; i < 3U; i++) {
        if (func_ov004_021ffc50(&data_ov004_02209478[i])) {
            func_ov004_021e3690(1);
            data_ov004_02293b6c = i;
            func_ov004_021e3bf8(data_ov004_02209490[data_ov004_02293b6c].value,
                                data_ov004_02209494[data_ov004_02293b6c].value,
                                data_ov004_02209492[data_ov004_02293b6c].value,
                                data_ov004_02209496[data_ov004_02293b6c].value);
            return;
        }
    }
    if (func_ov004_021ffd70(1)) {
        func_ov004_021e3690(1);
    } else if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
    } else if (func_ov004_021ffd4c(0x40)) {
        func_ov004_021e9c78(1);
    } else if (func_ov004_021ffd4c(0x80)) {
        func_ov004_021e9c78(3);
    }
}

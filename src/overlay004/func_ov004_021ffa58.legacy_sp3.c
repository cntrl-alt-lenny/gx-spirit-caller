typedef unsigned char u8;
typedef unsigned short u16;

extern u8 data_ov004_02293c8c;
extern int func_0209aa64(int);

static inline int DetectFold(void)
{
    return (*(u16 *)0x027fffa8 & 0x8000) >> 15;
}

void func_ov004_021ffa58(void)
{
    if (data_ov004_02293c8c) {
        if (DetectFold()) {
            return;
        }
        if (func_0209aa64(1)) {
            data_ov004_02293c8c = 0;
        }
    } else {
        if (!DetectFold()) {
            return;
        }
        if (func_0209aa64(0)) {
            data_ov004_02293c8c = 1;
        }
    }
}

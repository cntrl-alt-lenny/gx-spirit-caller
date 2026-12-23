typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef struct {
    u8 pad[0x74];
    u8 addr[6];
    u16 pad2;
} BootConfig;

typedef struct {
    u8 pad0[0x3c];
    u32 word3c;
    u8 pad1[0x40];
    BootConfig config;
    u8 pad2[0xec];
    u32 words[2];
    u8 pad3[0x1a0];
    u32 word390;
    u16 half394;
    u16 pad4;
    u16 half398;
    u8 pad5[0x10];
    u16 half3aa;
    u16 half3ac;
} SystemWork;

extern volatile u64 data_021a66c8; /* tick counter, advanced by the timer interrupt */
extern unsigned int func_020930a0(void);

void OS_GetLowEntropyData(u32 *out) {
    SystemWork *work = (SystemWork *)0x027ffc00;
    BootConfig *config = (BootConfig *)((u8 *)work + 0x80);
    u8 *addr = config->addr;
    u16 scan = *(u16 *)0x04000006;

    out[0] = func_020930a0() | ((u32)scan << 16);
    out[1] = ((u32)*(u16 *)(addr + 4) << 16) ^ (u32)data_021a66c8;
    out[2] = work->word3c ^ ((u32)(data_021a66c8 >> 32) ^ *(u32 *)addr);
    out[2] ^= *(u32 *)0x04000600;
    out[3] = work->words[0];
    out[4] = work->words[1];
    out[5] = work->word390 ^ ((u32)work->half394 << 16);
    out[6] = ((u32)work->half3aa << 16) | work->half3ac;
    out[7] = *(u16 *)0x04000130 | *(u16 *)0x027fffa8 | ((u32)work->half398 << 16);
}

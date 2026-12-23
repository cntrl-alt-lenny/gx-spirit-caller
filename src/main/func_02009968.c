/* Step entry `player - 1` of a table of timers inside the saved state block. */
typedef unsigned char u8;
typedef unsigned int u32;
struct Timer { u8 state; u8 delay; u8 pad2[0x12]; u32 start; u8 pad18; u8 flag; u8 pad1a[2]; };
struct Save { char pad0[0x157c]; struct Timer timers[26]; };
extern struct Save data_02104f3c;
extern u32 func_02019034(void);
extern void func_02019124(void);
extern u32 func_020097f0(void);
extern void func_02009ab0(int n);

void func_02009968(int player)
{
    int i;
    u32 mask;
    u32 now = func_02019034();
    func_02019124();
    mask = func_020097f0();
    if (player <= 0) return;
    i = player - 1;
    if (!(mask & (1 << i))) return;
    switch (data_02104f3c.timers[i].state) {
    case 0:
        data_02104f3c.timers[i].state = 4;
        data_02104f3c.timers[i].delay = 0x32;
        data_02104f3c.timers[i].start = now;
        func_02009ab0(i + 1);
        if (i >= 4) data_02104f3c.timers[i].flag = 1;
        break;
    case 4:
        data_02104f3c.timers[i].state = 3;
        break;
    case 3:
        if (now - data_02104f3c.timers[i].start >= 0xe) data_02104f3c.timers[i].state = 2;
        if (now - data_02104f3c.timers[i].start >= 0x1c) data_02104f3c.timers[i].state = 1;
        break;
    case 2:
        if (now - data_02104f3c.timers[i].start >= 0x1c) data_02104f3c.timers[i].state = 1;
        break;
    }
}

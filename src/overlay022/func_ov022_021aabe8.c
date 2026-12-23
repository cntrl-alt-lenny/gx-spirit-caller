typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int pad0, pad4, duration, timer; char gap[0x1130]; int width; } State;
/* 021abaa0 is the start of the block of memory that State lies in, 0x48 bytes
 * further on: duration and timer here are the same two words as in State. */
typedef struct { char gap[0x50]; int duration, timer; } Control;
typedef struct { u32 language : 3; } Settings;
typedef struct { short value; short pad[13]; } Count;
typedef struct { short slots[13]; short count; } Record;
extern State data_ov022_021abae8;
extern Control data_ov022_021abaa0;
extern u32 data_02104f4c[];
extern const Count data_ov022_021ab8fe[];   /* the .count of each record */
extern const Record data_ov022_021ab8e4[];
extern const u16 data_ov022_021ab8a8[];
extern void func_0208c940(void);
extern void func_0208c884(u16 *, int);
extern int func_020b3870(int, int);

static inline u32 getLanguage(void) {
    return ((Settings *)&data_02104f4c[1])->language;
}

int func_ov022_021aabe8(void) {
    State *state = &data_ov022_021abae8;
    int blend;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x100;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x100;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 3;
    *(volatile u16 *)0x0400000a = *(volatile u16 *)0x0400000a & ~3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 1;
    *(volatile u16 *)0x0400000e = (*(volatile u16 *)0x0400000e & ~3) | 2;
    *(volatile u16 *)0x04001008 = *(volatile u16 *)0x04001008 & ~3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 1;
    *(volatile u16 *)0x0400100c = (*(volatile u16 *)0x0400100c & ~3) | 2;
    *(volatile u16 *)0x0400100e = (*(volatile u16 *)0x0400100e & ~3) | 3;
    func_0208c940();
    *(volatile u32 *)0x04001000 |= 0x10000;
    data_ov022_021abaa0.timer -= 0x1000;
    if (data_ov022_021abaa0.timer < 0) state->timer = 0;
    blend = func_020b3870(-(state->timer << 4), state->duration);
    func_0208c884((u16 *)0x0400006c, blend);
    func_0208c884((u16 *)0x0400106c, blend);
    if (state->timer == 0) {
        int i;
        int slot;
        int count;
        func_0208c884((u16 *)0x0400006c, 0);
        func_0208c884((u16 *)0x0400106c, 0);
        data_ov022_021abaa0.duration = 0;
        data_ov022_021abaa0.timer = 0;
        *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x1100;
        count = data_ov022_021ab8fe[getLanguage()].value;
        state->width = 0;
        for (i = 0; i < count; i++) {
            slot = data_ov022_021ab8e4[getLanguage()].slots[i];
            if (slot == -1) state->width += 8;
            else state->width += data_ov022_021ab8a8[slot];
        }
        return 1;
    }
    return 0;
}

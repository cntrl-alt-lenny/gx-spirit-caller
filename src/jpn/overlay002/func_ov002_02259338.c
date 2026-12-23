#include "../game/ov002_selection.h"

typedef struct { u32 low:13; u32 side:1; u32 middle:8; u32 index:8; u32 high:2; } Entry;
typedef struct { char pad[0xd48]; int mode; int active; char pad2[0x30]; int error; int (*callback)(int,int,int); } State;
extern State data_ov002_022d008c;
extern int data_ov002_022cd65c[];
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern char data_ov002_022ce1a8[];
extern char data_ov002_022ce4a8[];
extern int func_ov002_021b9dec(int a,int b);
extern int func_ov002_022585a8(int card,int player,int slot);
extern int func_ov002_022588d8(int a,int b,int c);
extern int func_ov002_02258c64(int a,int b,int c);
extern int func_ov002_02258f70(int a,int b,unsigned int c);
extern int func_ov002_0225903c(int a,int b,int c,unsigned int d);
extern int func_ov002_022590fc(int a,int b);
extern int func_ov002_02259190(int a,int b);
extern int func_ov002_0226ea6c(int a,int b,int c,int d);
int func_ov002_02259338(int a,int b,unsigned int c)
{
    int result;
    if (!data_ov002_022d008c.active) return 0;
    switch (data_ov002_022d008c.mode) {
    case 1:
        switch (b) {
        case 12: case 13: case 14: case 15:
            result = func_ov002_022590fc(a,b);
            result |= func_ov002_02259190(a,b);
            if (a == data_ov002_022cd65c[1] && b == 13) result |= 0x1000;
            return result;
        }
        break;
    case 2: case 3:
        switch (b) {
        case 0: case 1: case 2: case 3: case 4:
            b += c;
            if (!((Entry *)(data_ov002_022cf08c + (a & 1)*0x868 + b*0x14 + 0x30))->low) return 0;
            return func_ov002_022588d8(func_ov002_021b9dec(a,b),a,b);
        case 5: case 6: case 7: case 8: case 9: case 10:
            b += c;
            if (!((Entry *)(data_ov002_022cf08c + (a & 1)*0x868 + b*0x14 + 0x30))->low) return 0;
            return func_ov002_02258c64(func_ov002_021b9dec(a,b),a,b);
        case 11:
            if (c >= *(u32 *)(data_ov002_022cf098 + (a & 1)*0x868)) return 0;
            return func_ov002_022585a8(((Entry *)(data_ov002_022cf08c + (a & 1)*0x868 + 0x120))[c].low,a,c);
        case 12: case 13: case 14: case 15:
            result = func_ov002_022590fc(a,b);
            result |= func_ov002_02259190(a,b);
            if (a == data_ov002_022cd65c[1] && b == 13) result |= 0x400;
            return result;
        }
        break;
    case 4: return func_ov002_02258f70(a,b,c);
    case 5: return func_ov002_0225903c((int)(data_ov002_022ce4a8 + (*(int *)(data_ov002_022ce1a8+0x484)-1)*0x18),a,b,c);
    case 6:
        if (a == data_ov002_022cd65c[1] && b == 11) {
            Entry *entry;
            if (c >= *(u32 *)(data_ov002_022cf098 + (a & 1)*0x868)) return 0;
            entry = &((Entry *)(data_ov002_022cf08c + (a & 1)*0x868 + 0x120))[c];
            return func_ov002_0226ea6c(a,entry->index*2+entry->side,1,data_ov002_022cd220.option);
        }
        break;
    case 7: case 9:
        if (data_ov002_022d008c.callback) {
            if (b == 11 && c >= *(u32 *)(data_ov002_022cf098 + (a & 1)*0x868)) return 0;
            return data_ov002_022d008c.callback(a,b,c);
        }
        break;
    case 8: case 10:
        if (data_ov002_022d008c.callback && (int)(b+c) <= 10) {
            if (data_ov002_022d008c.callback(*(int *)(data_ov002_022ce1a8+0x48c),a,b+c)) return 0x800;
            data_ov002_022d008c.error = 9;
        }
        break;
    }
    return 0;
}

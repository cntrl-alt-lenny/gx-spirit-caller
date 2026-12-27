typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Obj {
    u16 w0;
    u16 bit0 : 1;
    u16 rest : 15;
    u16 w4;
    u16 w6;
    u16 w8;
} Obj;

extern char data_ov002_022cf08c[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);
extern int Ov002_FindInHand(u32 bit, u32 w);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveDestinyHeroDasher(Obj *obj, int arg1)
{
    if (Ov002_CanActivateSpecialSummonWithFreeZone(obj, arg1) != 0) {
        int n = Ov002_FindInHand(obj->bit0, obj->w8);
        if (n >= 0) {
            func_ov002_0227acc8(obj->bit0, data_ov002_022cf08c + (obj->bit0 & 1) * 0x868 + 0x120 + n * 4, 1, obj->w0 << 16);
        }
    }
    return 0;
}

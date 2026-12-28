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

extern char gOv002_Duel[];
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_FindInHand(u32 player, u32 copy);
extern void func_ov002_0227adb8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveDestinyHeroDasher(Obj *obj, struct Ov002Effect *arg1)
{
    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)obj, arg1) != 0) {
        int n = Ov002_FindInHand(obj->bit0, obj->w8);
        if (n >= 0) {
            func_ov002_0227adb8(obj->bit0, gOv002_Duel + (obj->bit0 & 1) * 0x868 + 0x120 + n * 4, 1, obj->w0 << 16);
        }
    }
    return 0;
}

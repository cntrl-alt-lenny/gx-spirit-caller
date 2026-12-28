typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern s32 Ov002_IsZoneFreeIncludingBattle(s32 player, s32 slot);

typedef struct {
    u16 pad0;
    u16 lo : 1;
    u16 v : 5;
    u16 hi : 10;
} Obj;

s32 Ov002_FitsAdjacentFreeMonsterZone(Obj *obj, s32 a, s32 b) {
    s32 v;
    if (b > 4) {
        return 0;
    }
    v = obj->v;
    if (b == v - 1 || b == v + 1) {
        if (Ov002_IsZoneFreeIncludingBattle(a, b) == 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

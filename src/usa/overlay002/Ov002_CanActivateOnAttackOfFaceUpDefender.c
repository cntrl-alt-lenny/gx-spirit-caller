struct Obj { unsigned short _0; unsigned short side:1; unsigned short _p:5; unsigned short type:6; unsigned short _q:4; char _4[16]; int f14; };
struct G { int f0; int f4; int f8; char _c[20]; int f20; };
extern struct G gOv002_Battle;
extern unsigned short data_ov002_022cf0c2[];
extern unsigned short data_ov002_022cf0c4[];

int Ov002_CanActivateOnAttackOfFaceUpDefender(struct Obj *obj, int unused1) {
    unsigned int side;
    unsigned int idx;
    if (obj->type != 0x12) {
        return 0;
    }
    if (obj->f14 == 0) {
        return 0;
    }
    side = obj->side;
    if (gOv002_Battle.f0 != 1 - side) {
        return 0;
    }
    if (gOv002_Battle.f4 != side) {
        return 0;
    }
    if (gOv002_Battle.f8 != 0) {
        return 0;
    }
    idx = (gOv002_Battle.f4 & 1) * 0x868;
    if (*(unsigned short *)((char *)data_ov002_022cf0c4 + idx + gOv002_Battle.f20 * 20) == 0) {
        return 0;
    }
    return *(unsigned short *)((char *)data_ov002_022cf0c2 + idx + gOv002_Battle.f20 * 20) != 0;
}

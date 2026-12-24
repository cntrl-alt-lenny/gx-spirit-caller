typedef struct { int f0, f4, f8; int pad[4]; int f1c; } State;
typedef struct { int f0, f4; int pad[8]; int f28; int tail[3]; } Entry;
extern State gOv002_Battle;
extern Entry gOv002_BattleSides[];
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
int Ov002_GetBattleStatModifier(int id, int side) {
    int a = gOv002_Battle.f0;
    int b = gOv002_Battle.f4;
    int index = side ? 1-a : a;
    Entry *p = &gOv002_BattleSides[index];
    switch (id) {
    case 0x1184: return 1000 * (side && gOv002_Battle.f8 == 0 && Ov002_SlotHasAttribute(p->f0,p->f4,6));
    case 0x1397: return 500 * (gOv002_Battle.f8 == 0 && Ov002_SlotHasAttribute(p->f0,p->f4,2));
    case 0x1507: return 1000 * gOv002_Battle.f8;
    case 0x1952: return 500 * gOv002_Battle.f8;
    case 0x1508: return gOv002_Battle.f8 ? 0 : 1000;
    case 0x17ed: return 1000 * (gOv002_Battle.f8 == 0 && Ov002_SlotHasAttribute(p->f0,p->f4,1));
    case 0x18f2: return (side ? 500 : -500) * (gOv002_Battle.f8 == 0 && a != b);
    case 0x1a7a: return 200 * (gOv002_Battle.f8 == 0 && a != b) * p->f28;
    case 0x1aef: return 500 * (side && a != b && p->f4 == 4-gOv002_Battle.f1c);
    case 0x10c6: return !side && Ov002_SlotHasAttribute(p->f0,p->f4,1);
    case 0x1621: return !side && a != b;
    default: return -1;
    }
}

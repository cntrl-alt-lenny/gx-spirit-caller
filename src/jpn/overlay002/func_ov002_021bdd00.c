typedef unsigned int u32;
typedef unsigned short u16;
extern char data_ov002_022cf0cc[], data_ov002_022cf0c4[], data_ov002_022cf08c[], data_ov002_022cf0c8[];
struct Global { char pad[0x28]; int turn; };
extern struct Global gOv002_Battle;
struct Card { u32 id:13; u32 owner:1; u32 pad:8; u32 code:8; u32 rest:2; };
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_IsFieldSpell(int);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_CountMonsters(int);
extern int func_ov002_021b3f74(int, int, int, int);
extern int func_ov002_021b306c(int, int, int);
extern int func_ov002_021b3d48(int, int, int);
extern int Ov002_GetSlotEffectValue(int, int, int);
extern int func_ov002_021b3234(int, int);
extern int Ov002_CountInGrave(int, int);
int func_ov002_021bdd00(int a, int b) {
    u32 row = b * 0x14;
    u32 off = (a & 1) * 0x868;
    u32 f = *(u32 *)(data_ov002_022cf0cc + off + row);
    if (((f >> 22) & 1) == 0) return 0;
    if (((f >> 23) & 1) == 0) {
        { u32 w = *(u16 *)(data_ov002_022cf0c4 + off + row); if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            switch (Ov002_GetSlotCardId(a,b)) {
            case 0x174f: if (Ov002_IsFieldSpell(0x10f4) == 0) break;
            case 0x1411: case 0x170a: case 0x1723: case 0x18b9: case 0x18fc: case 0x1a62: return 0;
            case 0x14dc: case 0x1aec: case 0x1aed:
                if (Ov002_SlotHasEffect(a,b,Ov002_GetSlotCardId(a,b))) return 0;
                break;
            case 0x14d5: if (Ov002_CountMonsters(1-a)) return 0; break;
            case 0x19f8:
                if (Ov002_CountMonsters(1-a)) {
                    struct Card *p = (struct Card *)(data_ov002_022cf08c + off + 0x30 + row);
                    if (gOv002_Battle.turn == p->code * 2 + p->owner) return 0;
                }
                break;
            }
        }
        } if (func_ov002_021b3f74(a,b,0x16cb,4)) return 0;
        if (func_ov002_021b306c(a,b,0x1661)) return 0;
        if (Ov002_SlotHasEffect(a,b,0x18cb)) return 0;
        if (Ov002_SlotHasEffect(a,b,0x19ab)) return 0;
    }
    if (Ov002_SlotHasEffect(a,11,0x15ff)) return 0;
    if (Ov002_GetSlotCardId(a,b) == 0x18a6 && Ov002_SlotHasEffect(a,11,0x195b)) {
        int n = func_ov002_021b3d48(a,b,0x18a6);
        return n >= Ov002_GetSlotEffectValue(a,b,0x195b);
    }
    f = *(u32 *)((u32)data_ov002_022cf0cc + off + row);
    { u32 w = *(u16 *)(data_ov002_022cf0c4 + off + row); if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
        switch (Ov002_GetSlotCardId(a,b)) {
        case 0x1505: case 0x1644: case 0x1958:
            return Ov002_GetSlotEffectValue(a,b,0x1505) == 0;
        case 0x186c: {
            int n = func_ov002_021b3d48(a,b,0x186c);
            return n >= func_ov002_021b3234(a,b) + 1;
        }
        case 0x19c1: {
            int n = func_ov002_021b3d48(a,b,0x19c1);
            return n >= Ov002_CountInGrave(a,0x19c1) + 1;
        }
        case 0x1a4e:
            if (Ov002_GetSlotEffectValue(a,b,0x1505) == 0) return 1;
            return (u32)func_ov002_021b3d48(a,b,0x1a4e) >= *(u32 *)(data_ov002_022cf0c8 + off + row);
        case 0x1a79:
            if (*(u32 *)(data_ov002_022cf0c8 + off + row)) return 0;
            break;
        }
    }
    } return 1;
}

typedef unsigned int u32;
typedef unsigned short u16;
extern char data_ov002_022cf1ac[], data_ov002_022cf1a4[], data_ov002_022cf16c[], data_ov002_022cf1a8[];
struct Global { char pad[0x28]; int turn; };
extern struct Global data_ov002_022cd3f4;
struct Card { u32 id:13; u32 owner:1; u32 pad:8; u32 code:8; u32 rest:2; };
extern int func_ov002_021b9ecc(int, int);
extern int func_ov002_021bd6c8(int);
extern int func_ov002_021b3ecc(int, int, int);
extern int func_ov002_021bbf50(int);
extern int func_ov002_021b4054(int, int, int, int);
/* The original consumes r0 here; the existing void definition omits that return. */
extern int func_ov002_021b314c(int, int, int);
extern int func_ov002_021b3e28(int, int, int);
extern int func_ov002_021b4120(int, int, int);
extern int func_ov002_021b3314(int, int);
extern int func_ov002_021c2f24(int, int);
int func_ov002_021bdde0(int a, int b) {
    u32 row = b * 0x14;
    u32 off = (a & 1) * 0x868;
    u32 f = *(u32 *)(data_ov002_022cf1ac + off + row);
    if (((f >> 22) & 1) == 0) return 0;
    if (((f >> 23) & 1) == 0) {
        { u32 w = *(u16 *)(data_ov002_022cf1a4 + off + row); if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
            switch (func_ov002_021b9ecc(a,b)) {
            case 0x174f: if (func_ov002_021bd6c8(0x10f4) == 0) break;
            case 0x1411: case 0x170a: case 0x1723: case 0x18b9: case 0x18fc: case 0x1a62: return 0;
            case 0x14dc: case 0x1aec: case 0x1aed:
                if (func_ov002_021b3ecc(a,b,func_ov002_021b9ecc(a,b))) return 0;
                break;
            case 0x14d5: if (func_ov002_021bbf50(1-a)) return 0; break;
            case 0x19f8:
                if (func_ov002_021bbf50(1-a)) {
                    struct Card *p = (struct Card *)(data_ov002_022cf16c + off + 0x30 + row);
                    if (data_ov002_022cd3f4.turn == p->code * 2 + p->owner) return 0;
                }
                break;
            }
        }
        } if (func_ov002_021b4054(a,b,0x16cb,4)) return 0;
        if (func_ov002_021b314c(a,b,0x1661)) return 0;
        if (func_ov002_021b3ecc(a,b,0x18cb)) return 0;
        if (func_ov002_021b3ecc(a,b,0x19ab)) return 0;
    }
    if (func_ov002_021b3ecc(a,11,0x15ff)) return 0;
    if (func_ov002_021b9ecc(a,b) == 0x18a6 && func_ov002_021b3ecc(a,11,0x195b)) {
        int n = func_ov002_021b3e28(a,b,0x18a6);
        return n >= func_ov002_021b4120(a,b,0x195b);
    }
    f = *(u32 *)((u32)data_ov002_022cf1ac + off + row);
    { u32 w = *(u16 *)(data_ov002_022cf1a4 + off + row); if ((w & ~((f >> 6) & 1)) & ~(((f >> 1) | (f >> 2)) & 1)) {
        switch (func_ov002_021b9ecc(a,b)) {
        case 0x1505: case 0x1644: case 0x1958:
            return func_ov002_021b4120(a,b,0x1505) == 0;
        case 0x186c: {
            int n = func_ov002_021b3e28(a,b,0x186c);
            return n >= func_ov002_021b3314(a,b) + 1;
        }
        case 0x19c1: {
            int n = func_ov002_021b3e28(a,b,0x19c1);
            return n >= func_ov002_021c2f24(a,0x19c1) + 1;
        }
        case 0x1a4e:
            if (func_ov002_021b4120(a,b,0x1505) == 0) return 1;
            return (u32)func_ov002_021b3e28(a,b,0x1a4e) >= *(u32 *)(data_ov002_022cf1a8 + off + row);
        case 0x1a79:
            if (*(u32 *)(data_ov002_022cf1a8 + off + row)) return 0;
            break;
        }
    }
    } return 1;
}

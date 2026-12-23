#include "game/ov002_core.h"

typedef struct { u32 id:13; u32 rest:19; } Slot;
typedef struct { u16 id; u16 kind:4; u16 rest:12; u16 value; u16 next; } Effect;
extern char data_ov002_022cf08c[], data_ov002_022cf0c4[], data_ov002_022cf0cc[];
extern char data_ov002_022cf0c8[], data_ov002_022cf0c6[], data_ov002_022d008c[];
extern Effect data_ov002_022d0570[];
extern int func_0202b89c(int);
extern int func_0202b8cc(int);
extern int func_0202f1c4(int);
extern int func_ov002_021b3538(int, int);
extern int func_ov002_021b8eec(int, int);
extern int func_ov002_021b9dec(int, int);
extern int func_ov002_021bbf20(int, int (*)(int));
extern int func_ov002_021bd49c(u32, u32);
extern int func_ov002_021c2e44(int, int);
extern void func_ov002_021c4bbc(int, int, Ov002CardStats *);
void func_ov002_021c45c8(int side, int slot, Ov002CardStats *out)
{
    int pos = slot * 20;
    int off = (side & 1) * 0x868;
    u32 flags;
    int active;
    int swapped;
    int id;
    Effect *e;
    int effect;
    u32 link;
    Ov002CardStats temp;
    id = ((Slot *)(data_ov002_022cf08c + off + 0x30 + pos))->id;
    flags = *(u32 *)(data_ov002_022cf0cc + off + pos);
    active = *(u16 *)(data_ov002_022cf0c4 + off + pos);
    active = active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1);
    out->id = id;
    swapped = 0;
    out->baseAttack = func_0202b89c(out->id);
    out->baseDefense = func_0202b8cc(out->id);
    if (*(u16 *)(data_ov002_022cf0c4 + off + pos) == 0) return;
    out->id = func_ov002_021b9dec(side, slot);
    switch (out->id) {
    case 0x120e:
        if (*(u32 *)(data_ov002_022cf0c8 + off + pos) != 0) {
            if (*(u32 *)(data_ov002_022d008c + 0xcf0) > *(u32 *)(data_ov002_022cf0c8 + off + pos)) {
                out->baseAttack *= 2; out->baseDefense *= 2;
            } else {
                out->baseAttack = (out->baseAttack + 1) >> 1; out->baseDefense = (out->baseDefense + 1) >> 1;
            }
        }
        break;
    case 0x1472:
        if (func_ov002_021b8eec(side, slot)) { out->baseAttack = 1600; out->baseDefense = 1800; }
        break;
    case 0x14fc: swapped = 1; break;
    case 0x1636:
        if (func_ov002_021b8eec(side, slot)) out->baseDefense = 3000;
        break;
    case 0x172f:
        if (func_ov002_021b8eec(side, slot)) { out->baseAttack = 1800; out->baseDefense = 500; }
        break;
    case 0x1809:
        if (func_ov002_021b8eec(side, slot)) out->baseDefense = 2000;
        break;
    case 0x1838:
        if (*(int *)(data_ov002_022cf0c8 + off + pos)) { out->baseAttack /= 2; out->baseDefense /= 2; }
        break;
    case 0x1864:
        if (*(int *)(data_ov002_022cf0c8 + off + pos)) out->baseAttack = 2000;
        break;
    case 0x18b0:
        if (active) out->baseDefense = func_ov002_021bd49c(side, 6) * 700;
        break;
    case 0x18c5:
        if (active) {
            int a = func_ov002_021c2e44(side, 0xfbe);
            out->baseAttack = a * 1000 + func_ov002_021c2e44(side, 0x18c5) * 1000;
        }
        break;
    case 0x18b4: case 0x18fb:
        out->baseAttack = *(int *)(data_ov002_022cf0c8 + off + pos);
        out->baseDefense = *(int *)(data_ov002_022cf0c8 + off + pos);
        break;
    case 0x191b:
        if (active) out->baseAttack = func_ov002_021bd49c(side, 9) * 1000;
        break;
    case 0x19d2:
        if (*(int *)(data_ov002_022cf0c8 + off + pos)) {
            int t = out->baseAttack; out->baseAttack = out->baseDefense; out->baseDefense = t;
        }
        break;
    case 0x1a1e:
        if (active && func_ov002_021bbf20(side, func_0202f1c4) >= 2) { out->baseAttack *= 2; out->baseDefense *= 2; }
        break;
    case 0x1a4e:
        out->baseAttack = *(int *)(data_ov002_022cf0c8 + off + pos) * 800;
        out->baseDefense = *(int *)(data_ov002_022cf0c8 + off + pos) * 800;
        break;
    case 0x19ed:
        id = func_ov002_021b3538(side, slot);
        if (id != 0xffff) {
            func_ov002_021c4bbc(id & 0xff, ((u16)id >> 8) & 0xff, &temp);
            out->baseAttack = temp.attack; out->baseDefense = temp.defense;
        }
        swapped = 1;
        break;
    }
    link = *(u16 *)(data_ov002_022cf0c6 + off + pos);
    while (link != 0) {
        e = &data_ov002_022d0570[link];
        int kind = e->kind;
        effect = e->id;
        link = e->next;
        switch (kind) { case 2: case 4: case 5:
            switch (effect) {
            case 0x12cb: case 0x19f1:
                if (!swapped) { int t = out->baseAttack; out->baseAttack = out->baseDefense; out->baseDefense = t; }
                break;
            case 0x14b0: out->baseAttack = e->value; break;
            case 0x1602: case 0x1608:
                e = &data_ov002_022d0570[link];
                out->baseAttack = e->value;
                e = &data_ov002_022d0570[e->next];
                out->baseDefense = e->value;
                link = e->next;
                break;
            case 0x1621: out->baseAttack = 200; break;
            }
        }
    }
}

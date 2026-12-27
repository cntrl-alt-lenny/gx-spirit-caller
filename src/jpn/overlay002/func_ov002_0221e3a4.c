typedef unsigned short u16;
typedef unsigned int u32;

struct St {
    u16 f0;
    u16 player : 1;
    u16 idx : 5;
    u16 _p : 10;
};

struct Row {
    u32 a : 13;
    u32 side : 1;
    u32 _b : 18;
};

extern char data_ov002_022cf08c[];
extern int Ov002_ResolveEquipTarget(struct St *effect);
extern int Ov002_GetSlotAttack(int player, int i);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);

int func_ov002_0221e3a4(struct St *st)
{
    int i;
    int off;
    int total;
    total = 0;
    Ov002_ResolveEquipTarget(st);
    i = total;
    off = i;
    do {
        char *base = data_ov002_022cf08c + (st->player & 1) * 0x868;
        struct Row *r = (struct Row *)(base + 0x30 + off);
        if (r->a != 0 && *(u16 *)(base + off + 0x38) != 0 && st->player != r->side) {
            total += Ov002_GetSlotAttack(st->player, i);
        }
        i++;
        off += 0x14;
    } while (i <= 4);
    if (total > 0xffff) {
        total = 0xffff;
    }
    Ov002_QueueSetSlotCounter(st->player, st->idx, total);
    return 0;
}

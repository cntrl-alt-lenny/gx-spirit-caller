typedef unsigned int u32;
typedef unsigned short u16;
struct Bits { u32 id:13; u32 flag:1; u32 pad:8; u32 idx:8; u32 rest:2; };
struct Slot { u32 pad[14]; u16 h38; u16 pad3a; int w3c; u32 w40; };
struct Ctx { char pad[0xcec]; int w; };
extern char data_ov002_022cf16c[];
extern struct Ctx data_ov002_022d016c;
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern void Ov002_QueueGainLifePoints(int player, int amount);
int func_ov002_02255344(void)
{
    int result = 0;
    int i, player, j, amount;
    struct Bits *q;
    struct Slot *p;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022d016c.w ^ i;
        q = (struct Bits *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x94);
        p = (struct Slot *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x64);
        for (j = 5; j < 10; j++) {
            if (q->id == 0x1405 && (amount = p->w3c) != 0) {
                u32 f;
                Ov002_QueueSetSlotCounter(player, j, 0);
                f = p->w40;
                if (p->h38 & ~((f >> 6) & 1) & ~(((f >> 1) | (f >> 2)) & 1)) {
                    Ov002_QueueCardActivation(player, j, q->idx * 2 + q->flag);
                    Ov002_QueueGainLifePoints(player, amount * 500);
                    result = 1;
                }
            }
            q = (struct Bits *)((char *)q + 0x14);
            p = (struct Slot *)((char *)p + 0x14);
        }
    }
    return result;
}



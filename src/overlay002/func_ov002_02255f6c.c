typedef unsigned short u16;
typedef unsigned int u32;
struct Ctx { char pad[0xcec]; int w; };
struct Node { u16 id; u16 kind:4; u16 rest:12; u16 pair; u16 next; };
struct Card { u32 id:13; u32 rest:19; };
struct Player { char pad[0x116]; u16 head; char pad118[8]; struct Card cards[466]; };
extern struct Ctx data_ov002_022d016c;
extern struct Player data_ov002_022cf16c[];
extern struct Node data_ov002_022d0650[];
extern int func_ov002_021b4054(int arg0, int arg1, int arg2, int arg3);
/* Defined with u32 parameters; declared int here, as in func_ov002_021d2140.c,
 * because this caller only matches without the int to u32 conversion. */
extern int func_ov002_021b9aa8(int a, int b);
extern int func_ov002_021d5c50(int arg0, int arg1, int unused2, int unused3);
extern void func_ov002_021df6d4(int arg0, int arg1);
/* This caller passes a player number and a card pointer through the thunk. */
extern void func_ov002_021e2550(int self, int a, struct Card *b, int c);

int func_ov002_02255f6c(void)
{
    int result, i, side;
    int index;
    struct Node *node;
    int slot;

    result = 0;
    for (i = 0; i < 2; i++) {
        side = data_ov002_022d016c.w ^ i;
        if (!func_ov002_021b4054(side, 11, 0x188c, 2))
            continue;
        index = data_ov002_022cf16c[side & 1].head;
        while (index) {
            node = &data_ov002_022d0650[index];
            index = node->next;
            if (node->kind != 2 || node->id != 0x188c)
                continue;
            slot = func_ov002_021b9aa8(side, node->pair);
            if (slot >= 0) {
                if (!result)
                    func_ov002_021df6d4(1 - side, 0x188c);
                func_ov002_021e2550(side, slot, data_ov002_022cf16c[side & 1].cards + slot, 1);
                result = 1;
            }
            func_ov002_021d5c50(side, 11, 0x188c, node->pair);
        }
    }
    return result;
}

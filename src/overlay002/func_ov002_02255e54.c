typedef unsigned short u16;
typedef unsigned int u32;
struct Ctx { char pad[0xcec]; int w; };
struct Node { u16 id; u16 type:4; u16 rest:12; u16 slot; u16 next; };
struct Player { char pad[0x116]; u16 head; char pad118[8]; u32 cards[466]; };
extern struct Ctx data_ov002_022d016c;
extern struct Player data_ov002_022cf16c[];
extern struct Node data_ov002_022d0650[];
extern int func_ov002_021b4054(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021b9aa8(int a, int b);
extern int func_ov002_021d5c50(int arg0, int arg1, int unused2, int unused3);
extern void func_ov002_021df6d4(int arg0, int arg1);
extern void func_ov002_021e2550(int self, int a, int b, int c);
int func_ov002_02255e54(void)
{
    int result = 0;
    int player;
    u32 node;
    struct Node *p;
    int index;
    int i;
    for (i = 0; i < 2; i++) {
        player = data_ov002_022d016c.w ^ i;
        if (func_ov002_021b4054(player, 11, 0x123b, 2)) {
            node = data_ov002_022cf16c[player & 1].head;
            while (node != 0) {
                p = &data_ov002_022d0650[node];
                node = p->next;
                if (p->type == 2 && p->id == 0x123b) {
                    index = func_ov002_021b9aa8(player, p->slot);
                    if (index >= 0) {
                        if (result == 0) {
                            func_ov002_021df6d4(1 - player, 0x123b);
                        }
                        func_ov002_021e2550(player, index, (int)&data_ov002_022cf16c[player & 1].cards[index], 1);
                        result = 1;
                    }
                    func_ov002_021d5c50(player, 11, 0x123b, p->slot);
                }
            }
        }
    }
    return result;
}
